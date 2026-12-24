# CoolMasterNet

CoolMasterNet and CoolMasterPro bridges for central air conditioning from Daikin, Mitsubishi, LG, Samsung, Toshiba and others: every indoor unit.

**In Home Assistant:** [CoolMasterNet](https://www.home-assistant.io/integrations/coolmaster/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

CoolMasterNet and CoolMasterPro bridges for central air conditioning from Daikin, Mitsubishi, LG, Samsung, Toshiba and others.

## Prerequisites

Switch on the ASCII server in the CoolMaster: `set asciiserver enable`. Give the units names here in the hub.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **CoolMasterNet** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the CoolMaster**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `10102` from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Temperature** (°C)
- **Fault**

### Binary sensors

- **Clean the filter**: on when something is wrong

### Switches

- **On**

### Numbers

- **Wanted temperature**: 10 to 30 °C

### Selects

- **Fan**: Low, Med, High, Top, Auto
- **Mode**: Auto, Cool, Dry, Fan, Heat

## Examples

Cool with solar power, and turn it down when nobody is at home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Cool with the sun

- **When** *Power from the grid* of your meter is below -1,000 W for 5 minutes, and the room is warm
- **Then** turn on *On*
- **Afterwards** turn it off when power is bought

### Told when something is wrong

- **When** *Clean the filter* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values and controls. Choosing the swing and resetting the filter are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **CoolMasterNet** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
