-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================

--[[-> WARNING <-]]
--
-- Following expressions MUST NOT be defined in the related redefinition itself due to the risk of a
-- circular reference (endless loop due to recursion).
local _tonumber = tonumber
local _stringformat = string.format

-- ---[ Redefinitions ]----------------------------------------------------------------------------- --{{{1

function assert(v, message, level, ...) --{{{2
	--[[-> Short Description
	Redefine assert(v [, message]) to allow a ‘level’ argument like in error(message [, level]). All
	parameter are optional except ‘v’ (short for value); ‘level’ is treated as number with base 10.
<-]]
	--
	if v then
		if message then
			return true, message, ...
		end
		return true, ...
	end
	error(message or "assertion failed!", tonumber(level) or 1)
end

function tonumber(value, base) --{{{2
	--[[-> Short Description — This is just a test, so FIXME!
	Redefine tonumber(e [, base]) to try to be locale independently and allow usage of decimal point
	in rational numbers formated as string. Should affect also scientific notation strings.
<-]]
	--
	return _tonumber(value, base) or _tonumber(tostring(value):gsub("%,", "."), base or 10)
end

function string.format(formatstring, ...) --{{{2
	--[[-> Short Description
	Redefine string.format to bypass datatype or argument error messages like:
		“bad argument #4 to 'format' (xxxxxx expected, got no value)” or
		“bad argument #4 to 'format' (xxxxxx expected, got nil)”
	If a number cast fails, NaN (-1,#IND/-nan) will be used.
<-]]
	--
	local args = { ... }
	local i, p = 1, "%%[-+ #]?%d*%.?%d*([cdEefGgioqsuXx])" --> format field pattern (captures a Type)
	for t in formatstring:gmatch(p) do
		if t == "s" or t == "q" then
			if type(args[i]) ~= "string" then
				args[i] = tostring(args[i])
			end
		else
			if type(args[i]) ~= "number" then
				args[i] = tonumber(args[i]) or (math.huge * 0)
			end
		end
		i = i + 1
	end

	return _stringformat(formatstring, unpack(args)) --> Note: Lua 5.1/5.2 => _G.unpack/table.unpack
end
--}}}2

-- ---[ Methods ]----------------------------------------------------------------------------------- --{{{1

function printf(s, ...) --{{{2
	print(s:format(...))
end
--}}}2

-- ---[ Namespace ]--------------------------------------------------------------------------------- --{{{1
-- Modify and adopt package search path for required modules
--[[-> MUST BE ADAPTED TO FIT YOUR OWN REQUIREMENTS! <-]]
--
local mod_dir = os.getenv("HOME") .. "/tmp/neomutt/scripts/"
package.path = mod_dir .. "?.lua;" .. package.path

-- Provide a namespace for users — within this every new object gets a ‘Name’ property applied based
-- on the object. Notice, an existing field will be overridden.
--[[-> MODIFY IT FOR YOUR OWN REQUIREMENTS! <-]]
--
local user = os.getenv("USER") or "johndoe"
USERS = { [user] = { Name = "namespace." .. user } }
setmetatable(USERS[user], {
	__newindex = function(t, k, v)
		rawset(t, k, v)
		--		printf('StartupScript-Debug USERS.%s: t = %s; k = %s; v = %s; t[k] = %s', user, t, k, v, t[k])
		if type(v) == "table" then
			rawset(v, "Name", k)
		end
	end,
	__tostring = function(t)
		return t.Name or "<me>"
	end, --> just defined as a sample for print(USERS[user]) below
})

-- Always be aware of the modules loading order
USERS[user].Const = require("Constants") --> useful for own constants (required in base class below)
USERS[user].Class = require("Class") --> base (pseudo) class for multiple inheritance
USERS[user].Common = require("Common") --> place where probably common methods lives
USERS[user].Init = require("Initialise") --> probably useful for some base initialisation
-- ---
USERS[user].Devel = require("Devel") --> nomen est omen

-- ---[ Quick ’n Dirty Tests ]---------------------------------------------------------------------- --{{{1
do
	return
end --> comment out this line to invoke some quick ’n dirty tests probably defined below

local class = USERS[user].Class

-- Below examples are best printed by running: `mutt -B` in a terminal.
print()
class:PrintMember()
class:PrintHandler()
print()
class:PrintMember(mutt)
class:PrintMember(USERS[user])
print()
class:PrintMember(USERS[user].Devel)
USERS[user].Devel:PrintMember()
print()
print(USERS[user])
--print()
--class:PrintMember(class.Const.mutt)
print()

do
	return
end
--}}}1

-- -------------------------------------------------------------------------------------------------
-- vim: foldmethod=marker
