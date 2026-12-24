# Home Connect (Bosch, Siemens, Neff, Gaggenau)

**In Home Assistant:** [Home Connect](https://www.home-assistant.io/integrations/home_connect/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** In contact, Remote start allowed, State, Door, Door, fridge, Program, Time left (min), Progress (%).

**You can change:** Super mode, freezer (on and off), Super mode, fridge (on and off), Set temperature, fridge (2 to 8 °C), Child lock (on and off), Ambient light (on and off), Brightness of the ambient light (10 to 100 %), Power (on and off).

**An idea:** Get a message when the machine is ready.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Make a free account at developer.home-connect.com and register an application with *Device Flow*.
2. Write its client ID and secret here.
3. The hub then shows an address and a code. Open the address on your phone, sign in with your Home Connect account and approve.

## Compared with Home Assistant

Home Assistant's *Home Connect* gets changes at once and can also choose, set up and start programs. Home Connect allows a thousand questions a day, so the hub asks every ten minutes, and for the program only while something runs. Ovens and hobs are only read.
