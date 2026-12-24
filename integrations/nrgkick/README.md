# NRGkick

The NRGkick charging cable (second generation): power, current and energy, and set the current, pause, phases and a limit in kWh.

**In Home Assistant:** [NRGkick](https://www.home-assistant.io/integrations/nrgkick/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Car chargers  
**Reached:** At home, read now and then

## Supported devices

The NRGkick charging cable (second generation).

## Prerequisites

In the NRGkick app: *Extended, Local API*, switch on JSON, and the login if you want one. Give it a fixed address in the router.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NRGkick** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the NRGkick**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **User name, when it has one**: The one you sign in with. Can be left empty.
- **Password**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 5 to 3600, 15 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Power** (W)
- **Energy this time** (kWh)
- **Energy in total** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)
- **Current L1** (A)
- **Current L2** (A)
- **Current L3** (A)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Temperature of the box** (°C)

### Switches

- **Charge**

### Numbers

- **Charge with at most**: 6 to 32 A
- **Stop after, 0 is never**: 0 to 100 kWh

### Selects

- **Phases**: 1, 2, 3

## Examples

Let an automation start charging when electricity is cheap, or when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Charge when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** turn on *Charge*
- **Afterwards** turn it off

## Data updates

The hub asks the device for new values every 15 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same service and controls as Home Assistant's *NRGkick*, which has more values such as the mobile network and each connector's temperature.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NRGkick** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
