# E3/DC

## Before you start

Turn on Modbus in the power station under *Functions*, *Modbus* with the protocol *E3/DC* (simple mode), and TCP.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *E3DC* uses E3/DC's RSCP protocol with login and can also change the settings. This one reads only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
