#include <time.h>

#include <pebble.h>

#include <battery.h>
#include <bluetooth.h>
#include <fonts.h>
#include <settings.h>
#include <window.h>


static TextLayer *s_day_of_week_layer;
static TextLayer *s_name_of_month_layer;
static TextLayer *s_time_layer;
static TextLayer *s_am_pm_layer;
static TextLayer *s_seconds_layer;
static TextLayer *s_date_layer;
static TextLayer *s_day_of_week_shadow_layer;
static TextLayer *s_name_of_month_shadow_layer;
static TextLayer *s_time_shadow_layer;
static TextLayer *s_am_pm_shadow_layer;
static TextLayer *s_seconds_shadow_layer;
static Layer *s_background_layer;

void replace_letter_s(char *str) {
    // I'm not a fan of the way the letter "S" renders in the DSEG 14 font,
    // so I'll switch it out to the number five.
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'S') {
            str[i] = '5';
        }
    }
}

static void update_time() {
    time_t temp = time(NULL);
    struct tm *tick_time = localtime(&temp);

    // Day of week
    static char day_of_week_buffer[10];
    strftime(day_of_week_buffer, sizeof(day_of_week_buffer), "%a", tick_time);
    replace_letter_s(day_of_week_buffer);
    text_layer_set_text(s_day_of_week_layer, day_of_week_buffer);

    // Name of month
    static char name_of_month_buffer[10];
    strftime(name_of_month_buffer, sizeof(name_of_month_buffer), "%b", tick_time);
    replace_letter_s(name_of_month_buffer);
    text_layer_set_text(s_name_of_month_layer, name_of_month_buffer);

    // Time
    static char time_buffer[10];
    strftime(time_buffer, sizeof(time_buffer), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);
    // If the clock is in 12-hour format, and there is a leading zero, replace it with '!' (All-off character)
    if (!clock_is_24h_style() && time_buffer[0] == '0') {
        time_buffer[0] = '!';
    }
    text_layer_set_text(s_time_layer, time_buffer);

    // AM/PM indicator
    static char am_pm_buffer[10];
    strftime(am_pm_buffer, sizeof(am_pm_buffer), clock_is_24h_style() ? " " : " %p", tick_time);
    text_layer_set_text(s_am_pm_layer, am_pm_buffer);

    // Seconds
    static char seconds_buffer[10];
    strftime(seconds_buffer, sizeof(seconds_buffer), settings.show_seconds ? ":%S" : "", tick_time);
    text_layer_set_text(s_seconds_layer, seconds_buffer);

    // ISO date
    static char date_buffer[12];
    strftime(date_buffer, sizeof(date_buffer), "%F", tick_time);
    text_layer_set_text(s_date_layer, date_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
    update_time();
}

static void background_layer_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, settings.background_color);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);
}

static void main_window_load(Window *window) {
    // Get information about the Window
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);

    // Add a background layer
    s_background_layer = layer_create(bounds);
    layer_set_update_proc(s_background_layer, background_layer_update_proc);
    layer_add_child(window_layer, s_background_layer);

    if (settings.show_digit_shadows) {
        // Create the TextLayer for day of the week
        s_day_of_week_shadow_layer = text_layer_create(GRect(15, 50, 50, 20));
        text_layer_set_background_color(s_day_of_week_shadow_layer, GColorClear);
        text_layer_set_text_color(s_day_of_week_shadow_layer, settings.shadow_color);
        text_layer_set_font(s_day_of_week_shadow_layer, font_small);
        text_layer_set_text_alignment(s_day_of_week_shadow_layer, GTextAlignmentLeft);
        layer_add_child(window_layer, text_layer_get_layer(s_day_of_week_shadow_layer));
        text_layer_set_text(s_day_of_week_shadow_layer, "~~~");

        // Create the TextLayer month
        s_name_of_month_shadow_layer = text_layer_create(GRect(135, 50, 50, 20));
        text_layer_set_background_color(s_name_of_month_shadow_layer, GColorClear);
        text_layer_set_text_color(s_name_of_month_shadow_layer, settings.shadow_color);
        text_layer_set_font(s_name_of_month_shadow_layer, font_small);
        text_layer_set_text_alignment(s_name_of_month_shadow_layer, GTextAlignmentRight);
        layer_add_child(window_layer, text_layer_get_layer(s_name_of_month_shadow_layer));
        text_layer_set_text(s_name_of_month_shadow_layer, "~~~");

        // If we are not showing seconds, or the AM/PM indicator, the time_layer can be larger
        const bool larger_time_layer = clock_is_24h_style() && settings.show_seconds == false;

        // Create the TextLayer for time
        s_time_shadow_layer = text_layer_create(
            larger_time_layer
                ? GRect(0, bounds.size.h/2 - 52/2, bounds.size.w, 52)
                : GRect(9, bounds.size.h/2 - 42/2, 144, 42)
        );
        text_layer_set_background_color(s_time_shadow_layer, GColorClear);
        text_layer_set_text_color(s_time_shadow_layer, settings.shadow_color);
        text_layer_set_font(s_time_shadow_layer, larger_time_layer ? font_time_large : font_time_small);
        text_layer_set_text_alignment(s_time_shadow_layer, GTextAlignmentCenter);
        layer_add_child(window_layer, text_layer_get_layer(s_time_shadow_layer));
        text_layer_set_text(s_time_shadow_layer, "88:88");

        if (!larger_time_layer) {
            // Create the TextLayer for AM/PM
            s_am_pm_shadow_layer = text_layer_create(GRect(153, 93, 47, 20));
            text_layer_set_background_color(s_am_pm_shadow_layer, GColorClear);
            text_layer_set_text_color(s_am_pm_shadow_layer, settings.shadow_color);
            text_layer_set_font(s_am_pm_shadow_layer, font_small);
            text_layer_set_text_alignment(s_am_pm_shadow_layer, GTextAlignmentLeft);
            layer_add_child(window_layer, text_layer_get_layer(s_am_pm_shadow_layer));
            text_layer_set_text(s_am_pm_shadow_layer, " ~~");

            // Create the TextLayer for seconds
            s_seconds_shadow_layer = text_layer_create(GRect(153, 116, 47, 20));
            text_layer_set_background_color(s_seconds_shadow_layer, GColorClear);
            text_layer_set_text_color(s_seconds_shadow_layer, settings.shadow_color);
            text_layer_set_font(s_seconds_shadow_layer, font_seconds);
            text_layer_set_text_alignment(s_seconds_shadow_layer, GTextAlignmentLeft);
            layer_add_child(window_layer, text_layer_get_layer(s_seconds_shadow_layer));
            text_layer_set_text(s_seconds_shadow_layer, ":88");
        }
    }

    // Create the TextLayer for day of the week
    s_day_of_week_layer = text_layer_create(GRect(15, 50, 50, 20));
    text_layer_set_background_color(s_day_of_week_layer, GColorClear);
    text_layer_set_text_color(s_day_of_week_layer, settings.text_color);
    text_layer_set_font(s_day_of_week_layer, font_small);
    text_layer_set_text_alignment(s_day_of_week_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_day_of_week_layer));

    // Create the TextLayer month
    s_name_of_month_layer = text_layer_create(GRect(135, 50, 50, 20));
    text_layer_set_background_color(s_name_of_month_layer, GColorClear);
    text_layer_set_text_color(s_name_of_month_layer, settings.text_color);
    text_layer_set_font(s_name_of_month_layer, font_small);
    text_layer_set_text_alignment(s_name_of_month_layer, GTextAlignmentRight);
    layer_add_child(window_layer, text_layer_get_layer(s_name_of_month_layer));

    // If we are not showing seconds, or the AM/PM indicator, the time_layer can be larger
    const bool larger_time_layer = clock_is_24h_style() && settings.show_seconds == false;

    // Create the TextLayer for time
    s_time_layer = text_layer_create(
        larger_time_layer
            ? GRect(0, bounds.size.h/2 - 52/2, bounds.size.w, 52)
            : GRect(9, bounds.size.h/2 - 42/2, 144, 42)
    );
    text_layer_set_background_color(s_time_layer, GColorClear);
    text_layer_set_text_color(s_time_layer, settings.text_color);
    text_layer_set_font(s_time_layer, larger_time_layer ? font_time_large : font_time_small);
    text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_time_layer));

    // Create the TextLayer for AM/PM
    s_am_pm_layer = text_layer_create(GRect(153, 93, 47, 20));
    text_layer_set_background_color(s_am_pm_layer, GColorClear);
    text_layer_set_text_color(s_am_pm_layer, settings.text_color);
    text_layer_set_font(s_am_pm_layer, font_small);
    text_layer_set_text_alignment(s_am_pm_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_am_pm_layer));

    // Create the TextLayer for seconds
    s_seconds_layer = text_layer_create(GRect(153, 116, 47, 20));
    text_layer_set_background_color(s_seconds_layer, GColorClear);
    text_layer_set_text_color(s_seconds_layer, settings.text_color);
    text_layer_set_font(s_seconds_layer, font_seconds);
    text_layer_set_text_alignment(s_seconds_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_seconds_layer));

    // Create the TextLayer for date
    s_date_layer = text_layer_create(GRect(0, bounds.size.h / 2 - 25 + 75, bounds.size.w, 50));
    text_layer_set_background_color(s_date_layer, GColorClear);
    text_layer_set_text_color(s_date_layer, settings.text_color);
    text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_LECO_28_LIGHT_NUMBERS));
    text_layer_set_text_alignment(s_date_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
}

static void main_init() {
    main_window_load(main_window);
    // Show the Window on the watch with animated=true
    update_time();
    // Register with the TickTimerService
    tick_timer_service_subscribe(settings.show_seconds ? SECOND_UNIT : MINUTE_UNIT, tick_handler);
}

static void destroy_all_layers() {
    // Except background layer,
    text_layer_destroy(s_day_of_week_shadow_layer);
    text_layer_destroy(s_name_of_month_shadow_layer);
    text_layer_destroy(s_time_shadow_layer);
    text_layer_destroy(s_am_pm_shadow_layer);
    text_layer_destroy(s_seconds_shadow_layer);
    text_layer_destroy(s_day_of_week_layer);
    text_layer_destroy(s_name_of_month_layer);
    text_layer_destroy(s_time_layer);
    text_layer_destroy(s_am_pm_layer);
    text_layer_destroy(s_seconds_layer);
    text_layer_destroy(s_date_layer);
}

void main_settings_callback() {
    // Destroying and re-creating all the layers is pretty drastic, but it makes the logic easier
    // and I don't expect the setting to change that often.
    destroy_all_layers();
    main_window_load(main_window);
    update_time();

    if (settings.show_seconds) {
        tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
    } else {
        tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
    }
}

static void deinit() {
    layer_destroy(s_background_layer);
    destroy_all_layers();
}

int main(void) {
    window_init();
    fonts_init();
    settings_init();
    main_init();
    battery_init();
    bluetooth_init();
    app_event_loop();
    window_deinit();
    fonts_deinit();
    settings_deinit();
    battery_deinit();
    bluetooth_deinit();
    deinit();
}