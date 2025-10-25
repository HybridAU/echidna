#include <pebble.h>

#include <battery.h>
#include <bluetooth.h>
#include <decorations.h>
#include <main.h>
#include <settings.h>

ClaySettings settings;

static void load_default_settings() {
    settings.background_color = GColorBlack;
    settings.text_color = GColorCeleste;
    settings.shadow_color = GColorOxfordBlue;
    settings.show_seconds = true;
    settings.show_digit_shadows = true;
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
    Tuple *background_color_t = dict_find(iter, MESSAGE_KEY_background_color);
    if (background_color_t) {
        settings.background_color = GColorFromHEX(background_color_t->value->int32);
    }

    Tuple *text_color_t = dict_find(iter, MESSAGE_KEY_text_color);
    if (text_color_t) {
        settings.text_color = GColorFromHEX(text_color_t->value->int32);
    }

    Tuple *shadow_color_t = dict_find(iter, MESSAGE_KEY_shadow_color);
    if (shadow_color_t) {
        settings.shadow_color = GColorFromHEX(shadow_color_t->value->int32);
    }

    Tuple *show_seconds_t = dict_find(iter, MESSAGE_KEY_show_seconds);
    if (show_seconds_t) {
        settings.show_seconds = show_seconds_t->value->int32 == 1;
    }

    Tuple *show_digit_shadows_t = dict_find(iter, MESSAGE_KEY_show_digit_shadows);
    if (show_digit_shadows_t) {
        settings.show_digit_shadows = show_digit_shadows_t->value->int32 == 1;
    }

    Tuple *vibrate_on_bluetooth_disconnect_t = dict_find(iter, MESSAGE_KEY_vibrate_on_bluetooth_disconnect);
    if (vibrate_on_bluetooth_disconnect_t) {
        settings.vibrate_on_bluetooth_disconnect = vibrate_on_bluetooth_disconnect_t->value->int32 == 1;
    }

    save_settings();
    decorations_settings_callback();
    main_settings_callback();
    battery_settings_callback();
    bluetooth_settings_callback();
}

void settings_init(void) {
    load_settings();

    app_message_register_inbox_received(settings_inbox_received_handler);
    app_message_open(128,128);
}

void settings_deinit() {

}