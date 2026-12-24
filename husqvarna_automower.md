**In Home Assistant:** [Husqvarna Automower](https://www.home-assistant.io/integrations/husqvarna_automower/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.husqvarnagroup.cloud with the same account as in the app.
2. Press *Create application*, write any name, and `http://localhost` as redirect address.
3. Under *Connect new API*, connect *Authentication API* and *Automower Connect API*.
4. Copy the *Application key* and the *Application secret*.

The mower needs Automower Connect. Husqvarna allows 10,000 questions a month; every ten minutes takes 4,500.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **What it does**
- **State**
- **Battery** (%)
- **Number of the fault**
- **Mowed in total** (h)
- **Driven in total** (km)
- **Use of the blades** (h)
- **Bumps**
- **Charges**
- **Next start**

**Binary sensors**

- **In contact**: on while connected
- **Fault**: on when something is wrong

**Numbers**

- **Cutting height**: 1 to 9

**Buttons**

- **Follow the schedule**
- **Mow for three hours**
- **Pause**
- **Park until the next time**
- **Park until told otherwise**

## Differences from Home Assistant

Home Assistant's *Husqvarna Automower* is told of changes at once, over a lasting connection, and also has the calendar, the position on the map, work areas, zones to stay out of and the headlight. The names of all faults are left out: here is their number, which the app explains.
