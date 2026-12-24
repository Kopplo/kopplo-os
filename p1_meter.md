**In Home Assistant:** [DSMR Smart Meter](https://www.home-assistant.io/integrations/dsmr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

1. Open the P1 or HAN port at your grid company, if it is closed. In Sweden and the Netherlands the port sends DSMR texts.
2. You need a reader that passes the texts on over the network as they are, for example a serial adapter with ser2net or an ESPHome stream server.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy from the grid, tariff 1 to 2** (kWh)
- **Energy to the grid, tariff 1 to 2** (kWh)
- **Power from the grid** (kW)
- **Power to the grid** (kW)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Current L1** (A)
- **Current L2** (A)
- **Current L3** (A)
- **Power L1** (kW)
- **Power to the grid L1** (kW)
- **Power L2** (kW)
- **Power L3** (kW)
- **Gas** (m³)
- **Water** (m³)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same texts as Home Assistant's *DSMR Smart Meter* integration reads, over the network only and not from a USB cable. The values follow the hub's signs: plus at the grid is buying. Norwegian and Danish meters send another format (binary, sometimes encrypted), which is not covered; use a reader that speaks MQTT or ESPHome.
