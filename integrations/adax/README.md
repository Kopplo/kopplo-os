# Adax

**In Home Assistant:** [Adax](https://www.home-assistant.io/integrations/adax/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Energy (kWh).

**You can change:** Heating (on and off), Set temperature (5 to 35 °C).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the Adax Wi-Fi app, choose Account, then **Remote user client API** and **Add credential**. The app shows a password once: copy it here. The account ID stands on the same account page. Adax takes at most one question every half minute, so a change is seen after about 30 seconds.

## Compared with Home Assistant

The same as Home Assistant's connection through the cloud: rooms with temperature, set temperature, heating on or off, and energy. Home Assistant can also reach some heaters at home, after a pairing over Bluetooth; that is left out here.
