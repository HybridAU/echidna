#include <pebble.h>

#include <battery.h>
#include <main.h>
#include <settings.h>

ClaySettings settings;

static void load_default_settings() {
    settings.text_color = GColorBlack;
    settings.show_seconds = true;
    settings.vibrate_on_bluetooth_disconnect = true;
}

// Read settings from persistent storage
static void load_settings() {
    // Load the default settings first
    load_default_settings();
    // Then try to read settings from persistent storage, if they exist
    persist_read_data(SETTINGS_KEY, &settings, sizeof(settings));
}

static void save_settings() {
    persist_write_data(SETTINGS_KEY, &settings, sizeof(settings));
}

void settings_inbox_received_handler(DictionaryIterator *iter, void *context) {
    Tuple *text_color_t = dict_find(iter, MESSAGE_KEY_text_color);
    if (text_color_t) {
        settings.text_color = GColorFromHEX(text_color_t->value->int32);
    }

    Tuple *show_seconds_t = dict_find(iter, MESSAGE_KEY_show_seconds);
    if (show_seconds_t) {
        settings.show_seconds = show_seconds_t->value->int32 == 1;
    }

    Tuple *vibrate_on_bluetooth_disconnect_t = dict_find(iter, MESSAGE_KEY_vibrate_on_bluetooth_disconnect);
    if (vibrate_on_bluetooth_disconnect_t) {
        settings.vibrate_on_bluetooth_disconnect = vibrate_on_bluetooth_disconnect_t->value->int32 == 1;
    }

    save_settings();
    main_settings_callback();
    battery_settings_callback();
}

void settings_init(void) {
    load_settings();

    app_message_register_inbox_received(settings_inbox_received_handler);
    app_message_open(128,128);
}

void settings_deinit() {

}