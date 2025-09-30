#include <pebble.h>

Window *main_window;
Layer *main_layer;

void window_init() {
    main_window = window_create();
    window_stack_push(main_window, true);
}

void window_deinit() {
    window_destroy(main_window);
}