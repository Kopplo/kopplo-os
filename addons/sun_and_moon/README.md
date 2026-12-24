# Sun and moon

Where the sun is and when it rises and sets, how long the day is, the phase of the moon and the season. Works without internet.

**In Home Assistant:** [Sun](https://www.home-assistant.io/integrations/sun/), [Moon](https://www.home-assistant.io/integrations/moon/), [Season](https://www.home-assistant.io/integrations/season/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** On the hub, worked out there

## Prerequisites

Nothing is needed: the place is the one you gave the hub.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Sun and moon** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Latitude**: Filled in from the hub's own place.
- **Longitude**: Filled in from the hub's own place.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Height of the sun** (°)
- **Direction of the sun** (°)
- **Sun rises**
- **Sun sets**
- **Length of the day** (h)
- **Moon that is lit** (%)

### Binary sensors

- **Sun is up**

### Texts

- **Moon**
- **Season**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Three of Home Assistant's integrations in one: the sun, the moon and the season by the sun's position. Dawn, dusk and noon are left out. The automations of the hub have sunrise and sunset built in and do not need this.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Sun and moon** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
