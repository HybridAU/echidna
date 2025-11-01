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
                "messageKey": "background_color",
                "defaultValue": "0x000000",
                "label": "Background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "text_color",
                "defaultValue": "0xAAFFFF",
                "label": "Text color",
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
                "defaultValue": "0x000055",
                "label": "Shadow color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "day_of_week_background_color",
                "defaultValue": "0x5500AA",
                "label": "Day of week background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "day_of_week_boarder_color",
                "defaultValue": "0xFFFFAA",
                "label": "Day of week boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "month_background_color",
                "defaultValue": "0x5500AA",
                "label": "Month background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "month_boarder_color",
                "defaultValue": "0xFFFFAA",
                "label": "Month boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "time_background_color",
                "defaultValue": "0x5500AA",
                "label": "Time background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "time_boarder_color",
                "defaultValue": "0xFFFFAA",
                "label": "Time boarder color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "date_background_color",
                "defaultValue": "0x5500AA",
                "label": "Date background color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "date_boarder_color",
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
                "messageKey": "show_seconds",
                "label": "Show seconds",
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
