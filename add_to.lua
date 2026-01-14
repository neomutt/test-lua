-- Include the fruit table
require("fruit")

-- Add a new function to the table
fruit.banana = function(msg)
	print(msg, msg)
end

fruit.apple("pippin")
fruit.banana("cavendish")
