# Growatt

**In Home Assistant:** [Growatt](https://www.home-assistant.io/integrations/growatt_server/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Solar power (W), Power from the inverter (W), Power bought (W), Power sold (W), Power to the house (W), Solar energy today (kWh), Solar energy in total (kWh), Energy bought (kWh), Energy sold (kWh), Inverter temperature (°C), Discharged in total (kWh), Charged in total (kWh), Battery (%), Battery gives (W), Battery takes (W), Power from the grid (W).

It only reads; nothing can be changed.

**An idea:** Start the car charger or the water heater when the sun gives more than the house needs.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The usual speed is 9600 and the number of the inverter 1.

## Compared with Home Assistant

Home Assistant's own *Growatt* integration asks Growatt's cloud every five minutes. This one asks the inverter itself, as the community integrations over Modbus do, so it works without the internet. It reads only; the battery's timetable is not changed.
