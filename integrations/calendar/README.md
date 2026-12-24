# Calendar and waste collection

**In Home Assistant:** [Remote Calendar](https://www.home-assistant.io/integrations/remote_calendar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Something is on now, On now, Today, Tomorrow, Next, Next, starts, Next, starts in (min), Paper, days until (d), Paper tomorrow, Birthday, days until (d), Birthday tomorrow.

It only reads; nothing can be changed.

**An idea:** Get a message the evening before.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Find the calendar's link that ends with *.ics*:

- **Google Calendar:** *Settings*, choose the calendar, *Secret address in iCal format*.
- **iCloud:** share the calendar as *Public calendar*.
- **Outlook.com:** *Settings, Calendar, Shared calendars, Publish*, the ICS link.
- **Waste collection, school, club:** look for *Subscribe* or *iCal* on their page.

For waste collection, write the words of the calendar, such as *Paper, Plastic*, and you get the days until each.

The calendar may be up to 256 KB; for a very old and large one, make a new calendar.

## Compared with Home Assistant

Home Assistant's *Remote calendar* shows the whole calendar, and *Waste Collection Schedule* from the community knows hundreds of towns. Here one link gives the values an automation needs. Rules such as *the second Tuesday every month* are not understood yet.
