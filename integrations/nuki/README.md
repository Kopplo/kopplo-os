# Nuki

Nuki smart locks and openers through a Nuki Bridge at home: locked or not, the door, battery, locking, and unlocking when you allow it.

**In Home Assistant:** [Nuki Bridge](https://www.home-assistant.io/integrations/nuki/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** At home, read now and then

## Supported devices

Nuki smart locks and openers through a Nuki Bridge at home.

## Prerequisites

Needs a Nuki Bridge, or the bridge that is built in a smart lock and switched on for developers. In the Nuki app, open the bridge and switch on **HTTP API**; note the address, the port and the token. Unlocking and opening are not allowed until you switch them on in the settings of this integration. Think about who can reach the hub first.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Nuki** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the Nuki Bridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Port**: Change it only when the device or the program uses another one. `8080` from the start.
- **Token of the bridge**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 30 from the start.
- **Allow the hub to unlock and open**: Off from the start: then the hub can lock but never unlock.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Battery** (%)

### Binary sensors

- **Door open**: on when open
- **Motor stuck**: on when something is wrong
- **Battery low**: on when it is low

### Switches

- **Locked**
- **Ring to open**

### Buttons

- **Unlock and open the door**
- **Open the door**

## Examples

Lower the heating and turn off the lights when the house is locked.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Left open

- **When** *Door open* has been on for 10 minutes
- **Then** send a message to your phone, with an integration such as *ntfy* or *Telegram*

### All off when you leave

- **When** *State* shows that the home is locked
- **Then** turn off the lights and lower the heating

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Locks and openers as in Home Assistant: state, door sensor, battery, locking, unlocking and opening. The bridge is asked every half minute; Home Assistant also gets told by the bridge at once. Ringing at the door as an event is left out. Newer locks can also be reached by MQTT.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token of the bridge* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Nuki** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
