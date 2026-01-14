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

#ifndef MUTT_LUA_ITERATOR_H
#define MUTT_LUA_ITERATOR_H

#include <lua.h>

struct LuaIterator
{
  void **array; // pointer to array of pointers (Account*, Mailbox*, Email*)
  int length;
  int index;        // current position
  const char *type; // e.g. "Account"
};

int iterator_new(lua_State *l, void **arr, int len);

#endif /* MUTT_LUA_ITERATOR_H */
