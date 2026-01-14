#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Foo
{
  char *str;
};

/* Lua constructor: foo.new() */
static int l_foo_new(lua_State *l)
{
  /* allocate *C* object */
  struct Foo *obj = malloc(sizeof(struct Foo));
  obj->str = strdup("hello");

  /* create Lua userdata that *owns* the pointer */
  struct Foo **ud = lua_newuserdata(l, sizeof(struct Foo *));
  *ud = obj;

  /* set its metatable */
  luaL_getmetatable(l, "Foo");
  lua_setmetatable(l, -2);

  return 1; /* new userdata on stack */
}

/* __gc metamethod */
static int l_foo_gc(lua_State *l)
{
  struct Foo **ud = luaL_checkudata(l, 1, "Foo");
  if (*ud)
  {
    printf("GC freeing struct Foo(str=%s)\n", (*ud)->str);
    free((*ud)->str);
    free(*ud);
    *ud = NULL;
  }
  return 0;
}

/* method: foo:get() */
static int l_foo_get(lua_State *l)
{
  struct Foo **ud = luaL_checkudata(l, 1, "Foo");
  lua_pushstring(l, (*ud)->str);
  return 1;
}

int luaopen_foo(lua_State *l)
{
  /* return module table */
  lua_newtable(l);
  lua_pushcfunction(l, l_foo_new);
  lua_setfield(l, -2, "new");

  return 1;
}

void class_foo(lua_State *l)
{
  /* metatable for struct Foo */
  luaL_newmetatable(l, "Foo");

  /* metatable.__index = methods table */
  lua_newtable(l);
  lua_pushcfunction(l, l_foo_get);
  lua_setfield(l, -2, "get");
  lua_setfield(l, -2, "__index");

  /* metatable.__gc = l_foo_gc */
  lua_pushcfunction(l, l_foo_gc);
  lua_setfield(l, -2, "__gc");

  lua_pop(l, 1); /* pop metatable */
}

int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    fprintf(stderr, "Usage: %s script.lua\n", argv[0]);
    return 1;
  }

  lua_State *l = luaL_newstate();

  class_foo(l);

  luaL_openlibs(l);
  luaL_requiref(l, "foo", luaopen_foo, 1);
  lua_pop(l, 1);

  if (luaL_dofile(l, argv[1]) != LUA_OK)
  {
    fprintf(stderr, "Lua error: %s\n", lua_tostring(l, -1));
    lua_pop(l, 1);
  }

  // Manually clean up (not required)
  // This will clean up objects that have gone out of scope,
  // e.g. `local xyz`, but the globals will persist.
  lua_gc(l, LUA_GCCOLLECT);

  lua_close(l);
}
