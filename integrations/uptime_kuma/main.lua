--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local WORDS = {[0] = "Down", [1] = "Up", [2] = "Waiting", [3] = "Maintenance"}
local FIELDS = {monitor_status = true, monitor_response_time = true, monitor_cert_days_remaining = true, monitor_cert_is_valid = true}
poll{who = "Uptime Kuma", denied = "Uptime Kuma refuses the key", url = host .. "/metrics", headers = {Authorization = "Basic " .. kopplo.base64(":" .. trim(kopplo.setting("key")))}, max_body = 262144,
  -- The answer is lines of text, not JSON.
  ask = function(r, done) request(r, function(_, res) done(res.status == 200 and res.body:find("monitor_status{", 1, true) and {text = res.body} or nil, res) end) end,
  use = function(d)
    for what, labels, value in d.text:gmatch("(monitor_[%w_]+){(.-)} ([%d.eE+-]+)") do
      local name = FIELDS[what] and labels:match('monitor_name="(.-)"')
      if name then
        local k, x = key_of(labels:match('monitor_id="(.-)"') or name), tonumber(value)
        local about = {id = k, name = name, model = labels:match('monitor_type="(.-)"')}
        if what == "monitor_status" then
          show(k .. "_up", x == 1, {name = "Up", type = "binary_sensor", class = "connectivity", device = about})
          show(k .. "_status", WORDS[x] or "Unknown", {name = "Status", type = "sensor", device = about})
        elseif what == "monitor_response_time" and x >= 0 then show(k .. "_time", x, {name = "Answer time", unit = "ms", class = "duration", device = about})
        elseif what == "monitor_cert_days_remaining" then show(k .. "_certificate", x, {name = "Certificate valid for", unit = "d", class = "duration", device = about}) end
      end
    end
  end}
