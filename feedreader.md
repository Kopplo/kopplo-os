**In Home Assistant:** [Feedreader](https://www.home-assistant.io/integrations/feedreader/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home and internet, read now and then

## Supported devices

News from any page with a feed (RSS or Atom).

## Prerequisites

Find the address of the feed on the page you want to follow; it often ends with rss or feed.xml. Very long feeds, over 256 KB, are too large.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Newest**
- **Link**
- **Written**
- **In the feed**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant sends an event for every new title. Here the newest one is a value, which an automation can wait for. Two titles that come within the same reading give one change.
