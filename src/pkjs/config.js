module.exports = [
    {
        "type": "heading",
        "defaultValue": "App Configuration"
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Colors"
            },
            {
                "type": "color",
                "messageKey": "bg_c",
                "defaultValue": "0x000000",
                "label": "Main background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "t_c",
                "defaultValue": "0xAAFFFF",
                "label": "Text color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "s_c",
                "defaultValue": "0x000055",
                "label": "Text shadow color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "dow_bg",
                "defaultValue": "0x5500AA",
                "label": "Day of week background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "dow_l",
                "defaultValue": "0xFFFFAA",
                "label": "Day of week boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "m_bg",
                "defaultValue": "0x5500AA",
                "label": "Month background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "m_l",
                "defaultValue": "0xFFFFAA",
                "label": "Month boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "t_bg",
                "defaultValue": "0x5500AA",
                "label": "Time background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "t_l",
                "defaultValue": "0xFFFFAA",
                "label": "Time boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "d_bg",
                "defaultValue": "0x5500AA",
                "label": "Date background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "d_l",
                "defaultValue": "0xFFFFAA",
                "label": "Date boarder color",
                "sunlight": false
            },
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "More Settings"
            },
            {
                "type": "toggle",
                "messageKey": "sec",
                "label": "Show seconds",
                "defaultValue": true
            },
            {
                "type": "toggle",
                "messageKey": "vb_b",
                "label": "Vibrate on bluetooth disconnect",
                "defaultValue": true
            },
        ]
    },
    {
        "type": "submit",
        "defaultValue": "Save Settings"
    }
]
