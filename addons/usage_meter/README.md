# Usage per day, month and year

Turns any meter that counts upwards, such as kWh or m³, into usage today, this week, this month and this year.

**In Home Assistant:** [Utility Meter](https://www.home-assistant.io/integrations/utility_meter/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** On the hub, worked out there

## Prerequisites

Choose a value that only counts upwards, such as the energy of a charger or a heat pump. It counts from when it is added, not backwards. For one more meter, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Usage per day, month and year** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Meter to follow**: A value of another integration, chosen from a list.
- **Unit**: The number of the device on Modbus. Change it only when the device has another one. One of: kWh, m³, L, Wh, GB, h. `kWh` from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Today** (kWh)
- **Yesterday** (kWh)
- **This week** (kWh)
- **Last week** (kWh)
- **This month** (kWh)
- **Last month** (kWh)
- **This year** (kWh)
- **Last year** (kWh)

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same idea, with all four periods at once. A meter that starts again from zero is handled. Quarters of an hour, tariffs and correcting the number by hand are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Usage per day, month and year** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
