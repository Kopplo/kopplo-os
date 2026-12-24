# EMS-ESP (Bosch, Buderus, Nefit, IVT)

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Outdoor (°C), Supply line (°C), Return (°C), Supply line, wanted (°C), Hot water (°C), Burner (%), The heat pump does, Power (W), Electricity in total (kWh), Heat in total (kWh), Water pressure (bar), Heating, Making hot water, Service code, Room (°C).

**You can change:** Hot water, wanted (30 to 65 °C), Room, wanted (5 to 30 °C), Mode (off, manual, auto).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need an EMS-ESP board on the heating's bus, with version 3.7 or later. To change something from the hub, copy the access token of a user from the board's page under *Security*.

## Compared with Home Assistant

Home Assistant gets the same values through MQTT. Here no broker is needed, the board is asked over the home network. Only the values that most people look at are shown; the board's own page has them all.
