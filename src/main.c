#include <stdbool.h>
#include <time.h>

#include <pebble.h>

#include <battery.h>
#include <fonts.h>
#include <main.h>
#include <window.h>

static TextLayer *s_day_of_week_layer;
static TextLayer *s_name_of_month_layer;
static TextLayer *s_time_layer;
static TextLayer *s_am_pm_layer;
static TextLayer *s_seconds_layer;
static TextLayer *s_date_layer;

static bool show_seconds = true;
static int show_seconds_remaining = 10;


static void update_time() {
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Seconds remaining %d", show_seconds_remaining);
    time_t temp = time(NULL);
    struct tm *tick_time = localtime(&temp);

    // Day of week
    static char day_of_week_buffer[10];
    strftime(day_of_week_buffer, sizeof(day_of_week_buffer), "%a", tick_time);
    text_layer_set_text(s_day_of_week_layer, day_of_week_buffer);

    // Name of month
    static char name_of_month_buffer[10];
    strftime(name_of_month_buffer, sizeof(name_of_month_buffer), "%b", tick_time);
    text_layer_set_text(s_name_of_month_layer, name_of_month_buffer);

    // Time
    static char time_buffer[10];
    strftime(time_buffer, sizeof(time_buffer), clock_is_24h_style() ? "%H:%M" : "%l:%M", tick_time);
    text_layer_set_text(s_time_layer, time_buffer);

    // AM/PM indicator
    static char am_pm_buffer[10];
    strftime(am_pm_buffer, sizeof(am_pm_buffer), clock_is_24h_style() ? " " : " %p", tick_time);
    text_layer_set_text(s_am_pm_layer, am_pm_buffer);

    // Seconds
    if (show_seconds) {
        static char seconds_buffer[10];
        strftime(seconds_buffer, sizeof(seconds_buffer), ":%S", tick_time);
        text_layer_set_text(s_seconds_layer, seconds_buffer);
        text_layer_set_text_color(s_seconds_layer, GColorBlack);
        show_seconds_remaining -= 1;
        if (show_seconds_remaining == 0) {
            show_seconds = false;
            APP_LOG(APP_LOG_LEVEL_DEBUG, "Set to false");
            tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
        }
    } else {
        text_layer_set_text(s_seconds_layer, ":88");
        text_layer_set_text_color(s_seconds_layer, GColorLightGray);

    }

    // ISO date
    static char date_buffer[12];
    strftime(date_buffer, sizeof(date_buffer), "%F", tick_time);
    text_layer_set_text(s_date_layer, date_buffer);
}

void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
    update_time();
}

static void click_handler() {
    show_seconds = true;
    show_seconds_remaining = 10;
    update_time();
    tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
}

static void click_config_provider(void *context) {
    // All buttons trigger the same handler
    window_single_click_subscribe(BUTTON_ID_SELECT, click_handler);
    window_single_click_subscribe(BUTTON_ID_UP, click_handler);
    window_single_click_subscribe(BUTTON_ID_DOWN, click_handler);
    window_single_click_subscribe(BUTTON_ID_BACK, click_handler);
}

static void main_window_load(Window *window) {
    // Get information about the Window
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);

    // Create the TextLayer for day of the week
    s_day_of_week_layer = text_layer_create(GRect(15, 50, 50, 30));
    text_layer_set_background_color(s_day_of_week_layer, GColorClear);
    text_layer_set_text_color(s_day_of_week_layer, GColorBlack);
    text_layer_set_font(s_day_of_week_layer, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
    text_layer_set_text_alignment(s_day_of_week_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_day_of_week_layer));

    // Create the TextLayer for time
    s_name_of_month_layer = text_layer_create(GRect(135, 50, 50, 30));
    text_layer_set_background_color(s_name_of_month_layer, GColorClear);
    text_layer_set_text_color(s_name_of_month_layer, GColorBlack);
    text_layer_set_font(s_name_of_month_layer, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
    text_layer_set_text_alignment(s_name_of_month_layer, GTextAlignmentRight);
    layer_add_child(window_layer, text_layer_get_layer(s_name_of_month_layer));

    // Create the TextLayer for time
    s_time_layer = text_layer_create(GRect(0, bounds.size.h/2 - 42/2, 153, 42));
    text_layer_set_background_color(s_time_layer, GColorClear);
    text_layer_set_text_color(s_time_layer, GColorBlack);
    text_layer_set_font(s_time_layer, font_time);
    text_layer_set_text_alignment(s_time_layer, GTextAlignmentRight);
    layer_add_child(window_layer, text_layer_get_layer(s_time_layer));

    // Create the TextLayer for AM/PM
    s_am_pm_layer = text_layer_create(GRect(153, 93, 47, 20));
    text_layer_set_background_color(s_am_pm_layer, GColorClear);
    text_layer_set_text_color(s_am_pm_layer, GColorBlack);
    text_layer_set_font(s_am_pm_layer, font_am_pm);
    text_layer_set_text_alignment(s_am_pm_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_am_pm_layer));

    // Create the TextLayer for seconds
    s_seconds_layer = text_layer_create(GRect(153, 116, 47, 20));
    text_layer_set_background_color(s_seconds_layer, GColorClear);
    text_layer_set_text_color(s_seconds_layer, GColorBlack);
    text_layer_set_font(s_seconds_layer, font_seconds);
    text_layer_set_text_alignment(s_seconds_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_seconds_layer));

    // Create the TextLayer for date
    s_date_layer = text_layer_create(GRect(0, bounds.size.h / 2 - 25 + 75, bounds.size.w, 50));
    text_layer_set_background_color(s_date_layer, GColorClear);
    text_layer_set_text_color(s_date_layer, GColorBlack);
    text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_LECO_28_LIGHT_NUMBERS));
    text_layer_set_text_alignment(s_date_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
}

static void init () {
    window_set_click_config_provider(main_window, click_config_provider);
    main_window_load(main_window);
    // Show the Window on the watch with animated=true
    update_time();

    // Register with the TickTimerService
    tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
}

static void deinit() {
    text_layer_destroy(s_day_of_week_layer);
    text_layer_destroy(s_name_of_month_layer);
    text_layer_destroy(s_time_layer);
    text_layer_destroy(s_am_pm_layer);
    text_layer_destroy(s_seconds_layer);
    text_layer_destroy(s_date_layer);
}

int main(void) {
    window_init();
    fonts_init();
    battery_init();
    init();
    app_event_loop();
    window_deinit();
    fonts_deinit();
    battery_deinit();
    deinit();
}