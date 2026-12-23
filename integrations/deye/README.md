# Deye and Sunsynk, three phases

## Before you start

An inverter that only has RS485 needs an adapter from RS485 to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), turn on that setting here. The logger stick of Deye speaks its own protocol on port 8899 and does not work here; use the inverter's RS485 port. For inverters with a high voltage battery the solar power is shown ten times too low.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Solarman* reads the same registers through the logger stick. Reading only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
