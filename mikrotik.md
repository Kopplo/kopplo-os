**In Home Assistant:** [MikroTik](https://www.home-assistant.io/integrations/mikrotik/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

MikroTik routers with RouterOS 7.

## Prerequisites

RouterOS 7.1 or later, with *IP, Services, www* (or *www-ssl*) on. Make a user in a group that may only *read* and *rest-api*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Processor** (%)
- **Memory used** (%)
- **Running for** (d)
- **Cpu temperature** (°C)
- **Ether1, in** (Mbit/s)
- **Ether1, out** (Mbit/s)

**Binary sensors**

- **Ether1**: on while connected

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Mikrotik* is about something else: which phones are at home. This one shows the router itself. Knowing who is at home is not made yet.
