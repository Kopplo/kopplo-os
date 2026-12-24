# Comfort and dew point

Works out the dew point, how much water the air holds and how warm it feels, from a temperature and a humidity.

**In Home Assistant:** [Mold Indicator](https://www.home-assistant.io/integrations/mold_indicator/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a temperature and a humidity from the same room. The insulation is a guess: 0.7 is a common value for a corner in an older house, and 0.9 for a new one. For one more room, press **Add another** on its card.

## Configuration

1. On the hub's page or its screen, open **Add-ons** and press **Add add-on**.
2. Search for **Comfort and dew point** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Temperature in °C**: A value of another integration, chosen from a list.
- **Humidity**: A value of another integration, chosen from a list.
- **Temperature outside, for the risk of mould**: A value of another integration, chosen from a list. Can be left empty.
- **How well the coldest spot is insulated, 0 to 1**: From 0.3 to 1, 0.7 from the start.

Everything can be changed later, without adding it again.

## Supported functionality

### Sensors

- **Dew point** (°C)
- **Water in the air** (g/m³)
- **Feels like** (°C)
- **Humidity at the coldest spot** (%)

### Binary sensors

- **Risk of mould**: on when something is wrong

### Texts

- **Air**

## Data updates

The values are worked out on the hub, as soon as something they depend on changes.

## Differences from Home Assistant

Home Assistant's *Mold Indicator* gives the humidity at the coldest spot, which is here too, with a way to set it up without measuring. The dew point, the water in the air and how it feels are known from the community's *Thermal Comfort*.

## Troubleshooting

### A value is missing

Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Add-ons**, choose **Comfort and dew point** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.
