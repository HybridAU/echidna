cmake_minimum_required(VERSION 4.1)
project("Echidna")

set(CMAKE_C_STANDARD 11)

include_directories("~/.pebble-sdk/SDKs/current/sdk-core/pebble/emery/include" src)
add_executable(target
    src/battery.c
    src/battery.h
    src/bluetooth.c
    src/bluetooth.h
    src/fonts.c
    src/fonts.h
    src/main.c
    src/main.h
    src/settings.c
    src/settings.h
    src/window.c
    src/window.h
    src/decorations.c
    src/decorations.h
)
