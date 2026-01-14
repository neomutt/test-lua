local logfile = io.open("log.txt", "a")

function log(fmt, ...)
	if not logfile then
		return
	end
	local message = string.format(fmt, ...)
	logfile:write(message)
	logfile:flush() -- ensure immediate write
end

-- local n = require('neomutt')
local n = neomutt

log("NeoMutt: %s\n", n:name())

log("%d accounts\n", n:num_accounts())
for a in n:accounts() do
	log("  Account: %s\n", a:name())
	log("  %d mailboxes\n", a:num_mailboxes())
	for m in a:mailboxes() do
		log("    Mailbox: %s\n", m:name())
		log("    %d emails\n", m:num_emails())
		for e in m:emails() do
			log("      Email: %s\n", e:name())
		end
	end
end
