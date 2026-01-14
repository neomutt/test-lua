-- https://www.lua.org/pil/22.1.html

inspect = require("inspect/inspect")

-- current time
print(os.date("%Y-%m-%d %H:%M:%S"))
-- specific time
print(os.date("%Y-%m-%d %H:%M:%S", 1000000000))

now = os.time()
print(now)

-- time as a table
temp = os.date("*t", now)
print(temp)
print(inspect(temp))
