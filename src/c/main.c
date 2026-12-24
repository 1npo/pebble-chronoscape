#include <pebble.h>

#include "time_box.h"
#include "weather.h"

static Window *s_main_window;

static void tick_handler(struct tm *tick_time, TimeUnits units_changed)
{
	time_box_update(tick_time);
	if (tick_time->tm_min % 30 == 0) {
		weather_request();
	}
}

static void inbox_received_callback(DictionaryIterator *iter, void *context)
{
	weather_handle_message(iter);
}

static void main_window_load(Window *window)
{
	Layer *root = window_get_root_layer(window);
	time_t now = time(NULL);

	weather_load(root);
	time_box_load(root);
	time_box_update(localtime(&now));
}

static void main_window_unload(Window *window)
{
	time_box_unload();
	weather_unload();
}

static void init(void)
{
	s_main_window = window_create();
	window_set_background_color(s_main_window, GColorWhite);
	window_set_window_handlers(
		s_main_window,
		(WindowHandlers){ .load = main_window_load,
				  .unload = main_window_unload });
	window_stack_push(s_main_window, true);

	tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);

	/* Callbacks must be registered before app_message_open(). */
	app_message_register_inbox_received(inbox_received_callback);
	app_message_open(128, 32);
}

static void deinit(void)
{
	window_destroy(s_main_window);
}

int main(void)
{
	init();
	app_event_loop();
	deinit();
}
