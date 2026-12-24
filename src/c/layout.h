#pragma once

/* Geometry for emery (200x228). All values are pixels. */

/* Both boxes, borders included. */
#define BOX_X 11
#define BOX_W 177
#define BOX_RADIUS 6

/* Weather box: a 175x45 banner inside a 1 px border. */
#define WX_BOX_Y 18
#define WX_BOX_H 47

/* The condition, then the values. */
#define WX_COND_Y 64
#define WX_COND_H 21
#define WX_TEXT_Y 81
#define WX_TEXT_H 22
/* The rest of the weather string is relative to its own top. */
#define WX_ICON_Y 8
#define WX_ICON_GAP 2
#define WX_ITEM_GAP 7
#define WX_ICON_GAP_TIGHT 1
#define WX_ITEM_GAP_TIGHT 4

#define TIME_BOX_Y 109
#define TIME_BOX_H 76

/* The rest are relative to the time box. */
#define DATE_X 5
#define DATE_Y 0
#define DATE_W 98
#define DATE_H 22

#define DAY_RADIUS 3
#define DAY_GAP 3
#define DAY_RIGHT 5 /* from the last circle to the box edge */
#define DAY_CENTER_Y 12

#define TIME_Y 10
#define TIME_H 66
#define DIGITS_W 60 /* two digits */

/* The colon is two dots, drawn smaller and closer than the font's own. */
#define COLON_W 13
#define COLON_RADIUS 3
#define COLON_TOP_Y 38
#define COLON_BOTTOM_Y 56

#define AMPM_GAP 2
#define AMPM_Y 56
#define AMPM_W 9
#define AMPM_H 18

#define STATUS_Y 191
#define STATUS_H 22
/* The rest are relative to the status string. */
#define STATUS_ICON_Y 8
#define STATUS_ICON_GAP 2
#define STATUS_ITEM_GAP 6
#define STATUS_ICON_GAP_TIGHT 1
#define STATUS_ITEM_GAP_TIGHT 3
#define BATTERY_Y 8
#define BATTERY_MIN_W 16
#define BATTERY_NUB_W 2
#define BATTERY_NUB_H 5
