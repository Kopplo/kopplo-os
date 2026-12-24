**In Home Assistant:** [Homevolt](https://www.home-assistant.io/integrations/homevolt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Tibber's Homevolt battery on the home network.

## Prerequisites

Find the battery's address in your router. If it asks for a password, it is the one you chose for its own page.

Tibber normally steers the battery. Only when **Local control** is on does it listen to the hub, and then Tibber's plan and grid services stop until you turn it off again. Reading works all the time.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Battery power, plus is discharging** (W)
- **State**
- **Temperature** (°C)
- **Frequency** (Hz)
- **Can charge with** (W)
- **Can discharge with** (W)
- **Energy left in it** (kWh)
- **Error**
- **Solar power** (W)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Grid, plus is buying** (W)
- **Energy from the grid** (kWh)
- **Energy to the grid** (kWh)

**Switches**

- **Local control**

**Numbers**

- **With the power**: 200 to 12000 W

**Selects**

- **The battery shall**: Rest, Charge, Discharge, Charge from the sun

## Differences from Home Assistant

Home Assistant's *Homevolt* reads the same values. The orders are those of *homevolt-local* from the community, in a simpler form: one order at a time instead of a schedule.
