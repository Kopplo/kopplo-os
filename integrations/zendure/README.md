# Zendure SolarFlow

## Before you start

The local interface is off in newer firmware until you add a HEMS in the Zendure app and leave it again. The older Hub 1200, Hub 2000 and Ace speak MQTT instead.

## Compared with Home Assistant

Home Assistant has no own integration; the community integration *Zendure* uses the same interface and Zendure's cloud. The device remembers every limit in its memory, so do not change them every few seconds. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
