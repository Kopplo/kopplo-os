**In Home Assistant:** [ahoy](https://github.com/lumapu/ahoy), from the community  
**Compared with:** the version of December 2026 (`43a9d45`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Hoymiles micro inverters through an AhoyDTU.

## Prerequisites

The AhoyDTU must be on the home network. If its page has a password for settings, write it here to be able to change things.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy today** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)
- **Current** (A)
- **Frequency** (Hz)
- **Temperature** (°C)
- **Power from the panels** (W)
- **East, power** (W)
- **East, energy today** (kWh)
- **East, voltage** (V)
- **West, power** (W)
- **West, energy today** (kWh)
- **West, voltage** (V)

**Binary sensors**

- **In contact**: on while connected

**Switches**

- **On**

**Numbers**

- **Give at most**: 2 to 100 %

## Differences from Home Assistant

AhoyDTU can also send its values over MQTT, which Home Assistant finds by itself; here it is asked directly. A limit is forgotten when the inverter has been dark, so that it never stays low by mistake. For the similar *OpenDTU* there is a package of its own.
