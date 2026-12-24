# PrusaLink

Prusa 3D printers with PrusaLink (MK4, MINI, XL, CORE One and others): temperatures, progress, time left, and pause, resume and stop.

**In Home Assistant:** [PrusaLink](https://www.home-assistant.io/integrations/prusalink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** At home, read now and then

## Supported devices

Prusa 3D printers with PrusaLink (MK4, MINI, XL, CORE One and others).

## Prerequisites

On the printer's screen: *Settings, Network, PrusaLink*. There are the address, the user name (usually `maker`) and the password.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **PrusaLink** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the printer**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name**: The one you sign in with. `maker` from the start.
- **Password**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 20 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Status**
- **Nozzle** (°C)
- **Nozzle, wanted** (°C)
- **Bed** (°C)
- **Bed, wanted** (°C)
- **Speed** (%)
- **Flow** (%)
- **Height** (mm)
- **Fan of the nozzle** (rpm)
- **Fan of the print** (rpm)
- **Progress** (%)
- **Time left** (min)

### Binary sensors

- **Printing**: on while it runs

### Buttons

- **Pause**
- **Continue**
- **Stop the print**

## Examples

Get a message when the machine is ready.

## Data updates

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same source as Home Assistant's *PrusaLink*. The picture of the print, the file name and the state of the printer's connection to Prusa's cloud are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Password* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **PrusaLink** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
