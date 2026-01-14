local inspect = require("inspect/inspect")

print()
print(os.date("%Y-%m-%d %H:%M:%S"))
print()

local c = config

log(LOG_DEBUG, "Config:")
log(LOG_DEBUG, inspect(c))
log(LOG_DEBUG, "")

log(LOG_DEBUG, "wrap = %d", c.wrap)
log(LOG_DEBUG, "wrap = %d", c["wrap"])

c.status_format = "cavendish"
c["status_format"] = "cavendish"
c.status_format = 42
log(LOG_DEBUG, "status_format = %s", c.status_format)

log(LOG_DEBUG, "Index:")
log(LOG_DEBUG, inspect(index))
-- log(LOG_DEBUG, "")
