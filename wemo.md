**In Home Assistant:** [Belkin WeMo](https://www.home-assistant.io/integrations/wemo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

The Wemo must already be on your Wi-Fi; Belkin's app can no longer add most of them. Give it a fixed address in the router. The port is mostly 49153, sometimes 49152, 49154 or 49155, and may change after a power cut.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy today** (kWh)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **On today** (min)

**Switches**

- **On**

**Numbers**

- **Brightness**: 1 to 100 %

## Differences from Home Assistant

Plugs, switches, dimmers and Insight plugs, as in Home Assistant. Left out are the humidifier, the coffee maker, lamps behind a Wemo Link, long presses, and finding the port by itself.
