// Minimal C implementation of "class-like" inheritance for Lua
// Person -> Employee, with :new() and :greet()

#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

// ------------------ Person methods ------------------
int person_new(lua_State *l)
{
  const char *name = luaL_checkstring(l, 1);
  int age = luaL_checkinteger(l, 2);

  lua_newtable(l); // obj
  lua_pushstring(l, name);
  lua_setfield(l, -2, "name");
  lua_pushinteger(l, age);
  lua_setfield(l, -2, "age");

  luaL_getmetatable(l, "PersonMT");
  lua_setmetatable(l, -2);
  return 1;
}

int person_greet(lua_State *l)
{
  lua_getfield(l, 1, "name");
  const char *name = lua_tostring(l, -1);
  printf("Hi, I'm %s\n", name);
  return 0;
}

// ------------------ Employee methods ------------------
int employee_new(lua_State *l)
{
  const char *name = luaL_checkstring(l, 1);
  int age = luaL_checkinteger(l, 2);
  const char *role = luaL_checkstring(l, 3);

  // Call Person.new(self, name, age)
  luaL_getmetatable(l, "PersonMT");
  lua_getfield(l, -1, "new"); // Person.new
  lua_pushstring(l, name);
  lua_pushinteger(l, age);
  lua_call(l, 2, 1); // returns obj

  lua_pushstring(l, role);
  lua_setfield(l, -2, "role");

  // Set Employee metatable
  luaL_getmetatable(l, "EmployeeMT");
  lua_setmetatable(l, -2);
  return 1;
}

int employee_greet(lua_State *l)
{
  lua_getfield(l, 1, "name");
  const char *name = lua_tostring(l, -1);
  lua_pop(l, 1);
  lua_getfield(l, 1, "role");
  const char *role = lua_tostring(l, -1);
  printf("Hi, I'm %s and I work as a %s\n", name, role);
  return 0;
}

int inherit(lua_State *l)
{
  const char *key = luaL_checkstring(l, 2);

  // Look in EmployeeMT
  lua_getmetatable(l, 1);
  lua_getfield(l, -1, key);
  if (!lua_isnil(l, -1))
    return 1;
  lua_pop(l, 1);

  // Fallback to PersonMT
  lua_getfield(l, -1, "__fallback");
  lua_getfield(l, -1, key);
  return 1;
}

// ------------------------------------------------------
// Register types and inheritance
// ------------------------------------------------------
int luaopen_people(lua_State *l)
{
  // PersonMT ---------------------------------------------------
  luaL_newmetatable(l, "PersonMT");
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  lua_pushcfunction(l, person_new);
  lua_setfield(l, -2, "new");

  lua_pushcfunction(l, person_greet);
  lua_setfield(l, -2, "greet");

  // Person class table
  lua_newtable(l);
  luaL_getmetatable(l, "PersonMT");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Person");

  // EmployeeMT -------------------------------------------------
  luaL_newmetatable(l, "EmployeeMT");

  // Employee.__index = EmployeeMT
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  // Set EmployeeMT.__index = PersonMT fallback
  luaL_getmetatable(l, "PersonMT");
  lua_setfield(l, -2, "__fallback");

  // Override greet
  lua_pushcfunction(l, employee_greet);
  lua_setfield(l, -2, "greet");

  lua_pushcfunction(l, employee_new);
  lua_setfield(l, -2, "new");

  // __index metamethod implementing inheritance
  lua_pushcfunction(l, inherit);
  lua_setfield(l, -2, "__index");

  // Employee class table
  lua_newtable(l);
  luaL_getmetatable(l, "EmployeeMT");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Employee");

  return 0;
}

int main()
{
  return 0;
}
