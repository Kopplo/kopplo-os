**In Home Assistant:** [Home Connect](https://www.home-assistant.io/integrations/home_connect/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a free account at developer.home-connect.com and register an application with *Device Flow*.
2. Write its client ID and secret here.
3. The hub then shows an address and a code. Open the address on your phone, sign in with your Home Connect account and approve.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **State**
- **Program**
- **Time left** (min)
- **Progress** (%)

**Binary sensors**

- **In contact**: on while connected
- **Remote start allowed**
- **Door**: on when open
- **Door, fridge**: on when open

**Switches**

- **Super mode, freezer**
- **Super mode, fridge**
- **Child lock**
- **Ambient light**
- **Power**

**Numbers**

- **Set temperature, fridge**: 2 to 8 °C
- **Brightness of the ambient light**: 10 to 100 %

## Differences from Home Assistant

Home Assistant's *Home Connect* gets changes at once and can also choose, set up and start programs. Home Connect allows a thousand questions a day, so the hub asks every ten minutes, and for the program only while something runs. Ovens and hobs are only read.
