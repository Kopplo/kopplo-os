# Daikin (air heat pump)

Air heat pumps from Daikin with the older Wi-Fi adapter (BRP069 and similar with firmware 1.x): temperatures, and control of mode, temperature and fan, directly over the home network.

**In Home Assistant:** [Daikin AC](https://www.home-assistant.io/integrations/daikin/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Air heat pumps from Daikin with the older Wi-Fi adapter (BRP069 and similar with firmware 1.x).

## Prerequisites

1. For the older Wi-Fi adapters BRP069A and BRP069B with firmware 1.x. Newer adapters with firmware 2.8 or later, and those that only work with the Onecta app, have another interface and are not covered.
2. Give the adapter a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Daikin** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Addresses, with commas between them (at most 6)**
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Indoor temperature** (°C)
- **Outdoor temperature** (°C)
- **Compressor** (Hz)

### Switches

- **On**

### Numbers

- **Set temperature**: 10 to 32 °C

### Selects

- **Mode**: Automatic, Heating, Cooling, Drying, Fan
- **Fan**: Automatic, Silent, 1, 2, 3, 4, 5

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Mode* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same local interface as Home Assistant's *Daikin* integration uses for these adapters: on and off, mode, temperature and fan. The special modes (Powerful, Econo, streamer), adapters with a password and zones are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Daikin** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
