# Flexit Nordic

Flexit Nordic and EcoNordic ventilation at home: mode, set temperatures, all air temperatures, fans for each mode, heat recovery, electric heater, fireplace mode and filter.

**In Home Assistant:** [Flexit Nordic (BACnet)](https://www.home-assistant.io/integrations/flexit_bacnet/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, changes come at once

## Supported devices

Flexit Nordic and EcoNordic ventilation at home.

## Prerequisites

The unit must be on the home network, with a cable or the Wi-Fi module. In the Flexit GO app or on the panel, see that **BACnet** over IP is switched on, and read the device number there; it is 2 from the factory. There is no password, so keep the unit away from the internet.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Flexit Nordic** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Device number (BACnet ID)**: From 0 to 4.1943e+06, 2 from the start.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outside air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room temperature** (°C)
- **Humidity of the extract air** (%)
- **Supply fan** (%)
- **Extract fan** (%)
- **Heat exchanger** (%)
- **Heat recovery** (%)
- **Supply fan speed** (rpm)
- **Extract fan speed** (rpm)
- **Electric heater, power** (W)
- **Days to filter change** (d)
- **Fireplace mode, time left** (min)
- **High for a while, time left** (min)
- **State**

### Binary sensors

- **Change the filter**: on when something is wrong

### Switches

- **Electric heater**
- **Cooker hood mode**
- **Free cooling allowed**

### Numbers

- **Set temperature at home**: 10 to 30 °C
- **Set temperature when away**: 10 to 30 °C
- **Fireplace mode lasts**: 1 to 360 min
- **Supply fan, away**: 30 to 100 %
- **Extract fan, away**: 30 to 100 %
- **Supply fan, home**: 30 to 100 %
- **Extract fan, home**: 30 to 100 %
- **Supply fan, high**: 30 to 100 %
- **Extract fan, high**: 30 to 100 %
- **Supply fan, cooker hood**: 30 to 100 %
- **Extract fan, cooker hood**: 30 to 100 %
- **Supply fan, fireplace**: 30 to 100 %
- **Extract fan, fireplace**: 30 to 100 %

### Selects

- **Mode**: Off, Away, Home, High, Fireplace

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity of the extract air* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *Mode*
- **Afterwards** raise it at 16:00

## Data updates

The hub keeps a connection open, and the device tells about changes at once. To be sure, it also asks every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: mode, set temperatures, sensors, the fans for each mode, electric heater, cooker hood mode, free cooling and how long the fireplace mode lasts. Drying of damp air by the unit itself is set in Flexit's app. Changes to hot water on the EcoNordic are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Flexit Nordic** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
