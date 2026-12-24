**In Home Assistant:** [homeassistant-eloverblik](https://github.com/JonasPed/homeassistant-eloverblik), from the community  
**Compared with:** version 0.6.2 (`ac398ed`)  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at eloverblik.dk with MitID.
2. Under *Data sharing*, make a token for yourself. It lasts a year.
3. The metering point is on your bill and in Eloverblik: 18 digits that begin with 57.

The numbers come a day or two late: it is the grid company that sends them. For the power now, use a meter reader.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **The last whole day** (kWh)
- **The last whole day, date**
- **This month** (kWh)
- **This year** (kWh)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

*Eloverblik* from the community also shows each hour and the tariffs. For tariffs in the price, see *Energi Data Service*.
