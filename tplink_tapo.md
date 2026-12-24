**In Home Assistant:** [TP-Link Smart Home](https://www.home-assistant.io/integrations/tplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Tapo plugs, power strips, lamps, light strips and the hub with its sensors, at home.

## Prerequisites

Set the device up in the Tapo app and give it a fixed address in the router. The integration needs the e-mail and the password of the TP-Link account, which stay in the hub; nothing is sent to TP-Link. In newer versions of the app, switch on **Me, Third-Party Services, Third-Party Compatibility**, or the device refuses. For Kasa devices use the integration TP-Link Kasa.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Signal** (dBm)
- **Power** (W)
- **Energy today** (kWh)
- **Energy this month** (kWh)
- **Temperature** (°C)
- **Humidity** (%)
- **Battery** (%)

**Binary sensors**

- **Too hot**: on when something is wrong
- **Open**: on when open
- **Battery low**: on when it is low

**Switches**

- **On**

**Numbers**

- **Brightness**: 1 to 100 %
- **Colour temperature**: 2500 to 6500 K
- **Colour**: 0 to 359 °
- **Strength of the colour**: 0 to 100 %
- **Set temperature**: 5 to 30 °C

## Differences from Home Assistant

Plugs, strips, lamps, the hub and its sensors and radiator knobs work as in Home Assistant's TP-Link integration. Left out are cameras, vacuums, light effects, wall dimmers' fine settings and updates of the devices.
