**In Home Assistant:** no counterpart  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Prerequisites

In Home Assistant, open your profile, *Security*, and make a *Long-lived access token*. Find the entity IDs under *Developer tools*, *States*, and type those you want, such as `sensor.outdoor_temperature, switch.pump`. At most 30.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Temperature** (°C)

**Binary sensors**

- **Door**: on when open

**Switches**

- **Pump**

**Numbers**

- **Wanted temperature**: 7 to 30 °C
- **Goal**: 0 to 10

**Selects**

- **House**: Home, Away

## Differences from Home Assistant

For homes with both: the hub can use what only Home Assistant can reach, such as Zigbee devices or an integration that the hub lacks. The other way round, Home Assistant can read the hub through its API. It uses HTTP at home; with HTTPS on Home Assistant, use its address without it.
