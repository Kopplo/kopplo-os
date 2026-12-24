**In Home Assistant:** [AirGradient](https://www.home-assistant.io/integrations/airgradient/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

AirGradient ONE and Open Air sensors at home.

## Prerequisites

Firmware 3.1 or later. The hub finds the sensor on the network by itself. To change its settings from here, *Configuration control* on AirGradient's page must not be *cloud*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Carbon dioxide** (ppm)
- **Particles PM1** (µg/m³)
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **VOC index**
- **NOx index**
- **Signal** (dBm)
- **Temperature** (°C)
- **Humidity** (%)

**Numbers**

- **Brightness of the display**: 0 to 100 %
- **Brightness of the light**: 0 to 100 %

**Selects**

- **The light shows**: off, co2, pm

## Differences from Home Assistant

The same values as Home Assistant's *AirGradient*. Calibration, the test of the light, the raw values and updates of its firmware are left out.
