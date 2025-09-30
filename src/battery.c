#include <pebble.h>

#include "window.h"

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

void battery_init() {
    // Create battery meter Layer
    s_battery_layer = layer_create(GRect(15, 25, 200 - 30, 2));
    layer_set_update_proc(s_battery_layer, battery_update_proc);
    // Add to Window
    layer_add_child(window_get_root_layer(main_window), s_battery_layer);
    // Register for battery level updates
    battery_state_service_subscribe(battery_callback);
    battery_callback(battery_state_service_peek());
}

void battery_deinit() {
    layer_destroy(s_battery_layer);
}