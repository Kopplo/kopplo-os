# Östberg HERU

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Tried on a real device:** HERU with IQC

## Before you start

1. For units with IQC control. Connect the unit to the home network and switch on Modbus TCP in its service menu.
2. Give the unit a fixed address in the router.

## Compared with Home Assistant

Home Assistant has no own integration; owners write the registers by hand with *Modbus*. Here the usual ones are ready: temperatures, fans, heat recovery, filter and alarms, and control of temperature, boost, away and overpressure.
