# myUplink

Heat pumps from NIBE, Contura, Høiax and others that are connected to myUplink: temperatures, compressor, energy and alarms, and control of heating, hot water and ventilation. Some makers want a subscription for control.

**In Home Assistant:** [myUplink](https://www.home-assistant.io/integrations/myuplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

1. Make an application at dev.myuplink.com; the callback address can be anything. Copy its client identifier and secret.
2. Control needs a subscription at some makers, for example NIBE's *Premium Manage*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **myUplink** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Client identifier, made at dev.myuplink.com**
- **Client secret**: Kept on the hub only, and never shown again.
- **Which heat pump, when you have more than one**: From 1 to 10, 1 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Current outd temp (BT1)** (°C)
- **Hot water top (BT7)** (°C)
- **Hot water charging (BT6)** (°C)
- **Status compressor**
- **Degree minutes**
- **Fan mode** (%)

### Binary sensors

- **Alarm**: on when something is wrong
- **Connected to myUplink**: on while connected

### Switches

- **Temporary lux**

### Numbers

- **Heating offset climate system 1**: -10 to 10
- **Room sensor set point value**: 5 to 30 °C

### Selects

- **Hot water demand**: Small, Medium, Large

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Heating offset climate system 1* a little
- **Afterwards** set it back

### Told when something is wrong

- **When** *Alarm* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values at a pace that suits it. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same cloud service as Home Assistant's *myUplink* integration. Home Assistant shows every point the heat pump has, often hundreds; this one picks those that matter in daily life. A NIBE S-series pump is better read at home, with the integration *NIBE S series*.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Client secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **myUplink** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
