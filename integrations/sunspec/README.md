# SunSpec

Inverters, meters and batteries that follow the SunSpec standard, which many makes do: SolarEdge, Fronius, SMA, Kaco, Sunny and others. Modbus over the home network, reads only. Switch Modbus TCP on in the inverter first.

**In Home Assistant:** [ha-sunspec](https://github.com/CJNE/ha-sunspec), from the community  
**Compared with:** version 0.2.1 (`17dfe2a`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Inverters, meters and batteries that follow the SunSpec standard, which many makes do.

## Prerequisites

1. Switch on Modbus TCP in the inverter: on SolarEdge in SetApp, on Fronius on its web page with the type *SunSpec*, on SMA in its settings.
2. The unit number is often 1, on SMA 126. A Fronius meter is often 200 or 240.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **SunSpec** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the inverter**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `502` from the start.
- **Modbus unit, or several with commas between them (a Fronius meter is often 200 or 240)**: `1` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Current** (A)
- **Voltage L1** (V)
- **Voltage L2** (V)
- **Voltage L3** (V)
- **Frequency** (Hz)
- **Solar power** (W)
- **Solar voltage** (V)
- **Temperature** (°C)
- **State**
- **String 1 to 2** (W)
- **Battery** (%)
- **Battery state**
- **Meter power** (W)
- **Meter power L1** (W)
- **Meter power L2** (W)
- **Meter power L3** (W)
- **Exported** (kWh)
- **Imported** (kWh)

This integration only reads. Nothing can be changed with it.

## Examples

Start the car charger or the water heater when the sun gives more than the house needs.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Run something on the sun

- **When** *Battery* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

### Told when a battery runs low

- **When** *Battery* is below 15 %
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the device for new values at a pace that suits it. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *SunSpec* reads the same standard. The hub finds out by itself which parts the device has: inverter, strings, meters and battery. Reading only.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **SunSpec** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
