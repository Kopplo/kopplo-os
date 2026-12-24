# AirGradient

AirGradient ONE and Open Air sensors at home: carbon dioxide, particles, temperature, humidity, VOC and NOx.

**In Home Assistant:** [AirGradient](https://www.home-assistant.io/integrations/airgradient/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

AirGradient ONE and Open Air sensors at home.

## Prerequisites

Firmware 3.1 or later. The hub finds the sensor on the network by itself. To change its settings from here, *Configuration control* on AirGradient's page must not be *cloud*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **AirGradient** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the sensor**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Carbon dioxide** (ppm)
- **Particles PM1** (µg/m³)
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **VOC index**
- **NOx index**
- **Signal** (dBm)
- **Temperature** (°C)
- **Humidity** (%)

### Numbers

- **Brightness of the display**: 0 to 100 %
- **Brightness of the light**: 0 to 100 %

### Selects

- **The light shows**: off, co2, pm

## Examples

Cool with solar power, and turn it down when nobody is at home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Fresh air when it is needed

- **When** *Carbon dioxide* is above 1,000 ppm for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 800 ppm

### Dry the bathroom

- **When** *Humidity* is above 65 % for 5 minutes
- **Then** raise the ventilation
- **Afterwards** lower it below 55 %

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values as Home Assistant's *AirGradient*. Calibration, the test of the light, the raw values and updates of its firmware are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **AirGradient** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
