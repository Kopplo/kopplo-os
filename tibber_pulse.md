**In Home Assistant:** [ha-tibber-pulse-local](https://github.com/marq24/ha-tibber-pulse-local), from the community  
**Compared with:** version 2026.12.8 (`b933a7f`)  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

The Tibber Pulse on the electricity meter, read directly from its bridge on the home network.

## Prerequisites

The bridge's own page must be open. This is done once:

1. Take the bridge out of the socket and put it in again twice within a few seconds until it shines green; it is then its own Wi-Fi network called *Tibber Bridge*.
2. Join that network. The password is the nine characters on the bridge, with the line between.
3. Open http://10.133.70.1, go to *params*, and set *webserver_force_enable* to true.
4. Put the bridge in the socket again.

The password here is the same nine characters. The number of the Pulse is 1 unless you have several.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)
- **Power from the grid** (W)
- **Power to the grid** (W)
- **Voltage L1** (V)
- **Current L1** (A)
- **Power, plus is buying** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same way as *Tibber Pulse Local* from the community, for meters that send text (Sweden, Norway, the Netherlands) and SML (Germany). Tibber's own integration needs no opening of the bridge, but goes over the internet.
