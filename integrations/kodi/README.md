# Kodi

**In Home Assistant:** [Kodi](https://www.home-assistant.io/integrations/kodi/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Title, Artist, Album, Played so far (%).

**You can change:** Volume (0 to 100 %), Muted (on and off), Play (press), Pause (press), Stop (press), Next (press), Previous (press).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In Kodi: Settings, Services, Control, switch on **Allow remote control via HTTP**, and choose a port, a user name and a password. Give the computer a fixed address in the router.

## Compared with Home Assistant

What is playing, volume, mute and the buttons, as in Home Assistant. Left out are browsing, messages on the screen, seeking, shuffle, and switching the computer on and off. It is asked every 15 seconds; Home Assistant is told at once.
