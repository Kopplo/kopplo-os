# Husqvarna Automower

**In Home Assistant:** [Husqvarna Automower](https://www.home-assistant.io/integrations/husqvarna_automower/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, Fault, What it does, State, Battery (%), Number of the fault, Mowed in total (h), Driven in total (km), Use of the blades (h), Bumps, Charges, Next start.

**You can change:** Cutting height (1 to 9), Follow the schedule (press), Mow for three hours (press), Pause (press), Park until the next time (press), Park until told otherwise (press).

**An idea:** Leave out the watering when rain is on its way, or send the mower home.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Sign in at developer.husqvarnagroup.cloud with the same account as in the app.
2. Press *Create application*, write any name, and `http://localhost` as redirect address.
3. Under *Connect new API*, connect *Authentication API* and *Automower Connect API*.
4. Copy the *Application key* and the *Application secret*.

The mower needs Automower Connect. Husqvarna allows 10,000 questions a month; every ten minutes takes 4,500.

## Compared with Home Assistant

Home Assistant's *Husqvarna Automower* is told of changes at once, over a lasting connection, and also has the calendar, the position on the map, work areas, zones to stay out of and the headlight. The names of all faults are left out: here is their number, which the app explains.
