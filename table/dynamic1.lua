Dynamic = {}
setmetatable(Dynamic, {
	__index = function(tbl, key)
		return function(...)
			print("Function " .. key .. " called with", ...)
		end
	end,
})

Dynamic.foo(1, 2) -- prints "Function foo called with 1 2"
Dynamic.bar("x") -- prints "Function bar called with x"
