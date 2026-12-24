**In Home Assistant:** [Enphase Envoy](https://www.home-assistant.io/integrations/enphase_envoy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home and internet, read now and then

## Supported devices

Enphase IQ Gateway (Envoy) on the home network.

## Prerequisites

For gateways with firmware 7 or later. You need the account of the owner. The serial number is on the gateway and in the app. The gateway shows a certificate that it made itself; the hub accepts that only on the home network.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Solar energy today** (kWh)
- **Power to the house** (W)
- **Energy used** (kWh). It counts up, for the use of a day or a month.
- **Energy used today** (kWh). It counts up, for the use of a day or a month.
- **Power from the grid** (W)
- **Mains voltage** (V)
- **Battery** (%)
- **Energy in the battery** (kWh)
- **Reserve** (%)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Enphase Envoy* integration does the same, also with the cloud only for the token, and has each inverter and the settings of the battery as well.
