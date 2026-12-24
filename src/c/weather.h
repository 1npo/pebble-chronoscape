#pragma once
#include <pebble.h>

/* The banner box and the weather string beneath it. */
void weather_load(Layer *parent);
void weather_unload(void);

/* Ask the phone for current conditions. */
void weather_request(void);
void weather_handle_message(DictionaryIterator *iter);
