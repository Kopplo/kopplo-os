# Komfovent

Komfovent ventilation units with C6 and C8 controllers over Modbus: temperatures, air flow, heat recovery and mode.

**In Home Assistant:** [hass-komfovent](https://github.com/lnagel/hass-komfovent), from the community  
**Compared with:** version 0.13.5 (`469ccae`)  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Komfovent ventilation units with C6 and C8 controllers over Modbus.

## Prerequisites

The unit needs a network cable. Modbus TCP is on from the start on port 502.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Komfovent** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ventilation unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Active alarms**
- **Supply air** (°C)
- **Extract air** (°C)
- **Outdoor air** (°C)
- **Supply air flow** (m³/h)
- **Extract air flow** (m³/h)
- **Supply fan** (%)
- **Extract fan** (%)
- **Electric heater** (%)
- **Filter used up** (%)
- **Power** (W)
- **Heater power** (W)
- **Recovered heat** (W)
- **Heat recovery** (%)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Recovered in total** (kWh). It counts up, for the use of a day or a month.

### Switches

- **On**
- **ECO**
- **Automatic**

### Numbers

- **Temperature in Normal**: 5 to 40 °C

### Selects

- **Mode**: Away, Normal, Intensive, Boost

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *On*
- **Afterwards** raise it at 16:00

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *Komfovent* reads the same registers. Panels, air quality settings and the schedule are left out: set them on the unit. The air flow is shown in m³/h, which is the unit's own default.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Komfovent** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
