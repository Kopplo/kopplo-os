**In Home Assistant:** [Tailscale](https://www.home-assistant.io/integrations/tailscale/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** Internet, read now and then

## Prerequisites

Make an **API access token** at login.tailscale.com under Settings, Keys. This is another key than the one the hub itself joins the network with. It lasts at most 90 days.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Key ends in** (d)
- **Connected devices**
- **Devices**
- **Updates waiting**

**Binary sensors**

- **Connected**: on while connected
- **Update waiting**: on when there is one

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Connected, update and when the key ends. Addresses, routes and how the devices reach each other are left out.
