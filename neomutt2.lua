local inspect = require("inspect/inspect")

local n = neomutt

print(inspect(config))
-- print(config.sidebar_width)
-- do return end

print(os.date("%Y-%m-%d %H:%M:%S"))

log(LOG_DEBUG, "NeoMutt:")
log(LOG_DEBUG, inspect(neomutt))
log(LOG_DEBUG, "")

log(LOG_DEBUG, "Config:")
log(LOG_DEBUG, inspect(config))
log(LOG_DEBUG, "")

log(LOG_DEBUG, "wrap = %s", config.wrap)
log(LOG_DEBUG, "wrap = %s", config["wrap"])

config.status_format = "cavendish"
config["status_format"] = "cavendish"
config.status_format = 42
log(LOG_DEBUG, "status_format = %s", config.status_format)

index = gui:get_focus()

log(LOG_DEBUG, "Index:")
log(LOG_DEBUG, inspect(index))
log(LOG_DEBUG, "")

log(LOG_DEBUG, "before")
log(LOG_DEBUG, "index = %s", index.previous_undeleted)
log(LOG_DEBUG, "after")
