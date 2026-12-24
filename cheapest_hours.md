**In Home Assistant:** no counterpart  
**Tried on a real device:** yes  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add an integration with electricity prices. The quickest way to this add-on is **Automations**, **New automation**, **In the cheapest hours**: the hub then adds it by itself.

## Supported functionality

**Sensors**

- **Cheapest period starts**

**Binary sensors**

- **Cheapest period now**

## Differences from Home Assistant

In Home Assistant this is made with a template, a blueprint or a community integration. The add-on shows whether one of the cheapest hours is now and when the next begins, and an automation can start on it.

The hours are chosen between *Not before* and *Ready at*. With 18 and 7 they are chosen in the night, over midnight. With the same hour twice any time of the day will do. The cheapest hours are in one piece, unless you allow them to be apart from each other. When the prices for tomorrow come late, what has run already counts, so nothing runs longer than you asked for.
