#pragma once
#include <pebble.h>

extern GColor settings_text_color;
extern bool settings_show_seconds;

void settings_init();
void settings_deinit();