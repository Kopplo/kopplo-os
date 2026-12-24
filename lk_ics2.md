**In Home Assistant:** no counterpart  
**Tried on a real device:** ICS.2 with eleven rooms  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Every room of LK Systems ICS.2 by floor.

## Prerequisites

1. Connect the ICS.2 unit to the home network and give it a fixed address.
2. Use the same password as on the unit's own web page.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Average room temperature** (°C)
- **Rooms that are being heated**
- **Temperature** (°C)

**Binary sensors**

- **Heating**: on when it is too hot

**Numbers**

- **Set to**: 5 to 35 °C

## Differences from Home Assistant

Home Assistant has no own integration; owners use projects of their own. Every room is shown on its floor with its temperature, whether it is being heated and the temperature it should have, which can be set. The unit is asked for all rooms in turn, so a change can take some seconds to show. The unit's schedules stay in the unit.
