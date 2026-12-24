# Timer

Counts down a time you choose, for automations such as *turn off the fan 20 minutes after it started*.

**In Home Assistant:** [Timer](https://www.home-assistant.io/integrations/timer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

In an automation, turn on *Running* to start it, and let another automation start when *Running* becomes off. Without a value to start by itself, only you and automations start it. It goes on through a restart of the hub.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Timer** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Minutes from the start**: From 1 to 1440, 30 from the start.
- **Start by itself when this turns on**: A value of another integration, chosen from a list. Can be left empty.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Left** (min)
- **Ends**
- **Finished last**

### Switches

- **Running**

### Numbers

- **Length**: 1 to 1440 min

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

The same as the *Timer* helper, and it can also start by itself. A pause is left out.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Timer** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
