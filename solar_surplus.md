**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add the integration of your inverter or your meter: the add-on needs to know the power from the grid. The quickest way is **Automations**, **New automation**, **With spare sun**: the hub then adds it by itself.

## Supported functionality

**Sensors**

- **Sun to spare** (W)

**Binary sensors**

- **Enough sun to spare**

## Differences from Home Assistant

In Home Assistant this is made with templates, a blueprint or a community integration. The add-on shows how much is left over right now, and whether that has been enough for long enough to start something.

It starts when what you sell has been as much as the device needs for some minutes. It stops when a tenth of that has to be bought for as long, but not before the shortest time on. With a home battery, what goes into the battery counts as spare only above the level you choose, and what comes out of it never does. When the value of the grid is gone for five minutes, it says no.
