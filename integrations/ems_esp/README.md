# EMS-ESP (Bosch, Buderus, Nefit, IVT)

## Before you start

You need an EMS-ESP board on the heating's bus, with version 3.7 or later. To change something from the hub, copy the access token of a user from the board's page under *Security*.

## Compared with Home Assistant

Home Assistant gets the same values through MQTT. Here no broker is needed, the board is asked over the home network. Only the values that most people look at are shown; the board's own page has them all. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
