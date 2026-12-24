# Time on

How long something has been on today and how many times it started, such as a heat pump, a pump or a light.

**In Home Assistant:** [History Stats](https://www.home-assistant.io/integrations/history_stats/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Choose something that is on or off. A number counts as on when it is above zero, such as the power of a pump. For one more, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Time on** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **What to follow**: A value of another integration, chosen from a list.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **On today** (h)
- **On yesterday** (h)
- **Times today**
- **Times yesterday**
- **Last change**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant's *History Stats* asks its history with a start and an end you write. Here it is always today and yesterday, without anything to write.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Time on** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
