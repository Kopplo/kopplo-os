# OpenEVSE

## Before you start

The Wi-Fi module needs firmware 4 or later. Fill in the user name and password only when you have set them in the charger.

## Compared with Home Assistant

Home Assistant's *OpenEVSE* integration uses the same interface and has more values of the inner workings. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. What the hub sets counts as a manual change in the charger and stays until the car is unplugged or you clear it in the charger's page. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
