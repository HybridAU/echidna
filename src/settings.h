#pragma once
#include <pebble.h>

#define SETTINGS_KEY 1

typedef struct ClaySettings {
    GColor text_color;
    bool show_seconds;
} __attribute__((__packed__)) ClaySettings;

extern ClaySettings settings;

void settings_init();
void settings_deinit();