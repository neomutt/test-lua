-- Open the log file in append mode
local logfile = io.open("log.txt", "a")

-- Define a logging function
local function log(fmt, ...)
	if not logfile then
		return
	end
	local message = string.format(fmt, ...)
	logfile:write(message, "\n")
	logfile:flush() -- optional, ensures immediate write
end

-- Example usage
log("Program started: PID=%d", 1234)
log("Value of x = %.2f", 3.14159)
log("Status: %s", "OK")

-- Close when done
logfile:close()
