#include <pebble.h>

#include <settings.h>
#include <window.h>

static Layer *s_background_layer;
static Layer *s_day_of_week_background_layer;
static Layer *s_month_background_layer;
static Layer *s_time_background_layer;
static Layer *s_date_background_layer;

static void background_layer_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, settings.main_background_color);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);
}

static void draw_rounded_rectangle(
    Layer *layer,
    GContext *ctx,
    GColor const fill_color,
    GColor const outline_color
) {
    GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, fill_color);
    graphics_context_set_stroke_color(ctx, outline_color);
    graphics_context_set_stroke_width(ctx, 2);
    graphics_fill_rect(ctx, bounds, 5, GCornersAll);
    graphics_draw_round_rect(ctx, bounds, 5);
}

static void day_of_week_update_proc(Layer *layer, GContext *ctx) {
    draw_rounded_rectangle(
        layer,
        ctx,
        settings.day_of_week_background_color,
        settings.day_of_week_boarder_color
    );
}

static void month_update_proc(Layer *layer, GContext *ctx) {
    draw_rounded_rectangle(
        layer,
        ctx,
        settings.month_background_color,
        settings.month_boarder_color
    );
}

static void time_update_proc(Layer *layer, GContext *ctx) {
    draw_rounded_rectangle(
        layer,
        ctx,
        settings.time_background_color,
        settings.time_boarder_color
    );
}

static void date_update_proc(Layer *layer, GContext *ctx) {
    draw_rounded_rectangle(
        layer,
        ctx,
        settings.date_background_color,
        settings.date_boarder_color
    );
}

void decorations_init() {
    Layer *window_layer = window_get_root_layer(main_window);
    GRect bounds = layer_get_bounds(window_layer);

    // Add a background layer
    s_background_layer = layer_create(bounds);
    layer_set_update_proc(s_background_layer, background_layer_update_proc);
    layer_add_child(window_layer, s_background_layer);

    s_day_of_week_background_layer = layer_create(GRect(5, 55, 90, 40));
    layer_set_update_proc(s_day_of_week_background_layer, day_of_week_update_proc);
    layer_add_child(window_layer, s_day_of_week_background_layer);

    s_month_background_layer = layer_create(GRect(105, 55, 90, 40));
    layer_set_update_proc(s_month_background_layer, month_update_proc);
    layer_add_child(window_layer, s_month_background_layer);

    // If we are not showing seconds, or the AM/PM indicator, the time_layer can be larger
    const bool larger_time_layer = clock_is_24h_style() && settings.show_seconds == false;
    s_time_background_layer = layer_create(larger_time_layer ? GRect(5, 98, 190, 72) : GRect(5, 103, 190, 62));
    layer_set_update_proc(s_time_background_layer, time_update_proc);
    layer_add_child(window_layer, s_time_background_layer);

    s_date_background_layer = layer_create(GRect(5, 173, 190, 40));
    layer_set_update_proc(s_date_background_layer, date_update_proc);
    layer_add_child(window_layer, s_date_background_layer);
}

void decorations_deinit() {
    layer_destroy(s_background_layer);
    layer_destroy(s_day_of_week_background_layer);
    layer_destroy(s_month_background_layer);
    layer_destroy(s_time_background_layer);
    layer_destroy(s_date_background_layer);
}


void decorations_settings_callback() {
    decorations_deinit();
    decorations_init();
}