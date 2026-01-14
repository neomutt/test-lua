local i = gui.get_focus()
local m = i:get_current_mailbox()

local count = 0
local chars = { "⭐", "🛟", "🙂", "♥️ ", "🔔" }

for e in m:emails() do
	s = e:get_subject()
	s = chars[count + 1] .. s
	e:set_subject(s)
	count = (count + 1) % 5
end
