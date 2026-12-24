#pragma once
#include <pebble.h>

#define ICON_H 11

typedef enum {
	ICON_THERMOMETER,
	ICON_DROPLET,
	ICON_UMBRELLA,
	ICON_CALM,
	ICON_HEART,
	ICON_FOOT,
	/* Eight arrows, clockwise from north, pointing at where the wind is from. */
	ICON_ARROW_N,
	ICON_ARROW_NE,
	ICON_ARROW_E,
	ICON_ARROW_SE,
	ICON_ARROW_S,
	ICON_ARROW_SW,
	ICON_ARROW_W,
	ICON_ARROW_NW,
} IconId;

int icon_width(IconId icon);

/* Draws in the current stroke color, top left corner at origin. */
void icon_draw(GContext *ctx, IconId icon, GPoint origin);
