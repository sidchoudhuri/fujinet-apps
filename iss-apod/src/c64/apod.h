#ifndef APOD_H
#define APOD_H

#define APOD_OK         0
#define APOD_NO_PICTURE 1  // a day with no picture (the text is still there)
#define APOD_FAILED     2

// Load the picture of the day: offset 0 is the date shown (today at first),
// -1 the day before, 1 the day after. The screen is blank while it loads.
unsigned char apod_load(int offset);
void apod_show(void);
void apod_off(void);  // before leaving the picture for the map
unsigned char apod_loaded(void);
const char *apod_date(void);

// The title and explanation on a text screen; returns the last key pressed
unsigned char apod_text(void);

#endif /* APOD_H */
