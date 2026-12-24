# Sungrow

**In Home Assistant:** [Sungrow-SHx-Inverter-Modbus-Home-Assistant](https://github.com/mkaiser/Sungrow-SHx-Inverter-Modbus-Home-Assistant), from the community  
**Tried on a real device:** not yet

## Before you start

1. For the hybrid inverters SH. Connect the inverter's own LAN port to the network where you can; the WiNet-S stick answers on some versions of its software only.
2. Give the inverter a fixed address in the router.

## Compared with Home Assistant

Home Assistant has no own integration; the community has a well-known package of YAML for the same registers, which can also steer the battery. This one is reading only.
