inspect = require("inspect/inspect")

local sidebar_width = 30

local args = { ... }
sidebar_width = args[1]
print("sidebar_width = " .. sidebar_width)

function cycler(name, ...)
	print("---------------------------------------")
	local args = { ... }
	-- if not config[name] then
	-- 	print("Unknown config option: " .. tostring(name))
	-- 	return
	-- end

	print(#args)
	local match = -1
	for i, v in ipairs(args) do
		print(i, v)
		if tostring(sidebar_width) == tostring(v) then
			print("match")
			match = i - 1
			break
		end
	end
	print(match)
	match = ((match + 1) % #args) + 1

	print()
	print(match)
	print("---------------------------------------")
	print(name .. " = " .. args[match])
end

cycler("sidebar_width", 10, 20, 30)
