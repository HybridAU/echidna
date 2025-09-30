#include <time.h>
#include <pebble.h>
#include <window.h>

static TextLayer *s_day_of_week_layer;
static TextLayer *s_name_of_month_layer;
static TextLayer *s_time_layer;
static TextLayer *s_date_layer;

static GFont s_time_font;

// Battery stuff, move to its own file later
static int s_battery_level;
static Layer *s_battery_layer;

static void battery_callback(BatteryChargeState state) {
    // Record the new battery level
    s_battery_level = state.charge_percent;
    // Update meter
    layer_mark_dirty(s_battery_layer);
}


static void battery_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);

    // Find the width of the bar (total width = 114px)
    int width = (s_battery_level * 114) / 100;

    // Draw the background
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    // Draw the bar
    graphics_context_set_fill_color(ctx, GColorWhite);
    graphics_fill_rect(ctx, GRect(0, 0, width, bounds.size.h), 0, GCornerNone);
}


static void update_time() {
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
    strftime(time_buffer, sizeof(time_buffer), "%H:%M:%S", tick_time);
    text_layer_set_text(s_time_layer, time_buffer);

    // ISO date
    static char date_buffer[12];
    strftime(date_buffer, sizeof(date_buffer), "%F", tick_time);
    text_layer_set_text(s_date_layer, date_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
    update_time();
}

static void main_window_load(Window *window) {
    s_time_font = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_SEVEN_SEGMENT_48));

    // Get information about the Window
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);

    // Battery
    // Create battery meter Layer
    s_battery_layer = layer_create(GRect(15, 25, bounds.size.w - 30, 2));
    layer_set_update_proc(s_battery_layer, battery_update_proc);

    // Add to Window
    layer_add_child(window_get_root_layer(window), s_battery_layer);

    // Create the TextLayer for day of the week
    s_day_of_week_layer = text_layer_create(GRect(0, 50, 100, 30));
    text_layer_set_background_color(s_day_of_week_layer, GColorClear);
    text_layer_set_text_color(s_day_of_week_layer, GColorBlack);
    text_layer_set_font(s_day_of_week_layer, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
    text_layer_set_text_alignment(s_day_of_week_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_day_of_week_layer));

    // Create the TextLayer for time
    s_name_of_month_layer = text_layer_create(GRect(100, 50, 100, 30));
    text_layer_set_background_color(s_name_of_month_layer, GColorClear);
    text_layer_set_text_color(s_name_of_month_layer, GColorBlack);
    text_layer_set_font(s_name_of_month_layer, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
    text_layer_set_text_alignment(s_name_of_month_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_name_of_month_layer));

    // Create the TextLayer for time
    s_time_layer = text_layer_create(GRect(0, bounds.size.h / 2 - 25, bounds.size.w, 50));
    text_layer_set_background_color(s_time_layer, GColorClear);
    text_layer_set_text_color(s_time_layer, GColorBlack);
    text_layer_set_font(s_time_layer, s_time_font);
    text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_time_layer));

    // Create the TextLayer for date
    s_date_layer = text_layer_create(GRect(0, bounds.size.h / 2 - 25 + 75, bounds.size.w, 50));
    text_layer_set_background_color(s_date_layer, GColorClear);
    text_layer_set_text_color(s_date_layer, GColorBlack);
    text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_LECO_28_LIGHT_NUMBERS));
    text_layer_set_text_alignment(s_date_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
}

static void main_window_unload(Window *window) {
    fonts_unload_custom_font(s_time_font);
}

static void init () {
    // Create main Window element and assign to pointer0
    main_window = window_create();

    // Set handlers to manage the elements inside the Window
    window_set_window_handlers(main_window, (WindowHandlers) {
      .load = main_window_load,
      .unload = main_window_unload
    });

    // Show the Window on the watch with animated=true
    window_stack_push(main_window, true);
    update_time();

    // Register with the TickTimerService
    tick_timer_service_subscribe(SECOND_UNIT, tick_handler);

    // Register for battery level updates
    battery_state_service_subscribe(battery_callback);
    battery_callback(battery_state_service_peek());
}

static void deinit() {
    // Destroy Window
    window_destroy(main_window);
    text_layer_destroy(s_time_layer);
    layer_destroy(s_battery_layer);
}

int main(void) {
    window_init();
    init();
    app_event_loop();
    window_deinit();
    deinit();
}