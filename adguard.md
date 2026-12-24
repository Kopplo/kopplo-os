**In Home Assistant:** [AdGuard Home](https://www.home-assistant.io/integrations/adguard/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

AdGuard Home.

## Prerequisites

Write the address with its port, such as `192.168.1.5:3000` or `192.168.1.5:80`. The user name and password are those of AdGuard Home's own page.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **DNS questions**
- **Blocked**
- **Blocked by parental control**
- **Blocked as harmful**
- **Safe searches**
- **Average time for an answer** (ms)
- **Share blocked** (%)

**Binary sensors**

- **Running**: on while it runs

**Switches**

- **Protection**
- **Safe browsing**
- **Parental control**
- **Filtering**
- **Log of questions**

## Differences from Home Assistant

The same numbers and switches as Home Assistant's *AdGuard Home*. Its actions for adding and refreshing filter lists, and the number of rules, are left out: do that on AdGuard Home's page.
