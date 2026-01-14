-- test.lua
local p = Person:new("Alice", 40)
p:greet() -- Hi, I'm Alice

local e = Employee:new("Bob", 30, "Engineer")
e:greet() -- Hi, I'm Bob and I work as a Engineer

print("Employee name:", e.name)
print("Employee role:", e.role)

-- show method lookup fallback works:
-- call a Person method on e (if we had left it un-overridden)
-- (greet is overridden in Employee, but person_greet still exists on Person)
