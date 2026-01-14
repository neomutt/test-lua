Dynamic = {}
setmetatable(Dynamic, {
	__newindex = function(tbl, key, value)
		print("Assigning dynamic key '" .. key .. "' with value " .. tostring(value))
		rawset(tbl, key, value)
	end,
})

for i = 1, 3 do
	local key = "prop_" .. i
	Dynamic[key] = i * 10
end

print(Dynamic.prop_1) -- 10
print(Dynamic.prop_2) -- 20
print(Dynamic.prop_3) -- 30
