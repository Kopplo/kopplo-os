**In Home Assistant:** [SwitchBot Cloud](https://www.home-assistant.io/integrations/switchbot_cloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** Internet, read now and then

## Prerequisites

You need a SwitchBot hub, and **Cloud Services** switched on for each device. In the SwitchBot app: Profile, Preferences, About, tap the version ten times, then **Developer Options** gives the token and the secret. Unlocking is not allowed until you switch it on in the settings of this integration.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Battery** (%)
- **Voltage** (V)
- **Power** (W)
- **Current** (A)
- **State**

**Binary sensors**

- **Open**: on when open
- **Stuck**: on when something is wrong
- **Door open**: on when open

**Switches**

- **On**
- **Locked**

**Numbers**

- **Open**: 0 to 100 %
- **Brightness**: 1 to 100 %
- **Colour temperature**: 2700 to 6500 K

**Buttons**

- **On**
- **Off**
- **Stop**
- **Start**
- **Back to the dock**

## Differences from Home Assistant

Most of what Home Assistant's SwitchBot Cloud does: sensors, plugs, relays, curtains, roller shades, locks, lamps, Bot, vacuums and on and off of taught remotes. Left out are the settings of humidifiers, air purifiers and fans beyond on and off, blinds that tilt, temperature of air conditioners by remote, and pictures. SwitchBot meters also work without the cloud through the Bluetooth integration.
