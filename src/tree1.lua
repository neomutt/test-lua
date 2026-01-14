-- Example Lua script to traverse and dump the NeoMutt tree
-- Assuming the C module is called 'neomutt_tree' and exposes:
--   neomutt_tree.root() -> returns the root node
--   node:type(), node:name(), node:children() -> Lua-bound methods

local tree = require("neomutt_tree")

-- Recursively walk and print the tree
local function dump(node, indent)
	indent = indent or ""
	print(string.format("%s%s: %s", indent, node:type(), node:name() or "(unnamed)"))
	for child in node:children() do
		dump(child, indent .. "  ")
	end
end

-- Get the root of the NeoMutt configuration tree
dump(tree.root())
