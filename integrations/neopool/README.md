# NeoPool (Hayward, Sugar Valley)

Pool controls with NeoPool electronics, sold as Hidrolife, Aquascenic, Oxilife, Bionet, Hidroniser, UVScenic, Station, Brilix, Bayrol and Hayward: pH, redox, chlorine, temperature, salt electrolysis and filtration.

**In Home Assistant:** [NeoPool](https://www.home-assistant.io/integrations/neopool/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Garden and pool  
**Reached:** At home, read now and then

## Supported devices

Pool controls with NeoPool electronics, sold as Hidrolife, Aquascenic, Oxilife, Bionet, Hidroniser, UVScenic, Station, Brilix, Bayrol and Hayward.

## Prerequisites

The control needs an adapter from RS485 to the network on its connector *WIFI* or *EXTERN*, 19200 bits a second, one stop bit, number 1. An adapter that passes on the bytes as they are also works: turn on that setting.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NeoPool (Hayward, Sugar Valley)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the pool control**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Connected through an RS485 adapter that passes on Modbus RTU**: Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP). Off from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Electrolysis** (%)
- **PH**
- **Redox** (mV)
- **Chlorine** (ppm)
- **Conductivity** (%)
- **Water temperature** (°C)
- **Voltage of the cell** (V)
- **Mode of the filtration**
- **Hours of the cell** (h)

### Binary sensors

- **Filtration runs**: on while it runs

### Switches

- **Filtration, by hand**

## Examples

Leave out the watering when rain is on its way, or send the mower home.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### No watering in the rain

- **When** the rain expected today is more than 5 mm
- **Then** turn off *Filtration, by hand*

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same registers as Home Assistant's *NeoPool*, which has many more: set points, the timers, the relays, light and every alarm. The switch here only works while the filtration is in the mode *By hand*; the mode is chosen on the control itself. A chlorine or conductivity of 0 usually means that there is no such probe.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NeoPool (Hayward, Sugar Valley)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
