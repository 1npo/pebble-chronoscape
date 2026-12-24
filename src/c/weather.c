#include "weather.h"
#include "layout.h"
#include "wx_banners.h"

#define WX_MISSING (-32768)
#define WX_STALE_SECS (2 * 60 * 60)
#define WX_PERSIST_KEY 1

#define BANNER_SKC_DAY 1

static Layer *s_box_layer;
static GBitmap *s_banner;
static TextLayer *s_text_layer;
static char s_text[32];

/* Paint the pixels outside the rounded corners in the background color. */
static void clear_corners(GContext *ctx, GRect rect, int radius)
{
	const int right = rect.origin.x + rect.size.w - 1;
	const int bottom = rect.origin.y + rect.size.h - 1;

	graphics_context_set_stroke_color(ctx, GColorWhite);
	for (int y = 0; y < radius; y++) {
		for (int x = 0; x < radius; x++) {
			const int dx = radius - x;
			const int dy = radius - y;

			if (dx * dx + dy * dy <= radius * radius) {
				continue;
			}
			graphics_draw_pixel(ctx, GPoint(rect.origin.x + x,
							rect.origin.y + y));
			graphics_draw_pixel(ctx, GPoint(right - x,
							rect.origin.y + y));
			graphics_draw_pixel(ctx, GPoint(rect.origin.x + x,
							bottom - y));
			graphics_draw_pixel(ctx, GPoint(right - x, bottom - y));
		}
	}
}

static void box_update_proc(Layer *layer, GContext *ctx)
{
	const GRect bounds = layer_get_bounds(layer);

	if (s_banner) {
		graphics_draw_bitmap_in_rect(
			ctx, s_banner, grect_inset(bounds, GEdgeInsets(1)));
		clear_corners(ctx, bounds, BOX_RADIUS);
	}
	graphics_context_set_stroke_color(ctx, GColorBlack);
	graphics_draw_round_rect(ctx, bounds, BOX_RADIUS);
}

/* index is a position in WX_BANNERS. Anything else keeps the current banner. */
static void show_banner(int index)
{
	if (index < 0 || index >= (int)ARRAY_LENGTH(WX_BANNERS)) {
		return;
	}

	GBitmap *next = gbitmap_create_with_resource(WX_BANNERS[index]);
	if (!next) {
		return;
	}
	if (s_banner) {
		gbitmap_destroy(s_banner);
	}
	s_banner = next;
	layer_mark_dirty(s_box_layer);
}

static void set_text(const char *text)
{
	snprintf(s_text, sizeof(s_text), "%s", text);
	text_layer_set_text(s_text_layer, s_text);
}

static void format_value(char *buf, size_t size, const char *fmt, int value)
{
	if (value == WX_MISSING) {
		snprintf(buf, size, "--");
	} else {
		snprintf(buf, size, fmt, value);
	}
}

static void format_weather(char *buf, size_t size, int temp, int humidity,
			   int dir, int speed, int gust, bool stale)
{
	static const char *const compass[] = { "N", "NE", "E", "SE",
					       "S", "SW", "W", "NW" };
	const char *d = "";
	char t[8], h[8], w[8], g[8] = "";

	format_value(t, sizeof(t), "%d\xc2\xb0", temp);
	format_value(h, sizeof(h), "%d%%", humidity);
	if (speed == 0) {
		/* Calm is reported as direction 0, which would read "N0". */
		snprintf(w, sizeof(w), "calm");
	} else {
		format_value(w, sizeof(w), "%d", speed);
		if (dir != WX_MISSING) {
			d = compass[((dir + 22) / 45) % 8];
		}
	}
	if (gust != WX_MISSING) {
		snprintf(g, sizeof(g), "g%d", gust);
	}
	snprintf(buf, size, "%s%s %s %s%s%s", stale ? "~" : "", t, h, d, w, g);
}

void weather_handle_message(DictionaryIterator *iter)
{
	Tuple *status = dict_find(iter, MESSAGE_KEY_WxStatus);
	if (!status) {
		return;
	}
	switch (status->value->int32) {
	case 0:
		break;
	case 1:
		set_text("No data");
		return;
	case 3:
		set_text("No network");
		return;
	case 4:
		set_text("City not found");
		return;
	case 5:
		set_text("Set city");
		return;
	default:
		set_text("Error");
		return;
	}

	Tuple *obs = dict_find(iter, MESSAGE_KEY_ObsTime);
	Tuple *temp = dict_find(iter, MESSAGE_KEY_CurTemp);
	Tuple *hum = dict_find(iter, MESSAGE_KEY_CurHumidity);
	Tuple *dir = dict_find(iter, MESSAGE_KEY_CurWindDir);
	Tuple *spd = dict_find(iter, MESSAGE_KEY_CurWindSpeed);
	Tuple *gust = dict_find(iter, MESSAGE_KEY_CurWindGust);
	if (!obs || !temp || !hum || !dir || !spd || !gust) {
		return;
	}

	bool stale = obs->value->int32 != WX_MISSING &&
		     time(NULL) - obs->value->int32 > WX_STALE_SECS;
	char text[sizeof(s_text)];
	format_weather(text, sizeof(text), temp->value->int32,
		       hum->value->int32, dir->value->int32, spd->value->int32,
		       gust->value->int32, stale);
	set_text(text);
	persist_write_string(WX_PERSIST_KEY, s_text);
}

void weather_request(void)
{
	DictionaryIterator *iter;

	if (app_message_outbox_begin(&iter) != APP_MSG_OK) {
		return;
	}
	dict_write_uint8(iter, MESSAGE_KEY_RequestWeather, 1);
	app_message_outbox_send();
}

void weather_load(Layer *parent)
{
	s_box_layer = layer_create(GRect(BOX_X, WX_BOX_Y, BOX_W, WX_BOX_H));
	layer_set_update_proc(s_box_layer, box_update_proc);
	layer_add_child(parent, s_box_layer);

	show_banner(BANNER_SKC_DAY);

	s_text_layer =
		text_layer_create(GRect(BOX_X, WX_TEXT_Y, BOX_W, WX_TEXT_H));
	text_layer_set_background_color(s_text_layer, GColorClear);
	text_layer_set_text_color(s_text_layer, GColorBlack);
	text_layer_set_font(s_text_layer,
			    fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD));
	text_layer_set_text_alignment(s_text_layer, GTextAlignmentCenter);
	layer_add_child(parent, text_layer_get_layer(s_text_layer));

	if (persist_exists(WX_PERSIST_KEY)) {
		persist_read_string(WX_PERSIST_KEY, s_text, sizeof(s_text));
		text_layer_set_text(s_text_layer, s_text);
	}
}

void weather_unload(void)
{
	text_layer_destroy(s_text_layer);
	if (s_banner) {
		gbitmap_destroy(s_banner);
		s_banner = NULL;
	}
	layer_destroy(s_box_layer);
}
