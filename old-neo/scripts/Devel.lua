-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================

local Devel = require("Common"):New()
local MUTT = Devel.Const.mutt

local this --> pointer to self (makes this/derived module(s) accessible in local helper functions)

-- ---[ Devel Class Member ]------------------------------------------------------------------------ --{{{1

function Devel:DebugOnKey() --{{{2
	printf("[%s]: hello from DebugOnKey() in %s", os.date("%F %T"), self.Name)
end

function Devel:DebugPrint() --{{{2
	local timestamp = os.date("%F %T")
	printf("[%s]:Devel: const MUTT_ABORT: %s", "#1", MUTT.ABORT)
	printf("[%s]:Devel: mutt.pager.tabstop: default=%d; current=%d", "#2", unpack(mutt.pager.tabstop))
	printf("[%s]:Devel: 24 bit Hash of “%s”: %s", timestamp, mutt.VERSION, self:GetDivRemHash(mutt.VERSION))
	printf("[%s]:Devel: converted colour: hex=%s; dec=%d", "#4", "#839496", self:ConvertColour("#839496"))
	printf("[%s]:Devel: truncate rounding %.14g to %d digits = %g", "#5", math.pi, 5, self:trunc(math.pi, 5))
end

-- ---[ Sample Event Handler ]---------------------------------------------------------------------- --{{{1
-- Notice: The Handler ‘OnStartup()’ works out of the box and others (currently only fictional) will
-- hopefully be available in a future version of NeoMutt.

function Devel:OnStartup() --{{{2
	print(">> " .. self.Name .. ":OnStartup() event raised. Parameter:", nil)

	this = self

	mutt.pager = { tabstop = { 8, 4 } }
	self:DebugPrint()
end

function Devel:OnFolderHook(mailbox) --{{{2
	print(">> " .. self.Name .. ":OnFolderHook() event raised. Parameter:", mailbox)
end

function Devel:OnBeforePurge(what) --{{{2
	print(">> " .. self.Name .. ":OnBeforePurge() event raised. Parameter:", what)
end

function Devel:OnKey(key, shift, ctrl, alt, char) --{{{2
	--[[-> Short Description
	Fictional event handler which allows doing useful stuff pressing several key combos.
	Example of some fictional keycodes (decimal):
		Shift=16, Ctrl=17, Alt=18, CapsLock=20, ESC=27, KeyPadPlus=107, KeyPadMinus=109, F3=114
<-]]
	--	print('>> '..self.Name..':OnKey() event raised. Parameter:', key, shift, ctrl, alt, char)

	local keycode, modKey = 0, 0
	if shift then
		modKey = modKey + 16
	end
	if ctrl then
		modKey = modKey + 17
	end
	if alt then
		modKey = modKey + 18
	end

	if key == 27 then
		self:DebugOnKey()
	end
end
--}}}1

-- -------------------------------------------------------------------------------------------------
return Devel
-- vim: foldmethod=marker
