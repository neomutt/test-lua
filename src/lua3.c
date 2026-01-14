#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

#define LUA_NODE_MT "HeteroTree.Node"

/**
 * enum NodeType - XXX
 */
typedef enum
{
  NODE_INT,
  NODE_STR,
  NODE_CONTAINER
} NodeType;

/**
 * struct Node - XXX
 */
typedef struct Node
{
  NodeType type;
  /* type-specific data */
  union
  {
    long ival;
    char *sval;
  } data;

  /* children (only used for container nodes) */
  struct Node **children;
  size_t nchildren;
  size_t children_cap;

  /* simple reference counting to avoid double-free if Lua shares nodes */
  int refcount;
} Node;

static void node_decref(Node *n);

/**
 * struct LuaNode
 */
typedef struct
{
  Node *node;
  int owned_by_lua; /* if true, __gc will decref the node */
} LuaNode;

/**
 * node_new - XXX
 */
static Node *node_new(NodeType type)
{
  Node *n = (Node *) malloc(sizeof(Node));
  if (!n)
    return NULL;
  n->type = type;
  n->data.sval = NULL;
  n->children = NULL;
  n->nchildren = 0;
  n->children_cap = 0;
  n->refcount = 1;
  return n;
}

/**
 * node_incref - XXX
 */
static void node_incref(Node *n)
{
  if (n)
    n->refcount++;
}

/**
 * node_add_child - XXX
 */
static void node_add_child(Node *container, Node *child)
{
  if (!container || container->type != NODE_CONTAINER || !child)
    return;
  if (container->nchildren == container->children_cap)
  {
    size_t newcap = container->children_cap ? container->children_cap * 2 : 4;
    Node **tmp = realloc(container->children, newcap * sizeof(Node *));
    if (!tmp)
      return; /* OOM: silently ignore for brevity */
    container->children = tmp;
    container->children_cap = newcap;
  }
  node_incref(child); /* container owns a ref to child */
  container->children[container->nchildren++] = child;
}

/**
 * node_free - XXX
 */
static void node_free(Node *n)
{
  if (!n)
    return;
  if (n->type == NODE_STR)
  {
    free(n->data.sval);
  }
  if (n->children)
  {
    for (size_t i = 0; i < n->nchildren; ++i)
    {
      node_decref(n->children[i]);
    }
    free(n->children);
  }
  free(n);
}

/**
 * node_decref - XXX
 */
static void node_decref(Node *n)
{
  if (!n)
    return;
  n->refcount--;
  if (n->refcount <= 0)
  {
    node_free(n);
  }
}

/**
 * check_lua_node - utility: check and get userdata
 */
static LuaNode *check_lua_node(lua_State *l, int idx)
{
  return (LuaNode *) luaL_checkudata(l, idx, LUA_NODE_MT);
}

/**
 * push_lua_node - push a new Lua userdata that wraps an existing C Node*
 *
 * If 'take_ownership' is true, Lua will decref the node on __gc.
 * If false, the C side must manage lifecycle.
 */
static int push_lua_node(lua_State *l, Node *node, int take_ownership)
{
  LuaNode *ud = (LuaNode *) lua_newuserdata(l, sizeof(LuaNode));
  ud->node = node;
  ud->owned_by_lua = take_ownership ? 1 : 0;
  /* set metatable */
  luaL_getmetatable(l, LUA_NODE_MT);
  lua_setmetatable(l, -2);
  return 1;
}

/**
 * l_new_int - XXX
 */
static int l_new_int(lua_State *l)
{
  long v = luaL_checkinteger(l, 1);
  Node *n = node_new(NODE_INT);
  n->data.ival = v;
  push_lua_node(l, n, 1);
  return 1;
}

/**
 * l_new_str - XXX
 */
static int l_new_str(lua_State *l)
{
  const char *s = luaL_checkstring(l, 1);
  Node *n = node_new(NODE_STR);
  n->data.sval = strdup(s);
  push_lua_node(l, n, 1);
  return 1;
}

/**
 * l_new_container - XXX
 */
static int l_new_container(lua_State *l)
{
  Node *n = node_new(NODE_CONTAINER);
  push_lua_node(l, n, 1);
  return 1;
}

/**
 * l_node_add_child - XXX
 */
static int l_node_add_child(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  LuaNode *child_ud = check_lua_node(l, 2);
  if (ud->node->type != NODE_CONTAINER)
  {
    return luaL_error(l, "add_child: receiver is not a container node");
  }
  node_add_child(ud->node, child_ud->node);
  return 0;
}

/**
 * l_node_type - XXX
 */
static int l_node_type(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  switch (ud->node->type)
  {
    case NODE_INT:
      lua_pushstring(l, "int");
      break;
    case NODE_STR:
      lua_pushstring(l, "str");
      break;
    case NODE_CONTAINER:
      lua_pushstring(l, "container");
      break;
    default:
      lua_pushstring(l, "unknown");
      break;
  }
  return 1;
}

/**
 * l_node_children - XXX
 */
static int l_node_children(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  if (ud->node->type != NODE_CONTAINER)
  {
    lua_newtable(l);
    return 1;
  }
  lua_newtable(l);
  for (size_t i = 0; i < ud->node->nchildren; ++i)
  {
    push_lua_node(l, ud->node->children[i], 0); /* do not transfer ownership; container keeps ref */
    lua_rawseti(l, -2, (int) i + 1);
  }
  return 1;
}

/**
 * node_dump_to_lua - XXX
 */
static void node_dump_to_lua(lua_State *l, Node *n, int indent)
{
  /* push a string onto the Lua stack representing this node line */
  luaL_Buffer b;
  luaL_buffinit(l, &b);
  for (int i = 0; i < indent; ++i)
    luaL_addchar(&b, ' ');
  switch (n->type)
  {
    case NODE_INT:
    {
      char tmp[64];
      snprintf(tmp, sizeof(tmp), "INT %ld\n", n->data.ival);
      luaL_addstring(&b, tmp);
      break;
    }
    case NODE_STR:
      luaL_addstring(&b, "STR \"");
      luaL_addstring(&b, n->data.sval ? n->data.sval : "");
      luaL_addstring(&b, "\"\n");
      break;
    case NODE_CONTAINER:
      luaL_addstring(&b, "CONTAINER\n");
      break;
  }
  luaL_pushresult(&b);
  /* Now append and recursively process children if any */
  /* We'll append strings on Lua stack and concatenate later. */
  if (n->type == NODE_CONTAINER)
  {
    for (size_t i = 0; i < n->nchildren; ++i)
    {
      node_dump_to_lua(l, n->children[i], indent + 2);
    }
  }
}

/**
 * l_node_dump - XXX
 */
static int l_node_dump(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  /* We'll construct a large string by collecting pieces on the stack, then concat */
  int top_before = lua_gettop(l);
  node_dump_to_lua(l, ud->node, 0);
  /* now concatenate all the strings we pushed */
  int top_after = lua_gettop(l);
  int nstrings = top_after - top_before;
  if (nstrings <= 0)
  {
    lua_pushstring(l, "");
    return 1;
  }
  lua_concat(l, nstrings);
  /* single concatenated string on top */
  return 1;
}

/**
 * l_node_tostring -- __tostring metamethod
 */
static int l_node_tostring(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  switch (ud->node->type)
  {
    case NODE_INT:
      lua_pushfstring(l, "Node<int:%d>", ud->node->data.ival);
      break;
    case NODE_STR:
      lua_pushfstring(l, "Node<str:%s>", ud->node->data.sval ? ud->node->data.sval : "");
      break;
    case NODE_CONTAINER:
      lua_pushstring(l, "Node<container>");
      break;
    default:
      lua_pushstring(l, "Node<unknown>");
  }
  return 1;
}

/**
 * l_node_gc - __gc metamethod: decrement refcount
 *
 * (Lua releases its ownership)
 */
static int l_node_gc(lua_State *l)
{
  LuaNode *ud = check_lua_node(l, 1);
  if (ud->node && ud->owned_by_lua)
  {
    node_decref(ud->node);
    ud->node = NULL;
    ud->owned_by_lua = 0;
  }
  return 0;
}

/**
 * node_methods - XXX
 */
static const struct luaL_Reg node_methods[] = {
  { "add_child", l_node_add_child },
  { "children",  l_node_children  },
  { "type",      l_node_type      },
  { "dump",      l_node_dump      },
  { NULL, NULL },
};

/**
 * tree_class - XXX
 */
void tree_class(lua_State *l)
{
  /* create metatable for node userdata */
  luaL_newmetatable(l, LUA_NODE_MT);

  /* metatable.__index = methods table */
  lua_newtable(l);
  luaL_setfuncs(l, node_methods, 0);
  lua_setfield(l, -2, "__index");

  /* metamethods */
  lua_pushcfunction(l, l_node_tostring);
  lua_setfield(l, -2, "__tostring");
  lua_pushcfunction(l, l_node_gc);
  lua_setfield(l, -2, "__gc");

  lua_pop(l, 1); /* pop metatable */
}

/**
 * luaopen_tree - XXX
 */
static int luaopen_tree(lua_State *l)
{
  /* module table */
  lua_newtable(l);
  lua_pushcfunction(l, l_new_int);
  lua_setfield(l, -2, "new_int");
  lua_pushcfunction(l, l_new_str);
  lua_setfield(l, -2, "new_str");
  lua_pushcfunction(l, l_new_container);
  lua_setfield(l, -2, "new_container");

  return 1;
}

/**
 * main - XXX
 */
int main()
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);

  tree_class(l);

  /* register module 'tree' (so Lua can do local tree = require 'tree') */
  luaL_requiref(l, "tree", luaopen_tree, 1);
  lua_pop(l, 1);

  const char *script =
    "local tree = require('tree')\n"

    "local root = tree.new_container()\n"
    "local c1 = tree.new_container()\n"
    "local i1 = tree.new_int(42)\n"
    "local s1 = tree.new_str('hello')\n"

    "c1:add_child(i1)\n"
    "c1:add_child(s1)\n"
    "root:add_child(c1)\n"
    "root:add_child(tree.new_int(7))\n"
    "\n"

    "print('root type:', root:type())\n"
    "print('dump:\\n' .. root:dump())\n"
    "\n"

    "-- iterate children using :children()\n"
    "local ch = root:children()\n"
    "for i=1,#ch do\n"
    "  print('child', i, tostring(ch[i]))\n"
    "end\n";

  if (luaL_dostring(l, script) != LUA_OK)
  {
    const char *err = lua_tostring(l, -1);
    fprintf(stderr, "Lua error: %s\n", err);
    lua_pop(l, 1);
  }

  lua_close(l);
  return 0;
}
