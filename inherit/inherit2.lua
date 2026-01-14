i = require("inspect/inspect")

-- ---------------------------------------------------------------------

Person = {}
Person.__index = Person -- IMPORTANT: __index points back to itself

function Person:new(name, age)
	print("Person:new(self = " .. tostring(self) .. ")")
	local obj = { name = name, age = age }
	setmetatable(obj, self)
	return obj
end

function Person:greet()
	print("Person:greet(self = " .. tostring(self) .. ")")
	print("Hi, I'm " .. self.name)
end

print("Person: " .. tostring(Person))
print(i(Person))
print()

-- ---------------------------------------------------------------------

p = Person:new("Bob", 42)
print()

print("Person: " .. tostring(p))
print(i(p))
print()

p:greet() -- "Hi, I'm Bob"
print()

-- ---------------------------------------------------------------------

Employee = setmetatable({}, { __index = Person })
Employee.__index = Employee

function Employee:new(name, age, role)
	print("Employee:new(self = " .. tostring(self) .. ")")
	local obj = Person.new(self, name, age)
	obj.role = role
	return obj
end

function Employee:greet()
	print(self, "Employee:greet(self)")
	print("Hi, I'm " .. self.name .. " and I work as a " .. self.role)
end

print("Employee: " .. tostring(Employee))
print(i(Employee))
print()

-- ---------------------------------------------------------------------

e = Employee:new("Carol", 29, "Engineer")
print()

print("Employee: " .. tostring(e))
print(i(e))
print()

e:greet() -- "Hi, I'm Carol and I work as a Engineer"
print()
