**In Home Assistant:** [LG ThinQ](https://www.home-assistant.io/integrations/lg_thinq/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

Sign in at connect-pat.lgthinq.com with your LG account and make a personal access token. Tick the boxes for viewing the devices, their state, and controlling them.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Number of washes**
- **State**
- **Time left** (min)
- **Used time**
- **Filter lifetime**
- **Temperature** (°C)
- **Humidity** (%)
- **Total pollution**
- **PM1** (µg/m³)
- **PM10** (µg/m³)
- **PM2.5** (µg/m³)

**Binary sensors**

- **In contact**: on while connected
- **Remote control allowed**

**Switches**

- **Rotate left right**
- **Rotate up down**
- **Power save enabled**
- **On**

**Numbers**

- **Set temperature**: 18 to 30 °C
- **Set humidity**: 30 to 70 %

**Selects**

- **Mode**: Air clean, Cool, Air dry
- **Fan**: Low, Mid, High, Auto
- **Monitoring enabled**: On working, Always

## Differences from Home Assistant

Built on LG's own open service, as Home Assistant's *LG ThinQ*. Each appliance tells LG what it can do, and that is what you see here. Home Assistant gets changes at once and shows energy use; here the hub asks every minute. Ovens, hobs and timers are only read, for safety.
