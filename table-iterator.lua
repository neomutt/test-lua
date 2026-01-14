inspect = require("inspect/inspect")

a = { "one", "two", "three" }
print(inspect(a))

for i, v in ipairs(a) do
	print(i, v)
end
