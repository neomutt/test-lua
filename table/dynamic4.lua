Dynamic = {}
setmetatable(Dynamic, {
	__newindex = function(tbl, key, value)
		print("Setting " .. key .. " = " .. tostring(value))
		rawset(tbl, key, value) -- actually store the value
	end,
})

-- Assign values dynamically
Dynamic.Foo = 10 -- prints: Setting Foo = 10
Dynamic["Bar"] = 20 -- prints: Setting Bar = 20

print(Dynamic.Foo) -- 10
print(Dynamic.Bar) -- 20
