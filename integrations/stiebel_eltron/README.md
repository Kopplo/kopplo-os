# Stiebel Eltron and Tecalor

Stiebel Eltron and Tecalor heat pumps with WPM controller through the ISG gateway: temperatures, energy, mode and hot water.

**In Home Assistant:** [STIEBEL ELTRON](https://www.home-assistant.io/integrations/stiebel_eltron/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Stiebel Eltron and Tecalor heat pumps with WPM controller through the ISG gateway.

## Prerequisites

You need the maker's gateway *ISG web* or *ISG plus* with the Modbus software. Enter the gateway's address. This is for heat pumps with a WPM controller; the ventilation units LWZ have other registers.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Stiebel Eltron and Tecalor** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the heat pump**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Modbus number of the device**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 255, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Humidity** (%)
- **Outdoor** (°C)
- **Heating circuit** (°C)
- **Heating circuit, wanted** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Buffer tank** (°C)
- **Hot water** (°C)
- **Heat source** (°C)
- **Heat for heating today** (kWh)
- **Heat for heating in total** (kWh). It counts up, for the use of a day or a month.
- **Heat for hot water in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for heating today** (kWh)
- **Electricity for heating in total** (kWh). It counts up, for the use of a day or a month.
- **Electricity for hot water in total** (kWh). It counts up, for the use of a day or a month.

### Binary sensors

- **Fault**

### Numbers

- **Room temperature, comfort**: 5 to 30 °C
- **Room temperature, eco**: 5 to 30 °C
- **Hot water, comfort**: 10 to 60 °C
- **Hot water, eco**: 10 to 60 °C

### Selects

- **Mode**: Emergency, Standby, Program, Comfort, Eco, Only hot water

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, comfort*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Mode* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *STIEBEL ELTRON* integration covers the LWZ, and the community's *Stiebel Eltron ISG* both. This one covers WPM, one heating circuit and the first heat pump, and leaves out SG Ready and cooling. Change settings with care: a heat pump answers slowly, and small steps are best.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Stiebel Eltron and Tecalor** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
