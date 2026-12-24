**In Home Assistant:** [Schedule](https://www.home-assistant.io/integrations/schedule/), [Times of the Day](https://www.home-assistant.io/integrations/tod/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

Write the times as 06:30-08:30 with commas between. A time that ends before it begins, such as 22:00-06:00, goes on over midnight. *Next change* shows only what is left of today.

## Supported functionality

**Sensors**

- **Next change**

**Binary sensors**

- **On now**

## Differences from Home Assistant

Home Assistant's *Schedule* has a plan for each day, drawn in a calendar. Here there are two plans, written as text, and holidays can follow the weekend. The automations of the hub can also start at a time without this.
