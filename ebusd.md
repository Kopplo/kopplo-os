**In Home Assistant:** [ebusd](https://www.home-assistant.io/integrations/ebusd/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Boilers, heat pumps and ventilation on an eBUS, such as Vaillant and Wolf, through an ebusd that you run.

## Prerequisites

You need an eBUS adapter and a running *ebusd* (ebusd.eu) with its HTTP service: start it with *--httpport=8889*. Changes go to its command port, 8888. Many values come at once; name the circuits or values that you want when you know them.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **WaterPressure** (bar)

**Binary sensors**

- **Signal on the bus**: on while connected

**Numbers**

- **FlowTemp**: 20 to 70 °C

## Differences from Home Assistant

Home Assistant's *ebusd* has a fixed list for some Vaillant controllers. Here everything that ebusd knows is read.
