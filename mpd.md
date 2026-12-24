**In Home Assistant:** [Music Player Daemon (MPD)](https://www.home-assistant.io/integrations/mpd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Music and TV  
**Reached:** At home, changes come at once

## Supported devices

The music player MPD, also in moOde, Volumio and Mopidy.

## Prerequisites

The player must listen on the network: `bind_to_address` in its settings. A password is sent without encryption, so it only protects against mistakes.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Title**
- **Artist**
- **Album**
- **In the queue**

**Switches**

- **In random order**
- **Repeat**

**Numbers**

- **Volume**: 0 to 100 %

**Buttons**

- **Play**
- **Pause**
- **Stop**
- **Next**
- **Previous**

## Differences from Home Assistant

Volume, playback and what is playing as there. Playlists, outputs and pictures are left out.
