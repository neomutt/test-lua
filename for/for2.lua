inspect = require("inspect/inspect")

days = {
	["Mon"] = "Monday",
	["Tue"] = "Tuesday",
	["Wed"] = "Wednesday",
	["Thu"] = "Thursday",
	["Fri"] = "Friday",
	["Sat"] = "Saturday",
	["Sun"] = "Sunday",
}

print(days)
print(inspect(days))

for i, v in pairs(days) do
	print(i, v)
end
