**In Home Assistant:** [Shelly](https://www.home-assistant.io/integrations/shelly/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** RGBW2  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

1. Usually the hub finds the devices by itself. Otherwise write their addresses, with commas between them.
2. If you have set a password in the devices, write it in the settings. It has to be the same in all of them.
3. Battery devices sleep and do not answer: let them call the integration *Webhook*, or use *Bluetooth* for Shelly BLU.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power 1 to 2** (W)
- **Energy 1 to 2** (kWh)
- **Temperature** (°C)
- **Cover**
- **Valve** (%)
- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Returned energy** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)
- **Current** (A)
- **Light level** (lx)
- **Battery** (%)
- **Power, phase A** (W)
- **Left scent, left in the bottle** (%)
- **Right scent, left in the bottle** (%)
- **Humidity** (%)
- **Light**
- **Input 2** (%)
- **Session energy** (kWh). It counts up, for the use of a day or a month.
- **How many**
- **Note**

**Binary sensors**

- **Input**
- **Open**: on when open
- **Motion**: on when something moves
- **Water leak**: on when it is wet
- **Smoke**: on when there is smoke
- **Circuit breaker on**
- **Tripped**: on when something is wrong
- **Input 1**
- **Somebody there**: on when somebody is there
- **Heating**

**Switches**

- **Switch 1 to 2**
- **Light**
- **Switch**
- **Anti-freeze**
- **Left scent**
- **Right scent**
- **Thermostat**

**Numbers**

- **Brightness**: 0 to 100 %
- **Position**: 0 to 100 %
- **Set temperature**: 4 to 31 °C
- **White**: 2700 to 6500 K
- **Left scent, strength**: 0 to 100 %
- **Right scent, strength**: 0 to 100 %
- **Current limit**: 6 to 32 A

**Selects**

- **Fan speed**: Low, High

**Buttons**

- **Open**
- **Stop**
- **Close**

## Differences from Home Assistant

The same local interfaces as Home Assistant's *Shelly* integration, first generation (HTTP) and later ones (RPC). Home Assistant keeps a connection open and hears changes at once; this one asks at intervals. Covers can be opened, stopped, closed and moved to a position, and lights have brightness and white temperature. Virtual components, thermostats and radiator valves are there too. Colours, scripts, firmware updates and presses on buttons are left out.
