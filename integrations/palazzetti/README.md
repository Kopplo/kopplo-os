# Palazzetti stoves

Palazzetti pellet stoves with a Connection Box: on, temperature, power, fan, status, pellets and flue temperature.

**In Home Assistant:** [Palazzetti](https://www.home-assistant.io/integrations/palazzetti/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Palazzetti pellet stoves with a Connection Box.

## Prerequisites

For stoves with the Connection Box or built-in Wi-Fi. Lighting the stove must be allowed in the settings here. Do that only when nothing that can burn is near it and somebody would notice a fault.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Palazzetti stoves** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Connection Box**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.
- **Allow the hub to light the stove**: Off from the start: then the hub can turn it off but never on.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Temperature** (°C)
- **Pellets used** (kg)

### Binary sensors

- **Problem**: on when something is wrong

### Switches

- **On**

### Numbers

- **Power level**: 1 to 5
- **Wanted temperature**: 12 to 30 °C
- **Fan**: 0 to 5

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Wanted temperature* a little
- **Afterwards** set it back

### Told when something is wrong

- **When** *Problem* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Power, temperature, fan, status and pellets as there. Extra fans, silent mode, door and lamp are left out. There, lighting needs no permission.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Palazzetti stoves** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
