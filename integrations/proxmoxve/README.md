# Proxmox VE

**In Home Assistant:** [Proxmox VE](https://www.home-assistant.io/integrations/proxmoxve/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Running, Processor (%), Memory used (%), Disk used (%).

**You can change:** Running (on and off).

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In Proxmox: *Datacenter, Permissions, API Tokens*, make a token, and give it the role *PVEAuditor* for reading. To start and shut down it also needs *VM.PowerMgmt*.

## Compared with Home Assistant

Home Assistant's *Proxmox VE* shows more about each machine, its backups and storage, and has buttons for restart, stop and snapshots. Here a switch starts it or asks it to shut down.
