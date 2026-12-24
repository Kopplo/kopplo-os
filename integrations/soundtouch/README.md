# Bose SoundTouch

**In Home Assistant:** [Bose SoundTouch](https://www.home-assistant.io/integrations/soundtouch/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Source, Title, Artist, Album.

**You can change:** On (on and off), Volume (0 to 100 %), Muted (on and off), Play (press), Pause (press), Stop (press), Next (press), Previous (press), Preset 1: own music (press), Preset 2: MockStation (press).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Give the speaker a fixed address in the router. Bose has ended its cloud for SoundTouch; what is read here works at home without it, but presets that need Bose's service may be silent.

## Compared with Home Assistant

The same as in Home Assistant: on and off, volume, mute, what is playing, presets and the buttons. Left out are groups of speakers and playing an address. It is asked every 15 seconds; Home Assistant is told at once.
