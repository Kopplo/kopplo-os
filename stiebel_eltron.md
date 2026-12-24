**In Home Assistant:** [STIEBEL ELTRON](https://www.home-assistant.io/integrations/stiebel_eltron/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Stiebel Eltron and Tecalor heat pumps with WPM controller through the ISG gateway.

## Prerequisites

You need the maker's gateway *ISG web* or *ISG plus* with the Modbus software. Enter the gateway's address. This is for heat pumps with a WPM controller; the ventilation units LWZ have other registers.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Humidity** (%)
- **Outdoor** (°C)
- **Heating circuit** (°C)
- **Heating circuit, wanted** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Buffer tank** (°C)
- **Hot water** (°C)
- **Heat source** (°C)
- **Heat for heating today** (kWh)
- **Heat for heating in total** (kWh). It counts up, for the use of a day or a month.
- **Heat for hot water in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for heating today** (kWh)
- **Electricity for heating in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for hot water in total** (kWh). It counts up, for the use of a day or a month.

**Binary sensors**

- **Fault**

**Numbers**

- **Room temperature, comfort**: 5 to 30 °C
- **Room temperature, eco**: 5 to 30 °C
- **Hot water, comfort**: 10 to 60 °C
- **Hot water, eco**: 10 to 60 °C

**Selects**

- **Mode**: Emergency, Standby, Program, Comfort, Eco, Only hot water

## Differences from Home Assistant

Home Assistant's *STIEBEL ELTRON* integration covers the LWZ, and the community's *Stiebel Eltron ISG* both. This one covers WPM, one heating circuit and the first heat pump, and leaves out SG Ready and cooling. Change settings with care: a heat pump answers slowly, and small steps are best.
