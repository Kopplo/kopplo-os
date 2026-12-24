# Tailscale

**In Home Assistant:** [Tailscale](https://www.home-assistant.io/integrations/tailscale/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Connected, Update waiting, Key ends in (d), Connected devices, Devices, Updates waiting.

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Make an **API access token** at login.tailscale.com under Settings, Keys. This is another key than the one the hub itself joins the network with. It lasts at most 90 days.

## Compared with Home Assistant

Connected, update and when the key ends. Addresses, routes and how the devices reach each other are left out.
