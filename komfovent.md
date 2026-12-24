**In Home Assistant:** [hass-komfovent](https://github.com/lnagel/hass-komfovent), from the community  
**Compared with:** version 0.13.5 (`469ccae`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Komfovent ventilation units with C6 and C8 controllers over Modbus.

## Prerequisites

The unit needs a network cable. Modbus TCP is on from the start on port 502.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Active alarms**
- **Supply air** (°C)
- **Extract air** (°C)
- **Outdoor air** (°C)
- **Supply air flow** (m³/h)
- **Extract air flow** (m³/h)
- **Supply fan** (%)
- **Extract fan** (%)
- **Electric heater** (%)
- **Filter used up** (%)
- **Power** (W)
- **Heater power** (W)
- **Recovered heat** (W)
- **Heat recovery** (%)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Recovered in total** (kWh). It counts up, for the use of a day or a month.

**Switches**

- **On**
- **ECO**
- **Automatic**

**Numbers**

- **Temperature in Normal**: 5 to 40 °C

**Selects**

- **Mode**: Away, Normal, Intensive, Boost

## Differences from Home Assistant

The community integration *Komfovent* reads the same registers. Panels, air quality settings and the schedule are left out: set them on the unit. The air flow is shown in m³/h, which is the unit's own default.
