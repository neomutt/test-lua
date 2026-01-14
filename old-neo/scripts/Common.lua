-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================

local Common = require("Class"):New()
local MUTT = Common.Const.mutt
local MATH = Common.Const.math

local this --> pointer to self (makes this/derived module(s) accessible in local helper functions)

-- ---[ Common Class Member ]----------------------------------------------------------------------- --{{{1

function Common:sign(number) --{{{2
	--[[-> Short Description
	Returns -1 for negative, 1 for positive number and 0 otherwise.
<-]]
	--
	return ((number < 0) and -1) or ((number > 0) and 1) or 0
end

function Common:trunc(number, digits) --{{{2
	--[[-> Short Description
	Returns a stripped to length of digits and rounded number (IEEE 754).
	If digits is 0z(the default) it works like rounding towards zero:
		number < 0 and math.ceil(number) or math.floor(number)
	Note: Look for Lua’s default rounding length (LUA_NUMBER_FMT) at:
	  - [1] <https://www.lua.org/source/5.1/luaconf.h.html>
	  - [2] <https://www.lua.org/source/5.2/luaconf.h.html>
<-]]
	--
	local msg = "trunc: digits is out of supported bounds (0-" .. MATH.ROUND_MAXDIGITS
	local pow10 = MATH.POW10[digits or 0] or error(msg, 2)
	--	local pow10 = MATH.POW10[digits or 0] or error('trunc: digits is out of supported bounds (0-15).', 2)

	return (math.modf(number * pow10) / pow10)
end

function Common:ConvertColour(colour) --{{{2
	--[[-> Short Description
	Returns a colour value converted between hexadecimal and decimal.
<-]]
	--
	local bgr, h = tostring(colour):gsub("^#(%x%x)(%x%x)(%x%x)$", "%3%2%1", 1)
	local win, d = tostring(colour):gsub("^(%d+)$", "%1", 1)
	win = tonumber(win)

	if h == 1 then --> rgb2win conversion
		colour = tonumber(bgr, 16)
	elseif d == 1 and (0 <= win and win <= 0xffffff) then --> win2rgb conversion
		colour = string.format("%06x", win):gsub("^(%x%x)(%x%x)(%x%x)$", "#%3%2%1")
	else
		colour = nil
	end

	return colour
end

function Common:GetDivRemHash(s) --{{{2
	--[[-> Short Description
	Returns a 24 bit Hash by using the division-remainder-method (modulo).
<-]]
	--
	local h, s = 0, tostring(s)
	for i = 1, s:len() do
		h = (128 * h + s:byte(i)) % 16777213 --> denominator must be a prime number
	end

	return h
end
--}}}2

-- ---[ Sample Event Handler ]---------------------------------------------------------------------- --{{{1
-- Notice: The Handler ‘OnStartup()’ works out of the box and others (currently only fictional) will
-- hopefully be available in a future version of NeoMutt.

function Common:OnStartup() --{{{2
	print(">> " .. self.Name .. ":OnStartup() event raised. Parameter:", nil)

	this = self
end
--}}}1

-- -------------------------------------------------------------------------------------------------
return Common
-- vim: foldmethod=marker
