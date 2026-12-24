**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** HERU with IQC  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Prerequisites

1. For units with IQC control. Connect the unit to the home network and switch on Modbus TCP in its service menu.
2. Give the unit a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **After the heat exchanger** (°C)
- **Room** (°C)
- **Mode**
- **Supply fan** (%)
- **Exhaust fan** (%)
- **Heat recovery** (%)
- **Heating** (%)
- **Cooling** (%)
- **Days until the filter change** (d)

**Binary sensors**

- **Alarm**: on when something is wrong

**Switches**

- **Ventilation on**
- **Overpressure**
- **Boost**
- **Away**

**Numbers**

- **Set temperature**: 15 to 30 °C

**Buttons**

- **Clear the alarms**
- **The filter is changed**

## Differences from Home Assistant

Home Assistant has no own integration; owners write the registers by hand with *Modbus*. Here the usual ones are ready: temperatures, fans, heat recovery, filter and alarms, and control of temperature, boost, away and overpressure.
