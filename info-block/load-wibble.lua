w = require("wibble")

for k, v in pairs(wibble) do
	print(k, v)
end

print()
for k, v in pairs(package.loaded) do
	if v == true then
		print("X", _G[k].author)
	else
		print(k, v)
	end
end
