# Phoenix Contact CHARX

## Before you start

Turn on Modbus TCP in the controller's web page and set the release of the charging point to *Modbus*. A station with several outlets has one number for each.

## Compared with Home Assistant

Home Assistant has no own integration. A charger that speaks OCPP can use the integration *OCPP charger* instead. The status is the letter of the standard: A no car, B connected, C charging, E and F fault. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
