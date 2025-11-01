#pragma once
#include <pebble.h>

#define SETTINGS_KEY 1

typedef struct ClaySettings {
    GColor main_background_color;
    bool show_seconds;
    bool vibrate_on_bluetooth_disconnect;

    GColor battery_text_color;
    GColor battery_text_shadow_color;

    GColor day_of_week_text_color;
    GColor day_of_week_text_shadow_color;
    GColor day_of_week_background_color;
    GColor day_of_week_boarder_color;

    GColor month_text_color;
    GColor month_text_shadow_color;
    GColor month_background_color;
    GColor month_boarder_color;

    GColor time_text_color;
    GColor time_text_shadow_color;
    GColor time_background_color;
    GColor time_boarder_color;

    GColor date_text_color;
    GColor date_text_shadow_color;
    GColor date_background_color;
    GColor date_boarder_color;
} __attribute__((__packed__)) ClaySettings;

extern ClaySettings settings;

void settings_init();
void settings_deinit();