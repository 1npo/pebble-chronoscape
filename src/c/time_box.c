#include "time_box.h"
#include "layout.h"

#define WEEK_START_PERSIST_KEY 4

static Layer *s_layer;
static GFont s_time_font;
static char s_hour_text[4];
static char s_minute_text[4];
static char s_date_text[16];
static int s_wday;
static bool s_is_pm;

/* First day of the week as a tm_wday value: 0 is Sunday, 1 is Monday. */
static int s_week_start = 1;

static void draw_days(GContext *ctx, int box_width)
{
	const int step = 2 * DAY_RADIUS + 1 + DAY_GAP;
	const int last_x = box_width - 1 - DAY_RIGHT - DAY_RADIUS;
	const int today = (s_wday - s_week_start + 7) % 7;

	for (int i = 0; i < 7; i++) {
		GPoint center = GPoint(last_x - (6 - i) * step, DAY_CENTER_Y);

		if (i == today) {
			graphics_fill_circle(ctx, center, DAY_RADIUS);
		}
		graphics_draw_circle(ctx, center, DAY_RADIUS);
	}
}

static void draw_time(GContext *ctx, int box_width)
{
	const bool show_ampm = !clock_is_24h_style();
	const int time_width = 2 * DIGITS_W + COLON_W;
	const int width = time_width + (show_ampm ? AMPM_GAP + AMPM_W : 0);
	const int x = (box_width - width) / 2;
	const int colon_x = x + DIGITS_W + COLON_W / 2;

	graphics_draw_text(ctx, s_hour_text, s_time_font,
			   GRect(x, TIME_Y, DIGITS_W, TIME_H),
			   GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	graphics_fill_circle(ctx, GPoint(colon_x, COLON_TOP_Y), COLON_RADIUS);
	graphics_fill_circle(ctx, GPoint(colon_x, COLON_BOTTOM_Y),
			     COLON_RADIUS);
	graphics_draw_text(ctx, s_minute_text, s_time_font,
			   GRect(x + DIGITS_W + COLON_W, TIME_Y, DIGITS_W,
				 TIME_H),
			   GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	if (show_ampm) {
		graphics_draw_text(
			ctx, s_is_pm ? "P" : "A",
			fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD),
			GRect(x + time_width + AMPM_GAP, AMPM_Y, AMPM_W,
			      AMPM_H),
			GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	}
}

static void update_proc(Layer *layer, GContext *ctx)
{
	const GRect bounds = layer_get_bounds(layer);

	graphics_context_set_stroke_color(ctx, GColorBlack);
	graphics_context_set_fill_color(ctx, GColorBlack);
	graphics_context_set_text_color(ctx, GColorBlack);

	graphics_draw_round_rect(ctx, bounds, BOX_RADIUS);
	graphics_draw_text(ctx, s_date_text,
			   fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
			   GRect(DATE_X, DATE_Y, DATE_W, DATE_H),
			   GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	draw_days(ctx, bounds.size.w);
	draw_time(ctx, bounds.size.w);
}

void time_box_load(Layer *parent)
{
	if (persist_exists(WEEK_START_PERSIST_KEY)) {
		s_week_start = persist_read_int(WEEK_START_PERSIST_KEY);
	}
	s_time_font = fonts_load_custom_font(
		resource_get_handle(RESOURCE_ID_FONT_TIME_60));
	s_layer = layer_create(GRect(BOX_X, TIME_BOX_Y, BOX_W, TIME_BOX_H));
	layer_set_update_proc(s_layer, update_proc);
	layer_add_child(parent, s_layer);
}

void time_box_set_week_start(int wday)
{
	if (wday < 0 || wday > 6 || wday == s_week_start) {
		return;
	}
	s_week_start = wday;
	persist_write_int(WEEK_START_PERSIST_KEY, wday);
	layer_mark_dirty(s_layer);
}

void time_box_unload(void)
{
	layer_destroy(s_layer);
	fonts_unload_custom_font(s_time_font);
}

void time_box_update(const struct tm *now)
{
	strftime(s_hour_text, sizeof(s_hour_text),
		 clock_is_24h_style() ? "%H" : "%I", now);
	strftime(s_minute_text, sizeof(s_minute_text), "%M", now);
	strftime(s_date_text, sizeof(s_date_text), "%a %b %d", now);
	for (char *c = s_date_text; *c; c++) {
		if (*c >= 'a' && *c <= 'z') {
			*c -= 'a' - 'A';
		}
	}
	s_wday = now->tm_wday;
	s_is_pm = now->tm_hour >= 12;
	layer_mark_dirty(s_layer);
}
