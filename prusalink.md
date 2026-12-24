**In Home Assistant:** [PrusaLink](https://www.home-assistant.io/integrations/prusalink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** At home, read now and then

## Supported devices

Prusa 3D printers with PrusaLink (MK4, MINI, XL, CORE One and others).

## Prerequisites

On the printer's screen: *Settings, Network, PrusaLink*. There are the address, the user name (usually `maker`) and the password.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Status**
- **Nozzle** (°C)
- **Nozzle, wanted** (°C)
- **Bed** (°C)
- **Bed, wanted** (°C)
- **Speed** (%)
- **Flow** (%)
- **Height** (mm)
- **Fan of the nozzle** (rpm)
- **Fan of the print** (rpm)
- **Progress** (%)
- **Time left** (min)

**Binary sensors**

- **Printing**: on while it runs

**Buttons**

- **Pause**
- **Continue**
- **Stop the print**

## Differences from Home Assistant

The same source as Home Assistant's *PrusaLink*. The picture of the print, the file name and the state of the printer's connection to Prusa's cloud are left out.
