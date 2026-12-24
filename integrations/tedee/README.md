# tedee

tedee smart locks through a tedee bridge at home: locked or not, the door, battery, locking, and unlocking when you allow it.

**In Home Assistant:** [Tedee](https://www.home-assistant.io/integrations/tedee/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Locks and alarms  
**Reached:** At home, read now and then

## Supported devices

tedee smart locks through a tedee bridge at home.

## Prerequisites

Needs a tedee bridge. In the tedee app, open the bridge, Settings, **Local API**: switch it on, choose the token that is sent encrypted, and copy the token here. Unlocking and opening are not allowed until you switch them on in the settings of this integration.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **tedee** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the tedee bridge**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token of the bridge**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 10 to 3600, 20 from the start.
- **Allow the hub to unlock and open**: Off from the start: then the hub can lock but never unlock.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **State**
- **Battery** (%)

### Binary sensors

- **In contact**: on while connected
- **Charging**: on while it charges
- **Door open**: on when open

### Switches

- **Locked**

### Buttons

- **Unlock and open the door**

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

The hub asks the device for new values every 20 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

The same as in Home Assistant: state, door sensor, battery, locking, unlocking, and pulling the latch. The bridge is asked every 20 seconds; Home Assistant also gets told by the bridge at once.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token of the bridge* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **tedee** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
