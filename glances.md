**In Home Assistant:** [Glances](https://www.home-assistant.io/integrations/glances/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Computers and NAS with Glances.

## Prerequisites

Start Glances version 4 on the computer with `glances -w`, or as its Docker image with the web page on. Port 61208 is used unless you write another one.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Processor** (%)
- **Memory used** (%)
- **Swap used** (%)
- **Memory free** (GiB)
- **Load, 15 minutes**
- **Processes**
- **Disk /** (%)
- **Free on /** (GiB)
- **Package id 0** (°C)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same source as Home Assistant's *Glances*. Traffic of disks and network, single processes, RAID, graphics cards and containers are left out.
