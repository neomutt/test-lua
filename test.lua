local c = 0
for _ in pairs(mutt.command) do
	c = c + 1
end
print(c)

-- local inspect = require('inspect')
-- print(inspect(mutt))
