#include <pebble.h>

GFont font_small, font_seconds, font_time_small, font_time_large;

void fonts_init() {
    font_small = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_FOURTEEN_20));
    font_seconds = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_SEVEN_BOLD_20));
    font_time_small = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_SEVEN_BOLD_42));
    font_time_large = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_SEVEN_BOLD_52));
}

void fonts_deinit() {
    fonts_unload_custom_font(font_small);
    fonts_unload_custom_font(font_seconds);
    fonts_unload_custom_font(font_time_small);
    fonts_unload_custom_font(font_time_large);
}