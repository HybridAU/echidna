cmake_minimum_required(VERSION 4.1)
project("Echidna")

set(CMAKE_C_STANDARD 11)

include_directories("~/.pebble-sdk/SDKs/4.5/sdk-core/pebble/emery/include" src)
add_executable(target
    src/main.c
    src/battery.c
    src/battery.h
    src/window.c
    src/window.h
    src/fonts.c
    src/fonts.h
    src/bluetooth.c
    src/bluetooth.h
    src/settings.c
    src/settings.h
)
