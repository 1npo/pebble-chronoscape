#pragma once
#include <pebble.h>

/* The battery, heart rate and step string beneath the time box. */
void status_load(Layer *parent);
/* Also saves the last heart rate reading. */
void status_unload(void);
