# BSB-Lan (Brötje, Elco, Siemens)

Heating controllers with a BSB-LAN adapter, such as Brötje, Elco, Baxi and Atlantic with Siemens inside: room and hot water, their set temperatures and modes, outside temperature.

**In Home Assistant:** [BSB-LAN](https://www.home-assistant.io/integrations/bsblan/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Heating controllers with a BSB-LAN adapter, such as Brötje, Elco, Baxi and Atlantic with Siemens inside.

## Prerequisites

You need a BSB-LAN adapter on the controller's bus: github.com/fredlcore/BSB-LAN. In its settings, allow writing (*write access: standard*), otherwise it can only be read.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **BSB-Lan (Brötje, Elco, Siemens)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the BSB-LAN adapter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, when it has one**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Passkey, when it has one**: Kept on the hub only, and never shown again. Can be left empty.
- **Heating circuit 2 as well**: Off from the start.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Room temperature** (°C)
- **State**
- **Outside temperature** (°C)
- **Boiler temperature** (°C)
- **Flow temperature** (°C)
- **Hot water** (°C)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.

### Switches

- **Hot water**

### Numbers

- **Set temperature**: 8 to 28 °C
- **Set hot water**: 30 to 65 °C

### Selects

- **Mode**: Automatic, Comfort, Reduced, Protection

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Set hot water*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same main values and controls as Home Assistant's *BSB-LAN*. Time programmes and cooling are not here.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **BSB-Lan (Brötje, Elco, Siemens)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
