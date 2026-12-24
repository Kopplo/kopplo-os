# Huawei SUN2000 and LUNA2000

Solar, battery, grid and house power from a Huawei inverter, and control of the battery and of selling, directly over the home network.

**In Home Assistant:** [huawei_solar](https://github.com/wlcrs/huawei_solar), from the community  
**Compared with:** the version of December 2026 (`29dc9c8`)  
**Tried on a real device:** SUN2000 with LUNA2000 and SDongle  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Prerequisites

1. In FusionSolar or SUN2000, set *Communication configuration, Dongle parameter settings, Modbus TCP, Connection* to *Enabled (unrestricted)*.
2. Give the dongle a fixed address in the router.
3. **The dongle serves only one connection at a time.** Stop Home Assistant or anything else that reads it, or both will lose contact now and then.
4. Most inverters use unit number 1. In a chain it can be another.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Huawei SUN2000 and LUNA2000** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the inverter's dongle**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Unit number**: The number of the device on Modbus. Change it only when the device has another one. From 0 to 247, 1 from the start.
- **Read every (seconds)**: How often the values are read. From 15 to 600, 30 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Solar power** (W)
- **Inverter power** (W)
- **House consumption** (W)
- **Power from the grid (minus: sold)** (W)
- **Battery level** (%)
- **Battery power (plus: charging)** (W)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.
- **Bought from the grid in total** (kWh). It counts up, for the use of a day or a month.
- **Sold to the grid in total** (kWh). It counts up, for the use of a day or a month.
- **Battery charged today** (kWh)
- **Battery discharged today** (kWh)
- **Inverter status**
- **Battery status**
- **Inverter temperature** (°C)
- **Grid frequency** (Hz)
- **Power from the grid, phase 1 to 3** (W)
- **Grid voltage, phase 1 to 3** (V)
- **Solar string 1 to 2** (W)

### Switches

- **Charge from the grid**

### Numbers

- **Highest charging power**: 0 to 5000 W
- **Highest discharging power**: 0 to 5000 W
- **Stop charging at**: 90 to 100 %
- **Stop discharging at**: 0 to 20 %
- **Charge from the grid until**: 20 to 100 %
- **Force the battery, power**: 0 to 5000 W
- **Force the battery, minutes**: 1 to 1440 min
- **Limit selling, highest power**: 0 to 50000 W

### Selects

- **Battery mode**: Adaptive, Fixed charge and discharge, Maximise self-consumption, Time of use (LG), Fully fed to grid, Time of use, External control
- **Force the battery**: No, Charge, Discharge
- **Limit selling**: No limit, Sell nothing, Up to a set power

## Examples

Charge the battery in the cheap hours and use it in the expensive ones.

You make these under **Automations** on the hub's page, or ask your AI to make them.

### Save the battery for the expensive hours

- **When** the electricity price is among the cheapest hours
- **Then** set *Battery mode* to the mode that charges or waits
- **Afterwards** set it back to the usual mode

### Run something on the sun

- **When** *Battery level* is above 90 %
- **Then** turn on the water heater or the car charger
- **Afterwards** turn it off below 60 %

## Data updates

The hub asks the device for new values every 30 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant has no own integration; the community integration *Huawei Solar* reads the same registers. Control covers the battery: working mode, highest charge and discharge power, where charging and discharging stop, charging from the grid, charging or discharging by force for some minutes, and a limit for selling. Several inverters, the values of each optimizer and the timetables are left out. The dongle is slow, so the hub asks calmly, puts a pause between questions and keeps one connection open.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.
3. Many devices only take one Modbus connection at a time. Turn off other programs that read it.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Huawei SUN2000 and LUNA2000** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
