#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

#define BITS_PER_WORD (CHAR_BIT * sizeof(unsigned int))
#define I_WORD(i) ((unsigned int) (i) / BITS_PER_WORD)
#define I_BIT(i) (1 << ((unsigned int) (i) % BITS_PER_WORD))

typedef struct BitArray
{
  int size;
  unsigned int values[1]; /* variable part */
} BitArray;

static int newarray(lua_State *l)
{
  unsigned int i;
  size_t nbytes;
  BitArray *a;

  int n = (int) luaL_checkinteger(l, 1); /* number of bits */
  luaL_argcheck(l, n >= 1, 1, "invalid size");
  nbytes = sizeof(BitArray) + I_WORD(n - 1) * sizeof(unsigned int);
  a = (BitArray *) lua_newuserdata(l, nbytes);

  a->size = n;
  for (i = 0; i <= I_WORD(n - 1); i++)
    a->values[i] = 0; /* initialize array */

  luaL_getmetatable(l, "LuaBook.array");
  lua_setmetatable(l, -2);

  return 1; /* new userdata is already on the stack */
}

static int setarray(lua_State *l)
{
  BitArray *a = (BitArray *) lua_touserdata(l, 1);
  int index = (int) luaL_checkinteger(l, 2) - 1;

  luaL_argcheck(l, a != NULL, 1, "'array' expected");
  luaL_argcheck(l, 0 <= index && index < a->size, 2, "index out of range");
  luaL_checkany(l, 3);

  if (lua_toboolean(l, 3))
    a->values[I_WORD(index)] |= I_BIT(index); /* set bit */
  else
    a->values[I_WORD(index)] &= ~I_BIT(index); /* reset bit */
  return 0;
}

static int getarray(lua_State *l)
{
  BitArray *a = (BitArray *) lua_touserdata(l, 1);
  int index = (int) luaL_checkinteger(l, 2) - 1;

  luaL_argcheck(l, a != NULL, 1, "'array' expected");
  luaL_argcheck(l, 0 <= index && index < a->size, 2, "index out of range");

  lua_pushboolean(l, a->values[I_WORD(index)] & I_BIT(index));
  return 1;
}

static int getsize(lua_State *l)
{
  BitArray *a = (BitArray *) lua_touserdata(l, 1);
  luaL_argcheck(l, a != NULL, 1, "'array' expected");
  lua_pushinteger(l, a->size);
  return 1;
}

static const struct luaL_Reg arraylib[] = {
  { "new", newarray }, { "set", setarray }, { "get", getarray },
  { "size", getsize }, { NULL, NULL },
};

static const struct luaL_Reg arraylib_f[] = {
  { "new", newarray },
  { NULL, NULL },
};

static const struct luaL_Reg arraylib_m[] = {
  { "__newindex", setarray },     { "__index", getarray }, { "__len", getsize },
  { "__tostring", array2string }, { NULL, NULL },
};

int luaopen_array(lua_State *l)
{
  luaL_newmetatable(l, "LuaBook.array"); /* create metatable */
  lua_pushvalue(l, -1);                  /* duplicate the metatable */
  lua_setfield(l, -2, "__index");        /* mt.__index = mt */
  luaL_setfuncs(l, arraylib_m, 0);       /* register metamethods */
  luaL_newlib(l, arraylib_f);            /* create lib table */
  return 1;
}

int main(void)
{
  char buf[256];
  int error;
  lua_State *l = luaL_newstate(); /* opens Lua */
  luaL_openlibs(l);               /* opens the standard libraries */

  while (fgets(buf, sizeof(buf), stdin) != NULL)
  {
    error = luaL_loadstring(l, buf) || lua_pcall(l, 0, 0, 0);
    if (error)
    {
      fprintf(stderr, "%s\n", lua_tostring(l, -1));
      lua_pop(l, 1); /* pop error message from the stack */
    }
  }

  lua_close(l);
  return 0;
}
