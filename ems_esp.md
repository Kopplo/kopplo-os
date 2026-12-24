**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Prerequisites

You need an EMS-ESP board on the heating's bus, with version 3.7 or later. To change something from the hub, copy the access token of a user from the board's page under *Security*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Supply line, wanted** (°C)
- **Hot water** (°C)
- **Burner** (%)
- **The heat pump does**
- **Power** (W)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Heat in total** (kWh). It counts up, for the use of a day or a month.
- **Water pressure** (bar)
- **Service code**
- **Room** (°C)

**Binary sensors**

- **Heating**
- **Making hot water**

**Numbers**

- **Hot water, wanted**: 30 to 65 °C
- **Room, wanted**: 5 to 30 °C

**Selects**

- **Mode**: off, manual, auto

## Differences from Home Assistant

Home Assistant gets the same values through MQTT. Here no broker is needed, the board is asked over the home network. Only the values that most people look at are shown; the board's own page has them all.
