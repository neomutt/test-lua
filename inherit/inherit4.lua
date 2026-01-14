i = require("inspect/inspect")

print(Person)
print(i(Person))
print()

-- ---------------------------------------------------------------------

p = Person:new("Bob", 42)

print(p)
print(i(p))
print()

p:greet() -- "Hi, I'm Bob"
print()

-- ---------------------------------------------------------------------

print(Employee)
print(i(Employee))
print()

-- ---------------------------------------------------------------------

e = Employee:new("Carol", 29, "Engineer")

print(e)
print(i(e))
print()

e:greet()
print()

-- ---------------------------------------------------------------------
