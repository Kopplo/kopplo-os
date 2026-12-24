# Later

What is planned but not made, and why in this order. Nothing here is promised, and the hub stays light: what most small homes don't need is an integration or a separate box, not a part of the core.

## The standards of Home Assistant, and where they stand

The rule: what is light enough runs in the hub. What needs its own radio, a computer or a lot of memory goes through a separate bridge that the hub talks to over the home network.

| Standard | Here | How |
|---|---|---|
| Web addresses with JSON, in the cloud or at home | yes | `http` |
| Modbus over the network, and RS485 through an adapter | yes | `modbus` |
| ESPHome | yes | integration `esphome` |
| MQTT with Home Assistant's discovery | yes | integration `mqtt`; needs a broker |
| P1 and HAN ports of electricity meters (DSMR) | yes | integration `p1_meter`; needs a reader on the network |
| SunSpec, Modbus with the same registers for many makes of inverters | yes | integration `sunspec` |
| Webhook: a device calls the hub | yes | `webhook` in the core, and the integration `webhook` for anything that can call an address |
| WebSocket | yes | `connect` and `listen`; without encryption, so at home only |
| OCPP, chargers that connect to the hub | yes | integration `ocpp`, version 1.6 |
| KNX | yes | integration `knx`; needs an IP interface. KNX Secure is not supported |
| Bluetooth sensors that call out their values | yes | integration `bluetooth`: the hub listens, within its reach. Farther away an ESPHome device passes the values on |
| Bluetooth devices that need a connection or pairing | through a bridge | an ESPHome device nearby. It would take a whole Bluetooth stack in the hub, on the radio that Wi-Fi uses |
| Zigbee | through a bridge | below |
| Z-Wave | through a bridge | Z-Wave JS UI on a small computer with a Z-Wave stick, over MQTT |
| Thread | through a bridge | a radio and a border router; of no use without Matter |
| Matter | through a bridge | below |
| Infrared, 433 MHz | through a bridge | an ESPHome device |
| EnOcean, LoRaWAN, BACnet, M-Bus | through a bridge | a gateway that speaks MQTT or Modbus |

## 1. A broker in the hub

`mqtt` needs a broker that the owner already has. For homes without one the hub could be the broker. Espressif's port of Mosquitto takes [about 60 KB of program, 2 KB of memory and 4 KB more for every client](https://developer.espressif.com/blog/2025/05/esp-idf-mosquitto-port/). It needs its own users and passwords, and a switch that is off from the start.

## 2. Zigbee

The hub itself does not speak Zigbee. It needs a radio, and knowledge of how hundreds of makers' devices behave. Three ways, from the least work to the most:

| Way | What the owner needs | What we have to make | Open questions |
|---|---|---|---|
| **Zigbee2MQTT** | a small computer that is always on, a Zigbee adapter and an MQTT broker | nothing more: works through `mqtt` | to be tried with a real Zigbee network |
| **A wireless bridge** | a small box with an ESP32-H2 or ESP32-C6 anywhere at home | firmware for the bridge, which sends values over the home network | which devices to support first; range and Wi-Fi on the same chip (ESP32-C6) |
| **A stacked module** | a radio module on the back of the hub, such as M5Stack's [Module Gateway H2](https://docs.m5stack.com/en/module/Module_Gateway_H2) | the Zigbee host software in the hub, talking to the module over a serial port | does the module work on the Tab5: M5Stack does not say so by name, and the serial pins must be compared; memory use |

A wireless bridge is likely better than a stacked module: it can stand where the reception is good, works with every board, can be restarted without the hub, and costs the hub almost nothing. Start with a few kinds of devices (temperature, door, socket, motion), not everything.

Zigbee2MQTT can also use an ESP32-H2 or ESP32-C6 as its adapter, but calls that [experimental and not recommended for production](https://www.zigbee2mqtt.io/guide/adapters/zboss.html).

The Tab5's own ESP32-C6 is its Wi-Fi. It is left alone.

## 3. Matter and Thread

Home Assistant does not do this in its core either: it runs [a separate Matter server](https://www.home-assistant.io/integrations/matter/), which does not support 32-bit machines, and Thread devices also need a border router with its own radio. A Matter controller also has to manage certificates and keys for every device. That is too much beside everything else on a small board.

A possible bridge is a small box that is the Matter controller and passes values on, over MQTT for example. Until then: many Matter devices for power and heating also have a local web address or a cloud, and those work today.

## 4. Bridges for wired equipment

A small box by the heat pump or the meter, with RS485, that the hub reaches over Wi-Fi. This already works in two ways: an RS485 adapter with `modbus` and `rtu = true`, or an ESPHome device with the integration `esphome`. What is missing is a ready recipe: which box, how to wire it, and one file to install.

The Tab5 also has [an RS485 port of its own](https://docs.m5stack.com/en/core/Tab5). Using it would need a new, small part in the core.

## 5. After that

- Let the owner's AI try a reading on a real device before it writes an integration, only when the owner has allowed it.
- Encrypted Bluetooth sensors (BTHome with a key), OCPP 2.0.1.
- The current of a car charger that follows the sun step by step. The add-on *Spare sun* turns a charger on and off.
- More integrations. Looked at and put off, with the reason:

| Device or service | Why not, and what works instead |
|---|---|
| Volvo, Škoda, BMW, Polestar, Ohme, Miele, SmartThings, Spotify, the newer MELCloud Home | only let apps in that the maker has registered, with a page to come back to. Cars often work through evcc, and everything through the integration `home_assistant` |
| Daikin's newer adapters and Altherma | need Daikin's own login for developers |
| Samsung's TVs, LG's newer ones, Lutron Caseta, Bambu Lab, Worx | need a lasting connection with encryption, or a certificate of their own. The hub has encryption only for single questions |
| Xiaomi and Tuya without MQTT | every device has a key that must be fetched from the maker's cloud. Works with Zigbee2MQTT or Home Assistant |
| Homematic, Rain Bird, Prana, Hyperion, eGauge | possible, but larger than what they give to most homes, or the device's answers are not described well enough |
| Uponor Smatrix, Danfoss Ally | possible, not made yet. Wishes with somebody who can test go first |
| Vallox | the only description is in a library without a license |
| Wavin AHC 9000 | speaks a Modbus of its own kind on RS485. Works through an ESPHome device |
| Pollen and northern lights | very large answers for a small board, or no open source for the data |
| Govee over the network | the lamps always answer to one fixed port, which the hub cannot listen on yet |
| Plugwise, Fritz!Box phones, AirPlay and Chromecast | very large answers, or a lasting connection with encryption |
| Eheim, PoolDose, Prana, Guntamatic, my-PV, Kaco, Intesis | possible, not made yet: few owners. Wishes with somebody who can test go first |
| AccuWeather, Google and Waze travel times, Twitter, WhatsApp | cost money, or are closed to others. Open-Meteo and the calendars and traffic services in the list are free |
| Cameras, video doorbells, voice, pictures of the music | too heavy for the hub. That is what Home Assistant on a computer is for |
