# APC UPS (apcupsd)

**In Home Assistant:** [APC UPS Daemon](https://www.home-assistant.io/integrations/apcupsd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Status, Mains power, Load (%), Time left (min), Battery (%), Voltage in (V), Times on battery.

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In `apcupsd.conf` on the computer the UPS is connected to: `NETSERVER on`, `NISIP 0.0.0.0`, and port 3551 open.

## Compared with Home Assistant

Home Assistant's *APC UPS Daemon* shows about 50 values, many of them settings of the UPS. Here are those that change. Both only read.
