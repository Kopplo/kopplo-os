# NIBE S series

Temperatures, compressor, power and alarms from a NIBE S-series heat pump, and control of heating, room temperature and hot water, directly over the home network.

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

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NIBE S series** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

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

### Numbers

- **Heating, offset**: -10 to 10
- **Heating curve**: 0 to 15
- **Room, set to**: 5 to 30 °C

### Selects

- **Hot water demand**: Small, Medium, Large, Smart control
- **Operating mode**: Automatic, Manual, Additional heat only

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Heating, offset* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Nibe Heat Pump* integration reads the same registers, and also the F series through a gateway. There you choose among all registers of the model; here the usual ones are ready: temperatures, compressor, degree minutes, power and alarms, and control of the curve, its offset, room temperature, hot water and operating mode.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NIBE S series** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
