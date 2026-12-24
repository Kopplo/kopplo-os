# Fumis pellet stoves

Pellet stoves with a Fumis WiRCU box (Austroflamm, Haas+Sohn, HETA, Sunday, Blaze King and others): on and off, room temperature, power level, fuel, and what the stove is doing.

**In Home Assistant:** [Fumis](https://www.home-assistant.io/integrations/fumis/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** Internet, read now and then

## Prerequisites

The MAC address and the PIN stand on a label on the WiRCU box or on its manual. The stove must already be connected with the maker's app. Lighting a stove from afar is only wise when it is clean, filled and nobody can leave things in front of it.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Fumis pellet stoves** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **MAC address of the WiRCU box**
- **PIN**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 30 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Room temperature** (°C)
- **Combustion chamber** (°C)
- **Heating power** (kW)
- **Fuel left** (%)
- **Time burning** (h)
- **Time to service** (h)
- **Times lit**
- **Failed starts**
- **Times overheated**
- **Fault code**

### Binary sensors

- **Fault**: on when something is wrong
- **Notice**: on when something is wrong

### Switches

- **On**
- **Saving mode**
- **Week timer**

### Numbers

- **Set temperature**: 10 to 35 °C
- **Power level**: 1 to 5

## Examples

Lower the heating in the expensive hours, or while you are away.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save in the expensive hours

- **When** the electricity price is among the most expensive hours
- **Then** lower *Set temperature* a little
- **Afterwards** set it back

### Told when something is wrong

- **When** *Fault* turns on
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

## Data updates

The hub asks the service for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Most of what Home Assistant offers: on and off, temperatures, power level, saving mode, week timer, fuel, faults and counters. A delayed start or stop and setting the clock are left out; use an automation instead.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *PIN* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Fumis pellet stoves** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
