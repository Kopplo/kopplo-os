**In Home Assistant:** [Tessie](https://www.home-assistant.io/integrations/tessie/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

You need a subscription at tessie.com with your car connected. Make an access token at dash.tessie.com under *Settings, API*. Reading does not wake the car.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Range** (km)
- **Charging**
- **Charging power** (kW)
- **Energy this time** (kWh)
- **Charging current** (A)
- **Voltage** (V)
- **Time until full** (min)
- **Temperature inside** (°C)
- **Temperature outside** (°C)
- **Driven in total** (km)
- **Tyre, front left** (bar)
- **Tyre, front right** (bar)
- **Tyre, rear left** (bar)
- **Tyre, rear right** (bar)

**Binary sensors**

- **Awake**: on while connected
- **Locked**
- **Sentry mode**

**Switches**

- **Charge**
- **Climate**

**Numbers**

- **Charge to**: 50 to 100 %
- **Highest current**: 5 to 32 A

## Differences from Home Assistant

Home Assistant's *Tessie* has about a hundred values and buttons more, such as seats, windows, boot, navigation and the Powerwall. Locking and unlocking the car is left out on purpose.
