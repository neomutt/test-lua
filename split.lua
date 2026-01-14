local example = "an/example/string"

for i in string.gmatch(example, "[^/]+") do
	print(i)
end

s, e = string.find(example, "/")

print(s, e)

print(string.sub(example, 1, s - 1))
p = string.gmatch(example, "[^/]+")

print_r(p)

print(parts(2))
