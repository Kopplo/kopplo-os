# AI on the edge (meter camera)

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Meter reading (m³), Change per minute (m³/min), Read well.

It only reads; nothing can be changed.

**An idea:** Get a message when water runs that should not.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

The camera has to be set up and read the numbers right on its own page first (github.com/jomjol/AI-on-the-edge-device). Give it a fixed address in the router.

## Compared with Home Assistant

In Home Assistant the camera is usually connected through MQTT and announces itself. With a broker at home the integration *MQTT* does the same here; this one needs none.
