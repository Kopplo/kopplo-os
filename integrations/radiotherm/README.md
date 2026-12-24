# Radio Thermostat

Thermostats from Radio Thermostat and 3M, such as CT30, CT50 and CT80: temperature, heating and cooling, wanted temperature, and the fan.

**In Home Assistant:** [Radio Thermostat](https://www.home-assistant.io/integrations/radiotherm/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Thermostats from Radio Thermostat and 3M, such as CT30, CT50 and CT80.

## Prerequisites

The thermostat needs its Wi-Fi module. It is slow: do not read more often than every 30 seconds.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Radio Thermostat** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the thermostat**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Doing**

### Binary sensors

- **Fan runs**: on while it runs

### Switches

- **Hold the temperature**

### Numbers

- **Wanted temperature**: 5 to 32 °C

### Selects

- **Mode**: Off, Heat, Cool, Auto
- **Fan**: Auto, Circulate, On

## Examples

Cool with solar power, and turn it down when nobody is at home.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and control. The weekly programme and the clock are left out; the thermostat keeps its own.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Radio Thermostat** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
