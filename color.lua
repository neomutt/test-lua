local i = gui.get_focus()
local m = i:get_current_mailbox()

for e in m:emails() do
	e:set_color("color201")
end
