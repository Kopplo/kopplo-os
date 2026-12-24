# Workday and holidays

Whether today and tomorrow are workdays, and which public holiday comes next, for 38 countries.

**In Home Assistant:** [Workday](https://www.home-assistant.io/integrations/workday/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed: no account. Eves such as Christmas Eve are often not in the list; write them as days off of your own, like 12-24. In the add-on *Schedule*, choose *Workday today* so that holidays follow the weekend.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Workday and holidays** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Country**: One of: AT, AU, BE, BG, BR, CA, CH, CY, CZ, DE, DK, EE, ES, FI, FR and more.
- **Region, such as DE-BY, if only some holidays count there**: Can be left empty.
- **Days you work, 1 is Monday**: `1,2,3,4,5` from the start.
- **Days off of your own, such as 12-24, 12-31**: Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Next holiday is on**
- **Days until then** (d)

### Binary sensors

- **Workday today**
- **Workday tomorrow**

### Texts

- **Holiday today**
- **Next holiday**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message the evening before.

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same answer as *Workday*, and the next holiday as *Holiday*. Home Assistant has the holidays of many more countries inside it; here they come from date.nager.at.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Workday and holidays** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
