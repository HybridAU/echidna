module.exports = function(minified) {
    const clayConfig = this;
    const _ = minified._;

    const black = '000000'
    const white = 'FFFFFF'

    function toggleBackground() {
        if (this.get() === "mariekondo") {
            clayConfig.getItemByMessageKey('bc').set(white);
            clayConfig.getItemByMessageKey('sec').set(false);
            clayConfig.getItemByMessageKey('vb_b').set(true);
            clayConfig.getItemByMessageKey('bat_tc').set(black);
            clayConfig.getItemByMessageKey('dow_tc').set(white);
            clayConfig.getItemByMessageKey('dow_ts').set(white);
            clayConfig.getItemByMessageKey('dow_bg').set(white);
            clayConfig.getItemByMessageKey('dow_b').set(white);
            clayConfig.getItemByMessageKey('m_tc').set(white);
            clayConfig.getItemByMessageKey('m_ts').set(white);
            clayConfig.getItemByMessageKey('m_bg').set(white);
            clayConfig.getItemByMessageKey('m_b').set(white);
            clayConfig.getItemByMessageKey('t_tc').set(black);
            clayConfig.getItemByMessageKey('t_ts').set(white);
            clayConfig.getItemByMessageKey('t_bg').set(white);
            clayConfig.getItemByMessageKey('t_b').set(black);
            clayConfig.getItemByMessageKey('d_tc').set(white);
            clayConfig.getItemByMessageKey('d_ts').set(white);
            clayConfig.getItemByMessageKey('d_bg').set(white);
            clayConfig.getItemByMessageKey('d_b').set(white);
        }
    }

    clayConfig.on(clayConfig.EVENTS.AFTER_BUILD, function() {
        const themeSelect = clayConfig.getItemById('themeSelect');
        toggleBackground.call(themeSelect);
        themeSelect.on('change', toggleBackground);
    });

};