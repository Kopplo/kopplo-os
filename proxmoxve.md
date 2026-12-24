**In Home Assistant:** [Proxmox VE](https://www.home-assistant.io/integrations/proxmoxve/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Proxmox VE.

## Prerequisites

In Proxmox: *Datacenter, Permissions, API Tokens*, make a token, and give it the role *PVEAuditor* for reading. To start and shut down it also needs *VM.PowerMgmt*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Processor** (%)
- **Memory used** (%)
- **Disk used** (%)

**Binary sensors**

- **Running**: on while it runs

**Switches**

- **Running**

## Differences from Home Assistant

Home Assistant's *Proxmox VE* shows more about each machine, its backups and storage, and has buttons for restart, stop and snapshots. Here a switch starts it or asks it to shut down.
