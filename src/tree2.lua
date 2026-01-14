-- Lua script to walk and dump the NeoMutt tree
-- Assumes C bindings expose userdata types:
--   NeoMutt, Account, Mailbox, Email
-- with methods: name(), accounts(), mailboxes(), emails()

local function dump_email(e, indent)
	print(string.rep("\t", indent) .. "Email: ")
	print(string.rep("\t", indent) .. "Email: " .. e:name())
end

local function dump_mailbox(m, indent)
	print(string.rep("\t", indent) .. "Mailbox: ")
	print(string.rep("\t", indent) .. "Mailbox: " .. m:name())
	for e in m:emails() do
		dump_email(e, indent + 1)
	end
end

local function dump_account(a, indent)
	print(string.rep("\t", indent) .. "Account: ")
	print(string.rep("\t", indent) .. "Account: " .. a:name())
	for m in a:mailboxes() do
		dump_mailbox(m, indent + 1)
	end
end

local function dump_neomutt(n)
	print("NeoMutt: ")
	print("NeoMutt: " .. n:name())
	for a in n:accounts() do
		dump_account(a, 1)
	end
end

-- Example usage:
local nm = neomutt.setup()
dump_neomutt(nm)
