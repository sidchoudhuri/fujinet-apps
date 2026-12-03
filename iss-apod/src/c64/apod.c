/**
 * ISS tracker and APOD for the C64 Ultimate
 *
 * Sid Choudhuri (m0nde).
 * @license gpl v. 3
 *
 * @brief NASA's Astronomy Picture of the Day, converted to multicolour by
 * fujinet-uci-relay (/c64/apod), and its explanation (/c64/apod/text)
 */

#include <c64.h>
#include <6502.h>
#include <conio.h>
#include <string.h>
#include <stdio.h>
#include "c64u.h"
#include "apod.h"

#define PPORT ((unsigned char *)0x0001)
#define HIRES ((unsigned char *)0xE000)  // bitmap (as set up by TGI)
#define SCRRAM ((unsigned char *)0xD000) // screen RAM, under the I/O area
#define COLRAM ((unsigned char *)0xD800)

#define HEAD 51
#define PICTURE (HEAD + 10001)

static unsigned char hdr[HEAD];      // date, kind, title
static unsigned char scr[1000];      // screen RAM (colours 1 and 2)
static unsigned char col[1000];      // colour RAM (colour 3)
static unsigned char bg;
static unsigned int pos;
static unsigned char loaded;         // a picture is in memory

static char date[11];                // the date shown, "YYYY-MM-DD"
static char url[48];
static char text[2400];              // the explanation

// Reply bytes go straight to where they belong: the bitmap into its place,
// the colours into buffers until the screen is switched over
static void sink(unsigned char b)
{
  if (pos < HEAD)
    hdr[pos] = b;
  else if (pos < HEAD + 8000)
    HIRES[pos - HEAD] = b;           // RAM under the KERNAL: writes go to RAM
  else if (pos < HEAD + 9000)
    scr[pos - HEAD - 8000] = b;
  else if (pos < HEAD + 10000)
    col[pos - HEAD - 9000] = b;
  else if (pos == HEAD + 10000)
    bg = b;
  ++pos;
}

static void make_url(const char *path, int offset)
{
  strcpy(url, path);
  if (date[0]) {
    strcat(url, "?date=");
    strcat(url, date);
    if (offset)
      sprintf(url + strlen(url), "&offset=%d", offset);
  }
}

unsigned char apod_load(int offset)
{
  unsigned int n;

  make_url("/c64/apod", offset);
  VIC.ctrl1 &= ~0x10;                // blank the screen while the bitmap arrives
  VIC.bordercolor = COLOR_GRAY1;
  pos = 0;
  c64u_sink = sink;
  n = c64u_http_get(url, 0, 0);
  c64u_sink = 0;
  VIC.bordercolor = COLOR_BLACK;

  if (n < PICTURE) {
    loaded = 0;
    return APOD_FAILED;
  }
  memcpy(date, hdr, 10);
  date[10] = 0;
  loaded = (hdr[10] == 0x69 || hdr[10] == 0x76);  // ASCII 'i' picture, 'v' video
  return loaded ? APOD_OK : APOD_NO_PICTURE;
}

void apod_show(void)
{
  unsigned char b = *PPORT;

  SEI();
  *PPORT = 0x30;                     // RAM everywhere: reach $D000
  memcpy(SCRRAM, scr, 1000);
  *PPORT = b;
  CLI();
  memcpy(COLRAM, col, 1000);
  VIC.spr_ena = 0;
  VIC.bgcolor0 = bg;
  VIC.bordercolor = COLOR_BLACK;
  VIC.ctrl2 |= 0x10;                 // multicolour
  VIC.ctrl1 |= 0x10;                 // screen on
}

unsigned char apod_loaded(void)
{
  return loaded;
}

const char *apod_date(void)
{
  return date;
}

/* ---------------------------------------------------------------------------
   The explanation, on a text screen
--------------------------------------------------------------------------- */

static unsigned char save_dd00, save_d011, save_d016, save_d018;

static void text_mode(void)
{
  save_dd00 = CIA2.pra;
  save_d011 = VIC.ctrl1;
  save_d016 = VIC.ctrl2;
  save_d018 = VIC.addr;
  VIC.ctrl1 = 0x0B;                  // text, screen off while it's set up
  VIC.ctrl2 = 0x08;
  CIA2.pra = (CIA2.pra & 0xFC) | 0x03; // VIC bank 0: screen at $0400
  VIC.addr = 0x17;                   // lower/upper case characters
  bgcolor(COLOR_BLACK);
  bordercolor(COLOR_BLACK);
  clrscr();
  VIC.ctrl1 = 0x1B;
}

static void graphics_mode(void)
{
  VIC.ctrl1 = save_d011 & ~0x10;
  CIA2.pra = save_dd00;
  VIC.addr = save_d018;
  VIC.ctrl2 = save_d016;
  VIC.ctrl1 = save_d011;
}

// ASCII from the server to PETSCII for the screen
static unsigned char petscii(unsigned char c)
{
  if (c >= 0x41 && c <= 0x5A)
    return c + 0x80;
  if (c >= 0x61 && c <= 0x7A)
    return c - 0x20;
  if (c < 0x20 || c > 0x7E)
    return ' ';
  return c;
}

// Show the explanation a page at a time. Returns the key that ended it.
unsigned char apod_text(void)
{
  unsigned int n, i;
  unsigned char line, x, c;

  make_url("/c64/apod/text", 0);
  c64u_sink = 0;
  n = c64u_http_get(url, (unsigned char *)text, sizeof(text) - 1);
  text[n] = 0;

  text_mode();
  if (!n) {
    textcolor(COLOR_LIGHTRED);
    cputs("Couldn't get the text.\r\n");
  }

  i = 0;
  for (;;) {
    // One page: 23 lines, then the keys
    clrscr();
    textcolor(COLOR_WHITE);
    for (line = 0; line < 23 && text[i]; ++line) {
      x = 0;
      while (text[i] && text[i] != 0x0A) {
        cputc(petscii(text[i++]));
        ++x;
      }
      if (text[i] == 0x0A)
        ++i;
      if (x < 40)
        cputs("\r\n");
      textcolor(COLOR_GRAY3);
    }
    gotoxy(0, 24);
    textcolor(COLOR_GRAY2);
    cputs(text[i] ? "SPACE: more   any other key: back" : "Any key: back");
    c = cgetc();
    if (!text[i] || c != ' ')
      break;
  }

  graphics_mode();
  return c;
}
