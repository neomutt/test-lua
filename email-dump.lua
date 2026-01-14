local fields = {
	"attach_total",
	"date_sent",
	"flagged",
	"old",
	"read",
	"replied",
	"tags",
	"bcc",
	"cc",
	"from",
	"message_id",
	"reply_to",
	"sender",
	"subject",
	"to",
	"x_label",
}

local i = gui.get_focus()
local m = i:get_current_mailbox()
local e = i:get_current_email()

for n, f in ipairs(fields) do
	print(f .. " = " .. e[f])
end
