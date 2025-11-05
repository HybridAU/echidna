module.exports = function(minified) {
    const clayConfig = this;
    const _ = minified._;

    const black = "#000000"
    const white = "#FFFFFF"
    const pastelYellow = "#FFFFAA"
    const oxfordBlue = "#000055"
    const indigo = "#5500AA"
    const electricBlue = "#55FFFF"
    const brightGreen = "#55FF00"
    const midnightGreen = "#005555"
    const darkGreen = "#005500"
    const folly = "#ff0055"
    const bulgarianRose = "#550000"

    function toggleBackground() {
        if (this.get() === "echidna") {
            clayConfig.getItemByMessageKey("bc").set(black);
            clayConfig.getItemByMessageKey("sec").set(true);
            clayConfig.getItemByMessageKey("vb_b").set(true);
            clayConfig.getItemByMessageKey("bat_tc").set(pastelYellow);
            clayConfig.getItemByMessageKey("dow_tc").set(pastelYellow);
            clayConfig.getItemByMessageKey("dow_ts").set(oxfordBlue);
            clayConfig.getItemByMessageKey("dow_bg").set(indigo);
            clayConfig.getItemByMessageKey("dow_b").set(electricBlue);
            clayConfig.getItemByMessageKey("m_tc").set(pastelYellow);
            clayConfig.getItemByMessageKey("m_ts").set(oxfordBlue);
            clayConfig.getItemByMessageKey("m_bg").set(indigo);
            clayConfig.getItemByMessageKey("m_b").set(electricBlue);
            clayConfig.getItemByMessageKey("t_tc").set(pastelYellow);
            clayConfig.getItemByMessageKey("t_ts").set(oxfordBlue);
            clayConfig.getItemByMessageKey("t_bg").set(indigo);
            clayConfig.getItemByMessageKey("t_b").set(electricBlue);
            clayConfig.getItemByMessageKey("d_tc").set(pastelYellow);
            clayConfig.getItemByMessageKey("d_ts").set(oxfordBlue);
            clayConfig.getItemByMessageKey("d_bg").set(indigo);
            clayConfig.getItemByMessageKey("d_b").set(electricBlue);
        }

        if (this.get() === "mariekondo") {
            clayConfig.getItemByMessageKey("bc").set(white);
            clayConfig.getItemByMessageKey("sec").set(false);
            clayConfig.getItemByMessageKey("vb_b").set(true);
            clayConfig.getItemByMessageKey("bat_tc").set(black);
            clayConfig.getItemByMessageKey("dow_tc").set(white);
            clayConfig.getItemByMessageKey("dow_ts").set(white);
            clayConfig.getItemByMessageKey("dow_bg").set(white);
            clayConfig.getItemByMessageKey("dow_b").set(white);
            clayConfig.getItemByMessageKey("m_tc").set(white);
            clayConfig.getItemByMessageKey("m_ts").set(white);
            clayConfig.getItemByMessageKey("m_bg").set(white);
            clayConfig.getItemByMessageKey("m_b").set(white);
            clayConfig.getItemByMessageKey("t_tc").set(black);
            clayConfig.getItemByMessageKey("t_ts").set(white);
            clayConfig.getItemByMessageKey("t_bg").set(white);
            clayConfig.getItemByMessageKey("t_b").set(black);
            clayConfig.getItemByMessageKey("d_tc").set(white);
            clayConfig.getItemByMessageKey("d_ts").set(white);
            clayConfig.getItemByMessageKey("d_bg").set(white);
            clayConfig.getItemByMessageKey("d_b").set(white);
        }

        if (this.get() === "matrix") {
            clayConfig.getItemByMessageKey("bc").set(black);
            clayConfig.getItemByMessageKey("sec").set(true);
            clayConfig.getItemByMessageKey("vb_b").set(true);
            clayConfig.getItemByMessageKey("bat_tc").set(brightGreen);
            clayConfig.getItemByMessageKey("dow_tc").set(brightGreen);
            clayConfig.getItemByMessageKey("dow_ts").set(midnightGreen);
            clayConfig.getItemByMessageKey("dow_bg").set(darkGreen);
            clayConfig.getItemByMessageKey("dow_b").set(black);
            clayConfig.getItemByMessageKey("m_tc").set(brightGreen);
            clayConfig.getItemByMessageKey("m_ts").set(midnightGreen);
            clayConfig.getItemByMessageKey("m_bg").set(darkGreen);
            clayConfig.getItemByMessageKey("m_b").set(black);
            clayConfig.getItemByMessageKey("t_tc").set(brightGreen);
            clayConfig.getItemByMessageKey("t_ts").set(midnightGreen);
            clayConfig.getItemByMessageKey("t_bg").set(darkGreen);
            clayConfig.getItemByMessageKey("t_b").set(brightGreen);
            clayConfig.getItemByMessageKey("d_tc").set(brightGreen);
            clayConfig.getItemByMessageKey("d_ts").set(midnightGreen);
            clayConfig.getItemByMessageKey("d_bg").set(darkGreen);
            clayConfig.getItemByMessageKey("d_b").set(black);
        }

        if (this.get() === "defcon") {
            clayConfig.getItemByMessageKey("bc").set(black);
            clayConfig.getItemByMessageKey("sec").set(true);
            clayConfig.getItemByMessageKey("vb_b").set(true);
            clayConfig.getItemByMessageKey("bat_tc").set(folly);
            clayConfig.getItemByMessageKey("dow_tc").set(folly);
            clayConfig.getItemByMessageKey("dow_ts").set(bulgarianRose);
            clayConfig.getItemByMessageKey("dow_bg").set(black);
            clayConfig.getItemByMessageKey("dow_b").set(black);
            clayConfig.getItemByMessageKey("m_tc").set(folly);
            clayConfig.getItemByMessageKey("m_ts").set(bulgarianRose);
            clayConfig.getItemByMessageKey("m_bg").set(black);
            clayConfig.getItemByMessageKey("m_b").set(black);
            clayConfig.getItemByMessageKey("t_tc").set(folly);
            clayConfig.getItemByMessageKey("t_ts").set(bulgarianRose);
            clayConfig.getItemByMessageKey("t_bg").set(black);
            clayConfig.getItemByMessageKey("t_b").set(black);
            clayConfig.getItemByMessageKey("d_tc").set(folly);
            clayConfig.getItemByMessageKey("d_ts").set(bulgarianRose);
            clayConfig.getItemByMessageKey("d_bg").set(black);
            clayConfig.getItemByMessageKey("d_b").set(black);
        }
    }

    clayConfig.on(clayConfig.EVENTS.AFTER_BUILD, function() {
        const themeSelect = clayConfig.getItemById("themeSelect");
        toggleBackground.call(themeSelect);
        themeSelect.on("change", toggleBackground);
    });

};