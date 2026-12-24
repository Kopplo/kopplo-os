# Yamaha MusicCast

**In Home Assistant:** [MusicCast](https://www.home-assistant.io/integrations/yamaha_musiccast/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Title, Artist, Album.

**You can change:** On (on and off), Volume (0 to 100 %), Muted (on and off), Source (Hdmi1, Net radio, Spotify), Play (press), Pause (press), Stop (press), Next (press), Previous (press), Sound program (Straight, Munich).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Set the device up in the MusicCast app and give it a fixed address in the router. For switching on from the hub, Network Standby must be on in its menu.

## Compared with Home Assistant

On and off, volume, mute, source, sound program, what is playing and more zones, as in Home Assistant. Left out are groups over several devices, browsing, tone, sleep timer and lights of the device. It is asked every 20 seconds; Home Assistant is told at once.
