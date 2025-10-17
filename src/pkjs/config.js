module.exports = [
    {
        "type": "heading",
        "defaultValue": "App Configuration"
    },
    {
        "type": "text",
        "defaultValue": "Here is some introductory text."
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
                "label": "Text Color"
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
