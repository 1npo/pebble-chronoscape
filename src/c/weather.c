#include "weather.h"
#include "icons.h"
#include "layout.h"
#include "wx_banners.h"

#define WX_MISSING (-32768)
#define WX_STALE_SECS (2 * 60 * 60)
/* Phase 1 saved the formatted string under this key. */
#define OLD_PERSIST_KEY 1
#define WX_PERSIST_KEY 2
#define WX_VERSION 2
#define CONDITION_SIZE 40

typedef struct {
	int32_t version;
	int32_t obs_time;
	int32_t temp;
	int32_t dewpoint;
	int32_t wind_dir;
	int32_t wind_speed;
	int32_t wind_gust;
	int32_t precip;
	int32_t banner; /* -1 until the phone has named one */
	char condition[CONDITION_SIZE];
} Weather;

static Layer *s_box_layer;
static GBitmap *s_banner;
static TextLayer *s_condition_layer;
static Layer *s_text_layer;
static Weather s_weather;
static bool s_have_weather;
/* Shown in place of the values while set. */
static const char *s_status;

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

typedef struct {
	IconId icon;
	char text[12];
} Item;

#define ITEM_COUNT 4
#define ITEM_WIND 2

static GFont text_font(void)
{
	return fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
}

static int text_width(const char *text)
{
	return graphics_text_layout_get_content_size(
		       text, text_font(), GRect(0, 0, 200, WX_TEXT_H),
		       GTextOverflowModeWordWrap, GTextAlignmentLeft)
		.w;
}

static void draw_string(GContext *ctx, const char *text, GRect rect,
			GTextAlignment alignment)
{
	graphics_draw_text(ctx, text, text_font(), rect,
			   GTextOverflowModeWordWrap, alignment, NULL);
}

static void format_value(char *buf, size_t size, const char *fmt, int value)
{
	if (value == WX_MISSING) {
		snprintf(buf, size, "--");
	} else {
		snprintf(buf, size, fmt, value);
	}
}

static IconId wind_icon(void)
{
	const int dir = s_weather.wind_dir;

	if (dir == WX_MISSING || s_weather.wind_speed == 0) {
		return ICON_CALM;
	}
	return ICON_ARROW_N + ((dir * 2 + 45) / 90) % 8;
}

static void format_items(Item items[ITEM_COUNT], bool with_gust)
{
	Item *wind = &items[ITEM_WIND];

	items[0].icon = ICON_THERMOMETER;
	format_value(items[0].text, sizeof(items[0].text), "%d\xc2\xb0",
		     s_weather.temp);
	items[1].icon = ICON_DROPLET;
	format_value(items[1].text, sizeof(items[1].text), "%d\xc2\xb0",
		     s_weather.dewpoint);
	wind->icon = wind_icon();
	format_value(wind->text, sizeof(wind->text), "%d",
		     s_weather.wind_speed);
	if (with_gust && s_weather.wind_speed != WX_MISSING &&
	    s_weather.wind_gust != WX_MISSING) {
		const size_t used = strlen(wind->text);

		snprintf(wind->text + used, sizeof(wind->text) - used, "G%d",
			 (int)s_weather.wind_gust);
	}
	items[3].icon = ICON_UMBRELLA;
	format_value(items[3].text, sizeof(items[3].text), "%d%%",
		     s_weather.precip);
}

static int items_width(const Item items[ITEM_COUNT], bool stale, int icon_gap,
		       int item_gap)
{
	int width = stale ? text_width("~") : 0;

	for (int i = 0; i < ITEM_COUNT; i++) {
		width += icon_width(items[i].icon) + icon_gap +
			 text_width(items[i].text);
	}
	return width + (ITEM_COUNT - 1) * item_gap;
}

static void text_update_proc(Layer *layer, GContext *ctx)
{
	const GRect bounds = layer_get_bounds(layer);

	graphics_context_set_text_color(ctx, GColorBlack);
	graphics_context_set_stroke_color(ctx, GColorBlack);

	if (s_status) {
		draw_string(ctx, s_status, bounds, GTextAlignmentCenter);
		return;
	}
	if (!s_have_weather) {
		return;
	}

	const bool stale = s_weather.obs_time != WX_MISSING &&
			   time(NULL) - s_weather.obs_time > WX_STALE_SECS;
	int icon_gap = WX_ICON_GAP;
	int item_gap = WX_ITEM_GAP;
	Item items[ITEM_COUNT];

	format_items(items, true);
	int width = items_width(items, stale, icon_gap, item_gap);

	/* Too wide: give up the gust first, then some of the space. */
	if (width > bounds.size.w) {
		format_items(items, false);
		width = items_width(items, stale, icon_gap, item_gap);
	}
	if (width > bounds.size.w) {
		icon_gap = WX_ICON_GAP_TIGHT;
		item_gap = WX_ITEM_GAP_TIGHT;
		width = items_width(items, stale, icon_gap, item_gap);
	}

	int x = (bounds.size.w - width) / 2;

	if (stale) {
		draw_string(ctx, "~", GRect(x, 0, text_width("~"), WX_TEXT_H),
			    GTextAlignmentLeft);
		x += text_width("~");
	}
	for (int i = 0; i < ITEM_COUNT; i++) {
		const int w = text_width(items[i].text);

		icon_draw(ctx, items[i].icon, GPoint(x, WX_ICON_Y));
		x += icon_width(items[i].icon) + icon_gap;
		draw_string(ctx, items[i].text, GRect(x, 0, w, WX_TEXT_H),
			    GTextAlignmentLeft);
		x += w + item_gap;
	}
}

static void set_status(const char *status)
{
	s_status = status;
	/* The condition belongs to the values, so a status hides both. */
	text_layer_set_text(s_condition_layer, !status && s_have_weather ?
						       s_weather.condition :
						       "");
	layer_mark_dirty(s_text_layer);
}

static bool read_int(DictionaryIterator *iter, uint32_t key, int32_t *value)
{
	const Tuple *tuple = dict_find(iter, key);

	if (tuple) {
		*value = tuple->value->int32;
	}
	return tuple != NULL;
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
		set_status("NO DATA");
		return;
	case 3:
		set_status("NO NETWORK");
		return;
	case 4:
		set_status("CITY NOT FOUND");
		return;
	case 5:
		set_status("SET CITY");
		return;
	default:
		set_status("ERROR");
		return;
	}

	Weather next = { .version = WX_VERSION };
	int32_t banner;

	if (!read_int(iter, MESSAGE_KEY_ObsTime, &next.obs_time) ||
	    !read_int(iter, MESSAGE_KEY_CurTemp, &next.temp) ||
	    !read_int(iter, MESSAGE_KEY_CurDewpoint, &next.dewpoint) ||
	    !read_int(iter, MESSAGE_KEY_CurWindDir, &next.wind_dir) ||
	    !read_int(iter, MESSAGE_KEY_CurWindSpeed, &next.wind_speed) ||
	    !read_int(iter, MESSAGE_KEY_CurWindGust, &next.wind_gust) ||
	    !read_int(iter, MESSAGE_KEY_CurPrecip, &next.precip) ||
	    !read_int(iter, MESSAGE_KEY_BannerIndex, &banner)) {
		return;
	}
	const Tuple *condition = dict_find(iter, MESSAGE_KEY_CurCondition);

	if (!condition) {
		return;
	}
	snprintf(next.condition, sizeof(next.condition), "%s",
		 condition->value->cstring);

	/* No match keeps whatever banner is up. */
	next.banner = s_have_weather ? s_weather.banner : -1;
	if (banner >= 0 && banner < (int)ARRAY_LENGTH(WX_BANNERS)) {
		if (banner != next.banner || !s_banner) {
			show_banner(banner);
		}
		next.banner = banner;
	}
	s_weather = next;
	s_have_weather = true;
	persist_write_data(WX_PERSIST_KEY, &s_weather, sizeof(s_weather));
	set_status(NULL);
}

static void restore_weather(void)
{
	persist_delete(OLD_PERSIST_KEY);
	s_have_weather = persist_read_data(WX_PERSIST_KEY, &s_weather,
					   sizeof(s_weather)) ==
				 sizeof(s_weather) &&
			 s_weather.version == WX_VERSION;
	if (s_have_weather) {
		show_banner(s_weather.banner);
		set_status(NULL);
	}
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

	s_condition_layer =
		text_layer_create(GRect(BOX_X, WX_COND_Y, BOX_W, WX_COND_H));
	text_layer_set_background_color(s_condition_layer, GColorClear);
	text_layer_set_text_color(s_condition_layer, GColorBlack);
	/* Regular weight, to sit lighter than the bold values below. */
	text_layer_set_font(s_condition_layer,
			    fonts_get_system_font(FONT_KEY_GOTHIC_18));
	text_layer_set_text_alignment(s_condition_layer, GTextAlignmentCenter);
	text_layer_set_overflow_mode(s_condition_layer,
				     GTextOverflowModeTrailingEllipsis);
	layer_add_child(parent, text_layer_get_layer(s_condition_layer));

	s_text_layer = layer_create(GRect(BOX_X, WX_TEXT_Y, BOX_W, WX_TEXT_H));
	layer_set_update_proc(s_text_layer, text_update_proc);
	layer_add_child(parent, s_text_layer);

	restore_weather();
}

void weather_unload(void)
{
	layer_destroy(s_text_layer);
	text_layer_destroy(s_condition_layer);
	if (s_banner) {
		gbitmap_destroy(s_banner);
		s_banner = NULL;
	}
	layer_destroy(s_box_layer);
}
