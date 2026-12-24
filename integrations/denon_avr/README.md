# Denon and Marantz receivers

**In Home Assistant:** [Denon AVR Network Receivers](https://www.home-assistant.io/integrations/denonavr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Sound mode.

**You can change:** On (on and off), Volume (0 to 100 %), Muted (on and off), Source (8K, Aux 1, Aux 2, Blu-ray, Bluetooth, CD, Cable or satellite, DVD, Game, Media player, Network, Phono).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Give the receiver a fixed address in the router, and set **Network Control** (or IP Control) to Always On in its menu, or it cannot be switched on from the hub. Only one program at a time can use this connection on many models. A high volume can break speakers: set a highest volume in the receiver.

## Compared with Home Assistant

On and off, volume, mute, source and sound mode, and zone 2, as in Home Assistant, told by the receiver at once. Left out are zone 3, choosing the sound mode, what is playing from the network (use HEOS for that), and the names given to the sources.
