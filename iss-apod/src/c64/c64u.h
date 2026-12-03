/*
  C64 Ultimate support: runs the game with no FujiNet, using the
  Ultimate Command Interface (UCI) network target for HTTP and the
  drive the game was loaded from for app keys.
*/
#ifndef C64U_H
#define C64U_H

#include <stdint.h>

// Startup check (Command Interface, network, server). Runs once, on the first
// app key or network call: loadPrefs() at the top of main(), before the graphics.
void c64u_startup(void);

// Drive the game was loaded from (app keys and the server setting are kept there)
extern unsigned char c64u_dev;

// When set, body bytes go to this function instead of the buffer (for
// replies too big for a buffer); the byte count is still returned
extern void (*c64u_sink)(unsigned char b);

// HTTP GET of url's path on the server set at startup. The body goes to buffer.
// Returns the number of body bytes read, or 0 on any error.
uint16_t c64u_http_get(const char *url, unsigned char *buffer, uint16_t max_len);

#ifdef C64U_DEBUG
// Debug build: the program shows this line after every request
void c64u_debug(const char *line);
#endif

#endif /* C64U_H */
