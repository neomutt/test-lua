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
  struct Account *a = *(struct Account **) luaL_checkudata(l, 1, "Account");
  lua_pushinteger(l, a->num_mailboxes);
  return 1;
}

void register_account(lua_State *l)
{
  luaL_newmetatable(l, "Account");
  lua_newtable(l);
  lua_pushcfunction(l, l_account_name);
  lua_setfield(l, -2, "name");
  lua_pushcfunction(l, l_account_mailboxes);
  lua_setfield(l, -2, "mailboxes");
  lua_pushcfunction(l, l_account_num_mailboxes);
  lua_setfield(l, -2, "num_mailboxes");
  lua_setfield(l, -2, "__index");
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
