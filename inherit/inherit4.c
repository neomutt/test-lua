#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

int person_new(lua_State *l)
{
  // printf("person:new() stack %d\n", lua_gettop(l));
  // First stack entry is `self` (Person)
  if (lua_type(l, 1) != LUA_TTABLE)
  {
    printf("person:new(): bad call\n");
    printf("type(self) = %d\n", lua_type(l, 1));
    return 0;
  }

  const char *name = luaL_checkstring(l, 2);
  int age = luaL_checkinteger(l, 3);

  lua_newtable(l);
  lua_pushstring(l, name);
  lua_setfield(l, -2, "name");
  lua_pushinteger(l, age);
  lua_setfield(l, -2, "age");

  luaL_getmetatable(l, "Person");
  lua_setmetatable(l, -2);
  return 1;
}

int person_greet(lua_State *l)
{
  lua_getfield(l, 1, "name");
  const char *name = lua_tostring(l, -1);
  lua_pop(l, 1);

  printf("Hi, I'm %s\n", name);
  return 0;
}

int employee_new(lua_State *l)
{
  // printf("employee:new() stack %d\n", lua_gettop(l));
  // First stack entry is `self` (Employee)
  const char *name = luaL_checkstring(l, 2);
  int age = luaL_checkinteger(l, 3);
  const char *role = luaL_checkstring(l, 4);

  // call Person.new(self, name, age)
  luaL_getmetatable(l, "Person");

  lua_getfield(l, -1, "new"); // Person:new
  lua_pushvalue(l, 1); // Copy the first element in the stack (self)
  lua_pushstring(l, name);
  lua_pushinteger(l, age);
  lua_call(l, 3, 1); // returns obj

  lua_pushstring(l, role);
  lua_setfield(l, -2, "role");

  // Set Employee metatable
  luaL_getmetatable(l, "Employee");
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
  lua_pop(l, 1);

  printf("Hi, I'm %s and I work as a %s\n", name, role);
  return 0;
}

void class_person(lua_State *l)
{
  luaL_newmetatable(l, "Person"); // Person.__index = Person
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  lua_pushcfunction(l, person_new); // Person:new()
  lua_setfield(l, -2, "new");

  lua_pushcfunction(l, person_greet); // Person:greet()
  lua_setfield(l, -2, "greet");

  // Person class table
  lua_newtable(l);
  luaL_getmetatable(l, "Person");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Person");
}

void class_employee(lua_State *l)
{
  luaL_newmetatable(l, "Employee"); // Employee.__index = Employee
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  luaL_getmetatable(l, "Person"); // Employee's metatable = Person
  lua_setmetatable(l, -2);

  lua_pushcfunction(l, employee_new); // Employee:new()
  lua_setfield(l, -2, "new");

  lua_pushcfunction(l, employee_greet); // Employee:greet()
  lua_setfield(l, -2, "greet");

  // Employee class table
  lua_newtable(l);
  luaL_getmetatable(l, "Employee");
  lua_setmetatable(l, -2);
  lua_setglobal(l, "Employee");
}

int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    fprintf(stderr, "Usage: %s script.lua\n", argv[0]);
    return 1;
  }

  lua_State *l = luaL_newstate();

  luaL_openlibs(l);

  class_person(l);
  class_employee(l);

  if (luaL_dofile(l, argv[1]) != LUA_OK)
  {
    fprintf(stderr, "Lua error: %s\n", lua_tostring(l, -1));
    lua_pop(l, 1);
  }

  lua_close(l);
  return 0;
}
