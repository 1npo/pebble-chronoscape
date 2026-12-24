#pragma once

/* Geometry for emery (200x228). All values are pixels. */

/* Both boxes, borders included. */
#define BOX_X 11
#define BOX_W 177

/* Weather box: a 175x45 banner inside a 1 px border. */
#define WX_BOX_Y 12
#define WX_BOX_H 47

#define WX_TEXT_Y 64
#define WX_TEXT_H 22

#define TIME_BOX_Y 93
#define TIME_BOX_H 76

/* The rest are relative to the time box. */
#define DATE_X 5
#define DATE_Y 0
#define DATE_W 90
#define DATE_H 22

#define DAY_RADIUS 3
#define DAY_GAP 3
#define DAY_RIGHT 5 /* from the last circle to the box edge */
#define DAY_CENTER_Y 12

#define TIME_Y 16
#define TIME_W 156
#define TIME_H 60

#define AMPM_GAP 2
#define AMPM_Y 54
#define AMPM_W 9
#define AMPM_H 18
