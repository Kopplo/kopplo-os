# HomeWizard

P1 meter, kWh meter, water meter and energy socket from HomeWizard, read directly over the home network. The socket can be switched on and off. Turn on "Local API" in the HomeWizard app first.

**In Home Assistant:** [HomeWizard](https://www.home-assistant.io/integrations/homewizard/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Meters  
**Reached:** At home, read now and then

## Prerequisites

Switch on *Local API* for each device in the HomeWizard app.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **HomeWizard** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the meter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 10 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy bought** (kWh). It counts up, for the use of a day or a month.
- **Energy sold** (kWh). It counts up, for the use of a day or a month.
- **Highest power this month** (W)
- **Power, phase 1** (W)
- **Current, phase 1** (A)
- **Voltage, phase 1** (V)

### Switches

- **Socket on**
- **Locked on**

### Numbers

- **Status light**: 0 to 100 %

## Examples

Keep the house below its main fuse, and use what the sun gives instead of selling it.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Look after the main fuse

- **When** *Current, phase 1* is above 16 A for 30 seconds
- **Then** lower the car charger or turn off the water heater
- **Afterwards** turn it on again when there is room

### Notice what uses much

- **When** *Power* is above 8,000 W for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 10 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local interface (version 1) as Home Assistant's *HomeWizard* integration: the P1, kWh and water meters and the energy socket with its lamp and lock, and how full a battery is when the device tells it over version 1. The newer, encrypted version 2 is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **HomeWizard** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
