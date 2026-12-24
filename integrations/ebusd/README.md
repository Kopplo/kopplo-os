# ebusd (Vaillant, Wolf, Kromschröder)

**In Home Assistant:** [ebusd](https://www.home-assistant.io/integrations/ebusd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Signal on the bus, WaterPressure (bar).

**You can change:** FlowTemp (20 to 70 °C).

**An idea:** Lower the heating in the expensive hours, or while you are away.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

You need an eBUS adapter and a running *ebusd* (ebusd.eu) with its HTTP service: start it with *--httpport=8889*. Changes go to its command port, 8888. Many values come at once; name the circuits or values that you want when you know them.

## Compared with Home Assistant

Home Assistant's *ebusd* has a fixed list for some Vaillant controllers. Here everything that ebusd knows is read.
