# Mitsubishi Ecodan (MELCloud)

**In Home Assistant:** [MELCloud](https://www.home-assistant.io/integrations/melcloud/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** Ecodan air-to-water heat pump

## What you get

**You can read:** Works on, Outdoor temperature (°C), Supply line (°C), Return line (°C), Hot water (°C), Room 2 (°C).

**You can change:** Heat pump on (on and off), Hot water, set to (40 to 60 °C), Heat water now (on and off), Heats by (Room temperature, Fixed supply temperature, Weather curve), Supply line, set to (25 to 60 °C), Room 2, set to (10 to 30 °C).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Use the e-mail and the password of the MELCloud app. Accounts that have been moved to the new *MELCloud Home* app are not covered.
2. MELCloud blocks accounts that ask too often: leave the reading interval as it is.

## Compared with Home Assistant

The same cloud service as Home Assistant's *MELCloud* integration, for air-to-water heat pumps (Ecodan) only: on and off, what the pump works on, hot water temperature and *Heat now*, room and flow temperature, and whether the room, the flow or the curve decides. Air-to-air units and the timers are left out. Changes reach the heat pump within a minute or two.
