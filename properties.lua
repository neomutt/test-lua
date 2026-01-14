function get_properties()
	local x = { apple = "fruit", fiat = "car", blue = "colour" }
	return x
end

print(get_properties())

print("Object", "Type")
for k, v in pairs(get_properties()) do
	print(k, v)
end
