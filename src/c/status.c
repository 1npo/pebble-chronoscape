#include "status.h"
#include "icons.h"
#include "layout.h"

#define HEART_RATE_PERSIST_KEY 3
#define NO_STEPS (-1)

static Layer *s_layer;
static int s_battery;
static int s_heart_rate; /* 0 until there is a reading */
static int s_steps = NO_STEPS;

static int text_width(const char *text)
{
	return graphics_text_layout_get_content_size(
		       text, fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
		       GRect(0, 0, 200, STATUS_H), GTextOverflowModeWordWrap,
		       GTextAlignmentLeft)
		.w;
}

/* Draws text with its left edge at x and returns the x just after it. */
static int draw_value(GContext *ctx, const char *text, int x)
{
	const int width = text_width(text);

	graphics_draw_text(ctx, text,
			   fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
			   GRect(x, 0, width, STATUS_H),
			   GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
	return x + width;
}

static GColor battery_color(int percent)
{
	if (percent <= 20) {
		return GColorRed;
	}
	return percent <= 40 ? GColorYellow : GColorGreen;
}

/* An outline with a nub on the right, filled in proportion to the charge. */
static void draw_battery(GContext *ctx, int width)
{
	const GRect body = GRect(0, BATTERY_Y, width - BATTERY_NUB_W, ICON_H);
	const int inner = body.size.w - 4;

	graphics_draw_rect(ctx, body);
	graphics_fill_rect(ctx,
			   GRect(body.size.w,
				 BATTERY_Y + (ICON_H - BATTERY_NUB_H) / 2,
				 BATTERY_NUB_W, BATTERY_NUB_H),
			   0, GCornerNone);
	graphics_context_set_fill_color(ctx, battery_color(s_battery));
	graphics_fill_rect(ctx,
			   GRect(2, BATTERY_Y + 2,
				 (inner * s_battery + 50) / 100, ICON_H - 4),
			   0, GCornerNone);
}

static void update_proc(Layer *layer, GContext *ctx)
{
	const GRect bounds = layer_get_bounds(layer);
	char percent[8];
	char heart[8] = "--";
	char steps[12] = "--";

	snprintf(percent, sizeof(percent), "%d%%", s_battery);
	if (s_heart_rate > 0) {
		snprintf(heart, sizeof(heart), "%d", s_heart_rate);
	}
	if (s_steps != NO_STEPS) {
		snprintf(steps, sizeof(steps), "%d", s_steps);
	}

	int icon_gap = STATUS_ICON_GAP;
	int item_gap = STATUS_ITEM_GAP;
	const int fixed = text_width(percent) + icon_width(ICON_HEART) +
			  text_width(heart) + icon_width(ICON_FOOT) +
			  text_width(steps);
	/* The battery gets what's left, less the three gaps between items. */
	int battery = bounds.size.w - fixed - 2 * icon_gap - 3 * item_gap;

	if (battery < BATTERY_MIN_W) {
		icon_gap = STATUS_ICON_GAP_TIGHT;
		item_gap = STATUS_ITEM_GAP_TIGHT;
		battery = bounds.size.w - fixed - 2 * icon_gap - 3 * item_gap;
	}

	graphics_context_set_stroke_color(ctx, GColorBlack);
	graphics_context_set_fill_color(ctx, GColorBlack);
	graphics_context_set_text_color(ctx, GColorBlack);

	draw_battery(ctx, battery);
	int x = draw_value(ctx, percent, battery + item_gap) + item_gap;

	icon_draw(ctx, ICON_HEART, GPoint(x, STATUS_ICON_Y));
	x += icon_width(ICON_HEART) + icon_gap;
	x = draw_value(ctx, heart, x) + item_gap;
	icon_draw(ctx, ICON_FOOT, GPoint(x, STATUS_ICON_Y));
	x += icon_width(ICON_FOOT) + icon_gap;
	draw_value(ctx, steps, x);
}

/* Redraws only when the value differs from what is shown. */
static void set_value(int *value, int next)
{
	if (*value != next) {
		*value = next;
		layer_mark_dirty(s_layer);
	}
}

static void battery_handler(BatteryChargeState state)
{
	set_value(&s_battery, state.charge_percent);
}

static void read_heart_rate(void)
{
	const HealthValue bpm =
		health_service_peek_current_value(HealthMetricHeartRateBPM);

	/* 0 means no current reading: keep the last one. */
	if (bpm > 0) {
		set_value(&s_heart_rate, bpm);
	}
}

static void read_steps(void)
{
	const HealthServiceAccessibilityMask mask =
		health_service_metric_accessible(HealthMetricStepCount,
						 time_start_of_today(),
						 time(NULL));

	if (mask & HealthServiceAccessibilityMaskAvailable) {
		set_value(&s_steps,
			  health_service_sum_today(HealthMetricStepCount));
	} else {
		set_value(&s_steps, NO_STEPS);
	}
}

static void health_handler(HealthEventType event, void *context)
{
	if (event == HealthEventSignificantUpdate) {
		read_heart_rate();
		read_steps();
	} else if (event == HealthEventMovementUpdate) {
		read_steps();
	} else if (event == HealthEventHeartRateUpdate) {
		read_heart_rate();
	}
}

void status_load(Layer *parent)
{
	s_layer = layer_create(GRect(BOX_X, STATUS_Y, BOX_W, STATUS_H));
	layer_set_update_proc(s_layer, update_proc);
	layer_add_child(parent, s_layer);

	/* 0 if nothing was saved. */
	s_heart_rate = persist_read_int(HEART_RATE_PERSIST_KEY);
	s_battery = battery_state_service_peek().charge_percent;
	read_heart_rate();
	read_steps();
	battery_state_service_subscribe(battery_handler);
	health_service_events_subscribe(health_handler, NULL);
}

void status_unload(void)
{
	health_service_events_unsubscribe();
	battery_state_service_unsubscribe();
	if (s_heart_rate > 0) {
		persist_write_int(HEART_RATE_PERSIST_KEY, s_heart_rate);
	}
	layer_destroy(s_layer);
}
