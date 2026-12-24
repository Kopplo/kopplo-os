# Östberg HERU

Temperatures, fans, heat recovery, filter and alarms from a HERU ventilation unit with IQC control, and control of temperature, boost, away and overpressure, directly over the home network.

**In Home Assistant:** [Modbus](https://www.home-assistant.io/integrations/modbus/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** HERU with IQC  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Prerequisites

1. For units with IQC control. Connect the unit to the home network and switch on Modbus TCP in its service menu.
2. Give the unit a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Östberg HERU** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Show temperatures without the unit's own correction**: On from the start.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **After the heat exchanger** (°C)
- **Room** (°C)
- **Mode**
- **Supply fan** (%)
- **Exhaust fan** (%)
- **Heat recovery** (%)
- **Heating** (%)
- **Cooling** (%)
- **Days until the filter change** (d)

### Binary sensors

- **Alarm**: on when something is wrong

### Switches

- **Ventilation on**
- **Overpressure**
- **Boost**
- **Away**

### Numbers

- **Set temperature**: 15 to 30 °C

### Buttons

- **Clear the alarms**
- **The filter is changed**

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *Ventilation on*
- **Afterwards** raise it at 16:00

### Told when something is wrong

- **When** *Alarm* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; owners write the registers by hand with *Modbus*. Here the usual ones are ready: temperatures, fans, heat recovery, filter and alarms, and control of temperature, boost, away and overpressure.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Östberg HERU** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
