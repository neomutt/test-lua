#include <stdio.h>
#include <string.h>
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

int main(void)
{
  char buff[256];
  int error;
  lua_State *l = luaL_newstate(); /* opens Lua */
  luaL_openlibs(l);               /* opens the standard libraries */

  while (fgets(buff, sizeof(buff), stdin) != NULL)
  {
    error = luaL_loadstring(l, buff) || lua_pcall(l, 0, 0, 0);
    if (error)
    {
      fprintf(stderr, "%s\n", lua_tostring(l, -1));
      lua_pop(l, 1); /* pop error message from the stack */
    }
  }

  lua_close(l);
  return 0;
}
