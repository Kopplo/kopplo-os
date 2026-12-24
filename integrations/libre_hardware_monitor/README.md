# Libre Hardware Monitor

**In Home Assistant:** [Libre Hardware Monitor](https://www.home-assistant.io/integrations/libre_hardware_monitor/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** CPU (°C), System (°C), CPU Fan (rpm), Pump Fan (rpm), Package (W), Core (Tctl/Tdie) (°C), CPU Total load (%), GPU Package (W), GPU Core (°C), GPU Hot Spot (°C), GPU Core load (%), GPU Memory Controller load (%), GPU Video Engine load (%), GPU Fan 1 to 2 (rpm).

It only reads; nothing can be changed.

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Start the program's web server: Options, Remote Web Server, Run. Allow port 8085 in the firewall of Windows, and let the program start with Windows.

## Compared with Home Assistant

Temperatures, loads, power and fans. Voltages and clocks are left out. It works for Open Hardware Monitor too, which is an integration of its own there.
