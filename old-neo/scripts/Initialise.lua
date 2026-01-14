-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================

local Init = require("Common"):New()

local this --> pointer to self (makes this/derived module(s) accessible in local helper functions)

-- ---[ Init Class Member ]------------------------------------------------------------------------- --{{{1
-- Initialise here what you like.

-- ---[ Sample Event Handler ]---------------------------------------------------------------------- --{{{1
-- Notice: The Handler ‘OnStartup()’ works out of the box and others (currently only fictional) will
-- hopefully be available in a future version of NeoMutt.

function Init:OnStartup() --{{{2
	print(">> " .. self.Name .. ":OnStartup() event raised. Parameter:", nil)

	this = self
end

function Init:OnFolderHook(mailbox) --{{{2
	print(">> " .. self.Name .. ":OnFolderHook() event raised. Parameter:", mailbox)
end
--}}}1

-- -------------------------------------------------------------------------------------------------
return Init
-- vim: foldmethod=marker
