#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

int main(int argc, char **argv)
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);

  lua_pushinteger(l, 42);
  lua_setglobal(l, "answer");

  char *code = "print(answer)";

  if (luaL_dostring(l, code) == LUA_OK)
  {
    lua_pop(l, lua_gettop(l));
  }

  lua_close(l);
  return 0;
}
