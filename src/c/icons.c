#include "icons.h"

#define ARROW_SIZE ICON_H

/* One string per row; '#' is a pixel. */
typedef const char *const Pattern[ICON_H];

static Pattern s_thermometer = {
	" ### ", " # # ", " # # ", " # # ", " ### ", " ### ",
	" ### ", "#####", "#####", "#####", " ### ",
};

static Pattern s_droplet = {
	"   #   ", "   #   ", "  ###  ", "  ###  ", " ##### ", " ##### ",
	"#######", "#######", "#######", " ##### ", "  ###  ",
};

static Pattern s_umbrella = {
	"     #     ", "   #####   ", " ######### ", "###########",
	"###########", "     #     ", "     #     ", "     #     ",
	"     #     ", "   # #     ", "    #      ",
};

static Pattern s_calm = {
	"       ", "       ", "  ###  ", " #   # ", "#     #", "#     #",
	"#     #", " #   # ", "  ###  ", "       ", "       ",
};

static Pattern s_heart = {
	"           ", " ###   ### ", "##### #####", "###########",
	"###########", " ######### ", "  #######  ", "   #####   ",
	"    ###    ", "     #     ", "           ",
};

/* A bare sole and toes. */
static Pattern s_foot = {
	" ## ## # ", " ## ## # ", "         ", " ####### ",
	"######## ", "######## ", " ######  ", "  ####   ",
	"  ####   ", " #####   ", "  ###    ",
};

/* The other six arrows are quarter turns of these two. */
static Pattern s_arrow_n = {
	"     #     ", "    ###    ", "   #####   ", "  #######  ",
	" ######### ", "    ###    ", "    ###    ", "    ###    ",
	"    ###    ", "    ###    ", "    ###    ",
};

static Pattern s_arrow_ne = {
	"           ", "   ########", "    #######", "     ######",
	"      #####", "     ######", "    ### ###", "   ###   ##",
	"  ###     #", " ###       ", "  #        ",
};

static const char *const *pattern_for(IconId icon)
{
	switch (icon) {
	case ICON_THERMOMETER:
		return s_thermometer;
	case ICON_DROPLET:
		return s_droplet;
	case ICON_UMBRELLA:
		return s_umbrella;
	case ICON_CALM:
		return s_calm;
	case ICON_HEART:
		return s_heart;
	case ICON_FOOT:
		return s_foot;
	default:
		return (icon - ICON_ARROW_N) % 2 ? s_arrow_ne : s_arrow_n;
	}
}

int icon_width(IconId icon)
{
	return strlen(pattern_for(icon)[0]);
}

void icon_draw(GContext *ctx, IconId icon, GPoint origin)
{
	const char *const *rows = pattern_for(icon);
	const int width = icon_width(icon);
	const int turns = icon >= ICON_ARROW_N ? (icon - ICON_ARROW_N) / 2 : 0;

	for (int y = 0; y < ICON_H; y++) {
		for (int x = 0; x < width; x++) {
			int px = x;
			int py = y;

			if (rows[y][x] != '#') {
				continue;
			}
			/* Each turn is 90 degrees clockwise. */
			for (int i = 0; i < turns; i++) {
				const int old_x = px;

				px = ARROW_SIZE - 1 - py;
				py = old_x;
			}
			graphics_draw_pixel(ctx, GPoint(origin.x + px,
							origin.y + py));
		}
	}
}
