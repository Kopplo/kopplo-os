**In Home Assistant:** [Workday](https://www.home-assistant.io/integrations/workday/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

Nothing is needed: no account. Eves such as Christmas Eve are often not in the list; write them as days off of your own, like 12-24. In the add-on *Schedule*, choose *Workday today* so that holidays follow the weekend.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Next holiday is on**
- **Days until then** (d)

**Binary sensors**

- **Workday today**
- **Workday tomorrow**

**Texts**

- **Holiday today**
- **Next holiday**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same answer as *Workday*, and the next holiday as *Holiday*. Home Assistant has the holidays of many more countries inside it; here they come from date.nager.at.
