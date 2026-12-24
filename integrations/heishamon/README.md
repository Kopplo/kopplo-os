# HeishaMon (Panasonic Aquarea)

Panasonic Aquarea heat pumps with the HeishaMon board: temperatures, power, mode, heat, hot water and quiet mode.

**In Home Assistant:** [heishamon-homeassistant](https://github.com/kamaradclimber/heishamon-homeassistant), from the community  
**Compared with:** version 2.16.5 (`d7942d6`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Panasonic Aquarea heat pumps with the HeishaMon board.

## Prerequisites

You need the HeishaMon board (open source) in the heat pump. Its page must be reachable without a password.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **HeishaMon (Panasonic Aquarea)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the HeishaMon**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor** (°C)
- **Return** (°C)
- **Supply line** (°C)
- **Supply line, wanted** (°C)
- **Hot water** (°C)
- **Zone 1** (°C)
- **Compressor** (Hz)
- **Water flow** (L/min)
- **Running time** (h)
- **Starts**
- **Fault**
- **Power** (W)
- **Heat power** (W)

### Binary sensors

- **Defrosting**

### Switches

- **On**
- **Make hot water now**

### Numbers

- **Hot water, wanted**: 40 to 65 °C
- **Heating curve, shift**: -5 to 5 K

### Selects

- **Mode**: Heat, Cool, Automatic, Hot water, Heat and hot water, Cool and hot water, Automatic and hot water
- **Quiet mode**: Off, Quiet, Quieter, Quietest

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, wanted*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Mode* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The community integration *HeishaMon* reads the same values through MQTT; here no MQTT broker is needed, the board is asked over the home network. The curves, zone 2 and the settings for the installer are left out: change them on the board's own page.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **HeishaMon (Panasonic Aquarea)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
