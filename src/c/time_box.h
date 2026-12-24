#pragma once
#include <pebble.h>

/* The bordered box holding the date, the day circles, the time and A/P. */
void time_box_load(Layer *parent);
void time_box_unload(void);
void time_box_update(const struct tm *now);
/* A tm_wday value, 0 (Sunday) to 6. Saved across restarts. */
void time_box_set_week_start(int wday);
