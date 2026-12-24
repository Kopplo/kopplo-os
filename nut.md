**In Home Assistant:** [Network UPS Tools (NUT)](https://www.home-assistant.io/integrations/nut/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Uninterruptible power supplies through a NUT server (Network UPS Tools), also in Synology and QNAP.

## Prerequisites

On a Synology: *Control Panel, Hardware & Power, UPS*, turn on the network UPS server and allow the hub's address. On your own server `upsd` has to listen on the network (`LISTEN 0.0.0.0 3493`). User name and password can usually be left empty for reading.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Time left** (min)
- **Voltage in** (V)
- **Load** (%)
- **Status**

**Binary sensors**

- **Mains power**: on when there is power

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Network UPS Tools* shows about 90 values and can send commands such as a test of the battery or turning off the outlets; those are left out on purpose.
