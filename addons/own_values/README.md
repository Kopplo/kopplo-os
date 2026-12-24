# Values of your own

Switches, numbers and texts that belong to no device, to steer automations with, such as *Guests at home* or *Lowest price*.

**In Home Assistant:** [Input boolean](https://www.home-assistant.io/integrations/input_boolean/), [Input number](https://www.home-assistant.io/integrations/input_number/), [Input text](https://www.home-assistant.io/integrations/input_text/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Give names to those you need and leave the others empty. They stay as they are through a restart. For more, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Values of your own** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Name of the first switch**: `Guests at home` from the start.
- **Name of a second switch**: Can be left empty.
- **Name of a third switch**: Can be left empty.
- **Name of a number**: Can be left empty.
- **Name of a second number**: Can be left empty.
- **Unit of the numbers**: The number of the device on Modbus. Change it only when the device has another one. Can be left empty.
- **Lowest number**: From -100000 to 100000, 0 from the start.
- **Highest number**: From -100000 to 100000, 100 from the start.
- **Steps of**: From 0.01 to 1000, 1 from the start.
- **Name of a text**: Can be left empty.
- **Name of a second text**: Can be left empty.

Everything can be changed later, without adding it again.

## Supported functionality

### Switches

- **Guests at home**

### Numbers

- **Lowest price**: 0 to 10 kr

### Texts

- **Note**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant calls these *Toggle*, *Number* and *Text* helpers and makes one at a time. Lists to choose from, dates and buttons are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Values of your own** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
