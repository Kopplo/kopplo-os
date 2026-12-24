**In Home Assistant:** [Generic hygrostat](https://www.home-assistant.io/integrations/generic_hygrostat/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** On the hub, worked out there

## Prerequisites

You need a humidity and something to turn on and off, such as a bathroom fan on a relay. For one more room, press **Add another** on its card.

## Supported functionality

**Sensors**

- **Humidity now** (%)

**Binary sensors**

- **Drying**: on while it runs

**Switches**

- **Control on**

**Numbers**

- **Wanted humidity**: 20 to 90 %

## Differences from Home Assistant

The same way of working. The longest time on is extra, so that a fan does not run all summer; after it, the shortest time off counts before it starts again. Away is left out.
