function neolog(str)
	print(str)
end

function log(fmt, ...)
	neolog(string.format(fmt, ...))
end

log("number %d", 42)
