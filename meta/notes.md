# Screen Size
200x228 px

Width, Height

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