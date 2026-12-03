/**
 * ISS tracker and APOD for the C64 Ultimate
 *
 * Based on the #FujiNet ISS tracker for C64 by Thomas Cherryhomes.
 * C64 Ultimate version: Sid Choudhuri (m0nde).
 * @license gpl v. 3
 *
 * @brief Satellite position fetch, over the Ultimate's network (c64u.c)
 */

#include <string.h>
#include <stdlib.h>
#include "c64u.h"

static const char url[] = "http://api.open-notify.org/iss-now.json";

static unsigned char buf[400];
static unsigned int len;

/**
 * @brief The value of "key" in the JSON in buf, copied into out
 * @param key the key, as a C string (this file's literals are PETSCII; the
 *            JSON is ASCII, so letters are converted while comparing)
 * @return 1 if found
 */
static unsigned char json_value(const char *key, char *out, unsigned char outlen)
{
  unsigned int i, j, k;
  unsigned char c, n = 0;

  for (i = 0; i + 2 < len; ++i) {
    if (buf[i] != '"')
      continue;
    for (k = 0; key[k]; ++k) {
      c = key[k];
      if (c >= 0x41 && c <= 0x5A)  // PETSCII lower case to ASCII
        c += 0x20;
      if (i + 1 + k >= len || buf[i + 1 + k] != c)
        break;
    }
    if (key[k] || i + 1 + k >= len || buf[i + 1 + k] != '"')
      continue;
    // After the key: spaces, ':', spaces, then a quoted string or a number
    j = i + 2 + k;
    while (j < len && (buf[j] == ' ' || buf[j] == ':'))
      ++j;
    if (j < len && buf[j] == '"')
      ++j;
    while (j < len && n + 1 < outlen && buf[j] != '"' && buf[j] != ',' && buf[j] != 0x7D)  // '}' (not in PETSCII)
      out[n++] = buf[j++];
    out[n] = 0;
    return 1;
  }
  return 0;
}

/**
 * @brief fetch satellite telemetry, and return as ints and strings
 * @param lon pointer to integer longitude
 * @param lat pointer to integer latitude
 * @param lon_s pointer to longitude string (for showing floating point val)
 * @param lat_s pointer to latitude string (for showing floating point val)
 * @param ts pointer to timestamp
 * @return 1 on success
 */
unsigned char fetch(int *lon, int *lat, char *lon_s, char *lat_s, unsigned long *ts)
{
  static char tmp[20];

  c64u_sink = 0;
  len = c64u_http_get(url, buf, sizeof(buf) - 1);
  if (!len)
    return 0;
  buf[len] = 0;

  if (!json_value("timestamp", tmp, sizeof(tmp)))
    return 0;
  *ts = atol(tmp);

  if (!json_value("longitude", tmp, sizeof(tmp)))
    return 0;
  strncpy(lon_s, tmp, 15);
  *lon = atoi(tmp);

  if (!json_value("latitude", tmp, sizeof(tmp)))
    return 0;
  strncpy(lat_s, tmp, 15);
  *lat = atoi(tmp);

  return 1;
}
