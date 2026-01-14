local i = gui.get_focus()
local m = i:get_current_mailbox()

local yellow = { "⭐", "💡", "🙂", "⚠️", "🔔" }
local red = { "🩸", "🛟", "🚨", "♥️", "🍓" }
local green = { "🦜", "🦚", "🐸", "🐢", "🦎" }

for e in m:emails() do
	e:set_expando(1, yellow[math.random(1, 12)])
	e:set_expando(2, red[math.random(1, 12)])
	e:set_expando(3, green[math.random(1, 12)])
end
