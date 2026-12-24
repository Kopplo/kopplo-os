**In Home Assistant:** [Saunum](https://www.home-assistant.io/integrations/saunum/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Saunum sauna climate units.

## Prerequisites

Switch on Modbus TCP in the control unit's network settings. Starting a session must be allowed in the settings here. **Look inside the sauna before it is started.** In many countries a sauna may only be started from afar with a door guard.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Time in use** (s)
- **Heater elements on**

**Binary sensors**

- **Door**: on when open
- **Alarm: door open**: on when something is wrong
- **Alarm: door sensor**: on when something is wrong
- **Alarm: overheating guard**: on when something is wrong
- **Alarm: control unit too hot**: on when something is wrong
- **Alarm: temperature sensor shorted**: on when something is wrong
- **Alarm: temperature sensor missing**: on when something is wrong

**Switches**

- **Session**
- **Lamp**

**Numbers**

- **Length of the session**: 60 to 1080 min
- **The fan runs for**: 0 to 20 min
- **Wanted temperature**: 40 to 100 °C

**Selects**

- **Fan**: Off, Low, Medium, High

## Differences from Home Assistant

The same values and controls. The automatic water throwing and infrared are left out. There, starting needs no permission.
