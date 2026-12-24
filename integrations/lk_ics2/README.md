# LK Systems ICS.2 (floor heating)

Every room of LK Systems ICS.2 by floor: its temperature, whether it is being heated, and the temperature it should have, directly over the home network.

**In Home Assistant:** no counterpart  
**Tried on a real device:** ICS.2 with eleven rooms  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Every room of LK Systems ICS.2 by floor.

## Prerequisites

1. Connect the ICS.2 unit to the home network and give it a fixed address.
2. Use the same password as on the unit's own web page.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **LK floor heating** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the ICS.2 unit**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Password of its web page**: Kept on the hub only, and never shown again. Can be left empty.
- **Read every (seconds)**: How often the values are read. From 60 to 3600, 300 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Average room temperature** (°C)
- **Rooms that are being heated**
- **Temperature** (°C)

### Binary sensors

- **Heating**: on when it is too hot

### Numbers

- **Set to**: 5 to 35 °C

## Examples

Lower the heating in the expensive hours, or while you are away.

## Data updates

The hub asks the device for new values every 300 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; owners use projects of their own. Every room is shown on its floor with its temperature, whether it is being heated and the temperature it should have, which can be set. The unit is asked for all rooms in turn, so a change can take some seconds to show. The unit's schedules stay in the unit.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **LK floor heating** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
