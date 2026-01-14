function do_apple()
	print("apple")
end
function do_banana()
	print("banana")
end
function do_cherry()
	print("cherry")
end

do_apple()
do_banana()
do_cherry()

x = "apple"
x = "do_" .. x

print(x)

-- Call the generated function using its string name
_G[x]()
