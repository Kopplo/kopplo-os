# Schedule

On and off at the times you choose, one plan for weekdays and one for weekends, such as when the home is awake.

**In Home Assistant:** [Schedule](https://www.home-assistant.io/integrations/schedule/), [Times of the Day](https://www.home-assistant.io/integrations/tod/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Write the times as 06:30-08:30 with commas between. A time that ends before it begins, such as 22:00-06:00, goes on over midnight. *Next change* shows only what is left of today.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Schedule** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Monday to Friday**: `06:30-08:30, 16:00-22:30` from the start.
- **Saturday and Sunday**: `08:00-23:30` from the start.
- **Use the weekend's times when this is off, such as Workday today**: A value of another integration, chosen from a list. Can be left empty.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Next change**

### Binary sensors

- **On now**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant's *Schedule* has a plan for each day, drawn in a calendar. Here there are two plans, written as text, and holidays can follow the weekend. The automations of the hub can also start at a time without this.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Schedule** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
