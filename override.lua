apple = 10

old_print = print

local function my_print(...)
	local nargs = select("#", ...)
	old_print("Number of args: " .. nargs)
	old_print(...)
end

print = my_print

print("apple", apple)
