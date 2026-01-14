#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

int main(int argc, char **argv)
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);

  char *code = "print(return)"; // intentional error

  if (luaL_dostring(l, code) != LUA_OK)
  {
    puts(lua_tostring(l, lua_gettop(l)));
    lua_pop(l, lua_gettop(l));
  }

  lua_close(l);
  return 0;
}
