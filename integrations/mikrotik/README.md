# MikroTik

**In Home Assistant:** [MikroTik](https://www.home-assistant.io/integrations/mikrotik/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Processor (%), Memory used (%), Running for (d), Cpu temperature (°C), Ether1, Ether1, in (Mbit/s), Ether1, out (Mbit/s).

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

RouterOS 7.1 or later, with *IP, Services, www* (or *www-ssl*) on. Make a user in a group that may only *read* and *rest-api*.

## Compared with Home Assistant

Home Assistant's *Mikrotik* is about something else: which phones are at home. This one shows the router itself. Knowing who is at home is not made yet.
