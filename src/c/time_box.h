#pragma once
#include <pebble.h>

/* The bordered box holding the date, the day circles, the time and A/P. */
void time_box_load(Layer *parent);
void time_box_unload(void);
void time_box_update(const struct tm *now);
