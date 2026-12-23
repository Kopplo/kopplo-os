# Huawei SUN2000 and LUNA2000

Reads the inverter, the meter and the battery through the SDongle (or the inverter's own network port) with Modbus TCP. It only reads; it changes nothing.

**Before you start**

1. In FusionSolar or SUN2000, turn on *Communication configuration → Dongle parameter settings → Modbus TCP → Connection: Enabled (unrestricted)*.
2. Give the dongle a fixed address in your router.
3. **The dongle serves only one connection at a time.** Stop Home Assistant or anything else that reads it, or both will lose contact now and then.

Most inverters use unit number 1. Behind the inverter's own network port or in a chain it can be another.
