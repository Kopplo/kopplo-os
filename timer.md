**In Home Assistant:** [Timer](https://www.home-assistant.io/integrations/timer/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Helpers  
**Reached:** On the hub, worked out there

## Prerequisites

In an automation, turn on *Running* to start it, and let another automation start when *Running* becomes off. Without a value to start by itself, only you and automations start it. It goes on through a restart of the hub.

## Supported functionality

**Sensors**

- **Left** (min)
- **Ends**
- **Finished last**

**Switches**

- **Running**

**Numbers**

- **Length**: 1 to 1440 min

## Differences from Home Assistant

The same as the *Timer* helper, and it can also start by itself. A pause is left out.
