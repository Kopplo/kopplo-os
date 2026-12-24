**In Home Assistant:** [FRITZ!SmartHome](https://www.home-assistant.io/integrations/fritzbox/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Smart home devices at an AVM FRITZ!Box (DECT and Zigbee).

## Prerequisites

In the FRITZ!Box: *System, FRITZ!Box Users*, make a user for the hub that may use *Smart Home* and nothing else. The password must be of letters and digits.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Battery** (%)

**Binary sensors**

- **In contact**: on while connected
- **Open window**: on when open
- **Problem**: on when something is wrong
- **Open or alarm**: on when open

**Switches**

- **On**

**Numbers**

- **Set temperature**: 8 to 28 °C
- **Closed**: 0 to 100 %
- **Brightness**: 0 to 100 %

**Selects**

- **Mode**: Comfort, Saving, Off, Fully open
- **Move**: Open, Close, Stop

## Differences from Home Assistant

The same devices as Home Assistant's *FRITZ!SmartHome*. Colours of lamps, templates and routines are not here. The internet connection and the phone are other parts of Home Assistant's FRITZ!Box support.
