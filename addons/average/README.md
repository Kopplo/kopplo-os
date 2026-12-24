# Mean, lowest and highest

Puts up to six values together: their mean, lowest, highest and sum, such as the temperature of several rooms.

**In Home Assistant:** [Min/Max](https://www.home-assistant.io/integrations/min_max/), [Group](https://www.home-assistant.io/integrations/group/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Choose values with the same unit. For another group, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Mean, lowest and highest** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **First value**: A value of another integration, chosen from a list.
- **Second value**: A value of another integration, chosen from a list.
- **Third value**: A value of another integration, chosen from a list. Can be left empty.
- **Fourth value**: A value of another integration, chosen from a list. Can be left empty.
- **Fifth value**: A value of another integration, chosen from a list. Can be left empty.
- **Sixth value**: A value of another integration, chosen from a list. Can be left empty.
- **Unit**: The number of the device on Modbus. Change it only when the device has another one. One of: °C, °F, %, W, kW, kWh, ppm, A, V, none. `°C` from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Mean** (°C)
- **Lowest** (°C)
- **Highest** (°C)
- **Sum** (°C)
- **Values that answer**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Mean, lowest, highest and sum at once, where Home Assistant makes one at a time. A value that does not answer is left out of the mean, but then there is no sum. Median and range are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Mean, lowest and highest** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
