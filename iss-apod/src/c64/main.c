/**
 * ISS tracker and APOD for the C64 Ultimate
 *
 * Based on the #FujiNet ISS tracker for C64 by Thomas Cherryhomes.
 * C64 Ultimate version and APOD: Sid Choudhuri (m0nde).
 * @license gpl v. 3
 *
 * @brief main(): the ISS map, and NASA's Astronomy Picture of the Day
 *
 * Keys, on the map:      A  picture of the day
 * on the picture:        < >  day before / after (also , . and the cursor keys)
 *                        T  title and explanation
 *                        I  back to the map (also RUN/STOP)
 */

#include <c64.h>
#include <tgi.h>
#include <conio.h>
#include <peekpoke.h>
#include <stdbool.h>
#include <string.h>
#include "c64u.h"
#include "map.h"
#include "fetch.h"
#include "osd.h"
#include "satellite.h"
#include "text.h"
#include "apod.h"

#define UPDATE_JIFFIES 600  // about 10-12 seconds between ISS updates

#define MODE_ISS  0
#define MODE_APOD 1

unsigned long ts;
char lon_s[16], lat_s[16];
int lon, lat;
unsigned char have_pos;

#ifdef C64U_DEBUG
// Debug build: the last request's result on row 21, kept for 2 seconds
static char dbg[41];
void c64u_debug(const char *line)
{
  unsigned char k;
  strncpy(dbg, line, 40);
  for (k = (unsigned char)strlen(dbg); k < 40; ++k)
    dbg[k] = ' ';
  dbg[40] = 0;
  VIC.ctrl1 |= 0x10;  // screen on, even while a picture loads
  graphics_gotoxy(0, 21);
  text(dbg, true);
  for (k = 0; k < 100; ++k)
    waitvsync();
}
#endif

static unsigned int jiffies(void)
{
  unsigned int j;
  do {
    j = (PEEK(0xA1) << 8) | PEEK(0xA2);
  } while (j != ((PEEK(0xA1) << 8) | PEEK(0xA2)));
  return j;
}

static void iss_screen(bool failed)
{
  apod_off();
  VIC.ctrl2 &= ~0x10;  // hi-res
  VIC.bordercolor = COLOR_BLACK;
  map();
  VIC.ctrl1 |= 0x10;   // screen on (it's off while a picture loads)
  graphics_gotoxy(0, 22);
  if (failed)
    text("  COULDN'T GET THE PICTURE: A TO RETRY  ", false);
#ifdef C64U_DEBUG
  if (dbg[0]) {
    graphics_gotoxy(0, 21);
    text(dbg, true);
  }
#endif
  else
    text("      A: ASTRONOMY PICTURE OF THE DAY    ", false);
  if (have_pos) {
    osd(lon_s, lat_s, ts);
    satellite(lon, lat);
  }
}

static void iss_update(void)
{
  if (fetch(&lon, &lat, lon_s, lat_s, &ts)) {
    have_pos = 1;
    osd(lon_s, lat_s, ts);
    satellite(lon, lat);
  }
}

// Load and show a picture; a day without one shows its text, then a blank
// picture. A failed load has overwritten the bitmap, so the picture that was
// shown is loaded again. Returns false when nothing could be loaded.
static bool apod_go(int offset)
{
  unsigned char r = apod_load(offset);

  if (r == APOD_FAILED && offset)
    r = apod_load(0);
  if (r == APOD_FAILED)
    return false;
  apod_show();
  if (r == APOD_NO_PICTURE) {
    apod_text();
    apod_show();
  }
  return true;
}

void main(void)
{
  unsigned char mode = MODE_ISS, c;
  unsigned int last;

  // Command Interface, network and server check, on the text screen
  c64u_startup();

  tgi_install(c64_hi_tgi);
  tgi_init();
  tgi_clear();

  iss_screen(false);
  iss_update();
  last = jiffies();

  for (;;) {
    if (mode == MODE_ISS && jiffies() - last >= UPDATE_JIFFIES) {
      iss_update();
      last = jiffies();
    }

    if (!kbhit())
      continue;
    c = cgetc();

    if (mode == MODE_ISS) {
      if (c == 'a' || c == 'A') {
        if (apod_go(0)) {
          mode = MODE_APOD;
        } else {
          iss_screen(true);
        }
      }
      continue;
    }

    // Picture of the day
    switch (c) {
      case ',': case '<': case CH_CURS_LEFT:
      case '.': case '>': case CH_CURS_RIGHT:
        if (!apod_go((c == ',' || c == '<' || c == CH_CURS_LEFT) ? -1 : 1)) {
          mode = MODE_ISS;
          iss_screen(true);
          last = jiffies() - UPDATE_JIFFIES;
        }
        break;
      case 't': case 'T':
        apod_text();
        apod_show();
        break;
      case 'i': case 'I': case CH_STOP:
        mode = MODE_ISS;
        iss_screen(false);
        iss_update();
        last = jiffies();
        break;
    }
  }
}
