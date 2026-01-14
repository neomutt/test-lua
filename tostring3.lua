fruit = { apple = "aaa", banana = "bbb" }

function fruit:a(str)
	print(str .. self.apple)
end

function fruit:b(str)
	print(str .. self.banana)
end

meta = {
	__tostring = function(self)
		return "(" .. self.apple .. "," .. self.banana .. ")"
	end,
}

setmetatable(fruit, meta)

fruit:a("jim")
fruit:b("bob")

print(fruit)
