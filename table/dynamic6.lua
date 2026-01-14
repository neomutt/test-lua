Nested = {}
setmetatable(Nested, {
	__index = function(tbl, key)
		print(tbl, key)
		local sub = {}
		rawset(tbl, key, sub)
		return sub
	end,
})

-- Now you can do nested dynamic assignment
Nested.config.db = "sqlite"
Nested.settings.theme = "dark"

print(Nested.config.db) -- sqlite
print(Nested.settings.theme) -- dark
