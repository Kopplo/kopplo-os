# KNX

Lights, blinds, temperatures and meters on a KNX bus, through a KNX IP interface or router on the home network. The bus tells every change by itself.

**In Home Assistant:** [KNX](https://www.home-assistant.io/integrations/knx/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. You need a KNX IP interface or router. An interface has few places, and the hub takes one.
2. Have the list of group addresses from ETS at hand. KNX Secure is not supported.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **KNX** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the KNX IP interface**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Group address, kind and name, with commas between them, such as: 1/0/1 switch Kitchen, 1/0/2+1/1/2 dim Hall, 3/0/1 temperature Bedroom. With + comes the address that tells the state. Kinds: switch, on, dim, percent, blind, temperature, setpoint, humidity, lux, wind, power, energy, energy_kwh, current, voltage, count**
- **Port**: Change it only when the device or the program uses another one. `3671` from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Bedroom** (°C)
- **Boiler** (W)
- **Boiler energy** (kWh). It counts up, for the use of a day or a month.
- **Terrace** (lx)

### Binary sensors

- **Doorbell**

### Switches

- **Kitchen**

### Numbers

- **Hall**: 0 to 100 %
- **Bedroom target**: 5 to 35 °C

### Selects

- **Living room**: Open, Close

## Data updates

The hub asks the device for new values at a pace that suits it. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same tunnelling as Home Assistant's *KNX* integration, but the group addresses are written in one line instead of YAML. The common kinds are covered: switch, dim, percent, blind, temperatures, meters. Climate as one device, scenes, colours, exposing the hub's values to the bus and KNX Secure are left out.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **KNX** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
