#include <stdbool.h>

#include <pebble.h>

#include <settings.h>
#include <window.h>


static Layer *s_bt_icon_layer;
static GBitmap *s_bluetooth_connected_icon_bitmap, *s_bluetooth_disconnected_icon_bitmap;
static bool s_bt_connected;

static void bluetooth_callback(bool connected) {
    s_bt_connected = connected;
    layer_mark_dirty(s_bt_icon_layer);
    if (!connected && settings.vibrate_on_bluetooth_disconnect) {
        vibes_double_pulse();
    }
}

static void layer_update_proc(Layer *layer, GContext *ctx) {
    // Draw the image with the correct compositing mode
    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    if (s_bt_connected) {
        graphics_draw_bitmap_in_rect(
            ctx,
            s_bluetooth_connected_icon_bitmap,
            gbitmap_get_bounds(s_bluetooth_connected_icon_bitmap)
        );
    } else {
        graphics_draw_bitmap_in_rect(
            ctx,
            s_bluetooth_disconnected_icon_bitmap,
            gbitmap_get_bounds(s_bluetooth_disconnected_icon_bitmap)
        );
    }
}


void bluetooth_init() {
    connection_service_subscribe((ConnectionHandlers) {
        .pebble_app_connection_handler = bluetooth_callback
    });

    // Create the Bluetooth icon GBitmap
    s_bluetooth_connected_icon_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BLUETOOTH_CONNECTED_ICON);
    s_bluetooth_disconnected_icon_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BLUETOOTH_DISCONNECTED_ICON);

    s_bt_icon_layer = layer_create(GRect(114, 8, 20, 20));
    layer_set_update_proc(s_bt_icon_layer, layer_update_proc);
    layer_add_child(window_get_root_layer(main_window), s_bt_icon_layer);

    bluetooth_callback(connection_service_peek_pebble_app_connection());
};

void bluetooth_deinit() {
    gbitmap_destroy(s_bluetooth_connected_icon_bitmap);
    gbitmap_destroy(s_bluetooth_disconnected_icon_bitmap);
    layer_destroy(s_bt_icon_layer);
}

void bluetooth_settings_callback() {
    bluetooth_deinit();
    bluetooth_init();
}