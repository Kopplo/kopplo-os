**In Home Assistant:** [APC UPS Daemon](https://www.home-assistant.io/integrations/apcupsd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

APC uninterruptible power supplies through the program apcupsd.

## Prerequisites

In `apcupsd.conf` on the computer the UPS is connected to: `NETSERVER on`, `NISIP 0.0.0.0`, and port 3551 open.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Load** (%)
- **Time left** (min)
- **Battery** (%)
- **Voltage in** (V)
- **Times on battery**

**Binary sensors**

- **Mains power**: on when there is power

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *APC UPS Daemon* shows about 50 values, many of them settings of the UPS. Here are those that change. Both only read.
