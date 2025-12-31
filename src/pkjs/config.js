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
                "defaultValue": "Themes"
            },
            {
                "type": "select",
                "id": "themeSelect",
                "label": "Load a pre-built theme",
                "options": [
                    {
                        "label": "",
                        "value": ""
                    },
                    {
                        "label": "Echidna",
                        "value": "echidna"
                    },
                    {
                        "label": "Marie Kondo",
                        "value": "mariekondo"
                    },
                    {
                        "label": "Matrix",
                        "value": "matrix"
                    },
                    {
                        "label": "Defcon",
                        "value": "defcon"
                    }
                ]
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "General"
            },
            {
                "type": "color",
                "messageKey": "bc",
                "defaultValue": "0x000000",
                "label": "Main background color",
                "sunlight": false
            },
            {
                "type": "select",
                "id": "secSelect",
                "messageKey": "sec",
                "label": "Show seconds",
                "options": [
                    {
                        "label": "Never",
                        "value": "0"
                    },
                    {
                        "label": "After Interaction",
                        "value": "1"
                    },
                    {
                        "label": "Always",
                        "value": "2"
                    },
                ],
                "defaultValue": "1",
                "description": "Seconds can be displayed, always, never, or after an interaction such as a wrist flick or tap (for 30 seconds)",
            },
            {
                "type": "toggle",
                "messageKey": "vb_b",
                "label": "Vibrate on bluetooth disconnect",
                "defaultValue": true
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Battery"
            },
            {
                "type": "color",
                "messageKey": "bat_tc",
                "defaultValue": "0xAAFFFF",
                "label": "Battery text color",
                "sunlight": false
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Day of week"
            },
            {
                "type": "color",
                "messageKey": "dow_tc",
                "defaultValue": "0xAAFFFF",
                "label": "Day of week text color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "dow_ts",
                "defaultValue": "0x000055",
                "label": "Day of week text shadow color",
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
                "messageKey": "dow_b",
                "defaultValue": "0x55FFFF",
                "label": "Day of week boarder color",
                "sunlight": false
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Month"
            },
            {
                "type": "color",
                "messageKey": "m_tc",
                "defaultValue": "0xAAFFFF",
                "label": "Month text color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "m_ts",
                "defaultValue": "0x000055",
                "label": "Month text shadow color",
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
                "messageKey": "m_b",
                "defaultValue": "0x55FFFF",
                "label": "Month boarder color",
                "sunlight": false
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Time"
            },
            {
                "type": "color",
                "messageKey": "t_tc",
                "defaultValue": "0xAAFFFF",
                "label": "Time text color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "t_ts",
                "defaultValue": "0x000055",
                "label": "Time text shadow color",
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
                "messageKey": "t_b",
                "defaultValue": "0x55FFFF",
                "label": "Time boarder color",
                "sunlight": false
            }
        ]
    },
    {
        "type": "section",
        "items": [
            {
                "type": "heading",
                "defaultValue": "Date"
            },
            {
                "type": "color",
                "messageKey": "d_tc",
                "defaultValue": "0xAAFFFF",
                "label": "Date text color",
                "sunlight": false
            },
            {
                "type": "color",
                "messageKey": "d_ts",
                "defaultValue": "0x000055",
                "label": "Date text shadow color",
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
                "messageKey": "d_b",
                "defaultValue": "0x55FFFF",
                "label": "Date boarder color",
                "sunlight": false
            }
        ]
    },
    {
        "type": "submit",
        "defaultValue": "Save Settings"
    }
]
