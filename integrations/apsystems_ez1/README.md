# APsystems EZ1

APsystems EZ1 microinverter for balcony solar: power, energy, on or off and highest power.

**In Home Assistant:** [APsystems](https://www.home-assistant.io/integrations/apsystems/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

APsystems EZ1 microinverter for balcony solar.

## Prerequisites

In the APsystems app, connect directly to the inverter and turn on *Local mode* as *Continuous*. At night the inverter is off and the hub says that it does not answer; that is normal.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **APsystems EZ1** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the inverter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Solar power, panel 1 to 2** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.

### Switches

- **On**

### Numbers

- **Highest power**: 30 to 960 W

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *APsystems* integration uses the same interface; its alarms are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **APsystems EZ1** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
