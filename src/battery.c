#include "battery.h"

#include <stdio.h>
#include <pebble.h>

#include <settings.h>
#include <window.h>

#include "fonts.h"

static int s_battery_level;
static bool s_battery_charging;
static GBitmap *s_charging_yellow_icon_bitmap, *s_charging_blue_icon_bitmap;
static Layer *s_battery_layer;
static Layer *s_charging_layer;
static TextLayer *s_battery_percentage_layer;

static void battery_callback(BatteryChargeState state) {
    // Record the new battery level
    s_battery_level = state.charge_percent;
    s_battery_charging = state.is_charging;
    // Update meter
    layer_mark_dirty(s_battery_layer);
    layer_mark_dirty(s_charging_layer);
}

static void battery_update_proc(Layer *layer, GContext *ctx) {
    // Draw the terminal
    graphics_context_set_fill_color(ctx, settings.battery_text_color);
    graphics_fill_rect(ctx, GRect(56, 3, 4, 2), 0, GCornerNone);

    // Draw battery outline
    graphics_context_set_stroke_color(ctx, settings.battery_text_color);
    graphics_draw_rect(ctx, GRect(52, 5, 12, 20));

    // Draw the battery charge level
    int height = s_battery_level * 18 / 100;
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
    graphics_fill_rect(ctx, GRect(53, 24-height, 10, height), 0, GCornerNone);
    static char percentage_buffer[20];
    snprintf(percentage_buffer, sizeof(percentage_buffer),  "%d", s_battery_level);
    text_layer_set_text(s_battery_percentage_layer, percentage_buffer);
}

static void charging_update_proc(Layer *layer, GContext *ctx) {
    if (s_battery_charging) {
        // If the background is a light color, use the blue icon for contrast
        if (
            gcolor_equal(settings.main_background_color, GColorWhite) ||
            gcolor_equal(settings.main_background_color, GColorLightGray) ||
            gcolor_equal(settings.main_background_color, GColorPastelYellow) ||
            gcolor_equal(settings.main_background_color, GColorIcterine) ||
            gcolor_equal(settings.main_background_color, GColorRajah) ||
            gcolor_equal(settings.main_background_color, GColorChromeYellow) ||
            gcolor_equal(settings.main_background_color, GColorYellow) ||
            gcolor_equal(settings.main_background_color, GColorMintGreen) ||
            gcolor_equal(settings.main_background_color, GColorInchworm) ||
            gcolor_equal(settings.main_background_color, GColorSpringBud) ||
            gcolor_equal(settings.main_background_color, GColorMelon)
        ) {
            graphics_context_set_compositing_mode(ctx, GCompOpSet);
            graphics_draw_bitmap_in_rect(
                ctx,
                s_charging_blue_icon_bitmap,
                gbitmap_get_bounds(s_charging_blue_icon_bitmap)
            );
        } else {
            graphics_context_set_compositing_mode(ctx, GCompOpSet);
            graphics_draw_bitmap_in_rect(
                ctx,
                s_charging_yellow_icon_bitmap,
                gbitmap_get_bounds(s_charging_yellow_icon_bitmap)
            );
        }
    }
}


void battery_settings_callback() {
    battery_deinit();
    battery_init();
}

void battery_init() {
    // Create battery meter Layer
    s_battery_layer = layer_create(GRect(130, 5, 75, 30));
    layer_set_update_proc(s_battery_layer, battery_update_proc);
    // Add to Window
    layer_add_child(window_get_root_layer(main_window), s_battery_layer);

    // Add charging icon
    s_charging_layer = layer_create(GRect(184, 15, 50, 30));
    layer_set_update_proc(s_charging_layer, charging_update_proc);
    layer_add_child(window_get_root_layer(main_window), s_charging_layer);

    // Add battery percentage as text
    s_battery_percentage_layer = text_layer_create(GRect(0, 3, 50, 30));
    text_layer_set_background_color(s_battery_percentage_layer, GColorClear);
    text_layer_set_text_color(s_battery_percentage_layer, settings.battery_text_color);
    text_layer_set_font(s_battery_percentage_layer, font_seconds);
    text_layer_set_text_alignment(s_battery_percentage_layer, GTextAlignmentRight);
    layer_add_child(s_battery_layer, text_layer_get_layer(s_battery_percentage_layer));

    // Add charging icon
    s_charging_yellow_icon_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_CHARGING_YELLOW_ICON);
    s_charging_blue_icon_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_CHARGING_BLUE_ICON);

    // Register for battery level updates
    battery_state_service_subscribe(battery_callback);
    battery_callback(battery_state_service_peek());
}

void battery_deinit() {
    text_layer_destroy(s_battery_percentage_layer);
    gbitmap_destroy(s_charging_yellow_icon_bitmap);
    gbitmap_destroy(s_charging_blue_icon_bitmap);
    layer_destroy(s_charging_layer);
    layer_destroy(s_battery_layer);
}