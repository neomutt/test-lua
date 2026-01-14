inspect = require("inspect/inspect")

function my_print(...)
	local args = { ... }
	print(inspect(args))
	for i, v in ipairs(args) do
		print(i, v)
	end
end

my_print(10, 20, 30)
