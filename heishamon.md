**In Home Assistant:** [heishamon-homeassistant](https://github.com/kamaradclimber/heishamon-homeassistant), from the community  
**Compared with:** version 2.16.5 (`d7942d6`)  
**Tried on a real device:** not yet  
**Category:** Heat pumps and heating  
**Reached:** At home, read now and then

## Supported devices

Panasonic Aquarea heat pumps with the HeishaMon board.

## Prerequisites

You need the HeishaMon board (open source) in the heat pump. Its page must be reachable without a password.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor** (°C)
- **Return** (°C)
- **Supply line** (°C)
- **Supply line, wanted** (°C)
- **Hot water** (°C)
- **Zone 1** (°C)
- **Compressor** (Hz)
- **Water flow** (L/min)
- **Running time** (h)
- **Starts**
- **Fault**
- **Power** (W)
- **Heat power** (W)

**Binary sensors**

- **Defrosting**

**Switches**

- **On**
- **Make hot water now**

**Numbers**

- **Hot water, wanted**: 40 to 65 °C
- **Heating curve, shift**: -5 to 5 K

**Selects**

- **Mode**: Heat, Cool, Automatic, Hot water, Heat and hot water, Cool and hot water, Automatic and hot water
- **Quiet mode**: Off, Quiet, Quieter, Quietest

## Differences from Home Assistant

The community integration *HeishaMon* reads the same values through MQTT; here no MQTT broker is needed, the board is asked over the home network. The curves, zone 2 and the settings for the installer are left out: change them on the board's own page.
