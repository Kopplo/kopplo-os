# IOmeter

**In Home Assistant:** [IOmeter](https://www.home-assistant.io/integrations/iometer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Energy bought (kWh), Energy bought, tariff 1 to 2 (kWh), Energy sold (kWh), Power (W), Power, phase 1 to 3 (W), Battery of the reading head (%), Reading head in contact, Reading head sits on the meter, PIN of the meter entered.

It only reads; nothing can be changed.

**An idea:** Keep the house below its main fuse, and use what the sun gives instead of selling it.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The bridge and the reading head are set up with IOmeter's app. The electricity company gives a PIN for the meter; without it many meters show only the total energy and not the power. Give the bridge a fixed address in the router.

## Compared with Home Assistant

The same values as in Home Assistant: energy bought and sold, with the two tariffs, power for all and each phase, battery and contact of the reading head. `grid` is minus when electricity is sold.
