# VARTA home battery

## Before you start

The battery answers on port 502 without any setting. Its number is 255.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *VARTA Storage* reads the same registers. Solar power is there only when the battery has a sensor for it. Reading only. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
