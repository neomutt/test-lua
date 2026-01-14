-- Our dynamic function registry
Registry = {}
Registry.__index = Registry

-- Metatable makes Registry itself callable
setmetatable(Registry, {
	__call = function(tbl, func_name, ...)
		local f = tbl[func_name]
		if f then
			return f(...)
		else
			error("Function '" .. func_name .. "' not found!")
		end
	end,
})

-- Add dynamic functions
Registry["greet"] = function(name)
	print("Hello, " .. name)
end

Registry["farewell"] = function(name)
	print("Goodbye, " .. name)
end

-- Dynamically add more functions
for i = 1, 3 do
	Registry["dynamic_" .. i] = function()
		print("Dynamic function " .. i .. " called")
	end
end

-- Call functions using the table itself
Registry("greet", "Alice") -- prints "Hello, Alice"
Registry("farewell", "Bob") -- prints "Goodbye, Bob"
Registry("dynamic_2") -- prints "Dynamic function 2 called"
