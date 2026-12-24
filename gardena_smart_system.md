**In Home Assistant:** [hass-gardena-smart-system](https://github.com/py-smart-gardena/hass-gardena-smart-system), from the community  
**Compared with:** version 3.4.0 (`1708d6b`)  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.husqvarnagroup.cloud with the same account as in the app.
2. Press *Create application*, write any name, and `http://localhost` as redirect address.
3. Under *Connect new API*, connect *Authentication API* and *GARDENA smart system API*.
4. Copy the *Application key* and the *Application secret*.

Gardena allows about 3,000 questions a month, so the hub asks every 15 minutes, and right after something is changed here.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Signal** (%)
- **Drip, what it does**
- **Soil moisture** (%)
- **Soil temperature** (°C)
- **What it does**
- **Hours in total** (h)
- **Last fault**

**Binary sensors**

- **In contact**: on while connected

**Switches**

- **Drip**
- **On**

**Buttons**

- **Follow the schedule**
- **Mow for three hours**
- **Park until the next time**
- **Park until told otherwise**

## Differences from Home Assistant

The community integration is told of changes at once, over a lasting connection; here they come every 15 minutes. Home Assistant's own *Gardena Bluetooth* is for other devices, the ones with Bluetooth. The first garden of the account is used.
