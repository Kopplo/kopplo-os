# CTC EcoZenith and EcoPart

## Before you start

In the CTC's display: *Advanced*, *Settings*, *Communication*. Choose Modbus TCP, or connect RS485 to an adapter for the network. The integration is made after the i360; other models with the same menu use the same registers.

## Compared with Home Assistant

The community integration *CTC EcoZenith* reads the same registers. An order from outside lasts five minutes in the heat pump, so the hub repeats it every two minutes; when the hub is gone the heat pump goes back to its own settings. That saves the memory of the heat pump too. Change settings with care: a heat pump answers slowly, and small steps are best. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
