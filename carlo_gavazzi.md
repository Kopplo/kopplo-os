**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

Choose the right family, because the energy stands in different places. The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage, phase 1 to 3** (V)
- **Current, phase 1 to 3** (A)
- **Power, phase 1 to 3** (W)
- **Power** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter.
