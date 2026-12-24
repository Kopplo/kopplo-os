**In Home Assistant:** [Liebherr](https://www.home-assistant.io/integrations/liebherr/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

The appliance needs a SmartDeviceBox and must be in the SmartDevice app. In the app: *Settings, Beta features*, switch on the HomeAPI and copy the key.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature, top** (°C)

**Switches**

- **SuperFrost, bottom**

**Numbers**

- **Set temperature, top**: 2 to 8 °C
- **Presentation light**: 0 to 5

**Selects**

- **Ice maker, bottom**: Off, On, Max ice

## Differences from Home Assistant

The same service as Home Assistant's *Liebherr*, with the same controls. Opening the door by itself (AutoDoor) is left out.
