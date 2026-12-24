**In Home Assistant:** [OPNsense](https://www.home-assistant.io/integrations/opnsense/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

The router and firewall OPNsense.

## Prerequisites

In OPNsense, open System, Access, Users. Make a user with the rights *System: Gateways*, *Lobby: Dashboard* and *System: Firmware*, and make an API key for that user.

The hub accepts the router's own certificate.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Loss** (%)
- **Delay** (ms)
- **On for**
- **Load**
- **Memory used** (%)
- **Version**

**Binary sensors**

- **Online**: on while connected
- **Update waiting**: on when there is one

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Connections, load, memory and updates. Rules, traffic for each network, clients, VPN and switching services on and off are left out: a hub at home should not be able to open the firewall.
