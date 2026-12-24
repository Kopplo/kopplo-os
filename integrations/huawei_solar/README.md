# Huawei SUN2000 and LUNA2000

**In Home Assistant:** [huawei_solar](https://github.com/wlcrs/huawei_solar), from the community  
**Tried on a real device:** SUN2000 with LUNA2000 and SDongle

## Before you start

1. In FusionSolar or SUN2000, set *Communication configuration, Dongle parameter settings, Modbus TCP, Connection* to *Enabled (unrestricted)*.
2. Give the dongle a fixed address in the router.
3. **The dongle serves only one connection at a time.** Stop Home Assistant or anything else that reads it, or both will lose contact now and then.
4. Most inverters use unit number 1. In a chain it can be another.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Huawei Solar* reads the same registers. Control covers the battery: working mode, highest charge and discharge power, where charging and discharging stop, charging from the grid, charging or discharging by force for some minutes, and a limit for selling. Several inverters, the values of each optimizer and the timetables are left out. The dongle is slow, so the hub asks calmly, puts a pause between questions and keeps one connection open.
