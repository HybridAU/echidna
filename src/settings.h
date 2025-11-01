#pragma once
#include <pebble.h>

#define SETTINGS_KEY 1

typedef struct ClaySettings {
    GColor background_color;
    GColor text_color;
    GColor shadow_color;
    GColor day_of_week_background_color;
    GColor day_of_week_boarder_color;
    GColor month_background_color;
    GColor month_boarder_color;
    GColor time_background_color;
    GColor time_boarder_color;
    GColor date_background_color;
    GColor date_boarder_color;
    bool show_seconds;
    bool show_digit_shadows;
    bool vibrate_on_bluetooth_disconnect;
} __attribute__((__packed__)) ClaySettings;

extern ClaySettings settings;

void settings_init();
void settings_deinit();