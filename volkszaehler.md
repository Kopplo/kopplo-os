**In Home Assistant:** [Volkszaehler](https://www.home-assistant.io/integrations/volkszaehler/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Supported devices

Channels of a Volkszähler server at home.

## Prerequisites

In the Volkszähler page, press the *i* beside a channel to see its UUID. Write for example *House=57acbef0-..., Solar=...*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **House** (W)
- **House, the last 24 hours** (kWh)
- **House, highest** (W)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same as Home Assistant's *Volkszaehler*, for up to twelve channels at once.
