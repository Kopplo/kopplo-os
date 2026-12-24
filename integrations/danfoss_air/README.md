# Danfoss Air

Danfoss Air ventilation with the CCM: temperatures, humidity, fans, filter, boost, bypass, step and mode.

**In Home Assistant:** [Danfoss Air](https://www.home-assistant.io/integrations/danfoss_air/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Danfoss Air ventilation with the CCM.

## Prerequisites

The ventilation needs the Air CCM, the control unit that connects it to the home network. The step works in manual mode.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Danfoss Air** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Danfoss Air CCM**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outside air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Room** (°C)
- **Humidity** (%)
- **Filter left** (%)
- **Battery of the remote** (%)
- **Supply fan** (rpm)
- **Exhaust fan** (rpm)

### Binary sensors

- **Away**

### Switches

- **Boost**
- **Bypass**
- **Bypass by itself**

### Numbers

- **Fan step**: 1 to 10

### Selects

- **Mode**: Demand, Program, Manual

## Examples

Air more when the humidity or the carbon dioxide rises, and less while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

### Less air while you are away

- **When** the workday sensor is on and it is 08:00
- **Then** lower *Mode*
- **Afterwards** raise it at 16:00

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and switches.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Danfoss Air** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
