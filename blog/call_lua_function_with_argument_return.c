#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

int main(int argc, char **argv)
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);

  if (luaL_dofile(l, "call_lua_function_with_argument_return.lua") == LUA_OK)
  {
    lua_pop(l, lua_gettop(l));
  }

  // Put the function to be called onto the stack
  lua_getglobal(l, "my_function");
  lua_pushinteger(l, 3); // first argument
  lua_pushinteger(l, 4); // second argument

  // Execute my_function with 2 arguments and 1 return value
  if (lua_pcall(l, 2, 1, 0) == LUA_OK)
  {
    // Check if the return is an integer
    if (lua_isinteger(l, -1))
    {
      // Convert the return value to integer
      int result = lua_tointeger(l, -1);

      // Pop the return value
      lua_pop(l, 1);
      printf("Result: %d\n", result);
    }
    // Remove the function from the stack
    lua_pop(l, lua_gettop(l));
  }

  lua_close(l);
  return 0;
}
