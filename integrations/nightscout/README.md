# Nightscout

Blood sugar from your own Nightscout page: the value now, where it is heading, and how old the reading is.

**In Home Assistant:** [Nightscout](https://www.home-assistant.io/integrations/nightscout/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home and internet, read now and then

## Supported devices

Blood sugar from your own Nightscout page.

## Prerequisites

Make a token in Nightscout under Admin tools, Subjects, with the role *readable*, when the page is not open to all.

**Do not use this for treatment or as an alarm.** The hub can be off, the internet can be down, and a reading can be old.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Nightscout** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as https://example.herokuapp.com**: With `http://` or `https://` in front, and the port if there is one.
- **Access token, if the page asks for one**: Kept on the hub only, and never shown again. Can be left empty.
- **Unit**: The number of the device on Modbus. Change it only when the device has another one. One of: mmol/L, mg/dL. `mmol/L` from the start.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Blood sugar** (mmol/L)
- **Change** (mmol/L)
- **Heading**
- **Measured**
- **Age of the reading** (min)

This integration only reads. Nothing can be changed with it.

## Examples

Show the value on the hub's screen in the kitchen, or get a message when readings stop coming.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same values. The limits for high and low are left out: make an automation with your own.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Nightscout** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
