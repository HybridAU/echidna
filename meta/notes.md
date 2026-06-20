# Screen Size
200x228 px

Width, Height

# Build commands I use all the time
```shell
# Clean build and install
pebble clean && pebble build && pebble wipe && pebble install --emulator emery

# Open the config
pebble emu-app-config

# Tap the screen (wrist flick)
pebble emu-tap
```

# Curl to update settings
http://localhost:49169/close?%7B%22text_color%22%3A%7B%22value%22%3A5570560%7D%2C%22show_seconds%22%3A%7B%22value%22%3Afalse%7D%7D

# Sizing
Using layout.svg in Inkscape as quick and easy way to sketch out sizing. 

Header 5px padding, 30px high

(228 - 5 - 30 - 5) == 188 px remaining

Day and Month 20px high, 17px padding left and right

Time (Small) 42px high, 13px padding left and right
Time (large) 52px high, 16px padding left and right

ISO Date 20px high, ~20px padding left and right (it's not a fixed width font, so it changes)

Add 5px padding above and below, and a 20px gap between each element.

# Making a gif
```bash
ffmpeg -i "pebble_%04d.png" -vf "palettegen" palette.png
ffmpeg -framerate 1 -i "pebble_%04d.png" -i palette.png -lavfi paletteuse screenshot.gif
```

# Store listing

https://apps.rebble.io/en_US/application/691120802ed54b00092c263e

## Description
A minimalist but highly configurable digital watch face written from scratch for the Pebble Time 2.

Shows the day of the week, the month, time (24hr or 12hr), and the ISO date.

Seconds can be displayed Always, Never, or after an interaction (wrist flick / tap) for 30 seconds.

All the colors can be customized. Can vibrate on Bluetooth disconnect (or not).

MIT Licenced

## Release notes

### 1.0.0
1.0.0 Version

I think it's feature complete (it has everything I personally want from a watch face).

I think it's stable, it runs great in the emulator, but I don't have a Pebble Time 2 yet (they haven't started shipping them yet), so I haven't been able to test it on real hardware.

### 1.1.0
1.1.0 Version
Added option to display seconds after wrist flick.

I think it's stable, it runs great in the emulator, but I don't have a Pebble Time 2 yet (they haven't started shipping them yet), so I haven't been able to test it on real hardware.

### 1.2.0
1.2.0 Version

Fixed a bug where seconds were not cleared after interaction until next minute tick.

Changed default theme to light, after getting a real device, the contrast ratios
worked better with black text on a white background. The colours are still fully
customisable though. 
