local host, unit = kopplo.setting("address"):gsub("%s", ""), math.tointeger(kopplo.setting("unit"))
local function sensor(key, name, unit_, class) kopplo.entity{key = key, name = name, unit = unit_, class = class} end
sensor("solar", "Solar power", "W", "power")
sensor("house", "Power to the house", "W", "power")
sensor("grid", "Power from the grid", "W", "power")
sensor("battery_power", "Power from the battery", "W", "power")
sensor("battery", "Battery", "%", "battery")
sensor("solar_today", "Solar energy today", "kWh", "energy")
sensor("solar_total", "Solar energy in total", "kWh", "energy")
sensor("bought", "Energy bought", "kWh", "energy")
sensor("sold", "Energy sold", "kWh", "energy")
sensor("charged", "Charged in total", "kWh", "energy")
sensor("discharged", "Discharged in total", "kWh", "energy")
local ALL = {"solar", "house", "grid", "battery_power", "battery"}
local busy, fails = false, 0

local function read(start, count, done)
  kopplo.modbus({host = host, unit = unit, start = start, count = count, input = true, timeout = 8}, function(res)
    if not res.data then
      busy, fails = false, fails + 1
      if fails >= 3 then
        kopplo.status("No contact with the inverter: %s", res.error)
        for _, k in ipairs(ALL) do kopplo.update(k, nil) end
      end
      return
    end
    -- One register, or two with the low half first as Sungrow has it.
    done(function(at, signed) return (string.unpack(signed and ">i2" or ">I2", res.data, (at - start) * 2 + 1)) end,
      function(at) local lo, hi = string.unpack(">I2i2", res.data, (at - start) * 2 + 1) return hi * 65536 + lo end)
  end)
end

local function poll()
  if busy then return end
  busy = true
  read(5016, 2, function(_, long)
    local solar = long(5016)
    read(13000, 47, function(one, two)
      busy, fails = false, 0
      kopplo.status()
      kopplo.update("solar", solar)
      kopplo.update("house", two(13007))
      kopplo.update("grid", -two(13009))
      -- Older firmware gives the battery's power without a sign, and the direction in the state.
      local power = one(13021, true)
      if power > 0 and one(13000) & 2 ~= 0 then power = -power end
      kopplo.update("battery_power", power)
      kopplo.update("battery", one(13022) / 10)
      kopplo.update("solar_today", one(13001) / 10)
      kopplo.update("solar_total", two(13002) / 10)
      kopplo.update("bought", two(13036) / 10)
      kopplo.update("sold", two(13045) / 10)
      kopplo.update("charged", two(13040) / 10)
      kopplo.update("discharged", two(13026) / 10)
    end)
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
