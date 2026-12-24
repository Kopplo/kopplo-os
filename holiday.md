**In Home Assistant:** [Holiday](https://www.home-assistant.io/integrations/holiday/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Calendars and lists  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write the country's two letters, and the region only where holidays differ, such as DE-BY for Bavaria.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Today**
- **Next holiday**
- **Next holiday, date**
- **Days until the next holiday** (d)

**Binary sensors**

- **Holiday today**
- **Holiday tomorrow**
- **Working day today**
- **Working day tomorrow**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Holiday* and *Workday* reckon the days by themselves and are two integrations; here they are one, with the days from the open service date.nager.at. *Working day today* is what you want for heating and alarms.
