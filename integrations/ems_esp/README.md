# EMS-ESP (Bosch, Buderus, Nefit, IVT)

Boilers, heat pumps and thermostats from Bosch, Buderus, IVT, Junkers, Nefit and Worcester through the EMS-ESP board.

**In Home Assistant:** [MQTT](https://www.home-assistant.io/integrations/mqtt/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Prerequisites

You need an EMS-ESP board on the heating's bus, with version 3.7 or later. To change something from the hub, copy the access token of a user from the board's page under *Security*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **EMS-ESP (Bosch, Buderus, Nefit, IVT)** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the EMS-ESP**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Access token, needed to change something**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Outdoor** (°C)
- **Supply line** (°C)
- **Return** (°C)
- **Supply line, wanted** (°C)
- **Hot water** (°C)
- **Burner** (%)
- **The heat pump does**
- **Power** (W)
- **Electricity in total** (kWh). It counts up, for the use of a day or a month.
- **Heat in total** (kWh). It counts up, for the use of a day or a month.
- **Water pressure** (bar)
- **Service code**
- **Room** (°C)

### Binary sensors

- **Heating**
- **Making hot water**

### Numbers

- **Hot water, wanted**: 30 to 65 °C
- **Room, wanted**: 5 to 30 °C

### Selects

- **Mode**: off, manual, auto

## Examples

Heat the water when electricity is cheapest, and lower the heating while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Hot water when electricity is cheap

- **When** the electricity price is among the cheapest hours
- **Then** raise or turn on *Hot water, wanted*
- **Afterwards** set it back

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Hot water, wanted* a little
- **Afterwards** set it back

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant gets the same values through MQTT. Here no broker is needed, the board is asked over the home network. Only the values that most people look at are shown; the board's own page has them all.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **EMS-ESP (Bosch, Buderus, Nefit, IVT)** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
