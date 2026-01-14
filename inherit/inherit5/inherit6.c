// people.c — updated with error checking / safety wrappers

#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <string.h>

/* Utility: check and get string field, returns default if missing */
static const char *get_string_field(lua_State *l, int index, const char *field,
                                    const char *def)
{
  lua_getfield(l, index, field);
  const char *val = lua_tostring(l, -1);
  lua_pop(l, 1);
  return val ? val : def;
}

/* Utility: check and get integer field, returns default if missing */
static int get_int_field(lua_State *l, int index, const char *field, int def)
{
  lua_getfield(l, index, field);
  int val = lua_isinteger(l, -1) ? (int) lua_tointeger(l, -1) : def;
  lua_pop(l, 1);
  return val;
}

/* Safe call helper */
static void safe_lua_call(lua_State *l, int nargs, int nresults)
{
  if (lua_pcall(l, nargs, nresults, 0) != LUA_OK)
  {
    const char *err = lua_tostring(l, -1);
    lua_pop(l, 1);
    fprintf(stderr, "Lua error: %s\n", err ? err : "unknown");
  }
}

/* ---------------- Person ---------------- */
static int person_new(lua_State *l)
{
  const char *name = luaL_checkstring(l, 2);
  int age = (int) luaL_checkinteger(l, 3);

  lua_newtable(l);
  lua_pushstring(l, name);
  lua_setfield(l, -2, "name");
  lua_pushinteger(l, age);
  lua_setfield(l, -2, "age");

  luaL_getmetatable(l, "Person");
  if (!lua_istable(l, -1))
    return luaL_error(l, "Person missing");
  lua_setmetatable(l, -2);
  return 1;
}

static int person_greet(lua_State *l)
{
  const char *name = get_string_field(l, 1, "name", "(no name)");
  printf("Hi, I'm %s\n", name);
  return 0;
}

/* ---------------- Employee ---------------- */
static int employee_greet(lua_State *l)
{
  const char *name = get_string_field(l, 1, "name", "(no name)");
  const char *role = get_string_field(l, 1, "role", "(no role)");
  printf("Hi, I'm %s and I work as a %s\n", name, role);
  return 0;
}

static int employee_new(lua_State *l)
{
  const char *name = luaL_checkstring(l, 2);
  int age = (int) luaL_checkinteger(l, 3);
  const char *role = luaL_checkstring(l, 4);

  lua_getglobal(l, "Person");
  if (!lua_istable(l, -1))
    return luaL_error(l, "Person class not found");

  lua_getfield(l, -1, "new");
  if (!lua_isfunction(l, -1))
    return luaL_error(l, "Person.new not found");

  lua_pushvalue(l, -2); // Person as self
  lua_pushstring(l, name);
  lua_pushinteger(l, age);
  safe_lua_call(l, 3, 1); // call Person.new, get obj

  lua_pushstring(l, role);
  lua_setfield(l, -2, "role");

  luaL_getmetatable(l, "Employee");
  lua_setmetatable(l, -2);
  return 1;
}

/* Custom __index for Employee */
static int employee_index(lua_State *l)
{
  const char *key = luaL_checkstring(l, 2);

  if (!lua_getmetatable(l, 1))
  {
    lua_pushnil(l);
    return 1;
  }

  lua_pushstring(l, key);
  lua_rawget(l, -2);
  if (!lua_isnil(l, -1))
    return 1;
  lua_pop(l, 1);

  if (lua_getmetatable(l, -1))
  {
    lua_pushstring(l, key);
    lua_rawget(l, -2);
    if (!lua_isnil(l, -1))
      return 1;
    lua_pop(l, 1);
    lua_pop(l, 1);
  }
  else
  {
    lua_pop(l, 1);
  }

  lua_getfield(l, 1, key);
  return 1;
}

/* ---------------- Registration ---------------- */
int luaopen_people(lua_State *l)
{
  // Person
  luaL_newmetatable(l, "Person");
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");
  lua_pushcfunction(l, person_new);
  lua_setfield(l, -2, "new");
  lua_pushcfunction(l, person_greet);
  lua_setfield(l, -2, "greet");
  lua_newtable(l);
  luaL_getmetatable(l, "Person");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Person");

  // Employee
  luaL_newmetatable(l, "Employee");
  lua_pushcfunction(l, employee_new);
  lua_setfield(l, -2, "new");
  lua_pushcfunction(l, employee_greet);
  lua_setfield(l, -2, "greet");
  lua_pushcfunction(l, employee_index);
  lua_setfield(l, -2, "__index");
  luaL_getmetatable(l, "Person");
  lua_setmetatable(l, -2);
  lua_newtable(l);
  luaL_getmetatable(l, "Employee");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Employee");
  return 0;
}

#ifdef BUILD_TEST_MAIN
int main(void)
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);
  lua_pushcfunction(l, luaopen_people);
  lua_call(l, 0, 0);
  if (luaL_dofile(l, "test.lua") != LUA_OK)
  {
    const char *err = lua_tostring(l, -1);
    fprintf(stderr, "Lua error: %s\n", err ? err : "unknown");
  }
  lua_close(l);
  return 0;
}
#endif
