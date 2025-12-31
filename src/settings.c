#include <pebble.h>

#include <battery.h>
#include <bluetooth.h>
#include <decorations.h>
#include <main.h>
#include <settings.h>

ClaySettings settings;

// display_seconds
// 0 == Never
// 1 == Interaction
// 2 == Always

static void load_default_settings() {
    settings.main_background_color = GColorBlack;

    settings.battery_text_color = GColorPastelYellow;

    settings.day_of_week_text_color = GColorPastelYellow;
    settings.day_of_week_text_shadow_color = GColorOxfordBlue;
    settings.day_of_week_background_color = GColorIndigo;
    settings.day_of_week_boarder_color = GColorElectricBlue;

    settings.month_text_color = GColorPastelYellow;
    settings.month_text_shadow_color = GColorOxfordBlue;
    settings.month_background_color = GColorIndigo;
    settings.month_boarder_color = GColorElectricBlue;

    settings.time_text_color = GColorPastelYellow;
    settings.time_text_shadow_color = GColorOxfordBlue;
    settings.time_background_color = GColorIndigo;
    settings.time_boarder_color = GColorElectricBlue;

    settings.date_text_color = GColorPastelYellow;
    settings.date_text_shadow_color = GColorOxfordBlue;
    settings.date_background_color = GColorIndigo;
    settings.date_boarder_color = GColorElectricBlue;

    settings.display_seconds = 1;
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

// I'm a fan of long and descriptive variable names like "day_of_week_background_color"
// it can be overly verbose, but it's also very easy to read. This is especially helpful when
// taken out of context. However, there is an upper limit on the number of characters you can
// use. I thought this was a bug in clay, but it was how I was calling `app_message_open`,
// I'd set a buffer that was too small there is a warning about that on this page.
// https://developer.rebble.io/docs/c/Foundation/AppMessage/
//
// Anyway, the results is that I'm using keys like "bc" for "main_background_color".
void settings_inbox_received_handler(DictionaryIterator *iter, void *context) {
    // Genearl
    Tuple *main_background_color_t = dict_find(iter, MESSAGE_KEY_bc);
    if (main_background_color_t) {
        settings.main_background_color = GColorFromHEX(main_background_color_t->value->int32);
    }
    Tuple *show_seconds_t = dict_find(iter, MESSAGE_KEY_sec);
    if (show_seconds_t) {
        if (strcmp(show_seconds_t->value->cstring, "0") == 0) {
            // Never
            settings.display_seconds = 0;
            settings.show_seconds = false;
        }
        else if (strcmp(show_seconds_t->value->cstring, "1") == 0) {
            // Interaction
            // We set show_seconds to true, and will change it to false after 30 seconds.
            settings.display_seconds = 1;
            settings.show_seconds = true;
        }
        else if (strcmp(show_seconds_t->value->cstring, "2") == 0) {
            // Always
            settings.display_seconds = 2;
            settings.show_seconds = true;
        }
        else {
            // Something went wrong, set to "Interaction" as the default value.
            settings.display_seconds = 1;
            settings.show_seconds = true;
        }
    }

    Tuple *vibrate_on_bluetooth_disconnect_t = dict_find(iter, MESSAGE_KEY_vb_b);
    if (vibrate_on_bluetooth_disconnect_t) {
        settings.vibrate_on_bluetooth_disconnect = vibrate_on_bluetooth_disconnect_t->value->int32 == 1;
    }
    Tuple *battery_text_color_t = dict_find(iter, MESSAGE_KEY_bat_tc);
    if (battery_text_color_t) {
        settings.battery_text_color = GColorFromHEX(battery_text_color_t->value->int32);
    }

    Tuple *day_of_week_text_color_t = dict_find(iter, MESSAGE_KEY_dow_tc);
    if (day_of_week_text_color_t) {
        settings.day_of_week_text_color = GColorFromHEX(day_of_week_text_color_t->value->int32);
    }
    Tuple *day_of_week_text_shadow_color_t = dict_find(iter, MESSAGE_KEY_dow_ts);
    if (day_of_week_text_shadow_color_t) {
        settings.day_of_week_text_shadow_color = GColorFromHEX(day_of_week_text_shadow_color_t->value->int32);
    }
    Tuple *day_of_week_background_color_t = dict_find(iter, MESSAGE_KEY_dow_bg);
    if (day_of_week_background_color_t) {
        settings.day_of_week_background_color = GColorFromHEX(day_of_week_background_color_t->value->int32);
    }
    Tuple *day_of_week_boarder_color_t = dict_find(iter, MESSAGE_KEY_dow_b);
    if (day_of_week_boarder_color_t) {
        settings.day_of_week_boarder_color = GColorFromHEX(day_of_week_boarder_color_t->value->int32);
    }

    Tuple *month_text_color_t = dict_find(iter, MESSAGE_KEY_m_tc);
    if (month_text_color_t) {
        settings.month_text_color = GColorFromHEX(month_text_color_t->value->int32);
    }
    Tuple *month_text_shadow_color_t = dict_find(iter, MESSAGE_KEY_m_ts);
    if (month_text_shadow_color_t) {
        settings.month_text_shadow_color = GColorFromHEX(month_text_shadow_color_t->value->int32);
    }
    Tuple *month_background_color_t = dict_find(iter, MESSAGE_KEY_m_bg);
    if (month_background_color_t) {
        settings.month_background_color = GColorFromHEX(month_background_color_t->value->int32);
    }
    Tuple *month_boarder_color_t = dict_find(iter, MESSAGE_KEY_m_b);
    if (month_boarder_color_t) {
        settings.month_boarder_color = GColorFromHEX(month_boarder_color_t->value->int32);
    }

    Tuple *time_text_color_t = dict_find(iter, MESSAGE_KEY_t_tc);
    if (time_text_color_t) {
        settings.time_text_color = GColorFromHEX(time_text_color_t->value->int32);
    }
    Tuple *time_text_shadow_color_t = dict_find(iter, MESSAGE_KEY_t_ts);
    if (time_text_shadow_color_t) {
        settings.time_text_shadow_color = GColorFromHEX(time_text_shadow_color_t->value->int32);
    }
    Tuple *time_background_color_t = dict_find(iter, MESSAGE_KEY_t_bg);
    if (time_background_color_t) {
        settings.time_background_color = GColorFromHEX(time_background_color_t->value->int32);
    }
    Tuple *time_boarder_color_t = dict_find(iter, MESSAGE_KEY_t_b);
    if (time_boarder_color_t) {
        settings.time_boarder_color = GColorFromHEX(time_boarder_color_t->value->int32);
    }

    Tuple *date_text_color_t = dict_find(iter, MESSAGE_KEY_d_tc);
    if (date_text_color_t) {
        settings.date_text_color = GColorFromHEX(date_text_color_t->value->int32);
    }
    Tuple *date_text_shadow_color_t = dict_find(iter, MESSAGE_KEY_d_ts);
    if (date_text_shadow_color_t) {
        settings.date_text_shadow_color = GColorFromHEX(date_text_shadow_color_t->value->int32);
    }
    Tuple *date_background_color_t = dict_find(iter, MESSAGE_KEY_d_bg);
    if (date_background_color_t) {
        settings.date_background_color = GColorFromHEX(date_background_color_t->value->int32);
    }
    Tuple *date_boarder_color_t = dict_find(iter, MESSAGE_KEY_d_b);
    if (date_boarder_color_t) {
        settings.date_boarder_color = GColorFromHEX(date_boarder_color_t->value->int32);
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
    // I originally had this set to 128 (didn't really think about it, just copied the value from
    // https://developer.rebble.io/tutorials/watchface-tutorial/part3/#preparing-appmessage )
    // But then I ran into a bug where I couldn't configure the app because my message was too large
    // (see above) so I set it to app_message_inbox_size_maximum() which is marked as "best practice" on
    // https://developer.rebble.io/docs/c/Foundation/AppMessage/, but then it throws a warning in the logs
    // about excessive memory usage. So I've gone with 512 as a happy middle ground.
    app_message_open(512, 512);
}

void settings_deinit() {

}