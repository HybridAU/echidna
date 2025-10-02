#include <pebble.h>

GFont font_am_pm, font_seconds, font_time;

void fonts_init() {
    font_am_pm = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_FOURTEEN_20));
    font_seconds = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_SEVEN_BOLD_20));
    font_time = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_DSEG_SEVEN_BOLD_42));
}

void fonts_deinit() {
    fonts_unload_custom_font(font_am_pm);
    fonts_unload_custom_font(font_seconds);
    fonts_unload_custom_font(font_time);
}