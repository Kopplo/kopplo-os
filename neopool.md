**In Home Assistant:** [NeoPool](https://www.home-assistant.io/integrations/neopool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

Pool controls with NeoPool electronics, sold as Hidrolife, Aquascenic, Oxilife, Bionet, Hidroniser, UVScenic, Station, Brilix, Bayrol and Hayward.

## Prerequisites

The control needs an adapter from RS485 to the network on its connector *WIFI* or *EXTERN*, 19200 bits a second, one stop bit, number 1. An adapter that passes on the bytes as they are also works: turn on that setting.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Electrolysis** (%)
- **PH**
- **Redox** (mV)
- **Chlorine** (ppm)
- **Conductivity** (%)
- **Water temperature** (°C)
- **Voltage of the cell** (V)
- **Mode of the filtration**
- **Hours of the cell** (h)

**Binary sensors**

- **Filtration runs**: on while it runs

**Switches**

- **Filtration, by hand**

## Differences from Home Assistant

The same registers as Home Assistant's *NeoPool*, which has many more: set points, the timers, the relays, light and every alarm. The switch here only works while the filtration is in the mode *By hand*; the mode is chosen on the control itself. A chlorine or conductivity of 0 usually means that there is no such probe.
