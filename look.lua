-- copied from dynamic7.lua
-- use inspect.lua

local inspect = require("inspect/inspect")

Config = {}
setmetatable(Config, {

	__newindex = function(tbl, key, value)
		print("Setting " .. key .. " = " .. tostring(value))
	end,

	__index = function(tbl, key)
		return ("Query " .. key)
	end,
})

-- Assign values dynamically
Config.sidebar_width = 10
Config["pager_index_lines"] = 20

-- Query dynamic values
print(Config.sidebar_width)
print(Config.pager_index_lines)

print()
print(inspect(Config))
