**In Home Assistant:** [Teslemetry](https://www.home-assistant.io/integrations/teslemetry/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** Internet, read now and then

## Prerequisites

You need an account at teslemetry.com with your car connected, and an access token from its console. Every question costs a little there; every two minutes is a good balance. A sleeping car is not woken.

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

- **Locked**
- **Sentry mode**

**Switches**

- **Charge**
- **Climate**

**Numbers**

- **Charge to**: 50 to 100 %
- **Highest current**: 5 to 16 A

## Differences from Home Assistant

Home Assistant's *Teslemetry* gets the values streamed at once, and has many more, also for Powerwall and Tesla's wall connector. Locking and unlocking is left out on purpose. Tesla's own service, *Tesla Fleet*, needs a public address of your own and is not made.
