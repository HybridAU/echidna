#include <stdbool.h>

#include <pebble.h>


static BitmapLayer *s_background_layer, *s_bt_icon_layer;
static GBitmap *s_background_bitmap, *s_bt_icon_bitmap;

static void bluetooth_callback(bool connected) {

}

void bluetooth_init() {
    connection_service_subscribe((ConnectionHandlers) {
        .pebble_app_connection_handler = bluetooth_callback
    });

};

void bluetooth_deinit();