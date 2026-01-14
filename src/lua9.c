#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Email
{
  const char *name;
};

struct Mailbox
{
  const char *name;
  struct Email *emails[10];
  int num_emails;
};

struct Account
{
  const char *name;
  struct Mailbox *mailboxes[10];
  int num_mailboxes;
};

struct NeoMutt
{
  const char *name;
  struct Account *accounts[10];
  int num_accounts;
};

struct NeoMutt *NeoMutt = NULL;

struct Email *email_new(const char *name)
{
  struct Email *e = calloc(1, sizeof(struct Email));
  e->name = strdup(name);
  return e;
}

struct Mailbox *mailbox_new(const char *name)
{
  struct Mailbox *m = calloc(1, sizeof(struct Mailbox));
  m->name = strdup(name);
  return m;
}

struct Account *account_new(const char *name)
{
  struct Account *a = calloc(1, sizeof(struct Account));
  a->name = strdup(name);
  return a;
}

struct NeoMutt *neomutt_new(const char *name)
{
  struct NeoMutt *n = calloc(1, sizeof(struct NeoMutt));
  n->name = strdup(name);
  return n;
}

// -----------------------------------------------------------------------------

struct Email *mailbox_add_email(struct Mailbox *m, struct Email *e)
{
  m->emails[m->num_emails++] = e;
  return e;
}

struct Mailbox *account_add_mailbox(struct Account *a, struct Mailbox *m)
{
  a->mailboxes[a->num_mailboxes++] = m;
  return m;
}

struct Account *neomutt_add_account(struct NeoMutt *n, struct Account *a)
{
  n->accounts[n->num_accounts++] = a;
  return a;
}

// -----------------------------------------------------------------------------

void email_free(struct Email *e)
{
  free((void *) e->name);
  free(e);
}

void mailbox_free(struct Mailbox *m)
{
  free((void *) m->name);
  for (int i = 0; i < m->num_emails; i++)
    email_free(m->emails[i]);
  free(m);
}

void account_free(struct Account *a)
{
  free((void *) a->name);
  for (int i = 0; i < a->num_mailboxes; i++)
    mailbox_free(a->mailboxes[i]);
  free(a);
}

void neomutt_free(struct NeoMutt *n)
{
  free((void *) n->name);
  for (int i = 0; i < n->num_accounts; i++)
    account_free(n->accounts[i]);
  free(n);
}

// -----------------------------------------------------------------------------

const char *fruit(int index)
{
  static const char *fruit_names[] = {
    "apple",      "banana",    "cherry", "damson",    "elderberry", "fig",
    "guava",      "hawthorn",  "ilama",  "jackfruit", "kumquat",    "lemon",
    "mango",      "nectarine", "olive",  "papaya",    "quince",     "raspberry",
    "strawberry", "tangerine", "ugli",   "vanilla",   "wolfberry",  "xigua",
    "yew",        "ziziphus"
  };
  return fruit_names[index % 26];
}

struct NeoMutt *setup(void)
{
  int f = 0;
  struct NeoMutt *n = neomutt_new(fruit(f++));
  for (int i = 0; i < 2; i++)
  {
    struct Account *a = account_new(fruit(f++));
    neomutt_add_account(n, a);
    for (int j = 0; j < 3; j++)
    {
      struct Mailbox *m = mailbox_new(fruit(f++));
      account_add_mailbox(a, m);
      for (int k = 0; k < (3+i-j); k++)
      {
        struct Email *e = email_new(fruit(f++));
        mailbox_add_email(m, e);
      }
    }
  }
  return n;
}

// -----------------------------------------------------------------------------

int l_email_name(lua_State *l)
{
  struct Email *e = *(struct Email **) luaL_checkudata(l, 1, "Email");
  lua_pushstring(l, e->name);
  return 1;
}

void register_email(lua_State *l)
{
  luaL_newmetatable(l, "Email");
  lua_newtable(l);
  lua_pushcfunction(l, l_email_name);
  lua_setfield(l, -2, "name");
  lua_setfield(l, -2, "__index");
}

// -----------------------------------------------------------------------------

#define LUA_PUSH_OBJECT(l, TYPENAME, OBJ)                                      \
  do                                                                           \
  {                                                                            \
    struct TYPENAME **ud = lua_newuserdata(l, sizeof(struct TYPENAME *));      \
    *ud = OBJ;                                                                 \
    luaL_getmetatable(l, #TYPENAME);                                           \
    lua_setmetatable(l, -2);                                                   \
  } while (0)

int l_mailbox_name(lua_State *l)
{
  struct Mailbox *m = *(struct Mailbox **) luaL_checkudata(l, 1, "Mailbox");
  lua_pushstring(l, m->name);
  return 1;
}

int l_mailbox_emails_iter(lua_State *l)
{
  struct Mailbox *m = (struct Mailbox *) lua_touserdata(l, lua_upvalueindex(1));
  int i = lua_tointeger(l, lua_upvalueindex(2));
  if (i < m->num_emails)
  {
    lua_pushinteger(l, i + 1);
    lua_replace(l, lua_upvalueindex(2));
    LUA_PUSH_OBJECT(l, Email, m->emails[i]);
    return 1;
  }
  return 0;
}

int l_mailbox_emails(lua_State *l)
{
  struct Mailbox *m = *(struct Mailbox **) luaL_checkudata(l, 1, "Mailbox");
  lua_pushlightuserdata(l, m);
  lua_pushinteger(l, 0);
  lua_pushcclosure(l, l_mailbox_emails_iter, 2);
  return 1;
}

int l_mailbox_num_emails(lua_State *l)
{
  struct Mailbox *m = *(struct Mailbox **) luaL_checkudata(l, 1, "Mailbox");
  lua_pushinteger(l, m->num_emails);
  return 1;
}

void register_mailbox(lua_State *l)
{
  luaL_newmetatable(l, "Mailbox");
  lua_newtable(l);
  lua_pushcfunction(l, l_mailbox_name);
  lua_setfield(l, -2, "name");
  lua_pushcfunction(l, l_mailbox_emails);
  lua_setfield(l, -2, "emails");
  lua_pushcfunction(l, l_mailbox_num_emails);
  lua_setfield(l, -2, "num_emails");
  lua_setfield(l, -2, "__index");
}

// -----------------------------------------------------------------------------

int l_account_name(lua_State *l)
{
  struct Account *a = *(struct Account **) luaL_checkudata(l, 1, "Account");
  lua_pushstring(l, a->name);
  return 1;
}

int l_account_mailboxes_iter(lua_State *l)
{
  struct Account *a = (struct Account *) lua_touserdata(l, lua_upvalueindex(1));
  int i = lua_tointeger(l, lua_upvalueindex(2));
  if (i < a->num_mailboxes)
  {
    lua_pushinteger(l, i + 1);
    lua_replace(l, lua_upvalueindex(2));
    LUA_PUSH_OBJECT(l, Mailbox, a->mailboxes[i]);
    return 1;
  }
  return 0;
}

int l_account_mailboxes(lua_State *l)
{
  struct Account *a = *(struct Account **) luaL_checkudata(l, 1, "Account");
  lua_pushlightuserdata(l, a);
  lua_pushinteger(l, 0);
  lua_pushcclosure(l, l_account_mailboxes_iter, 2);
  return 1;
}

int l_account_num_mailboxes(lua_State *l)
{
  printf("\033[1;36mstack(M) %d\033[0m\n", lua_gettop(l));
  struct Account *a = *(struct Account **) luaL_checkudata(l, 1, "Account");
  lua_pushinteger(l, a->num_mailboxes);
  return 1;
}

int l_unknown(lua_State *l)
{
  const char *missing = lua_tostring(l, lua_upvalueindex(1));
  printf("\033[1;33mUnknown method called: %s\033[0m\n", missing);

  lua_pushstring(l, "UNKNOWN");
  return 1;
}

int l_account_tostring(lua_State *l)
{
  printf("\033[1;36mTOSTRING\033[0m\n");

  struct Account *a = *(struct Account **) luaL_checkudata(l, 1, "Account");

  char buf[128] = { 0 };
  snprintf(buf, sizeof(buf), "STR>>%s<<", a ? a->name : "UNKNOWN");

  lua_pushstring(l, buf);
  return 1;
}

int l_account_index(lua_State *l)
{
  printf("\033[1mHIT\033[0m: l_account_index\n");
  // printf("stack(A) %d\n", lua_gettop(l));

  // Stack:
  // 1 = userdata (Account)
  // 2 = key (string)

  // Try actual metatable methods first
  luaL_getmetatable(l, "Account"); // mt
  lua_pushvalue(l, 2);             // key
  lua_rawget(l, -2);               // mt[key]

  if (!lua_isnil(l, -1))
  {
    printf("\033[1;32mREAL %s\033[0m\n", luaL_checkstring(l, 2));
    // printf("stack(B) %d\n", lua_gettop(l));
    return 1; // Found a real method
  }

  // printf("stack(C) %d\n", lua_gettop(l));
  lua_pop(l, 2); // remove nil + metatable
  // printf("stack(D) %d\n", lua_gettop(l));

  // --- Fallback handler ---
  const char *key = luaL_checkstring(l, 2);
  printf("\033[1;31mBAD: '%s'\033[0m\n", key);

  lua_pushstring(l, key); // store key as upvalue
  lua_pushcclosure(l, l_unknown, 1);
  // lua_setupvalue(l, -2, 1);

  // lua_pushfstring(l, "Unknown method: %s", key);
  // printf("stack(E) %d\n", lua_gettop(l));
  return 1;
}

static const struct luaL_Reg AccountMethods[] = {
  // clang-format off
  { "name",          l_account_name          },
  { "mailboxes",     l_account_mailboxes     },
  { "num_mailboxes", l_account_num_mailboxes },
  { NULL, NULL },
  // clang-format on
};

void register_account(lua_State *l)
{
  luaL_newmetatable(l, "Account");

  luaL_setfuncs(l, AccountMethods, 0);

  lua_pushcfunction(l, l_account_index);
  lua_setfield(l, -2, "__index");

  lua_pushcfunction(l, l_account_tostring);
  lua_setfield(l, -2, "__tostring");

  lua_pop(l, 1);
}

// -----------------------------------------------------------------------------

int l_neomutt_name(lua_State *l)
{
  struct NeoMutt *n = *(struct NeoMutt **) luaL_checkudata(l, 1, "NeoMutt");
  lua_pushstring(l, n->name);
  return 1;
}

int l_neomutt_accounts_iter(lua_State *l)
{
  struct NeoMutt *n = (struct NeoMutt *) lua_touserdata(l, lua_upvalueindex(1));
  int i = lua_tointeger(l, lua_upvalueindex(2));
  if (i < n->num_accounts)
  {
    lua_pushinteger(l, i + 1);
    lua_replace(l, lua_upvalueindex(2));
    LUA_PUSH_OBJECT(l, Account, n->accounts[i]);
    return 1;
  }
  return 0;
}

int l_neomutt_accounts(lua_State *l)
{
  struct NeoMutt *n = *(struct NeoMutt **) luaL_checkudata(l, 1, "NeoMutt");
  lua_pushlightuserdata(l, n);
  lua_pushinteger(l, 0);
  lua_pushcclosure(l, l_neomutt_accounts_iter, 2);
  return 1;
}

int l_neomutt_num_accounts(lua_State *l)
{
  struct NeoMutt *n = *(struct NeoMutt **) luaL_checkudata(l, 1, "NeoMutt");
  lua_pushinteger(l, n->num_accounts);
  return 1;
}

void register_neomutt(lua_State *l)
{
  luaL_newmetatable(l, "NeoMutt");
  lua_newtable(l);
  lua_pushcfunction(l, l_neomutt_name);
  lua_setfield(l, -2, "name");
  lua_pushcfunction(l, l_neomutt_accounts);
  lua_setfield(l, -2, "accounts");
  lua_pushcfunction(l, l_neomutt_num_accounts);
  lua_setfield(l, -2, "num_accounts");
  lua_setfield(l, -2, "__index");
}

// -----------------------------------------------------------------------------

int luaopen_neomutt(lua_State *l)
{
  register_email(l);
  register_mailbox(l);
  register_account(l);
  register_neomutt(l);

  LUA_PUSH_OBJECT(l, NeoMutt, NeoMutt);

  return 1;
}

int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    fprintf(stderr, "Usage: %s script.lua\n", argv[0]);
    return 1;
  }

  NeoMutt = setup();

  lua_State *l = luaL_newstate();

  luaL_openlibs(l);
  luaL_requiref(l, "neomutt", luaopen_neomutt, 1);
  lua_pop(l, 1);

  if (luaL_dofile(l, argv[1]) != LUA_OK)
  {
    fprintf(stderr, "Lua error: %s\n", lua_tostring(l, -1));
    lua_pop(l, 1);
  }

  lua_close(l);
  neomutt_free(NeoMutt);
  return 0;
}
