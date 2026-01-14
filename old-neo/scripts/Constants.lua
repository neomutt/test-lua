-- Lua ignores this (first) line for the ability of a shebang definition (e.g. ‘#!/usr/bin/env lua’)
-- =================================================================================================

local const = {}

-- ---[ Math ]-------------------------------------------------------------------------------------- --{{{1

const.math = {
	--> minimal/maximal integer value in Lua 5.1.x (see <http://lua-users.org/wiki/IntegerDomain>)
	INT_MAX = 9.0071992547409940e+015,
	INT_MIN = 9.0071992547409940e-015,
	NaN = (math.huge * 0),
	--> powers of 10 (-15—15) for faster access
	POW10 = {
		[-15] = 1e-15,
		[-14] = 1e-14,
		[-13] = 1e-13,
		[-12] = 1e-12,
		[-11] = 1e-11,
		[-10] = 1e-10,
		[-09] = 1e-09,
		[-08] = 1e-08,
		[-07] = 1e-07,
		[-06] = 1e-06,
		[-05] = 1e-05,
		[-04] = 1e-04,
		[-03] = 1e-03,
		[-02] = 1e-02,
		[-01] = 1e-01,
		[000] = 1e+00,
		[001] = 1e+01,
		[002] = 1e+02,
		[003] = 1e+03,
		[004] = 1e+04,
		[005] = 1e+05,
		[006] = 1e+06,
		[007] = 1e+07,
		[008] = 1e+08,
		[009] = 1e+09,
		[010] = 1e+10,
		[011] = 1e+11,
		[012] = 1e+12,
		[013] = 1e+13,
		[014] = 1e+14,
		[015] = 1e+15,
	},
	--> rounding limit taken from .NET Framework (Math.doubleRoundLimit)
	ROUND_LIMIT = 10 ^ 16,
	--> rounding modes taken from .NET Framework (System.MidpointRounding)
	ROUND_MODE = { ToEven = 0, AwayFromZero = 1, [0] = 0, [1] = 1 },
	--> maximal rounding digits taken from .NET Framework (Math.maxRoundingDigits)
	ROUND_MAXDIGITS = 15,
}

-- ---[ Text ]-------------------------------------------------------------------------------------- --{{{1

const.text = {
	--> end of line (EOL) strings – can be used dynamically when the Lua host provides some system
	--	information like has('unix') in Vim or editor.EOLMode in SciTE (e.g. EOL[editor.EOLMode]),
	--	also have a look at <https://stackoverflow.com/questions/295052>
	EOL = { [0] = "\r\n", [1] = "\r", [2] = "\n" },
}

-- ---[ Mutt ]-------------------------------------------------------------------------------------- --{{{1

const.mutt = {
	ABORT = -1,
	NO = 0,
	YES = 1,
	ASKNO = 2,
	ASKYES = 3,
}
--}}}1

-- -------------------------------------------------------------------------------------------------
return const
-- vim: foldmethod=marker
