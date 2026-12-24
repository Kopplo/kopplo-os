**In Home Assistant:** [UniFi Network](https://www.home-assistant.io/integrations/unifi/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

UniFi network from Ubiquiti.

## Prerequisites

A console with UniFi OS and Network 9 or later. Make a key under *Settings, Control Plane, Integrations*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Connected by Wi-Fi**
- **Connected by cable**
- **Connected by VPN**

**Binary sensors**

- **In contact**: on while connected

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *UniFi Network* signs in with a user name and also shows every phone and computer, with who is at home, traffic, power on the ports of a switch, and switches for blocking. This one uses UniFi's official interface and stays small.
