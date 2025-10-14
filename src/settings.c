#include <pebble.h>

GColor settings_text_color;
bool settings_show_seconds;

void settings_inbox_received_handler(DictionaryIterator *iter, void *context) {
    Tuple *text_color_t = dict_find(iter, MESSAGE_KEY_text_color);
    if (text_color_t) {
        settings_text_color = GColorFromHEX(text_color_t->value->int32);
    }

    Tuple *show_seconds_t = dict_find(iter, MESSAGE_KEY_show_seconds);
    if (show_seconds_t) {
        settings_show_seconds = show_seconds_t->value->int32 == 1;
    }
}

void settings_init(void) {
    app_message_register_inbox_received(settings_inbox_received_handler);
    app_message_open(128,128);
}

void settings_deinit() {

}