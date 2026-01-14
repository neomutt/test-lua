function cycler(name, ...)
	local args = { ... }
	local option = config[name]
	print("OPTION = " .. option)
	if not option then
		print("Unknown config option: " .. tostring(name))
	end

	local match = -1
	print("option = ", option)
	print("match = ", match)
	for i, v in ipairs(args) do
		print("loop:", i, v)
		if tostring(option) == tostring(v) then
			print("match")
			match = i - 1
			break
		end
	end
	match = ((match + 1) % #args) + 1
	print("match = ", match)

	config[name] = args[match]
end
