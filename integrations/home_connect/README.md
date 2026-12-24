# Home Connect (Bosch, Siemens, Neff, Gaggenau)

Appliances with Home Connect: state, door, program and time left, and settings such as power, child lock, fridge temperature and lighting.

**In Home Assistant:** [Home Connect](https://www.home-assistant.io/integrations/home_connect/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a free account at developer.home-connect.com and register an application with *Device Flow*.
2. Write its client ID and secret here.
3. The hub then shows an address and a code. Open the address on your phone, sign in with your Home Connect account and approve.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Home Connect (Bosch, Siemens, Neff, Gaggenau)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Client ID**
- **Client secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Program**
- **Time left** (min)
- **Progress** (%)

### Binary sensors

- **In contact**: on while connected
- **Remote start allowed**
- **Door**: on when open
- **Door, fridge**: on when open

### Switches

- **Super mode, freezer**
- **Super mode, fridge**
- **Child lock**
- **Ambient light**
- **Power**

### Numbers

- **Set temperature, fridge**: 2 to 8 °C
- **Brightness of the ambient light**: 10 to 100 %

## Examples

Get a message when the machine is ready.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Home Connect* gets changes at once and can also choose, set up and start programs. Home Connect allows a thousand questions a day, so the hub asks every ten minutes, and for the program only while something runs. Ovens and hobs are only read.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *Client secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Home Connect (Bosch, Siemens, Neff, Gaggenau)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
