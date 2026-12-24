# myUplink

**In Home Assistant:** [myUplink](https://www.home-assistant.io/integrations/myuplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Alarm, Connected to myUplink, Current outd temp (BT1) (°C), Hot water top (BT7) (°C), Hot water charging (BT6) (°C), Status compressor, Degree minutes, Fan mode (%).

**You can change:** Heating offset climate system 1 (-10 to 10), Hot water demand (Small, Medium, Large), Temporary lux (on and off), Room sensor set point value (5 to 30 °C).

**An idea:** Heat the water when electricity is cheapest, and lower the heating while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Make an application at dev.myuplink.com; the callback address can be anything. Copy its client identifier and secret.
2. Control needs a subscription at some makers, for example NIBE's *Premium Manage*.

## Compared with Home Assistant

The same cloud service as Home Assistant's *myUplink* integration. Home Assistant shows every point the heat pump has, often hundreds; this one picks those that matter in daily life. A NIBE S-series pump is better read at home, with the integration *NIBE S series*.
