# Iskra

**In Home Assistant:** [iskra](https://www.home-assistant.io/integrations/iskra/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Power L1 (W), Voltage L1 (V), Current L1 (A), Power factor L1, Power (W), Frequency (Hz), Energy from the grid 1 (kWh), Energy to the grid 2 (kWh).

It only reads; nothing can be changed.

**An idea:** Keep the house below its main fuse, and use what the sun gives instead of selling it.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In the device's own page, switch on the REST API under its settings. For a smart gateway with several meters, write the number of the meter, counted from 0; add the integration's settings again for another.

## Compared with Home Assistant

The same REST service as Home Assistant's *Iskra*, for the smart gateway SG and meters with a built-in network. That one also reads over Modbus.
