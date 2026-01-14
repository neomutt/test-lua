local n = require("neomutt")

print("NeoMutt:", n:name())

print(n:num_accounts() .. " accounts")
for a in n:accounts() do
	print("  Account:", a:name())
	print("  " .. a:num_mailboxes() .. " mailboxes")
	for m in a:mailboxes() do
		print("    Mailbox:", m:name())
		print("    " .. m:num_emails() .. " emails")
		for e in m:emails() do
			print("      Email:", e:name())
		end
	end
end
