# Lambda and Zewotherm heat pumps

Lambda Eureka and Zewotherm heat pumps over Modbus: temperatures, power, energy, hot water and solar surplus.

**In Home Assistant:** [lambda_heat_pumps](https://github.com/GuidoJeuken-6512/lambda_heat_pumps), from the community  
**Compared with:** version 3.8.0 (`616030c`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Lambda Eureka and Zewotherm heat pumps over Modbus.

## Prerequisites

Turn on Modbus TCP in the heat pump's display and give it a fixed address. For the solar surplus the installer chooses *E-Manager, Modbus client* as the source. The software of the heat pump decides how the energy meters are read: if they are far too large, choose the other software in the settings.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Lambda and Zewotherm heat pumps** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Software in the heat pump**: One of: V0.0.10 and later, Before V0.0.10. `V0.0.10 and later` from the start.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor** (°C)
- **Power for the whole system** (W)
- **Status**
- **Supply line** (°C)
- **Return** (°C)
- **Heat source in** (°C)
- **Heat source out** (°C)
- **Compressor** (%)
- **Heat power** (kW)
- **Compressor power** (W)
- **COP now**
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Heat in total** (kWh). It counts up, for the use of a day or a month.
- **Hot water, top** (°C)
- **Hot water, bottom** (°C)
- **Buffer tank, top** (°C)
- **Buffer tank, bottom** (°C)
- **Heating circuit** (°C)

### Numbers

- **Solar surplus for the heat pump**: 0 to 20000 W
- **Hot water, wanted**: 35 to 60 °C

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, wanted*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Hot water, wanted* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Lambda heat pumps* reads the same registers and finds out how many modules there are. This one covers one heat pump, one tank, one buffer and one heating circuit. The heat pump forgets the solar surplus after a few minutes, so the hub repeats it every minute. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Lambda and Zewotherm heat pumps** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
