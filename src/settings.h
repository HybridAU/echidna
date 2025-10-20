#pragma once
#include <pebble.h>

#define SETTINGS_KEY 1

typedef struct ClaySettings {
    GColor background_color;
    GColor text_color;
    GColor shadow_color;
    bool show_seconds;
    bool show_digit_shadows;
    bool vibrate_on_bluetooth_disconnect;
} __attribute__((__packed__)) ClaySettings;

extern ClaySettings settings;

void settings_init();
void settings_deinit();