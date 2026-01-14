it = nm:accounts()
while true do
	local acc = it:next()
	if not acc then
		break
	end
	print(acc:name())
end

it = nm:accounts()
for acc in it do
	print(acc:name())
end

for acc in nm:accounts() do
	print(acc:name())
end
