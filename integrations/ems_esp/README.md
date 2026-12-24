# EMS-ESP (Bosch, Buderus, Nefit, IVT)

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Tried on a real device:** not yet

## Before you start

You need an EMS-ESP board on the heating's bus, with version 3.7 or later. To change something from the hub, copy the access token of a user from the board's page under *Security*.

## Compared with Home Assistant

Home Assistant gets the same values through MQTT. Here no broker is needed, the board is asked over the home network. Only the values that most people look at are shown; the board's own page has them all.
