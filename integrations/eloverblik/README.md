# Eloverblik (Denmark)

**In Home Assistant:** [homeassistant-eloverblik](https://github.com/JonasPed/homeassistant-eloverblik), from the community  
**Compared with:** version 0.6.2 (`ac398ed`)  
**Tried on a real device:** not yet

## What you get

**You can read:** The last whole day (kWh), The last whole day, date, This month (kWh), This year (kWh).

It only reads; nothing can be changed.

**An idea:** Follow the use day by day in the history.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Sign in at eloverblik.dk with MitID.
2. Under *Data sharing*, make a token for yourself. It lasts a year.
3. The metering point is on your bill and in Eloverblik: 18 digits that begin with 57.

The numbers come a day or two late: it is the grid company that sends them. For the power now, use a meter reader.

## Compared with Home Assistant

*Eloverblik* from the community also shows each hour and the tariffs. For tariffs in the price, see *Energi Data Service*.
