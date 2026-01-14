-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================
--[[-> Annotations: {{{1
  - Unfortunately Lua 5.1 and maybe above has some discrepancies related to metatables/metamethods:
	  • __len is not re-definable for strings and tables respectively will be ignored
	  • __index and __newindex are bypassed via raw access (e.g. in table.insert and table.remove)
	  • __index and __newindex fired only for non existing keys. This makes it really difficult to
		handle access/modification events for tables/objects.
	  • the left-hand-side operator ‘#’ counts only items with a numeric index in a table, so it is
		useless for tables with mixed content.
  - Remark/Usage example for the herein provided base class:
	  • all classes should derive from the base class
			[env.sub1.subN.]MyClass = require('[folder.sub1.subN.]Class'):New()
	  • setting package.path and awareness of definition order is mostly mandatory
	  • create a new class from Class (Class.lua — this file)
			MyClass = require('Class'):New()
	  • create a new class like above by using copy constructor
			MyClass = require('Class'):Copy()					--> get all public member from Class
			MyClass = require('Class'):Copy(obj1, obj2, objN)	--> get public member from parameter
	  • create a new class from Lua’s native string object
			MyString = MyClass:New(string)
<-]]
--

-- ---[ Helper Definitions ]------------------------------------------------------------------------ --{{{1

local assert = function(v, message, level, ...) --{{{2
	if v then
		if message then
			return true, message, ...
		end
		return true, ...
	end
	error(message or "assertion failed!", tonumber(level) or 1)
end

local printf = printf
	or function(formatstring, ...) --{{{2
		local args = { ... }
		local i, p = 1, "%%[-+ #]?%d*%.?%d*([cdEefGgioqsuXx])"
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

		print(string.format(formatstring, unpack(args)))
	end

-- ---[ Events ]------------------------------------------------------------------------------------ --{{{1
-- NOTE: all events below are fictional and therefore not exposed by NeoMutt currently
-- TODO: implement member IsEvent, AddHandler() and DelHandler()
--	  - but recognise remarks in file header above
--	  -	this will sanitise getMT() below and make it more neat by using something like:
--			__newindex = function(t, k, v) if k.IsEvent then k:AddHandler(v) end; end;
--		or
--			__newindex = function(t, k, v) if k.IsEvent then k:AddHandler(v) end; rawset(t, k, v); end;
--
local events = {
	OnKey = {},
	OnSendHook = {},
	OnSend2Hook = {},
	OnFolderHook = {},
	OnBeforePurge = {},
}

local e = {}
function e:handle(event, ...) --{{{2
	local handled = false
	for i, call in pairs(events[event]) do
		handled = call.func(...) or false
		if handled then
			break
		end
	end
	return handled
end

function e:showhandler(event) --{{{2
	local e = event and events[event] or events
	assert(type(e) == "table", ("“%s” is not a regular event or it is not supported!"):format(e), 3)

	local header, footer = "-- ---[Eventhandler: %s]", "%s"
	local function writeout(event, handlers)
		local head = header:format(event)
		head = head .. string.rep("-", 68 - #head)
		print(head)
		for i, h in pairs(handlers) do
			printf("#%02d:\t%s defined in %s (%s)", i, h.func, h.class, h.class.Name)
		end
		printf(footer, "-- " .. string.rep("-", #head - 3))
	end

	if type(event) == "string" then
		writeout(event, e)
	else
		for event, handlers in pairs(e) do
			if 0 < #handlers then
				writeout(event, handlers)
			end
		end
	end
end

-- Provides a metatable for inheritance
local function getMT(members) --{{{2
	members = members or {}

	-- TODO: make newindex smarter — but recognise annotations in file header above
	--   - the main goal must be a consistent event handler list until next reload/initialising
	local newindex = function(t, k, v)
		if events[k] and type(v) == "function" then --> collect event handlers in table events and set up a global handler
			--> this notation allows usage of self within the event handlers otherwise
			--> table.insert(events[k], { func=v, class=t }) --> would also be sufficient
			table.insert(events[k], {
				func = function(...)
					return v(t, ...)
				end,
				class = t,
			})
			--> push the handler where NeoMutt can find it some day (this overrides otherwise created ones)
			--> maybe _G.mutt.events would be a better place for the event handler
			_G[k] = function(...)
				return e:handle(k, ...)
			end
		elseif k == "OnStartup" and type(v) == "function" then --> call OnStartup() pseudo handler
			v(t) --> useful for any kind of initialisation (e.g. variables, call helper functions)
		else
			rawset(t, k, v) --> transmit all public member (excepting event handler, those shouldn’t be in public scope)
		end
	end

	local mt = {
		__metatable = members, --> protect metatable (as long as members ~= nil) — used as return value for getmetatable()
		__index = members, --> provide inheritance with a pointer to parent
		__newindex = newindex,
		--		__call		= function(t, ...) print('mt.call:', unpack(arg)) end;	--> just an example — callable with Class(parlist)
		--		__tostring	= function(t) return t.Name or '<me>' end;				--> just an example — test usage with print(Class)
	}

	return mt
end
--}}}2

-- ---[ Base Class ]-------------------------------------------------------------------------------- --{{{1
-- Create local base class and its default member
local Class = setmetatable({
	Author = "Floyd Anderson",
	Const = require("Constants"),
	Name = "Class",
}, getMT())

-- Constructor
function Class:New(obj) --{{{2
	--[[-> Short Description
	Creates a new class or derive from an existing one. If obj owns a protected metatable, all members
	will be copied instead of instantiated. This prevents a script from aborting with the error:
		“cannot change a protected metatable”
<-]]
	--
	obj = obj or {}
	assert(type(obj) == "table", "Only classes can be inherited!", 4)
	local success, newobj = pcall(setmetatable, obj, getMT(self))
	if not success then
		newobj = {}
		for k, v in pairs(obj) do
			newobj[k] = v
		end
		newobj = setmetatable(newobj, getMT(self))
	end
	return newobj
end

-- Copy constructor
function Class:Copy(...) --{{{2
	--[[-> Short Description
	Creates a new class by copying all base class members (self or ...) and not by instantiate them.
	Basically self will be derived. This way the metamethod __metatable of the new class will always
	point to self. This constructor have to be used for multiple inheritance but always keep in mind
	that members with the same name from different classes overrides each other silently.
<-]]
	--
	local newobj = self:New()
	for i = 1, select("#", ...) do
		assert(type(select(i, ...)) == "table", "Only classes can be inherited!", 3)
		for k, v in pairs(select(i, ...)) do
			newobj[k] = v
		end
	end
	if not ... then
		for k, v in pairs(self) do
			newobj[k] = v
		end
	end
	return newobj
end

function Class:PrintMember(obj) --{{{2
	obj = obj or self
	assert(type(obj) == "table", "Argument is not an object.", 3)
	local i, len, tbl, header =
		0,
		0,
		{},
		"---[Member of " .. (obj.Name or ":Unnamed:") .. "]" .. ("-"):rep(20) .. "[" .. tostring(obj) .. "]---"
	for k, v in pairs(obj) do
		if len < #tostring(k) then
			len = #tostring(k)
		end
		table.insert(tbl, k)
	end
	table.sort(tbl, function(x, y)
		return tostring(x) < tostring(y)
	end)

	print("-- " .. header)
	for k, v in pairs(tbl) do
		i = i + 1
		printf("#%02d:\t%-" .. len .. "s\t%18s", i, v, rawget(obj, v))
	end
	print("-- " .. ("-"):rep(#header))
	tbl = nil
end

function Class:PrintHandler(event) --{{{2
	e:showhandler(event)
end
--}}}1

-- -------------------------------------------------------------------------------------------------
return Class
-- vim: foldmethod=marker
