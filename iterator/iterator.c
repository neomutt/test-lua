struct LuaIterator
{
  void **array; // pointer to array of pointers (Account*, Mailbox*, Email*)
  int length;
  int index;        // current position
  const char *type; // e.g. "Account"
};

int l_iter_pairs_next(lua_State *l)
{
  struct LuaIterator *it = luaL_checkudata(l, 1, "Iterator");

  if (it->index >= it->length)
    return 0;

  int key = it->index;
  void *elem = it->array[it->index++];

  // push key
  lua_pushinteger(l, key);

  // push value (Lua-wrapped object)
  push_object_to_lua(l, elem);

  return 2; // key, value
}

int pairs_function(lua_State *l)
{
  // argument 1 is the iterator userdata
  luaL_checkudata(l, 1, "Iterator");

  // return: next_function, state, initial_key
  lua_pushcfunction(l, l_iter_pairs_next); // iterator function
  lua_pushvalue(l, 1);                     // iterator state (userdata)
  lua_pushnil(l);                          // initial key

  return 3;
}

int l_iter_next(lua_State *l)
{
  struct LuaIterator *it = luaL_checkudata(l, 1, "Iterator");
  if (it->index >= it->length)
    return 0; // nil

  void *elem = it->array[it->index++];
  push_object_to_lua(l, elem); // your existing Account/Mailbox/Email wrapper
  return 1;
}

void iterator_class(void)
{
  luaL_newmetatable(l, "Iterator");

  lua_pushcfunction(l, l_iter_next);
  lua_setfield(l, -2, "next");

  // Optional: make it callable
  lua_pushcfunction(l, l_iter_next);
  lua_setfield(l, -2, "__call");

  // Optional: make it work with 'for x in iterator do'
  lua_pushcfunction(l, pairs_function);
  lua_setfield(l, -2, "__pairs");
}

int iterator_new(lua_State *l, void **arr, int len)
{
  struct LuaIterator *it = lua_newuserdata(l, sizeof(struct LuaIterator));
  it->array = arr;
  it->length = len;
  it->index = 0;

  luaL_getmetatable(l, "Iterator");
  lua_setmetatable(l, -2);

  return 1; // userdata returned to Lua
}

int l_nm_accounts(lua_State *l)
{
  return iterator_new(l, (void **) NeoMutt->accounts, NeoMutt->account_count);
}

int l_account_mailboxes(lua_State *l)
{
  Account *acc = check_account(l, 1);

  return iterator_new(l, (void **) acc->mailboxes, acc->mailbox_count);
}

int l_mailbox_emails(lua_State *l)
{
  Mailbox *mbox = check_mailbox(l, 1);

  return iterator_new(l, (void **) mbox->emails, mbox->email_count);
}

void iterator_register(lua_State *l)
{
  luaL_newmetatable(l, "Iterator");

  /* methods */
  lua_pushcfunction(l, l_iter_next);
  lua_setfield(l, -2, "next");

  /* metamethods */
  lua_pushcfunction(l, l_iter_call);
  lua_setfield(l, -2, "__call");

  lua_pushcfunction(l, l_iter_pairs);
  lua_setfield(l, -2, "__pairs");

  /* __index = table itself */
  lua_pushvalue(l, -1);
  lua_setfield(l, -2, "__index");

  lua_pop(l, 1); /* pop metatable */
}
