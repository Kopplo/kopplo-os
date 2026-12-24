**In Home Assistant:** [OctoPrint](https://www.home-assistant.io/integrations/octoprint/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Appliances and printers  
**Reached:** At home, read now and then

## Supported devices

3D printers with OctoPrint.

## Prerequisites

Make a key in OctoPrint under *Settings, Application Keys*. The hub finds OctoPrint on the network by itself.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Bed** (°C)
- **Bed, wanted** (°C)
- **Nozzle 1** (°C)
- **Nozzle 1, wanted** (°C)
- **Status**
- **Progress** (%)
- **Time left** (min)
- **File**

**Binary sensors**

- **Printing**: on while it runs

**Buttons**

- **Pause**
- **Continue**
- **Stop the print**

## Differences from Home Assistant

Home Assistant's *OctoPrint* also has the camera, the free space, the start and end times, and buttons to restart the computer; those are left out.
