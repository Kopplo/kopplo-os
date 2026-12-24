# ebusd (Vaillant, Wolf, Kromschröder)

Boilers, heat pumps and ventilation on an eBUS, such as Vaillant and Wolf, through an ebusd that you run: every value it knows, and the numbers you want to change.

**In Home Assistant:** [ebusd](https://www.home-assistant.io/integrations/ebusd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Boilers, heat pumps and ventilation on an eBUS, such as Vaillant and Wolf, through an ebusd that you run.

## Prerequisites

You need an eBUS adapter and a running *ebusd* (ebusd.eu) with its HTTP service: start it with *--httpport=8889*. Changes go to its command port, 8888. Many values come at once; name the circuits or values that you want when you know them.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **ebusd (Vaillant, Wolf, Kromschröder)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of ebusd, with the port of its HTTP service**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Circuits, with commas between, such as bai,700**: Can be left empty.
- **Only these values, with commas between**: Can be left empty.
- **Numbers to be changed, as circuit.name:lowest:highest**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 20 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **WaterPressure** (bar)

### Binary sensors

- **Signal on the bus**: on while connected

### Numbers

- **FlowTemp**: 20 to 70 °C

## Examples

Lower the heating in the expensive hours, or while you are away.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *ebusd* has a fixed list for some Vaillant controllers. Here everything that ebusd knows is read.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **ebusd (Vaillant, Wolf, Kromschröder)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
