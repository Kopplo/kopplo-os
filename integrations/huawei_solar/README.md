# Huawei SUN2000 and LUNA2000

**In Home Assistant:** [huawei_solar](https://github.com/wlcrs/huawei_solar), from the community  
**Compared with:** the version of December 2026 (`29dc9c8`)  
**Tried on a real device:** SUN2000 with LUNA2000 and SDongle

## What you get

**You can read:** Solar power (W), Inverter power (W), House consumption (W), Power from the grid (minus: sold) (W), Battery level (%), Battery power (plus: charging) (W), Solar energy today (kWh), Solar energy in total (kWh), Bought from the grid in total (kWh), Sold to the grid in total (kWh), Battery charged today (kWh), Battery discharged today (kWh), Inverter status, Battery status, Inverter temperature (°C), Grid frequency (Hz), Power from the grid, phase 1 to 3 (W), Grid voltage, phase 1 to 3 (V), Solar string 1 to 2 (W).

**You can change:** Battery mode, Highest charging power (0 to 5000 W), Highest discharging power (0 to 5000 W), Stop charging at (90 to 100 %), Stop discharging at (0 to 20 %), Charge from the grid until (20 to 100 %), Charge from the grid (on and off), Force the battery, power (0 to 5000 W), Force the battery, minutes (1 to 1440 min), Force the battery (No, Charge, Discharge), Limit selling (No limit, Sell nothing, Up to a set power), Limit selling, highest power (0 to 50000 W).

**An idea:** Charge the battery in the cheap hours and use it in the expensive ones.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. In FusionSolar or SUN2000, set *Communication configuration, Dongle parameter settings, Modbus TCP, Connection* to *Enabled (unrestricted)*.
2. Give the dongle a fixed address in the router.
3. **The dongle serves only one connection at a time.** Stop Home Assistant or anything else that reads it, or both will lose contact now and then.
4. Most inverters use unit number 1. In a chain it can be another.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Huawei Solar* reads the same registers. Control covers the battery: working mode, highest charge and discharge power, where charging and discharging stop, charging from the grid, charging or discharging by force for some minutes, and a limit for selling. Several inverters, the values of each optimizer and the timetables are left out. The dongle is slow, so the hub asks calmly, puts a pause between questions and keeps one connection open.
