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


    // Fill the background (remove this later)
    graphics_context_set_fill_color(ctx, GColorArmyGreen);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    // Draw the terminal
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(36, 5, 4, 2), 0, GCornerNone);

    // Draw battery outline
    graphics_context_set_stroke_color(ctx, GColorBlack);
    graphics_draw_rect(ctx, GRect(33, 7, 10, 18));

    // Draw the battery charge level
    int height = (s_battery_level * 18 / 100) + 1;
    if (s_battery_level >= 40) {
        graphics_context_set_fill_color(ctx, GColorIslamicGreen);
    }
    else if (s_battery_level >= 30) {
        graphics_context_set_fill_color(ctx, GColorChromeYellow);
    }
    else if (s_battery_level >= 25) {
        graphics_context_set_fill_color(ctx, GColorOrange);
    }
    else if (s_battery_level >= 20) {
        graphics_context_set_fill_color(ctx, GColorRed);
    }
    else if (s_battery_level >= 10) {
        graphics_context_set_fill_color(ctx, GColorDarkCandyAppleRed);
    }
    graphics_fill_rect(ctx, GRect(33, 25-height, 10, height), 0, GCornerNone);

}

void battery_init() {
    // Create battery meter Layer
    s_battery_layer = layer_create(GRect(150, 0, 50, 27));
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