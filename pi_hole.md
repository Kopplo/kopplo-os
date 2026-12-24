**In Home Assistant:** [Pi-hole](https://www.home-assistant.io/integrations/pi_hole/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Pi-hole version 6 or later.

## Prerequisites

Pi-hole has to be version 6 or later. Under *Settings, Web interface/API* an app password can be made; the ordinary password works too, unless two-step login is on. Without a password on the Pi-hole, leave the field empty.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **DNS questions**
- **Blocked**
- **Share blocked** (%)
- **Different addresses**
- **Passed on**
- **Answered from memory**
- **Clients now**
- **Clients ever seen**
- **Addresses on the block lists**

**Switches**

- **Blocking**

## Differences from Home Assistant

Home Assistant's *Pi-hole* also works with version 5, which is no longer developed, and shows whether an update is available. Turning blocking off for a number of minutes is left out: let an automation turn it on again.
