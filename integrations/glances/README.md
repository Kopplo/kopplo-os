# Glances

**In Home Assistant:** [Glances](https://www.home-assistant.io/integrations/glances/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Processor (%), Memory used (%), Swap used (%), Memory free (GiB), Load, 15 minutes, Processes, Disk / (%), Free on / (GiB), Package id 0 (°C).

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Start Glances version 4 on the computer with `glances -w`, or as its Docker image with the web page on. Port 61208 is used unless you write another one.

## Compared with Home Assistant

The same source as Home Assistant's *Glances*. Traffic of disks and network, single processes, RAID, graphics cards and containers are left out.
