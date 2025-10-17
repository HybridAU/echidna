#include <stdio.h>
#include <pebble.h>

#include <settings.h>
#include <window.h>

static int s_battery_level;
static Layer *s_battery_layer;
static TextLayer *s_battery_percentage_layer;

static void battery_callback(BatteryChargeState state) {
    // Record the new battery level
    s_battery_level = state.charge_percent;
    // Update meter
    layer_mark_dirty(s_battery_layer);
}

static void battery_update_proc(Layer *layer, GContext *ctx) {
    // Fill the background (for debugging)
    // GRect bounds = layer_get_bounds(layer);
    // graphics_context_set_fill_color(ctx, GColorArmyGreen);
    // graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    // Draw the terminal
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(43, 5, 4, 2), 0, GCornerNone);

    // Draw battery outline
    graphics_context_set_stroke_color(ctx, GColorBlack);
    graphics_draw_rect(ctx, GRect(40, 7, 10, 18));

    // Draw the battery charge level
    int height = (s_battery_level * 18 / 100) + 1;
    if (s_battery_level >= 40) {
        graphics_context_set_fill_color(ctx, GColorIslamicGreen);
    }
    else if (s_battery_level >= 30) {
        graphics_context_set_fill_color(ctx, GColorChromeYellow);
    }
    else if (s_battery_level >= 20) {
        graphics_context_set_fill_color(ctx, GColorOrange);
    }
    else if (s_battery_level >= 10) {
        graphics_context_set_fill_color(ctx, GColorRed);
    }
    else { // less than 10%
        graphics_context_set_fill_color(ctx, GColorDarkCandyAppleRed);
    }
    graphics_fill_rect(ctx, GRect(40, 25-height, 10, height), 0, GCornerNone);
    static char percentage_buffer[20];
    snprintf(percentage_buffer, sizeof(percentage_buffer),  "%d%%", s_battery_level);
    text_layer_set_text(s_battery_percentage_layer, percentage_buffer);
}

void battery_settings_callback() {
    text_layer_set_text_color(s_battery_percentage_layer, settings.text_color);
}

void battery_init() {
    // Create battery meter Layer
    s_battery_layer = layer_create(GRect(140, 0, 60, 27));
    layer_set_update_proc(s_battery_layer, battery_update_proc);
    // Add to Window
    layer_add_child(window_get_root_layer(main_window), s_battery_layer);
    // Add battery percentage as text
    s_battery_percentage_layer = text_layer_create(GRect(0, 2, 35, 27));
    text_layer_set_background_color(s_battery_percentage_layer, GColorClear);
    text_layer_set_text_color(s_battery_percentage_layer, settings.text_color);
    text_layer_set_font(s_battery_percentage_layer, fonts_get_system_font(FONT_KEY_GOTHIC_18));
    text_layer_set_text_alignment(s_battery_percentage_layer, GTextAlignmentRight);
    layer_add_child(s_battery_layer, text_layer_get_layer(s_battery_percentage_layer));

    // Register for battery level updates
    battery_state_service_subscribe(battery_callback);
    battery_callback(battery_state_service_peek());
}

void battery_deinit() {
    text_layer_destroy(s_battery_percentage_layer);
    layer_destroy(s_battery_layer);
}