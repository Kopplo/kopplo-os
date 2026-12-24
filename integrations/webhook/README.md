# Webhook

**In Home Assistant:** [Webhook](https://www.home-assistant.io/integrations/webhook/)  
**Tried on a real device:** not yet

## Before you start

1. Add the integration, then copy its address into the device or script that shall call it.
2. The address is a secret: who has it can send values.

## Compared with Home Assistant

Home Assistant's *Webhook* trigger starts an automation. Here a call becomes values, such as `{"temperature": 21.5}` or `?door=1`, which automations and the history then use like any other value.
