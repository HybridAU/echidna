#include <stdbool.h>

#include <pebble.h>

#include <settings.h>
#include <window.h>


static BitmapLayer *s_bt_icon_layer;
static GBitmap *s_bt_icon_bitmap;

static void bluetooth_callback(bool connected) {
    layer_set_hidden(bitmap_layer_get_layer(s_bt_icon_layer), connected);

    if (!connected && settings.vibrate_on_bluetooth_disconnect) {
        vibes_double_pulse();
    }
}

void bluetooth_init() {
    connection_service_subscribe((ConnectionHandlers) {
        .pebble_app_connection_handler = bluetooth_callback
    });

    // Create the Bluetooth icon GBitmap
    s_bt_icon_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BT_ICON);

    s_bt_icon_layer = bitmap_layer_create(GRect(100, 0, 30, 30));
    bitmap_layer_set_bitmap(s_bt_icon_layer, s_bt_icon_bitmap);
    layer_add_child(window_get_root_layer(main_window), bitmap_layer_get_layer(s_bt_icon_layer));

    bluetooth_callback(connection_service_peek_pebble_app_connection());
};

void bluetooth_deinit() {
    gbitmap_destroy(s_bt_icon_bitmap);
    bitmap_layer_destroy(s_bt_icon_layer);
};