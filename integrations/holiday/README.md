# Public holidays

Is today a holiday? The public holidays of over a hundred countries: today, tomorrow, the next one and the days until it.

**In Home Assistant:** [Holiday](https://www.home-assistant.io/integrations/holiday/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write the country's two letters, and the region only where holidays differ, such as DE-BY for Bavaria.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Public holidays** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Country**
- **Region, such as DE-BY (when it matters)**: Can be left empty.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Today**
- **Next holiday**
- **Next holiday, date**
- **Days until the next holiday** (d)

### Binary sensors

- **Holiday today**
- **Holiday tomorrow**
- **Working day today**
- **Working day tomorrow**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message the evening before.

## Data updates

The hub asks the service for new values at a pace that suits it. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Holiday* and *Workday* reckon the days by themselves and are two integrations; here they are one, with the days from the open service date.nager.at. *Working day today* is what you want for heating and alarms.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Public holidays** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
