inspect = require("inspect/inspect")

numbers = { 20, 10, 30, 40, 50, 65, 12, 11 }

print(numbers)
print(inspect(numbers))

for i, v in ipairs(numbers) do
	print(i, v)
end
