# Sonoff in DIY mode

Sonoff switches and dimmers in DIY mode, over the home network without a cloud: Basic R3, Mini R2 and R4, RF R3, Duo and others.

**In Home Assistant:** [SonoffLAN](https://github.com/AlexxIT/SonoffLAN), from the community  
**Compared with:** version 3.13.3 (`5f376c2`)  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

Sonoff switches and dimmers in DIY mode, over the home network without a cloud.

## Prerequisites

Put the Sonoff in DIY mode: hold its button for 5 seconds so that the light blinks, hold it 5 seconds more, connect to its Wi-Fi *ITEAD-...* and give it yours. A Sonoff in DIY mode leaves the eWeLink app.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Sonoff in DIY mode** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Sonoff**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Wi-Fi signal** (dBm)

### Switches

- **On**
- **Outlet 1 to 2**

## Examples

Turn things on by time, price or another value.

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration. The community's *SonoffLAN* also reaches devices that stay in eWeLink; this one is for the maker's own DIY mode, which needs neither cloud nor keys. Sonoffs with Tasmota or ESPHome use the integrations *Tasmota* and *ESPHome*, and those with Zigbee need a bridge, see *MQTT*.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Sonoff in DIY mode** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
