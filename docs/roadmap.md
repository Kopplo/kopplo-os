# Later

What is planned but not made, and why in this order. Nothing here is promised, and the hub stays light: what most small homes don't need is an integration or a separate box, not a part of the core.

## 1. MQTT

An integration that connects to an MQTT broker the owner already has, and understands Home Assistant's MQTT discovery. Devices that announce themselves that way then get their values, names and units without any work.

- It builds on `kopplo.connect`, which already keeps lasting connections. The core needs nothing new for a client.
- Limits from the start: how many devices, how large a message, and a clear line in Resources about what it costs.
- A broker in the hub is a possible second step, for homes without one. Espressif's port of Mosquitto takes [about 60 KB of program, 2 KB of memory and 4 KB more for every client](https://developer.espressif.com/blog/2025/05/esp-idf-mosquitto-port/).

## 2. Zigbee

The hub itself does not speak Zigbee. It needs a radio, and knowledge of how hundreds of makers' devices behave. Three ways, from the least work to the most:

| Way | What the owner needs | What we have to make | Open questions |
|---|---|---|---|
| **Zigbee2MQTT** | a small computer that is always on, a Zigbee adapter and an MQTT broker | only MQTT, above | none; this comes first |
| **A wireless bridge** | a small box with an ESP32-H2 or ESP32-C6 anywhere at home | firmware for the bridge, which sends values over the home network | which devices to support first; range and Wi-Fi on the same chip (ESP32-C6) |
| **A stacked module** | a radio module on the back of the hub, such as M5Stack's [Module Gateway H2](https://docs.m5stack.com/en/module/Module_Gateway_H2) | the Zigbee host software in the hub, talking to the module over a serial port | does the module work on the Tab5: M5Stack does not say so by name, and the serial pins must be compared; memory use |

A wireless bridge is likely better than a stacked module: it can stand where the reception is good, works with every board, can be restarted without the hub, and costs the hub almost nothing. Start with a few kinds of devices (temperature, door, socket, motion), not everything.

Zigbee2MQTT can also use an ESP32-H2 or ESP32-C6 as its adapter, but calls that [experimental and not recommended for production](https://www.zigbee2mqtt.io/guide/adapters/zboss.html).

The Tab5's own ESP32-C6 is its Wi-Fi. It is left alone.

## 3. Bridges for wired equipment

A small box by the heat pump or the meter, with RS485, that the hub reaches over Wi-Fi. This already works in two ways: an RS485 adapter with `modbus` and `rtu = true`, or an ESPHome device with the integration `esphome`. What is missing is a ready recipe: which box, how to wire it, and one file to install.

The Tab5 also has [an RS485 port of its own](https://docs.m5stack.com/en/core/Tab5). Using it would need a new, small part in the core.

## 4. After that

- Let the owner's AI try a reading on a real device before it writes an integration, only when the owner has allowed it.
- OCPP, so that chargers can connect straight to the hub.
- Bluetooth sensors, through an ESPHome device nearby.
- A page for energy, as in Home Assistant.
- Thread and Matter: only through a separate bridge, if ever.
