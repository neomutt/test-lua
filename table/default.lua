i = require("inspect/inspect")

defaults = { color = "blue", size = 10 }

item = {}
setmetatable(item, { __index = defaults })

print(i(item))

print(item.color) -- "blue" (from defaults)
print(item.size) -- 10 (from defaults)
item.size = 20
print(item.size) -- 20 (local value now overrides default)

print(i(item))
