module.exports = [
    {
        "type": "heading",
        "defaultValue": "App Configuration"
    },
    {
        "type": "text",
        "defaultValue": "Here is some introductory text."  // TODO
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
                "messageKey": "text_color",
                "defaultValue": "0x000000",
                "label": "Text Color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "background_color",
                "defaultValue": "0xFFFFFF",
                "label": "Background Color",
                "sunlight": false
            },
            {
                "type": "toggle",
                "messageKey": "show_digit_shadows",
                "label": "Show digit shadows",
                "defaultValue": true
            },
            {
                "type": "color",
                "messageKey": "shadow_color",
                "defaultValue": "0xAAAAAA",
                "label": "Background Color",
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
                "messageKey": "show_seconds",
                "label": "Show Seconds",
                "defaultValue": true
            },
            {
                "type": "toggle",
                "messageKey": "vibrate_on_bluetooth_disconnect",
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
