function listIterator(list)
	local i = 0
	local n = #list -- size of the list
	-- closure function to get next element
	return function()
		i = i + 1
		if i <= n then
			return list[i]
		end
	end
end

list = { "A", "B", "C", "D", "E" }
for element in listIterator(list) do
	print(element)
end
