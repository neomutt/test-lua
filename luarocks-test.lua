found, runner = pcall(require, "busted.runner")
if not found then
	print("Please install busted, e.g. with luarocks:")
	print(" %% luarocks install busted")
	os.exit(1)
end

print("Success")
