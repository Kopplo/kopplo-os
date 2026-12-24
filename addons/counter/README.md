# Counter

Counts how many times something happens, such as how often a door opens, and shows it for today and in all.

**In Home Assistant:** [Counter](https://www.home-assistant.io/integrations/counter/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Choose something that is on or off, or leave it empty and let automations press *Add one*. A number counts when it goes from zero to more.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Counter** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **What to count**: A value of another integration, chosen from a list. Can be left empty.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **In all**
- **Today**
- **Last time**

### Buttons

- **Add one**
- **Start from zero**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same as the *Counter* helper, and it can also count by itself. Steps other than one and limits are left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Counter** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
