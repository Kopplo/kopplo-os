# Webhook

**In Home Assistant:** [Webhook](https://www.home-assistant.io/integrations/webhook/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Door, Temperature (°C), Air humidity, Calls, Note, Battery (%).

It only reads; nothing can be changed.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Add the integration, then copy its address into the device or script that shall call it.
2. The address is a secret: who has it can send values.

## Compared with Home Assistant

Home Assistant's *Webhook* trigger starts an automation. Here a call becomes values, such as `{"temperature": 21.5}` or `?door=1`, which automations and the history then use like any other value.
