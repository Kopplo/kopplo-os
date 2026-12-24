# Daikin (air heat pump)

**In Home Assistant:** [Daikin AC](https://www.home-assistant.io/integrations/daikin/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Indoor temperature (°C), Outdoor temperature (°C), Compressor (Hz).

**You can change:** On (on and off), Mode (Automatic, Heating, Cooling, Drying, Fan), Set temperature (10 to 32 °C), Fan (Automatic, Silent, 1, 2, 3, 4, 5).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. For the older Wi-Fi adapters BRP069A and BRP069B with firmware 1.x. Newer adapters with firmware 2.8 or later, and those that only work with the Onecta app, have another interface and are not covered.
2. Give the adapter a fixed address in the router.

## Compared with Home Assistant

The same local interface as Home Assistant's *Daikin* integration uses for these adapters: on and off, mode, temperature and fan. The special modes (Powerful, Econo, streamer), adapters with a password and zones are left out.
