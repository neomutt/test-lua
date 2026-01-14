/**
 * @file
 * Lua Iterator
 *
 * @authors
 * Copyright (C) 2025 Richard Russon <rich@flatcap.org>
 *
 * @copyright
 * This program is free software: you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 2 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.  If not, see <http://www.gnu.org/licenses/>.
 */

/**
 * @page lua_iterator Lua Iterator
 *
 * Lua Iterator
 */

#include "config.h"
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdbool.h>
#include <stdio.h>
#include "mutt/lib.h"
#include "iterator.h"
#include "config2.h"
#include "global.h"
#include "gui.h"
#include "helpers.h"
#include "logging.h"
#include "module.h"
#include "neomutt.h"

/**
 * iterator_new - XXX
 */
int iterator_new(lua_State *l, void **arr, int len)
{
  struct LuaIterator *it = lua_newuserdata(l, sizeof(struct LuaIterator));
  it->array = arr;
  it->length = len;
  it->index = 0;
  it->type = strdup("Email");

  luaL_getmetatable(l, "Iterator");
  lua_setmetatable(l, -2);

  return 1; // userdata returned to Lua
}

/**
 * push_object_to_lua - XXX
 */
void push_object_to_lua(lua_State *l, void *elem)
{
}

/**
 * lua_iterator_cb_gc - XXX
 */
static int lua_iterator_cb_gc(lua_State *l)
{
  lua_debug(LL_DEBUG1, "garbage collection: %d\n", lua_gettop(l));

  struct LuaIterator *it = luaL_checkudata(l, 1, "Iterator");
  FREE(&it->type);
  lua_debug(LL_DEBUG1, "Iterator %p\n", it);

  return 1;
}

/**
 * lua_iterator_cb_next - XXX
 */
static int lua_iterator_cb_next(lua_State *l)
{
  // lua_debug(LL_DEBUG1, "lua_iterator_cb_next\n");
  struct LuaIterator *it = luaL_checkudata(l, 1, "Iterator");
  if (it->index >= it->length)
    return 0; // nil

  void *elem = it->array[it->index++];

  // push_object_to_lua(l, elem); // your existing Account/Mailbox/Email wrapper

  lua_pushinteger(l, it->index);
  lua_replace(l, lua_upvalueindex(2));

  struct Email **ud = lua_newuserdata(l, sizeof(struct Email *));
  *ud = elem;
  luaL_getmetatable(l, "Email");
  lua_setmetatable(l, -2);

  return 1;
}

/**
 * lua_iterator_cb_pairs_next - XXX
 */
static int lua_iterator_cb_pairs_next(lua_State *l)
{
  // lua_debug(LL_DEBUG1, "lua_iterator_cb_pairs_next\n");
  /* state = iterator userdata */
  struct LuaIterator *it = luaL_checkudata(l, 1, "Iterator");

  if (it->index >= it->length)
    return 0;

  void *elem = it->array[it->index++];

  // push_object_to_lua(l, elem); // your existing Account/Mailbox/Email wrapper

  lua_pushinteger(l, it->index);
  lua_replace(l, lua_upvalueindex(2));

  struct Email **ud = lua_newuserdata(l, sizeof(struct Email *));
  *ud = elem;
  luaL_getmetatable(l, "Email");
  lua_setmetatable(l, -2);

  return 2;
}

static int lua_iterator_cb_pairs(lua_State *l)
{
  // lua_debug(LL_DEBUG1, "lua_iterator_cb_pairs\n");
  /* arg #1 = iterator userdata */
  luaL_checkudata(l, 1, "Iterator");

  lua_pushcfunction(l, lua_iterator_cb_pairs_next); /* iteration function */
  lua_pushvalue(l, 1);                              /* state */
  lua_pushnil(l);                                   /* initial key */

  return 3;
}

/**
 * lua_iterator_cb_tostring - XXX - Implements ::lua_callback_t
 */
static int lua_iterator_cb_tostring(lua_State *l)
{
  // lua_debug(LL_DEBUG1, "lua_iterator_cb_tostring\n");
  struct Iterator *it = *(struct Iterator **) luaL_checkudata(l, 1, "Iterator");
  if (!it)
    return 0;

  struct Buffer *buf = buf_pool_get();
  buf_printf(buf, "It:%lX", (long) it);
  lua_pushstring(l, buf_string(buf));
  buf_pool_release(&buf);

  return 1;
}

/**
 * lua_iterator_cb_index - Callback for Lua Metamethod Index::__index() - Implements ::lua_callback_t
 */
static int lua_iterator_cb_index(lua_State *l)
{
  // lua_debug(LL_DEBUG1, "lua_iterator_cb_index\n");
  bool found = lua_index_lookup(l, "Iterator");
  if (found)
    return 1;

  return 0;
}

/**
 * IteratorMethods - Iterator Class Methods
 */
static const struct luaL_Reg IteratorMethods[] = {
  // clang-format off
  { "__call",     lua_iterator_cb_next     },
  { "__gc",       lua_iterator_cb_gc       },
  { "__index",    lua_iterator_cb_index    },
  { "__pairs",    lua_iterator_cb_pairs    },
  { "__tostring", lua_iterator_cb_tostring },
  { "next",       lua_iterator_cb_next     },
  { NULL, NULL },
  // clang-format on
};

/**
 * lua_iterator_class - Declare the Iterator Class
 */
void lua_iterator_class(lua_State *l)
{
  luaL_newmetatable(l, "Iterator");
  luaL_setfuncs(l, IteratorMethods, 0);
  lua_pop(l, 1);
}
