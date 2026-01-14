i = require("inspect/inspect")

-- Define a "class"
Person = {}
Person.__index = Person -- IMPORTANT: __index points back to itself

function Person:new(name, age)
	local obj = { name = name, age = age }
	setmetatable(obj, self)
	return obj
end

function Person:greet()
	print("Hi, I'm " .. self.name)
end

-- Create instances
alice = Person:new("Alice", 30)
bob = Person:new("Bob", 25)

alice:greet() -- "Hi, I'm Alice"
bob:greet() -- "Hi, I'm Bob"
