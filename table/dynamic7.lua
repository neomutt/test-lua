-- local inspect = require('inspect/inspect')

Config = {}
setmetatable(Config, {

	__newindex = function(tbl, key, value)
		-- print("New: ", tbl, inspect(tbl))
		print("Setting " .. key .. " = " .. tostring(value))
		-- print()
	end,

	__index = function(tbl, key)
		-- print("Query: ", tbl, inspect(tbl))
		-- print()
		return ("Query " .. key)
	end,
})

-- Assign values dynamically
Config.sidebar_width = 10
Config["pager_index_lines"] = 20

-- Query dynamic values
print(Config.sidebar_width)
print(Config.pager_index_lines)

-- print("Config: ", Config)
-- print(inspect(Config))
