# Calendar and waste collection

Any calendar with a link (ICS): Google, iCloud, Outlook, the waste collection of your town, school or club. What is on now, today and tomorrow, and the days until each word you choose.

**In Home Assistant:** [Remote Calendar](https://www.home-assistant.io/integrations/remote_calendar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Supported devices

Any calendar with a link (ICS).

## Prerequisites

Find the calendar's link that ends with *.ics*:

- **Google Calendar:** *Settings*, choose the calendar, *Secret address in iCal format*.
- **iCloud:** share the calendar as *Public calendar*.
- **Outlook.com:** *Settings, Calendar, Shared calendars, Publish*, the ICS link.
- **Waste collection, school, club:** look for *Subscribe* or *iCal* on their page.

For waste collection, write the words of the calendar, such as *Paper, Plastic*, and you get the days until each.

The calendar may be up to 256 KB; for a very old and large one, make a new calendar.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Calendar and waste collection** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Link to the calendar (ICS)**: Kept on the hub only, and never shown again.
- **Count the days until these, with commas between**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 900 to 86400, 3600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **On now**
- **Today**
- **Tomorrow**
- **Next**
- **Next, starts**
- **Next, starts in** (min)
- **Paper, days until** (d)
- **Birthday, days until** (d)

### Binary sensors

- **Something is on now**
- **Paper tomorrow**
- **Birthday tomorrow**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message the evening before.

## Data updates

The hub asks the service for new values every 3600 seconds unless you choose otherwise. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Remote calendar* shows the whole calendar, and *Waste Collection Schedule* from the community knows hundreds of towns. Here one link gives the values an automation needs. Rules such as *the second Tuesday every month* are not understood yet.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Link to the calendar (ICS)* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Calendar and waste collection** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
