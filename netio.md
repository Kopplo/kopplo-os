**In Home Assistant:** [Netio](https://www.home-assistant.io/integrations/netio/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

NETIO power sockets and PDUs with a network connection.

## Prerequisites

On the page of the NETIO, open **M2M API Protocols, JSON API**: switch it on, allow reading and writing, and choose a user name and password. Works with NETIO 4, PowerCable, PowerPDU, PowerBOX and others with JSON API.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Voltage** (V)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)

**Switches**

- **On**

**Buttons**

- **Off and on again**

## Differences from Home Assistant

Outputs with on and off, as in Home Assistant, and also power, current, energy, and off and on again. Home Assistant uses NETIO's older push connection.
