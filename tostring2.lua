i = require("inspect/inspect")

table = { 10, 20, 30 }

print()
print(i(table))
print()

meta = {
	__tostring = function(currtable)
		sum = 0
		for k, v in pairs(currtable) do
			sum = sum + v
		end
		return "The sum is: " .. sum
	end,
}

print(i(meta))
print()

table = setmetatable(table, meta)

print(table)
print()
print(type(table))
print()

print(i(table))
print()
