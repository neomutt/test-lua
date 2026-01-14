local inspect = require("inspect/inspect")

local n = neomutt

print()
print("________________________________________")
print(os.date("%Y-%m-%d %H:%M:%S"))

-- print(inspect(config))

index = gui.get_focus()

print(inspect(index))
print(index.apple)
index.apple = "banana"

index:up()
-- index.down()
