# Synology NAS

**In Home Assistant:** [Synology DSM](https://www.home-assistant.io/integrations/synology_dsm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Processor (%), Memory used (%), Received (kB/s), Sent (kB/s), Volume 1, used (%), Volume 1, free (TB), Volume 1, all is well, Drive 1, temperature (°C), Drive 1, all is well.

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Make a user of its own for the hub on the NAS, in the group *administrators* (Synology shows these numbers to administrators only), without two-step login and without access to folders. With *https* on, the hub accepts the NAS's own certificate.

## Compared with Home Assistant

Home Assistant's *Synology DSM* can also show cameras and photos, restart and shut down the NAS, tell about updates and take backups. Here is only what warns you: load, space and disks.
