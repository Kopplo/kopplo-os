# Goal Zero Yeti

Portable power stations from Goal Zero with Wi-Fi: charge, power in and out, time left, and the outlets.

**In Home Assistant:** [Goal Zero Yeti](https://www.home-assistant.io/integrations/goalzero/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Portable power stations from Goal Zero with Wi-Fi.

## Prerequisites

Connect the Yeti to your Wi-Fi with Goal Zero's app first, and give it a fixed address in your router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Goal Zero Yeti** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Yeti**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Charge** (%)
- **Power in** (W)
- **Power out** (W)
- **Current in** (A)
- **Current out** (A)
- **Energy out** (Wh)
- **Energy stored** (Wh)
- **Voltage** (V)
- **Temperature** (°C)
- **Wi-Fi signal** (dBm)

### Binary sensors

- **Charging**: on while it charges

### Switches

- **12 V outlet**
- **USB outlets**
- **Mains outlet**

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Charge* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Told when a battery runs low

- **When** *Charge* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and outlets. The light of its display is left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Goal Zero Yeti** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
