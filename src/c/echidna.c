# include <pebble.h>
#include <stddef.h>
#include <time.h>

static Window *s_main_window;
static TextLayer *s_time_layer;
static GFont s_time_font;


static void update_time() {
    time_t temp = time(NULL);
    struct tm *tick_time = localtime(&temp);

    static char s_buffer[10];
    strftime(s_buffer, sizeof(s_buffer), "%H:%M:%S", tick_time);

    text_layer_set_text(s_time_layer, s_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
    update_time();
}

static void main_window_load(Window *window) {
    s_time_font = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_SEVEN_SEGMENT_48));
    // Get information about the Window
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);


    // Create the TextLayer with specific bounds
    s_time_layer = text_layer_create(GRect(0, bounds.size.h / 2 - 25, bounds.size.w, 50));


    text_layer_set_background_color(s_time_layer, GColorClear);
    text_layer_set_text_color(s_time_layer, GColorBlack);
    text_layer_set_font(s_time_layer, s_time_font);
    text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);

    layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
}

static void main_window_unload(Window *window) {
    fonts_unload_custom_font(s_time_font);
}

static void init () {
    // Create main Window element and assign to pointer0
    s_main_window = window_create();

    // Set handlers to manage the elements inside the Window
    window_set_window_handlers(s_main_window, (WindowHandlers) {
      .load = main_window_load,
      .unload = main_window_unload
    });

    // Show the Window on the watch with animated=true
    window_stack_push(s_main_window, true);
    update_time();

    // Register with the TickTimerService
    tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
}

static void deinit() {
    // Destroy Window
    window_destroy(s_main_window);
    text_layer_destroy(s_time_layer);
}

int main(void) {
    init();
    app_event_loop();
    deinit();
}