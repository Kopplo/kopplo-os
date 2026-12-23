# Carlo Gavazzi EM24 and EM340

## Before you start

Choose the right family, because the energy stands in different places. The meter has RS485 and needs an adapter to the network. When the adapter passes on the bytes as they are (*transparent*, *RTU over TCP*), leave that setting on; when it is a real Modbus gateway, turn it off.

## Compared with Home Assistant

Home Assistant reads such a meter through its *Modbus* integration, where every register is written by hand in YAML. Here you only choose the meter. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
