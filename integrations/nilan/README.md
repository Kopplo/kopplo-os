# Nilan

Nilan Comfort, Compact P, VP and other units with the CTS602 controller over Modbus: temperatures, humidity, fan step and hot water.

**In Home Assistant:** [nilan](https://github.com/veista/nilan), from the community  
**Compared with:** version 1.2.28 (`6cdbbfe`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Nilan Comfort, Compact P, VP and other units with the CTS602 controller over Modbus.

## Prerequisites

Newer units with CTS602 HMI 350T have a network socket and Modbus TCP. Older ones have RS485: connect it to an adapter for the network, speed 19200, even parity. The unit's bus number is 30 from the factory.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Nilan** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 30 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). Off from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Extract air** (°C)
- **Exhaust air** (°C)
- **Supply air** (°C)
- **Outdoor air** (°C)
- **Hot water, top** (°C)
- **Hot water, bottom** (°C)
- **Room** (°C)
- **Humidity** (%)
- **CO2** (ppm)
- **Status**
- **Supply fan, step**
- **Extract fan, step**
- **Days to a new filter** (d)
- **Heat recovery** (%)

### Switches

- **On**

### Numbers

- **Fan step**: 0 to 4
- **Temperature**: 5 to 30 °C
- **Hot water, wanted**: 10 to 60 °C

### Selects

- **Mode**: Heating, Cooling, Automatic

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *CO2* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Nilan* reads the same registers and changes what it shows after the model. The heat pump part (GEO and AIR) and the settings for air quality are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Nilan** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
