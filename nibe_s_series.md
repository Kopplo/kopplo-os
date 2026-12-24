**In Home Assistant:** [Nibe Heat Pump](https://www.home-assistant.io/integrations/nibe_heatpump/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Prerequisites

1. For pumps with a touch screen and network, such as S1155, S1255, S320, S325, S735, S2125 with VVM S320, or SMO S40.
2. Switch on Modbus TCP in the pump: menu **7.5.9 Modbus TCP/IP**.
3. Give the pump a fixed address in the router.
4. The older F series (F750, F1245 and others) has no network port for this. It needs an RS485 connection through an ESPHome device, or the integration *myUplink*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor temperature (BT1)** (°C)
- **Supply line (BT2)** (°C)
- **Return line (BT3)** (°C)
- **Calculated supply line** (°C)
- **Room (BT50)** (°C)
- **Hot water, top (BT7)** (°C)
- **Hot water, charging (BT6)** (°C)
- **Brine in (BT10)** (°C)
- **Brine out (BT11)** (°C)
- **Works on**
- **Compressor speed** (Hz)
- **Power used** (W)
- **Additional heat** (kW)
- **Alarm number**
- **Degree minutes**

**Numbers**

- **Heating, offset**: -10 to 10
- **Heating curve**: 0 to 15
- **Room, set to**: 5 to 30 °C

**Selects**

- **Hot water demand**: Small, Medium, Large, Smart control
- **Operating mode**: Automatic, Manual, Additional heat only

## Differences from Home Assistant

Home Assistant's *Nibe Heat Pump* integration reads the same registers, and also the F series through a gateway. There you choose among all registers of the model; here the usual ones are ready: temperatures, compressor, degree minutes, power and alarms, and control of the curve, its offset, room temperature, hot water and operating mode.
