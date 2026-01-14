-- lua cli.lua apple banana cherry

inspect = require("inspect/inspect")

local args = { ... }

print(inspect(args))

for i, v in ipairs(args) do
	print(i, v)
end
