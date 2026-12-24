# Music Player Daemon (MPD)

**In Home Assistant:** [Music Player Daemon (MPD)](https://www.home-assistant.io/integrations/mpd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Title, Artist, Album, In the queue.

**You can change:** Volume (0 to 100 %), Play (press), Pause (press), Stop (press), Next (press), Previous (press), In random order (on and off), Repeat (on and off).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The player must listen on the network: `bind_to_address` in its settings. A password is sent without encryption, so it only protects against mistakes.

## Compared with Home Assistant

Volume, playback and what is playing as there. Playlists, outputs and pictures are left out.
