**In Home Assistant:** [Energy](https://www.home-assistant.io/integrations/energy/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Energy  
**Reached:** On the hub, worked out there

## Prerequisites

First add an integration with electricity prices, and one with a meter in kWh. If the price is without taxes and grid fees, write those as fees per kWh.

## Supported functionality

**Sensors**

- **Today** (kr)
- **Yesterday** (kr)
- **This month** (kr)
- **Last month** (kr)
- **Since it was added** (kr)
- **Mean price this month** (kr/kWh)

## Differences from Home Assistant

Home Assistant works this out inside its Energy page. Here it is a value like any other, which can be shown, recorded and used in automations. Fixed fees per month are not counted.
