#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <string.h>

static int person_new(lua_State *l)
{
  // Expect: self (Person table) at 1, name at 2, age at 3
  const char *name = luaL_checkstring(l, 2);
  int age = (int) luaL_checkinteger(l, 3);

  lua_newtable(l); // obj

  lua_pushstring(l, name);
  lua_setfield(l, -2, "name");

  lua_pushinteger(l, age);
  lua_setfield(l, -2, "age");

  // Set Person metatable on the object
  luaL_getmetatable(l, "Person"); // pushes Person
  lua_setmetatable(l, -2);        // setmetatable(obj, Person)

  return 1; // return obj
}

static int person_greet(lua_State *l)
{
  // Expect: object (self) at 1
  lua_getfield(l, 1, "name");
  const char *name = lua_tostring(l, -1);
  if (!name)
    name = "(no name)";
  printf("Hi, I'm %s\n", name);
  lua_pop(l, 1);
  return 0;
}

static int employee_greet(lua_State *l)
{
  // Expect: object (self) at 1
  lua_getfield(l, 1, "name");
  const char *name = lua_tostring(l, -1);
  lua_pop(l, 1);

  lua_getfield(l, 1, "role");
  const char *role = lua_tostring(l, -1);
  if (!role)
    role = "(no role)";
  lua_pop(l, 1);

  printf("Hi, I'm %s and I work as a %s\n", name ? name : "(no name)", role);
  return 0;
}

static int employee_new(lua_State *l)
{
  // employee_new: self (Employee table) at 1, name at 2, age at 3, role at 4
  const char *name = luaL_checkstring(l, 2);
  int age = (int) luaL_checkinteger(l, 3);
  const char *role = luaL_checkstring(l, 4);

  // Call Person.new(Person, name, age) so Person:new(...) behaviour is replicated.
  // Get global Person table
  lua_getglobal(l, "Person"); // +1: Person
  if (lua_isnil(l, -1))
  {
    lua_pop(l, 1);
    return luaL_error(l, "Person class not found");
  }

  // Get Person.new
  lua_getfield(l, -1, "new"); // +1: Person.new
  if (!lua_isfunction(l, -1))
  {
    lua_pop(l, 2);
    return luaL_error(l, "Person.new not found");
  }

  // Push the arguments for the call: Person (self), name, age
  lua_pushvalue(l, -2); // push Person as self (copy of Person table)
  lua_pushstring(l, name);
  lua_pushinteger(l, age);

  // Call Person.new(self, name, age)
  if (lua_pcall(l, 3, 1, 0) != LUA_OK)
  {
    const char *err = lua_tostring(l, -1);
    return luaL_error(l, "Error calling Person.new: %s", err ? err : "unknown");
  }
  // Now stack top is the returned obj

  // set role field
  lua_pushstring(l, role);
  lua_setfield(l, -2, "role");

  // set Employee metatable on the object
  luaL_getmetatable(l, "Employee");
  lua_setmetatable(l, -2);

  return 1; // return obj
}

static int employee_index(lua_State *l)
{
  /* Custom __index for Employee: look in Employee, then Person, then object fields */
  // args: obj (table) at 1, key at 2
  const char *key = luaL_checkstring(l, 2);

  // 1) get metatable of the object (should be Employee)
  if (!lua_getmetatable(l, 1))
  {
    // no metatable: return nil
    lua_pushnil(l);
    return 1;
  }
  // stack: mt

  // 1.a) lookup in Employee
  lua_pushstring(l, key);
  lua_rawget(l, -2); // mt[key]
  if (!lua_isnil(l, -1))
  {
    // found in Employee (a method or value)
    return 1;
  }
  lua_pop(l, 1); // pop nil

  // 2) get metatable of Employee (should be Person)
  if (lua_getmetatable(l, -1))
  {
    // stack: mt, parent_mt
    lua_pushstring(l, key);
    lua_rawget(l, -2); // parent_mt[key]
    if (!lua_isnil(l, -1))
    {
      return 1;
    }
    lua_pop(l, 1); // pop nil
    lua_pop(l, 1); // pop parent_mt
  }
  else
  {
    // pop mt if no parent_mt
    lua_pop(l, 1);
  }

  // 3) fallback to object field
  lua_getfield(l, 1, key);
  // (may be nil or value) -- return it (nil is fine)
  return 1;
}

static void class_person(lua_State *l)
{
  // Person
  luaL_newmetatable(l, "Person"); // mt

  // Person.__index = Person (so Person methods are found via class table)
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  // Person.new = person_new
  lua_pushcfunction(l, person_new);
  lua_setfield(l, -2, "new");

  // Person.greet = person_greet
  lua_pushcfunction(l, person_greet);
  lua_setfield(l, -2, "greet");

  // create Person class table and set its metatable to Person
  lua_newtable(l);                // Person table
  luaL_getmetatable(l, "Person"); // Person
  lua_setmetatable(l, -2);        // setmetatable(Person, Person)
  lua_setglobal(l, "Person");     // _G.Person = Person
}

static void class_employee(lua_State *l)
{
  // Employee
  luaL_newmetatable(l, "Employee"); // mt

  // Set Employee.__index to our custom function
  lua_pushcfunction(l, employee_index);
  lua_setfield(l, -2, "__index");

  // Employee methods
  lua_pushcfunction(l, employee_new);
  lua_setfield(l, -2, "new");

  lua_pushcfunction(l, employee_greet);
  lua_setfield(l, -2, "greet");

  // Make Employee's metatable = Person so we can find parent methods if desired
  luaL_getmetatable(l, "Person");
  lua_setmetatable(l, -2); // setmetatable(Employee, Person)

  // create Employee class table and set its metatable to Employee
  lua_newtable(l); // Employee table
  luaL_getmetatable(l, "Employee");
  lua_setmetatable(l, -2);      // setmetatable(Employee, Employee)
  lua_setglobal(l, "Employee"); // _G.Employee = Employee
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
