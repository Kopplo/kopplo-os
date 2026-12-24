# Pi-hole

**In Home Assistant:** [Pi-hole](https://www.home-assistant.io/integrations/pi_hole/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** DNS questions, Blocked, Share blocked (%), Different addresses, Passed on, Answered from memory, Clients now, Clients ever seen, Addresses on the block lists.

**You can change:** Blocking (on and off).

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Pi-hole has to be version 6 or later. Under *Settings, Web interface/API* an app password can be made; the ordinary password works too, unless two-step login is on. Without a password on the Pi-hole, leave the field empty.

## Compared with Home Assistant

Home Assistant's *Pi-hole* also works with version 5, which is no longer developed, and shows whether an update is available. Turning blocking off for a number of minutes is left out: let an automation turn it on again.
