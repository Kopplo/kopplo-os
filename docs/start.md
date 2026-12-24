# Get started

You need an [M5Stack Tab5](https://docs.m5stack.com/en/core/Tab5), a USB-C cable, a computer for the first installation, and Wi-Fi on 2.4 GHz.

## Put it on the board

1. Download the file that ends with `-full.bin` from [the latest release](https://github.com/Kopplo/kopplo-os/releases/latest).
2. Connect the board to the computer with the USB cable.
3. Install [Python](https://www.python.org/downloads/), then write in a terminal, with the name of the file you downloaded:

```
python -m pip install esptool
python -m esptool --chip esp32p4 write_flash 0x0 kopplo-os-full.bin
```

This erases what was on the board. Later versions come over the network: the hub tells you about them and you choose when.

## The first five minutes

1. Join the Wi-Fi network "Kopplo setup" with your phone, or use the hub's own screen. The page opens by itself; otherwise go to http://192.168.4.1.
2. Choose your Wi-Fi from the list. The setup network closes, the phone goes back to your Wi-Fi and the page continues at the hub's new address, or http://kopplo.local.
3. Choose a password and say where you live. The place gives the sunrise, the weather and which integrations are offered first.
4. Open **Integrations**. What the hub has found at home is at the top; add it with two taps. **Add** shows all [integrations](integrations.md).
5. Open **History**, **Energy** when you have an inverter, a meter or a price. The hub finds the values itself; **Set up** corrects it, and is where you add the fee and tax for each kWh.
6. Open **Automations**, **New automation**, and take a ready-made one: in the cheapest hours, with spare sun, lights in the evening. Choose the devices and save. This part is on the web page only.

## Good to know

- **Fixed addresses.** Give the heat pump, the inverter and the charger a fixed address in the router, or the hub loses them when the address changes.
- **One question at a time.** Many inverters and gateways serve only one program. Stop the other one, or both will lose contact now and then.
- **Watch the first change.** Most integrations have only been tried against simulated devices. After the first change from the hub, look at the device itself.
- **Your equipment protects itself.** Leave its own controls and protections on. If the hub stops, everything goes on as the device was last set.
- **Something does not work?** Settings, Log shows the faults of every integration. *Find a fault* there writes down everything it says for a while.

## Remove it

Any other firmware for the board can be written over it in the same way.
