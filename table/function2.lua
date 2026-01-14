i = require("inspect/inspect")

shape = {
	set_colour = function(tbl, col)
		print("setting colour to " .. col)
	end,
	set_width = function(tbl, w)
		print("setting width to " .. w)
	end,
	set_other = function(tbl, o)
		print("setting other to " .. o)
	end,
}

meta = {
	__index = function(tbl, key)
		return function()
			print("hello", tbl, key)
		end
	end,
}

setmetatable(shape, meta)

print(shape)
print(i(shape))

shape:set_colour("red")
shape:set_width(42)
shape:set_other("purple")

shape.wibble()
shape:hatstand()

-- print(shape.width())   -- "hello table: 0x5627bc0c59e0 width"
