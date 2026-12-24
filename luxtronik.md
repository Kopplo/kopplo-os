**In Home Assistant:** [luxtronik](https://github.com/BenPru/luxtronik), from the community  
**Compared with:** version 2026.12.22 (`185cb9c`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heat pumps with the Luxtronik 2.1 controller over Modbus.

## Prerequisites

The controller needs software 3.90 or later. Turn on the smart home interface (Modbus TCP) in the heat pump's settings under *System setup*, and give it network.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Heating**
- **Hot water status**
- **Return** (°C)
- **Return, wanted** (°C)
- **Supply line** (°C)
- **Room** (°C)
- **Outdoor** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Hot water** (°C)
- **Hot water, wanted** (°C)
- **Fault number**
- **Heat power** (W)
- **Power** (W)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for hot water** (kWh)
- **Heat in total** (kWh). It counts up, for the use of a day or a month.

**Numbers**

- **Heating, fixed return temperature**: 15 to 60 °C
- **Heating, shift**: -5 to 5 K
- **Hot water, fixed temperature**: 30 to 65 °C
- **Hot water, shift**: -10 to 10 K

**Selects**

- **Heating is controlled by**: The heat pump's own, Fixed temperature, Own with a shift
- **Hot water is controlled by**: The heat pump's own, Fixed temperature, Own with a shift

## Differences from Home Assistant

Home Assistant's own integration and the community's *Luxtronik* read all parameters through another port that has no description from the maker. This one uses the maker's own smart home interface: fewer values, but made for control. To shift the heating after the price, choose *Own with a shift* and set the shift. Change settings with care: a heat pump answers slowly, and small steps are best.
