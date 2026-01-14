#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Global buffer to store the print output
char output_buffer[BUFFER_SIZE];
size_t buffer_index = 0;

// Custom print function to capture Lua print output into the buffer
int custom_print(lua_State *l)
{
  int nargs = lua_gettop(l); // Number of arguments passed to print
  for (int i = 1; i <= nargs; ++i)
  {
    // Convert the argument to a string
    const char *str = lua_tostring(l, i);
    if (str == NULL)
    {
      str = "(nil)";
    }

    // Append the string to the buffer
    size_t len = strlen(str);
    if (buffer_index + len < BUFFER_SIZE)
    {
      strcpy(output_buffer + buffer_index, str);
      buffer_index += len;
    }
    else
    {
      // If buffer is full, stop appending (you can handle this case as needed)
      break;
    }

    // Add a space between arguments
    if (i < nargs)
    {
      output_buffer[buffer_index++] = ' ';
    }
  }
  // Ensure null-termination of the string
  output_buffer[buffer_index++] = '\n';
  output_buffer[buffer_index] = '\0';

  return 0; // No return values to Lua
}

int main()
{
  lua_State *l = luaL_newstate();
  luaL_openlibs(l);

  // Set the custom print function
  lua_pushcfunction(l, custom_print);
  lua_setglobal(l, "print");

  // Lua script to test the custom print function
  const char *lua_script = "print('Hello, Lua!');\n"
                           "print('This is', 'a test', 123);\n"
                           "print('Another message');";

  if (luaL_dostring(l, lua_script) != LUA_OK)
  {
    fprintf(stderr, "Error executing Lua script: %s\n", lua_tostring(l, -1));
    lua_close(l);
    return 1;
  }

  // Output the captured result from the buffer
  printf("Captured output:\n%s\n", output_buffer);

  lua_close(l);
  return 0;
}
