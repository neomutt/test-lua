-- Dated logging

local oldPrint = print
print = function(...)
	oldPrint(os.date("%Y-%m-%d %H:%M:%S: "), ...)
end
