**In Home Assistant:** [Libre Hardware Monitor](https://www.home-assistant.io/integrations/libre_hardware_monitor/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home and internet, read now and then

## Supported devices

A Windows computer with Libre Hardware Monitor or Open Hardware Monitor.

## Prerequisites

Start the program's web server: Options, Remote Web Server, Run. Allow port 8085 in the firewall of Windows, and let the program start with Windows.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **CPU** (°C)
- **System** (°C)
- **CPU Fan** (rpm)
- **Pump Fan** (rpm)
- **Package** (W)
- **Core (Tctl/Tdie)** (°C)
- **CPU Total load** (%)
- **GPU Package** (W)
- **GPU Core** (°C)
- **GPU Hot Spot** (°C)
- **GPU Core load** (%)
- **GPU Memory Controller load** (%)
- **GPU Video Engine load** (%)
- **GPU Fan 1 to 2** (rpm)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Temperatures, loads, power and fans. Voltages and clocks are left out. It works for Open Hardware Monitor too, which is an integration of its own there.
