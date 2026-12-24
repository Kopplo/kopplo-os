# NextDNS

NextDNS: DNS questions, how many were blocked, and the most used switches of your profile.

**In Home Assistant:** [NextDNS](https://www.home-assistant.io/integrations/nextdns/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** Internet, read now and then

## Prerequisites

The key is at the bottom of your account page at my.nextdns.io, and the ID of the profile on the page *Setup*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **NextDNS** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **ID of the profile**
- **API key**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 120 to 3600, 600 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **DNS questions, a day**
- **Blocked, a day**
- **Let through by your list, a day**
- **Share blocked** (%)

### Switches

- **Block known threats**
- **Find threats with AI**
- **Google Safe Browsing**
- **Block hidden mining**
- **Block new addresses**
- **Safe search**
- **YouTube restricted mode**
- **Block ways around it**

## Examples

Get a message when something is down.

## Data updates

The hub asks the service for new values every 600 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the service does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *NextDNS* has about 60 switches, one for each app and website that can be blocked, and splits the questions by kind of connection. Here are the eight general switches and the totals of the last day.

## Troubleshooting

### The service does not answer

Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back.

### The login is refused

Type *API key* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **NextDNS** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
