# OpenDTU (Hoymiles)

Hoymiles, TSUN and Solenso microinverters through an OpenDTU: solar power and energy, in total and for each inverter.

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Hoymiles, TSUN and Solenso microinverters through an OpenDTU.

## Prerequisites

Set up the inverters in the OpenDTU first. If you have turned off reading without a login there, fill in the password.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **OpenDTU (Hoymiles)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the OpenDTU**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password, if reading is not open to everyone**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Limit** (%)

### Binary sensors

- **In contact**: on while connected
- **Producing**: on when there is power

This integration only reads. Nothing can be changed with it.

## Examples

Compare the days in the history, and start something when the sun shines.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

In Home Assistant an OpenDTU is connected through MQTT and shows itself there; with a broker at home the integration *MQTT* does the same here, with more values. This one needs no broker. Limiting the inverters is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **OpenDTU (Hoymiles)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
