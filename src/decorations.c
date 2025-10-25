#include <pebble.h>

#include <settings.h>
#include <window.h>

static Layer *s_background_layer;

static void background_layer_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, settings.background_color);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);
}

void decorations_init() {
    Layer *window_layer = window_get_root_layer(main_window);
    GRect bounds = layer_get_bounds(window_layer);

    // Add a background layer
    s_background_layer = layer_create(bounds);
    layer_set_update_proc(s_background_layer, background_layer_update_proc);
    layer_add_child(window_layer, s_background_layer);
}

void decorations_deinit() {
    layer_destroy(s_background_layer);
}


void decorations_settings_callback() {
    decorations_deinit();
    decorations_init();
}