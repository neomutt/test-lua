#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>

static void hook(lua_State *l, lua_Debug *ar)
{
  if ((ar->event == LUA_HOOKCALL) && lua_getinfo(l, "Snl", ar))
  {
    printf("Function (%s): %s\n", ar->what, ar->name ? ar->name : "(no name)");
    printf("Source: %s\n", ar->short_src);
    printf("Line: %d\n", ar->currentline);
  }
}

int main(void)
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);
  const char *luaCode = "function jj()\nprint('Hello from Lua!')\ntrace()\nend";
  luaL_dostring(l, luaCode);
  lua_sethook(l, hook, LUA_MASKCALL, 0);
  lua_getglobal(l, "jj");
  lua_pcall(l, 0, 0, 0);
  lua_close(l);
}
