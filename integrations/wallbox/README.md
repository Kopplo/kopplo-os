# Wallbox

## Before you start

Use the e-mail and password of the myWallbox app. Wallbox stops accounts that ask too often, so the hub reads every 90 seconds. Chargers with OCPP can use the integration *OCPP charger* instead, without the cloud.

## Compared with Home Assistant

Home Assistant's *Wallbox* integration uses the same service. The price, the solar mode (Eco-Smart) and the timetable are left out. *Highest current* is the number an automation sets to follow the solar power or a cheap price; 6 A is the lowest a car understands. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
