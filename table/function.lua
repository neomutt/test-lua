i = require("inspect/inspect")

shape = {}
setmetatable(shape, {
	__index = function(tbl, key)
		return "No such property: " .. key
	end,
})

print(i(shape))

print(shape.width) -- "No such property: width"
