# Stiebel Eltron and Tecalor

**In Home Assistant:** [STIEBEL ELTRON](https://www.home-assistant.io/integrations/stiebel_eltron/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Humidity (%), Outdoor (°C), Heating circuit (°C), Heating circuit, wanted (°C), Supply line (°C), Return (°C), Buffer tank (°C), Hot water (°C), Heat source (°C), Fault, Heat for heating today (kWh), Heat for heating in total (kWh), Heat for hot water in total (kWh), Electricity for heating today (kWh), Electricity for heating in total (kWh), Electricity for hot water in total (kWh).

**You can change:** Mode (Emergency, Standby, Program, Comfort, Eco, Only hot water), Room temperature, comfort (5 to 30 °C), Room temperature, eco (5 to 30 °C), Hot water, comfort (10 to 60 °C), Hot water, eco (10 to 60 °C).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need the maker's gateway *ISG web* or *ISG plus* with the Modbus software. Enter the gateway's address. This is for heat pumps with a WPM controller; the ventilation units LWZ have other registers.

## Compared with Home Assistant

Home Assistant's *STIEBEL ELTRON* integration covers the LWZ, and the community's *Stiebel Eltron ISG* both. This one covers WPM, one heating circuit and the first heat pump, and leaves out SG Ready and cooling. Change settings with care: a heat pump answers slowly, and small steps are best.
