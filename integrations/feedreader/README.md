# Feed reader

News from any page with a feed (RSS or Atom): the newest title and its link, so that an automation can tell you about it.

**In Home Assistant:** [Feedreader](https://www.home-assistant.io/integrations/feedreader/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home and internet, read now and then

## Supported devices

News from any page with a feed (RSS or Atom).

## Prerequisites

Find the address of the feed on the page you want to follow; it often ends with rss or feed.xml. Very long feeds, over 256 KB, are too large.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Feed reader** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server, such as https://www.example.com/rss.xml**: With `http://` or `https://` in front, and the port if there is one.
- **Only titles with this word**: Can be left empty.
- **Read every (seconds)**: How often the values are read. From 300 to 3600, 900 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Newest**
- **Link**
- **Written**
- **In the feed**

This integration only reads. Nothing can be changed with it.

## Examples

Get a message when something new is written about what interests you.

## Data updates

The hub asks the device for new values every 900 seconds unless you choose otherwise. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant sends an event for every new title. Here the newest one is a value, which an automation can wait for. Two titles that come within the same reading give one change.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Feed reader** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
