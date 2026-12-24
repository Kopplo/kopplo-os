**In Home Assistant:** [Uptime Kuma](https://www.home-assistant.io/integrations/uptime_kuma/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Uptime Kuma.

## Prerequisites

Write the address with its port, usually `192.168.1.5:3001`. Make a key in Uptime Kuma under *Settings, API keys*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Certificate valid for** (d)
- **Answer time** (ms)
- **Status**

**Binary sensors**

- **Up**: on while connected

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same source as Home Assistant's *Uptime Kuma*. Its share of time up over a day, a month and a year, and the address of each watch, are left out.
