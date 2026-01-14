currtable = setmetatable({ 10, 20, 30 }, {
	__tostring = function(currtable)
		sum = 0
		for k, v in pairs(currtable) do
			sum = sum + v
		end
		return "The sum is: " .. sum
	end,
})
print(currtable)
print(type(currtable))
