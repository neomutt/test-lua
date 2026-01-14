local foo = require("foo")

function dummy()
	local obj = foo.new()
	print("str:", obj:get())
	print("marker5")
	obj = nil -- garbage collection doesn't happen yet
	print("marker6")
	-- not even when the object goes out of scope
end

local obj = foo.new()
print("str:", obj:get())

print("marker1")
obj = nil
print("marker2")
collectgarbage()
print("marker3")
collectgarbage() -- Lua may require 2 cycles
print("marker4")

print()
dummy()
print("marker7")
collectgarbage()
print("marker8")
collectgarbage() -- Lua may require 2 cycles
print("marker9")
