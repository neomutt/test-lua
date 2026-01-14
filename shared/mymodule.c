// gcc -O2 -fPIC -shared -o mymodule.so mymodule.c

#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>

// The function to be called from Lua
static int l_greet(lua_State *L)
{
  const char *name = luaL_checkstring(L, 1); // get first argument
  lua_pushfstring(L, "Hello, %s!", name);    // push return value
  return 1;                                  // number of return values
}

// Module's function registration
static const struct luaL_Reg mymodule[] = {
  { "greet", l_greet },
  { NULL, NULL },
};

// Lua module entry point
int luaopen_mymodule(lua_State *L)
{
  luaL_newlib(L, mymodule);
  return 1;
}
