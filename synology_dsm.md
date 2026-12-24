**In Home Assistant:** [Synology DSM](https://www.home-assistant.io/integrations/synology_dsm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Synology DiskStation.

## Prerequisites

Make a user of its own for the hub on the NAS, in the group *administrators* (Synology shows these numbers to administrators only), without two-step login and without access to folders. With *https* on, the hub accepts the NAS's own certificate.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Processor** (%)
- **Memory used** (%)
- **Received** (kB/s)
- **Sent** (kB/s)
- **Volume 1, used** (%)
- **Volume 1, free** (TB)
- **Drive 1, temperature** (°C)

**Binary sensors**

- **Volume 1, all is well**
- **Drive 1, all is well**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Synology DSM* can also show cameras and photos, restart and shut down the NAS, tell about updates and take backups. Here is only what warns you: load, space and disks.
