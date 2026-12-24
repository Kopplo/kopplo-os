# Philips TV

**In Home Assistant:** [Philips TV](https://www.home-assistant.io/integrations/philips_js/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** State, Source.

**You can change:** On (on and off), Volume (0 to 100 %), Muted (on and off), Play (press), Pause (press), Stop (press), Next (press), Previous (press), Home (press), Back (press), OK (press), Watch TV (press).

**An idea:** Turn everything off with one automation at night.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

For TVs that answer at `http://ADDRESS:1925/6/system` without a login; try 5 or 1 for older ones. A TV that is fully off does not answer. To wake it, the integration *Wake on LAN* may help.

## Compared with Home Assistant

Volume, power and buttons as there. TVs with Android from 2016 and later want to be paired with a code over an encrypted connection; that, channels and Ambilight are left out.
