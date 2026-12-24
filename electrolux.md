**In Home Assistant:** [Electrolux](https://www.home-assistant.io/integrations/electrolux/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at developer.electrolux.one with the account of your Electrolux or AEG app.
2. Make an API key there.
3. Press *Generate token* and copy the **refresh token**. The hub renews it by itself after that.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Temperature** (°C)
- **Filter**
- **Alerts**
- **Phase**
- **Door**
- **Remote control**
- **Time left** (min)
- **Worked in total** (h)
- **Number of programs**
- **Water hardness**
- **PM2.5** (µg/m³)
- **State, fridge**
- **Door, fridge**
- **State, freezer**
- **Door, freezer**

**Binary sensors**

- **In contact**: on while connected
- **Clean air**

**Switches**

- **Sleep mode**
- **On**
- **Child lock**
- **Lights on it**
- **Holiday mode**
- **Energy saving**
- **Fast cooling, fridge**
- **Fast cooling, freezer**

**Numbers**

- **Set temperature**: 15.56 to 32.22 °C
- **Fan speed**: 1 to 3
- **Set temperature, fridge**: 1 to 8 °C
- **Set temperature, freezer**: -24 to -16 °C

**Selects**

- **Mode**: Cool, Eco, Fanonly, Off
- **Fan**: Auto, High, Low, Middle
- **Sound when done**: No sound, Short sound

## Differences from Home Assistant

Built on the brand's own open service, as Home Assistant's *Electrolux*. That one gets changes at once, can start programs and has robot vacuums with maps. Here the hub asks every two minutes. Ovens and hobs are only read, for safety.
