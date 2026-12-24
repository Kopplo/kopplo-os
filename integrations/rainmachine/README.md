# RainMachine

RainMachine sprinkler controllers: zones on and off, programs, rain delay and what holds back the watering.

**In Home Assistant:** [RainMachine](https://www.home-assistant.io/integrations/rainmachine/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

RainMachine sprinkler controllers.

## Prerequisites

Use the password of the RainMachine's own page. The hub finds the controller by itself. It is asked directly at home, not through RainMachine's cloud.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **RainMachine** and press **Add**.
3. Devices that the hub finds on the home network are offered by themselves; then the address is filled in.
4. Fill in what is asked for below and save.

### Settings

- **Address of the RainMachine**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password**: Kept on the hub only, and never shown again.
- **Water for (minutes) when a zone is turned on**: From 1 to 240, 10 from the start.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Landscaping, time left** (min)
- **Flower Box, time left** (min)

### Binary sensors

- **Held back by rain delay**
- **Held back by frost**
- **Rain sensor**: on when it is wet

### Switches

- **Landscaping**
- **Flower Box**

### Numbers

- **Rain delay**: 0 to 7 d

### Buttons

- **Stop all watering**
- **Run Morning**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Water where it should not be

- **When** *Rain sensor* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### No watering in the rain

- **When** the rain expected today is more than 5 mm
- **Then** turn off *Landscaping*

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *RainMachine* also has switches that turn programs and zones off for good, the flow meter, frost protection settings and updates of its firmware.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **RainMachine** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
