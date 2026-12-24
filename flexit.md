**In Home Assistant:** [Flexit Nordic (BACnet)](https://www.home-assistant.io/integrations/flexit_bacnet/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, changes come at once

## Supported devices

Flexit Nordic and EcoNordic ventilation at home.

## Prerequisites

The unit must be on the home network, with a cable or the Wi-Fi module. In the Flexit GO app or on the panel, see that **BACnet** over IP is switched on, and read the device number there; it is 2 from the factory. There is no password, so keep the unit away from the internet.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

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

**Binary sensors**

- **Change the filter**: on when something is wrong

**Switches**

- **Electric heater**
- **Cooker hood mode**
- **Free cooling allowed**

**Numbers**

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

**Selects**

- **Mode**: Off, Away, Home, High, Fireplace

## Differences from Home Assistant

The same as in Home Assistant: mode, set temperatures, sensors, the fans for each mode, electric heater, cooker hood mode, free cooling and how long the fireplace mode lasts. Drying of damp air by the unit itself is set in Flexit's app. Changes to hot water on the EcoNordic are left out.
