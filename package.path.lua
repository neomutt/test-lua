-- print(package.path)
for i in string.gmatch(package.path, "[^;]+") do
	print(i)
end
print()
