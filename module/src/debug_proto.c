#include <lua.h>

int debug_setmetatable(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  unsigned __int64 v4;
  __int64 v5;
  _OWORD *v6;
  __int64 result;
  _OWORD *v8;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v1 >= v3 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  v4 = v1 + 16;
  if ( v4 >= v3
    || (v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 6)
    && (v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 0) )
  {
    luaL_argerrorL(L, 2, "Table or nil.");
  }
  lua_setmetatable(L, 1);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v5 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v5 + 48);
    *(_QWORD *)(v5 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v6 = *(_OWORD **)(L + 88);
  result = 1;
  v8 = *(_OWORD **)(L + 96);
  if ( v6 >= v8 )
    v6 = (_OWORD *)qword_180999D30;
  *v8 = *v6;
  *(_QWORD *)(L + 96) += 16LL;
  return result;
}

int getcallstack(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  unsigned int v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  int v14;
  __int64 v15;
  unsigned __int64 v16;
  __int64 v17;
  __int64 v18;
  int v19;
  __int64 v20;
  __int64 v21;
  const char *v22;
  __int64 v23;
  __int64 v24;
  const char *v25;
  _DWORD *v26;
  __int64 v27;
  __int64 v28;
  int v29;
  _QWORD *v30;
  unsigned int v31;
  __int64 v32;
  __int64 v33;
  __int64 v34;
  const char *v35;
  __int64 v36;
  __int64 v37;
  const char *v38;
  __int64 v39;
  __int64 v40;
  __int64 v41;
  __int64 v42;
  __int64 v43;
  _BYTE *v44;
  __int64 v45;
  __int64 v47;
  int v48;
  __int64 v49;
  __int64 v50;
  void *v51;
  unsigned __int64 v52;
  _QWORD v53[6];
  __int128 v54;
  char Destination[256];

  v2 = L;
  v47 = L;
  v3 = *(_QWORD *)(L + 88);
  v4 = *(_QWORD *)(L + 96);
  v5 = v3;
  if ( v3 >= v4 )
    v5 = qword_180999D30;
  if ( v5 != qword_180999D30 && *(_DWORD *)(v5 + 12) == 9 )
  {
    if ( v3 >= v4 )
      v3 = qword_180999D30;
    if ( *(_DWORD *)(v3 + 12) == 9 )
      v2 = *(_QWORD *)v3;
    else
      v2 = 0;
    v47 = v2;
  }
  memset(v53, 0, sizeof(v53));
  v54 = 0;
  v6 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v51 = operator new(0x4C0u);
    memset(v51, 0, 0x4C0u);
    memset(v51, 0, 0x4C0u);
    v6 = sub_180319940(v51);
    qword_18099F340 = v6;
  }
  sub_180323C90(v53, v6 + 1024);
  v7 = *(_QWORD *)(v53[3]
                 + 16
                 * (v54
                  & (0x100000001B3LL
                   * (HIBYTE(v47)
                    ^ (0x100000001B3LL
                     * (BYTE6(v47)
                      ^ (0x100000001B3LL
                       * (BYTE5(v47)
                        ^ (0x100000001B3LL
                         * (BYTE4(v47)
                          ^ (0x100000001B3LL
                           * (BYTE3(v47)
                            ^ (0x100000001B3LL
                             * (BYTE2(v47)
                              ^ (0x100000001B3LL
                               * (BYTE1(v47) ^ (0x100000001B3LL * ((unsigned __int8)v2 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                 + 8);
  if ( v7 != v53[1] )
  {
    if ( v2 == *(_QWORD *)(v7 + 16) )
      goto LABEL_19;
    while ( v7 != *(_QWORD *)(v53[3]
                            + 16
                            * (v54
                             & (0x100000001B3LL
                              * (HIBYTE(v47)
                               ^ (0x100000001B3LL
                                * (BYTE6(v47)
                                 ^ (0x100000001B3LL
                                  * (BYTE5(v47)
                                   ^ (0x100000001B3LL
                                    * (BYTE4(v47)
                                     ^ (0x100000001B3LL
                                      * (BYTE3(v47)
                                       ^ (0x100000001B3LL
                                        * (BYTE2(v47)
                                         ^ (0x100000001B3LL
                                          * (BYTE1(v47)
                                           ^ (0x100000001B3LL * ((unsigned __int8)v2 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
    {
      v7 = *(_QWORD *)(v7 + 8);
      if ( v2 == *(_QWORD *)(v7 + 16) )
        goto LABEL_19;
    }
  }
  v7 = 0;
LABEL_19:
  v8 = v53[1];
  if ( v7 != 0 )
    v8 = v7;
  if ( v8 != v53[1] )
    v2 = *(_QWORD *)(v8 + 24);
  lua_createtable(L, 0, 0);
  v9 = 0;
  v48 = 0;
  v10 = 1;
  v49 = 1;
  v52 = (unsigned int)((*(_QWORD *)(v2 + 56) - *(_QWORD *)(v2 + 112)) / 48LL);
  if ( v52 > 1 )
  {
    v11 = 48;
    v50 = 48;
    while ( 1 )
    {
      v12 = *(_QWORD *)(v2 + 56) - v11;
      v13 = **(_QWORD **)(v12 + 8);
      lua_createtable(L, 0, 0);
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v14 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v14 < 1 )
          v15 = (unsigned int)(v14 + 1);
        else
          v15 = (unsigned int)(2 * v14);
        luaD_growstack(L, v15, 0);
      }
      v16 = *(_QWORD *)(L + 96) + 16LL;
      v17 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v17 + 16) < v16 )
        *(_QWORD *)(v17 + 16) = v16;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v18 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v18 + 48);
        *(_QWORD *)(v18 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v13;
      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v19 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v19 < 1 )
          v20 = (unsigned int)(v19 + 1);
        else
          v20 = (unsigned int)(2 * v19);
        luaD_growstack(L, v20, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      lua_setfield(L, 4294967294LL, "func");
      if ( v13 == 0 )
        luaL_argerrorL(L, 1, "invalid level");
      if ( *(_BYTE *)(v13 + 3) == 0 )
        break;
      lua_pushlstring(L, "=[C]", 4);
      lua_setfield(L, 4294967294LL, "source");
      lua_pushlstring(L, "[C]", 3);
      lua_setfield(L, 4294967294LL, "short_src");
      lua_pushlstring(L, "C", 1);
      lua_setfield(L, 4294967294LL, "what");
      lua_pushnumber(L, 0xFFFFFFFFLL);
      lua_setfield(L, 4294967294LL, "currentline");
      if ( *(_BYTE *)(v13 + 3) != 0 )
        v21 = *(_QWORD *)(v13 + 40);
      else
        v21 = *(_QWORD *)(v13 + 24) + 64LL - *(_QWORD *)(*(_QWORD *)(v13 + 24) + 64LL);
      if ( v21 != 0 )
      {
        v22 = (const char *)(v21 + 24);
        v23 = *(unsigned int *)(v21 + 20);
      }
      else
      {
        v22 = Src;
        v23 = 0;
      }
      lua_pushlstring(L, v22, v23);
      lua_setfield(L, 4294967294LL, "name");
      lua_pushnumber(L, *(unsigned __int8 *)(v13 + 6));
      lua_setfield(L, 4294967294LL, "nups");
      lua_pushnumber(L, 0);
      lua_setfield(L, 4294967294LL, "numparams");
      lua_pushnumber(L, 1);
      lua_setfield(L, 4294967294LL, "is_vararg");
LABEL_76:
      v48 = ++v9;
      v40 = *(_QWORD *)(L + 96);
      v41 = *(_QWORD *)(v40 - 32);
      if ( *(_BYTE *)(v41 + 4) != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v41, v9) = *(_OWORD *)(v40 - 16);
      v42 = *(_QWORD *)(L + 96);
      if ( *(int *)(v42 - 4) >= 5 )
      {
        v43 = *(_QWORD *)(v40 - 32);
        if ( (*(_BYTE *)v43 & 4) != 0 )
        {
          v44 = *(_BYTE **)(v42 - 16);
          if ( (*v44 & 3) != 0 )
          {
            v45 = *(_QWORD *)(L + 72);
            if ( *(_BYTE *)(v45 + 70) == 2 )
            {
              sub_1802C2780(v45, v44);
            }
            else
            {
              *(_BYTE *)v43 &= ~4u;
              *(_QWORD *)(v43 + 40) = *(_QWORD *)(v45 + 48);
              *(_QWORD *)(v45 + 48) = v43;
            }
          }
        }
      }
      *(_QWORD *)(L + 96) -= 16LL;
      v49 = ++v10;
      v11 += 48;
      v50 = v11;
      if ( v10 >= v52 )
        goto LABEL_84;
    }
    v24 = *(_QWORD *)(v13 + 24);
    if ( v24 + 8 == *(_QWORD *)(v24 + 8) )
      v25 = Src;
    else
      v25 = (const char *)sub_1802C68B0(Destination);
    v26 = *(_DWORD **)(v12 + 8);
    if ( v26[3] != 7 || *(_BYTE *)(*(_QWORD *)v26 + 3LL) != 0 )
    {
      v31 = *(_DWORD *)(v24 + 180);
      v32 = *(_QWORD *)v26;
      if ( *(_BYTE *)(*(_QWORD *)v26 + 3LL) != 0 )
      {
        v33 = *(_QWORD *)(v32 + 40);
        goto LABEL_62;
      }
    }
    else
    {
      v27 = *(_QWORD *)(v12 + 32);
      if ( v27 == 0 || (v28 = *(_QWORD *)(*(_QWORD *)v12 + 120LL), v27 == v28) )
        v29 = 0;
      else
        v29 = ((v27 - v28) >> 2) - 1;
      v30 = (_QWORD *)(*(_QWORD *)v12 + 96LL);
      if ( v30 == (_QWORD *)*v30 )
        v31 = 0;
      else
        v31 = *(_DWORD *)((*(_QWORD *)(*(_QWORD *)v12 + 56LL) ^ (*(_QWORD *)v12 + 56LL))
                        + 4 * ((__int64)v29 >> *(_DWORD *)(*(_QWORD *)v12 + 160LL)))
            + *((unsigned __int8 *)v30 + v29 - *v30);
      v32 = *(_QWORD *)v26;
    }
    v33 = *(_QWORD *)(v32 + 24) + 64LL - *(_QWORD *)(*(_QWORD *)(v32 + 24) + 64LL);
LABEL_62:
    v34 = v24 + 8 - *(_QWORD *)(v24 + 8);
    if ( v34 != 0 )
    {
      v35 = (const char *)(v34 + 24);
      v36 = *(unsigned int *)(v34 + 20);
    }
    else
    {
      v35 = Src;
      v36 = 0;
    }
    lua_pushlstring(L, v35, v36);
    lua_setfield(L, 4294967294LL, "source");
    if ( v25 != nullptr )
    {
      v37 = -1;
      do
        ++v37;
      while ( v25[v37] != 0 );
      lua_pushlstring(L, v25, v37);
    }
    else
    {
      lua_pushnil(L);
    }
    lua_setfield(L, 4294967294LL, "short_src");
    lua_pushlstring(L, "Lua", 3);
    lua_setfield(L, 4294967294LL, "what");
    lua_pushnumber(L, v31);
    lua_setfield(L, 4294967294LL, "currentline");
    if ( v33 != 0 )
    {
      v38 = (const char *)(v33 + 24);
      v39 = *(unsigned int *)(v33 + 20);
    }
    else
    {
      v38 = Src;
      v39 = 0;
    }
    lua_pushlstring(L, v38, v39);
    lua_setfield(L, 4294967294LL, "name");
    lua_pushnumber(L, *(unsigned __int8 *)(v13 + 6));
    lua_setfield(L, 4294967294LL, "nups");
    lua_pushnumber(L, *(unsigned __int8 *)(v24 + 5));
    lua_setfield(L, 4294967294LL, "numparams");
    lua_pushnumber(L, *(unsigned __int8 *)(v24 + 4));
    lua_setfield(L, 4294967294LL, "is_vararg");
    v10 = v49;
    v11 = v50;
    v9 = v48;
    goto LABEL_76;
  }
LABEL_84:
  sub_18025B110(&v53[3]);
  sub_180323C30(&v53[1]);
  return 1;
}

int getconstant(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  int v21;
  __int64 v22;
  int v23;
  __int64 v25;
  int v26;
  int v27;
  __int64 v28;
  unsigned __int64 v29;
  __int64 v30;
  __int64 v31;
  unsigned __int8 v32;
  void *v33;
  _QWORD v34[6];
  __int128 v35;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v6 = 0;
LABEL_12:
      v8 = 0;
      v9 = L;
      v10 = HIBYTE(L);
      v11 = HIWORD(L);
      memset(v34, 0, sizeof(v34));
      v35 = 0;
      v32 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v33 = operator new(0x4C0u);
        memset(v33, 0, 0x4C0u);
        memset(v33, 0, 0x4C0u);
        v12 = sub_180319940(v33);
        qword_18099F340 = v12;
        v32 = L;
        LOBYTE(v11) = BYTE6(L);
      }
      sub_180323C90(v34, v12 + 1024);
      v13 = *(_QWORD *)(v34[3]
                      + 16
                      * (v35
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v11
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v34[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v34[3]
                                 + 16
                                 * (v35
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v11
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v34[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v34[1] )
        v9 = *(_QWORD *)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v18 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v18 = *(_QWORD *)v16;
            }
            else
            {
              v18 = 0;
            }
            if ( *(_QWORD *)v18 == 0 || (v8 = *(_QWORD *)(*(_QWORD *)v18 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v34[3]);
      sub_180323C30(&v34[1]);
      if ( *(_BYTE *)(v8 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v20 = luaL_checkinteger(L, 2);
      v21 = v20 - 1;
      v22 = *(_QWORD *)(v8 + 24);
      v23 = *(_DWORD *)(v22 + 168);
      if ( v23 > 0 )
      {
        if ( v21 < 0 || v21 >= v23 )
          luaL_errorL(L, "Constant index out of range.");
        v25 = *(_QWORD *)(v22 + 112) + 16LL * v20;
        v26 = *(_DWORD *)(v25 - 4);
        if ( v26 != 0 && (unsigned int)(v26 - 6) > 1 )
        {
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v27 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v27 < 1 )
              v28 = (unsigned int)(v27 + 1);
            else
              v28 = (unsigned int)(2 * v27);
            luaD_growstack(L, v28, 0);
          }
          v29 = *(_QWORD *)(L + 96) + 16LL;
          v30 = *(_QWORD *)(L + 56);
          if ( *(_QWORD *)(v30 + 16) < v29 )
            *(_QWORD *)(v30 + 16) = v29;
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v31 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v31 + 48);
            *(_QWORD *)(v31 + 48) = L;
          }
          if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
            || (unsigned int)luaD_checkstack(L, 1) != 0 )
          {
            *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(v25 - 16);
            goto LABEL_49;
          }
        }
        else if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
               || (unsigned int)luaD_checkstack(L, 1) != 0 )
        {
          goto LABEL_48;
        }
LABEL_71:
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_71;
      }
LABEL_48:
      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
LABEL_49:
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getconstantcount(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  __int64 v21;
  unsigned __int8 v23;
  void *v24;
  _QWORD v25[6];
  __int128 v26;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = 0;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = 0;
      v6 = 0;
LABEL_12:
      v9 = (_QWORD *)L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v25, 0, sizeof(v25));
      v26 = 0;
      v23 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v24 = operator new(0x4C0u);
        memset(v24, 0, 0x4C0u);
        memset(v24, 0, 0x4C0u);
        v12 = sub_180319940(v24);
        qword_18099F340 = v12;
        v23 = L;
        v11 = L >> 40;
      }
      sub_180323C90(v25, v12 + 1024);
      v13 = *(_QWORD *)(v25[3]
                      + 16
                      * (v26
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v25[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v25[3]
                                 + 16
                                 * (v26
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v25[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v25[1] )
        v9 = *(_QWORD **)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v8 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v8 = *(_QWORD *)v16;
            }
            v18 = *(_QWORD *)v8;
            if ( v18 == 0 || (v8 = *(_QWORD *)(v18 + 24)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v9[7] - v9[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(v9[7] - 48LL * v7 + 8);
      }
      sub_18025B110(&v25[3]);
      sub_180323C30(&v25[1]);
      if ( *(_BYTE *)(v8 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v20 = *(_DWORD *)(*(_QWORD *)(v8 + 24) + 168LL);
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v21 = *(_QWORD *)(L + 96);
      *(double *)v21 = (double)v20;
      *(_DWORD *)(v21 + 12) = 3;
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getconstants(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;
  unsigned int v23;
  __int64 v24;
  __int64 v25;
  int v26;
  int v27;
  __int64 v28;
  unsigned __int64 v29;
  __int64 v30;
  __int64 v31;
  _OWORD *v32;
  __int64 v33;
  __int64 v34;
  char *v35;
  char v36;
  _BYTE *v37;
  __int64 v38;
  _OWORD *v39;
  __int64 v40;
  __int64 v41;
  unsigned __int8 v43;
  __int64 v44;
  void *v45;
  _QWORD v46[6];
  __int128 v47;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v6 = 0;
LABEL_12:
      v8 = 0;
      v9 = L;
      v10 = HIBYTE(L);
      v11 = HIWORD(L);
      memset(v46, 0, sizeof(v46));
      v47 = 0;
      v43 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v45 = operator new(0x4C0u);
        memset(v45, 0, 0x4C0u);
        memset(v45, 0, 0x4C0u);
        v12 = sub_180319940(v45);
        qword_18099F340 = v12;
        v43 = L;
        LOBYTE(v11) = BYTE6(L);
      }
      sub_180323C90(v46, v12 + 1024);
      v13 = *(_QWORD *)(v46[3]
                      + 16
                      * (v47
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v11
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v43 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v46[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v46[3]
                                 + 16
                                 * (v47
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v11
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v43 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v46[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v46[1] )
        v9 = *(_QWORD *)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v18 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v18 = *(_QWORD *)v16;
            }
            else
            {
              v18 = 0;
            }
            if ( *(_QWORD *)v18 == 0 || (v8 = *(_QWORD *)(*(_QWORD *)v18 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v46[3]);
      sub_180323C30(&v46[1]);
      if ( *(_BYTE *)(v8 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v20 = *(_QWORD *)(v8 + 24);
      v21 = *(int *)(v20 + 168);
      lua_createtable(L, 0, 0);
      if ( (int)v21 > 0 )
      {
        v22 = 0;
        v44 = v21;
        v23 = 1;
        v24 = 0;
        do
        {
          v25 = *(_QWORD *)(v20 + 112);
          v26 = *(_DWORD *)(v25 + v24 + 12);
          if ( v26 != 0 && (unsigned int)(v26 - 6) > 1 )
          {
            if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
            {
              v27 = *(_DWORD *)(L + 40) - (L + 40);
              if ( v27 < 1 )
                v28 = (unsigned int)(v27 + 1);
              else
                v28 = (unsigned int)(2 * v27);
              luaD_growstack(L, v28, 0);
            }
            v29 = *(_QWORD *)(L + 96) + 16LL;
            v30 = *(_QWORD *)(L + 56);
            if ( *(_QWORD *)(v30 + 16) < v29 )
              *(_QWORD *)(v30 + 16) = v29;
            if ( (*(_BYTE *)L & 4) != 0 )
            {
              *(_BYTE *)L &= ~4u;
              v31 = *(_QWORD *)(L + 72);
              *(_QWORD *)(L + 8) = *(_QWORD *)(v31 + 48);
              *(_QWORD *)(v31 + 48) = L;
            }
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
LABEL_82:
              luaG_pusherror(L, "stack overflow");
              lua_error(L);
            }
            *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(v25 + v24);
            v32 = *(_OWORD **)(L + 96);
            *(_QWORD *)(L + 96) = v32 + 1;
            v33 = *((_QWORD *)v32 - 2);
            if ( *(_BYTE *)(v33 + 4) != 0 )
              goto LABEL_76;
            *(_OWORD *)sub_1802CED20(L, v33, v23) = *v32;
            v34 = *(_QWORD *)(L + 96);
            if ( *(int *)(v34 - 4) >= 5 )
            {
              v35 = *((char **)v32 - 2);
              v36 = *v35;
              if ( (*v35 & 4) != 0 )
              {
                v37 = *(_BYTE **)(v34 - 16);
                if ( (*v37 & 3) != 0 )
                {
                  v38 = *(_QWORD *)(L + 72);
                  if ( *(_BYTE *)(v38 + 70) != 2 )
                    goto LABEL_73;
LABEL_65:
                  sub_1802C2780(v38, v37);
                }
              }
            }
          }
          else
          {
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_82;
            }
            *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
            v39 = *(_OWORD **)(L + 96);
            *(_QWORD *)(L + 96) = v39 + 1;
            v40 = *((_QWORD *)v39 - 2);
            if ( *(_BYTE *)(v40 + 4) != 0 )
LABEL_76:
              sub_1802C0D00(L);
            *(_OWORD *)sub_1802CED20(L, v40, v23) = *v39;
            v41 = *(_QWORD *)(L + 96);
            if ( *(int *)(v41 - 4) >= 5 )
            {
              v35 = *((char **)v39 - 2);
              v36 = *v35;
              if ( (*v35 & 4) != 0 )
              {
                v37 = *(_BYTE **)(v41 - 16);
                if ( (*v37 & 3) != 0 )
                {
                  v38 = *(_QWORD *)(L + 72);
                  if ( *(_BYTE *)(v38 + 70) != 2 )
                  {
LABEL_73:
                    *v35 = v36 & 0xFB;
                    *((_QWORD *)v35 + 5) = *(_QWORD *)(v38 + 48);
                    *(_QWORD *)(v38 + 48) = v35;
                    goto LABEL_74;
                  }
                  goto LABEL_65;
                }
              }
            }
          }
LABEL_74:
          *(_QWORD *)(L + 96) -= 16LL;
          ++v23;
          ++v22;
          v24 += 16;
        }
        while ( v22 < v44 );
      }
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getinfo(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  unsigned int v4;
  __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  __int64 v9;
  int v10;
  __int64 *v11;
  __int64 v12;
  _QWORD **v13;
  int v14;
  _DWORD *v15;
  int v16;
  __int64 v17;
  unsigned __int64 v18;
  int v19;
  __int64 v20;
  int v21;
  __int64 v22;
  unsigned __int64 v23;
  __int64 v24;
  __int64 v25;
  int v26;
  __int64 v27;
  __int64 v28;
  __int64 v29;
  const char *v30;
  __int64 v31;
  __int64 v32;
  const char *v33;
  _QWORD *v34;
  char *v35;
  char *v36;
  int v37;
  _QWORD *v38;
  __int64 v39;
  __int64 v40;
  __int64 v41;
  __int64 v42;
  const char *v43;
  __int64 v44;
  __int64 v45;
  const char *v46;
  void *v48;
  _QWORD v49[6];
  __int128 v50;
  char Destination[256];

  memset(v49, 0, sizeof(v49));
  v50 = 0;
  v2 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v48 = operator new(0x4C0u);
    memset(v48, 0, 0x4C0u);
    memset(v48, 0, 0x4C0u);
    v2 = sub_180319940(v48);
    qword_18099F340 = v2;
  }
  sub_180323C90(v49, v2 + 1024);
  v3 = *(_QWORD *)(v49[3]
                 + 16
                 * (v50
                  & (0x100000001B3LL
                   * (HIBYTE(L)
                    ^ (0x100000001B3LL
                     * (BYTE6(L)
                      ^ (0x100000001B3LL
                       * (BYTE5(L)
                        ^ (0x100000001B3LL
                         * (BYTE4(L)
                          ^ (0x100000001B3LL
                           * (BYTE3(L)
                            ^ (0x100000001B3LL
                             * (BYTE2(L)
                              ^ (0x100000001B3LL
                               * ((0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL)) ^ BYTE1(L))))))))))))))))
                 + 8);
  v4 = 0;
  if ( v3 == v49[1] )
  {
LABEL_8:
    v3 = 0;
    goto LABEL_9;
  }
  if ( L != *(_QWORD *)(v3 + 16) )
  {
    while ( v3 != *(_QWORD *)(v49[3]
                            + 16
                            * (v50
                             & (0x100000001B3LL
                              * (HIBYTE(L)
                               ^ (0x100000001B3LL
                                * (BYTE6(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE5(L)
                                   ^ (0x100000001B3LL
                                    * (BYTE4(L)
                                     ^ (0x100000001B3LL
                                      * (BYTE3(L)
                                       ^ (0x100000001B3LL
                                        * (BYTE2(L)
                                         ^ (0x100000001B3LL
                                          * ((0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL))
                                           ^ BYTE1(L))))))))))))))))) )
    {
      v3 = *(_QWORD *)(v3 + 8);
      if ( L == *(_QWORD *)(v3 + 16) )
        goto LABEL_9;
    }
    goto LABEL_8;
  }
LABEL_9:
  v5 = v49[1];
  if ( v3 != 0 )
    v5 = v3;
  v6 = L;
  if ( v5 != v49[1] )
    v6 = *(_QWORD *)(v5 + 24);
  v7 = *(_QWORD *)(L + 88);
  v8 = *(_QWORD *)(L + 96);
  v9 = v7;
  if ( v7 >= v8 )
    v9 = qword_180999D30;
  if ( v9 != qword_180999D30 )
  {
    v10 = *(_DWORD *)(v9 + 12);
    if ( v10 == 7 )
    {
      v11 = *(__int64 **)(L + 88);
      if ( v7 >= v8 )
        v11 = (__int64 *)qword_180999D30;
      if ( v11 == (__int64 *)qword_180999D30 )
        v11 = nullptr;
      v12 = *v11;
      v13 = nullptr;
      goto LABEL_47;
    }
    if ( v10 == 3 )
    {
      v14 = lua_tointegerx(L, 1, 0);
      if ( v14 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      if ( v14 < (unsigned int)((*(_QWORD *)(v6 + 56) - *(_QWORD *)(v6 + 112)) / 48LL) )
      {
        v13 = (_QWORD **)(*(_QWORD *)(v6 + 56) - 48LL * v14);
        v12 = *v13[1];
        goto LABEL_47;
      }
LABEL_104:
      lua_createtable(L, 0, 0);
      lua_pushlstring(L, Src, 0);
      lua_setfield(L, 4294967294LL, "func");
      luaL_argerrorL(L, 1, "invalid level");
    }
  }
  v15 = *(_DWORD **)(L + 88);
  if ( v7 >= v8 )
    v15 = (_DWORD *)qword_180999D30;
  if ( v15[3] == 8 && *(_BYTE *)(*(_QWORD *)v15 + 3LL) == 127 )
  {
    if ( v7 >= v8 )
      v7 = qword_180999D30;
    v16 = *(_DWORD *)(v7 + 12);
    if ( v16 == 8 )
      v17 = *(_QWORD *)v7 + 16LL;
    else
      v17 = v16 == 2 ? *(_QWORD *)v7 : 0LL;
    if ( *(_BYTE *)(*(_QWORD *)v17 + 8LL) == 3 )
    {
      v13 = nullptr;
      v18 = *(_QWORD *)(L + 88);
      if ( v18 >= *(_QWORD *)(L + 96) )
        v18 = qword_180999D30;
      v19 = *(_DWORD *)(v18 + 12);
      if ( v19 == 8 )
      {
        v20 = *(_QWORD *)v18 + 16LL;
      }
      else if ( v19 == 2 )
      {
        v20 = *(_QWORD *)v18;
      }
      else
      {
        v20 = 0;
      }
      if ( *(_QWORD *)v20 == 0 )
        goto LABEL_104;
      v12 = *(_QWORD *)(*(_QWORD *)v20 + 24LL);
      if ( v12 == 0 )
        goto LABEL_104;
LABEL_47:
      lua_createtable(L, 0, 0);
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v21 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v21 < 1 )
          v22 = (unsigned int)(v21 + 1);
        else
          v22 = (unsigned int)(2 * v21);
        luaD_growstack(L, v22, 0);
      }
      v23 = *(_QWORD *)(L + 96) + 16LL;
      v24 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v24 + 16) < v23 )
        *(_QWORD *)(v24 + 16) = v23;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v25 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v25 + 48);
        *(_QWORD *)(v25 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v12;
      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v26 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v26 < 1 )
          v27 = (unsigned int)(v26 + 1);
        else
          v27 = (unsigned int)(2 * v26);
        luaD_growstack(L, v27, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      lua_setfield(L, 4294967294LL, "func");
      if ( v12 == 0 )
        luaL_argerrorL(L, 1, "invalid level");
      if ( *(_BYTE *)(v12 + 3) != 0 )
      {
        lua_pushlstring(L, "=[C]", 4);
        lua_setfield(L, 4294967294LL, "source");
        lua_pushlstring(L, "[C]", 3);
        lua_setfield(L, 4294967294LL, "short_src");
        lua_pushlstring(L, "C", 1);
        lua_setfield(L, 4294967294LL, "what");
        lua_pushnumber(L, -1);
        lua_setfield(L, 4294967294LL, "currentline");
        if ( *(_BYTE *)(v12 + 3) != 0 )
          v28 = *(_QWORD *)(v12 + 40);
        else
          v28 = *(_QWORD *)(v12 + 24) + 64LL - *(_QWORD *)(*(_QWORD *)(v12 + 24) + 64LL);
        if ( v28 != 0 )
        {
          v29 = *(unsigned int *)(v28 + 20);
          v30 = (const char *)(v28 + 24);
        }
        else
        {
          v29 = 0;
          v30 = Src;
        }
        lua_pushlstring(L, v30, v29);
        lua_setfield(L, 4294967294LL, "name");
        lua_pushnumber(L, *(unsigned __int8 *)(v12 + 6));
        lua_setfield(L, 4294967294LL, "nups");
        lua_pushnumber(L, 0);
        lua_setfield(L, 4294967294LL, "numparams");
        v31 = 1;
        goto LABEL_103;
      }
      v32 = *(_QWORD *)(v12 + 24);
      if ( v32 + 8 == *(_QWORD *)(v32 + 8) )
        v33 = Src;
      else
        v33 = (const char *)sub_1802C68B0(Destination);
      if ( v13 != nullptr && *((_DWORD *)(v34 = v13[1]) + 3) == 7 && *(_BYTE *)(*v34 + 3LL) == 0 )
      {
        v35 = (char *)v13[4];
        if ( v35 == nullptr || (v36 = (char *)(*v13)[15], v35 == v36) )
          v37 = 0;
        else
          v37 = ((v35 - v36) >> 2) - 1;
        v38 = *v13 + 12;
        if ( v38 != (_QWORD *)*v38 )
          v4 = *(_DWORD *)(((*v13)[7] ^ (unsigned __int64)(*v13 + 7)) + 4 * ((__int64)v37 >> *((_DWORD *)*v13 + 40)))
             + *((unsigned __int8 *)v38 + v37 - *v38);
        v39 = *v13[1];
      }
      else
      {
        if ( v13 == nullptr )
        {
          if ( *(_BYTE *)(v12 + 3) != 0 )
            v40 = *(_QWORD *)(v12 + 40);
          else
            v40 = *(_QWORD *)(v12 + 24) + 64LL - *(_QWORD *)(*(_QWORD *)(v12 + 24) + 64LL);
          v4 = *(_DWORD *)(v32 + 180);
          goto LABEL_91;
        }
        v39 = *v13[1];
        v4 = *(_DWORD *)(v32 + 180);
        if ( *(_BYTE *)(v39 + 3) != 0 )
        {
          v40 = *(_QWORD *)(v39 + 40);
          goto LABEL_91;
        }
      }
      v40 = *(_QWORD *)(v39 + 24) + 64LL - *(_QWORD *)(*(_QWORD *)(v39 + 24) + 64LL);
LABEL_91:
      v41 = v32 + 8 - *(_QWORD *)(v32 + 8);
      if ( v41 != 0 )
      {
        v42 = *(unsigned int *)(v41 + 20);
        v43 = (const char *)(v41 + 24);
      }
      else
      {
        v42 = 0;
        v43 = Src;
      }
      lua_pushlstring(L, v43, v42);
      lua_setfield(L, 4294967294LL, "source");
      if ( v33 != nullptr )
      {
        v44 = -1;
        do
          ++v44;
        while ( v33[v44] != 0 );
        lua_pushlstring(L, v33, v44);
      }
      else
      {
        lua_pushnil(L);
      }
      lua_setfield(L, 4294967294LL, "short_src");
      lua_pushlstring(L, "Lua", 3);
      lua_setfield(L, 4294967294LL, "what");
      lua_pushnumber(L, v4);
      lua_setfield(L, 4294967294LL, "currentline");
      if ( v40 != 0 )
      {
        v45 = *(unsigned int *)(v40 + 20);
        v46 = (const char *)(v40 + 24);
      }
      else
      {
        v45 = 0;
        v46 = Src;
      }
      lua_pushlstring(L, v46, v45);
      lua_setfield(L, 4294967294LL, "name");
      lua_pushnumber(L, *(unsigned __int8 *)(v12 + 6));
      lua_setfield(L, 4294967294LL, "nups");
      lua_pushnumber(L, *(unsigned __int8 *)(v32 + 5));
      lua_setfield(L, 4294967294LL, "numparams");
      v31 = *(unsigned __int8 *)(v32 + 4);
LABEL_103:
      lua_pushnumber(L, v31);
      lua_setfield(L, 4294967294LL, "is_vararg");
      sub_18025B110(&v49[3]);
      sub_180323C30(&v49[1]);
      return 1;
    }
  }
  luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
}

int getproto(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  int v14;
  unsigned __int64 v15;
  int v16;
  __int64 v17;
  __int64 *v18;
  __int64 v19;
  int v20;
  __int64 v21;
  int v22;
  _DWORD *v23;
  unsigned __int64 v24;
  __int64 v25;
  __int64 v26;
  int v27;
  char v28;
  __int64 v29;
  __int64 v31;
  unsigned __int8 v32;
  _QWORD v33[3];
  void *v34;
  unsigned __int64 v35;
  __int64 v36;
  int v37;
  _QWORD v38[6];
  __int128 v39;

  v35 = L;
  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v6 = 0;
LABEL_12:
      v8 = 0;
      v9 = L;
      v10 = HIBYTE(L);
      memset(v38, 0, sizeof(v38));
      v39 = 0;
      v32 = L;
      v11 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v34 = operator new(0x4C0u);
        memset(v34, 0, 0x4C0u);
        memset(v34, 0, 0x4C0u);
        v11 = sub_180319940(v34);
        qword_18099F340 = v11;
        v32 = L;
        LOBYTE(v10) = HIBYTE(L);
      }
      sub_180323C90(v38, v11 + 1024);
      v12 = *(_QWORD *)(v38[3]
                      + 16
                      * (v39
                       & (0x100000001B3LL
                        * ((unsigned __int8)v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v12 != v38[1] )
      {
        if ( L == *(_QWORD *)(v12 + 16) )
          goto LABEL_20;
        while ( v12 != *(_QWORD *)(v38[3]
                                 + 16
                                 * (v39
                                  & (0x100000001B3LL
                                   * ((unsigned __int8)v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v12 = *(_QWORD *)(v12 + 8);
          if ( L == *(_QWORD *)(v12 + 16) )
            goto LABEL_20;
        }
      }
      v12 = 0;
LABEL_20:
      v13 = v38[1];
      if ( v12 != 0 )
        v13 = v12;
      if ( v13 != v38[1] )
        v9 = *(_QWORD *)(v13 + 24);
      if ( v6 != 0 )
      {
        v14 = v6 - 1;
        if ( v14 != 0 )
        {
          if ( v14 == 1 )
          {
            v15 = *(_QWORD *)(L + 88);
            if ( v15 >= *(_QWORD *)(L + 96) )
              v15 = qword_180999D30;
            v16 = *(_DWORD *)(v15 + 12);
            if ( v16 == 8 )
            {
              v17 = *(_QWORD *)v15 + 16LL;
            }
            else if ( v16 == 2 )
            {
              v17 = *(_QWORD *)v15;
            }
            else
            {
              v17 = 0;
            }
            if ( *(_QWORD *)v17 == 0 || (v8 = *(_QWORD *)(*(_QWORD *)v17 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v18 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v18 >= *(_QWORD *)(L + 96) )
            v18 = (__int64 *)qword_180999D30;
          if ( v18 == (__int64 *)qword_180999D30 )
            v18 = nullptr;
          v8 = *v18;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v38[3]);
      sub_180323C30(&v38[1]);
      if ( *(_BYTE *)(v8 + 3) != 0 )
        luaL_argerrorL(v35, 1, "Closure cannot be a C closure.");
      v19 = *(_QWORD *)(v8 + 24);
      v20 = luaL_checkinteger(v35, 2);
      v21 = v20;
      v22 = v20 - 1;
      v23 = (_DWORD *)(*(_QWORD *)(v35 + 88) + 32LL);
      v24 = *(_QWORD *)(v35 + 96);
      v25 = (__int64)v23;
      if ( (unsigned __int64)v23 >= v24 )
        v25 = qword_180999D30;
      if ( v25 == qword_180999D30 || *(int *)(v25 + 12) <= 0 )
        goto LABEL_59;
      v26 = *(_QWORD *)(v35 + 88) + 32LL;
      if ( (unsigned __int64)v23 >= v24 )
        v26 = qword_180999D30;
      if ( v26 == qword_180999D30 || *(_DWORD *)(v26 + 12) != 1 )
        tag_error(v35, 3, 1);
      if ( (unsigned __int64)v23 >= v24 )
        v23 = (_DWORD *)qword_180999D30;
      v27 = v23[3];
      if ( v27 == 0 || v27 == 1 && *v23 == 0 )
LABEL_59:
        v28 = 0;
      else
        v28 = 1;
      if ( v22 < 0 || v22 >= *(_DWORD *)(v19 + 164) )
        luaL_argerrorL(v35, 2, "Proto index out of range.");
      v29 = *(_QWORD *)(*(_QWORD *)(v19 + 72) + 8 * v21 - 8);
      v36 = v29;
      if ( v28 != 0 )
      {
        lua_createtable(v35, 0, 0);
        v37 = 0;
        if ( qword_18099F338 == 0 )
          qword_18099F338 = (__int64)operator new(1u);
        v33[0] = &v36;
        v33[1] = &v35;
        v33[2] = &v37;
        sub_180323790(v31, v35, v33);
      }
      else
      {
        sub_1803B1EE0(v35, v29, v8);
      }
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getprotos(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  __int64 v9;
  _QWORD *v10;
  unsigned __int64 v11;
  unsigned __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  int v16;
  unsigned __int64 v17;
  int v18;
  __int64 v19;
  __int64 *v20;
  __int64 v21;
  __int64 v22;
  __int64 v23;
  unsigned int v24;
  __int64 v25;
  __int64 v26;
  __int64 v27;
  __int64 v28;
  _BYTE *v29;
  __int64 v30;
  unsigned __int8 v32;
  void *v33;
  _QWORD v34[6];
  __int128 v35;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = 0;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = 0;
      v6 = 0;
LABEL_12:
      v9 = 0;
      v10 = (_QWORD *)L;
      v11 = HIBYTE(L);
      v12 = HIWORD(L);
      memset(v34, 0, sizeof(v34));
      v35 = 0;
      v32 = L;
      v13 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v33 = operator new(0x4C0u);
        memset(v33, 0, 0x4C0u);
        memset(v33, 0, 0x4C0u);
        v13 = sub_180319940(v33);
        qword_18099F340 = v13;
        v32 = L;
        LOBYTE(v12) = BYTE6(L);
      }
      sub_180323C90(v34, v13 + 1024);
      v14 = *(_QWORD *)(v34[3]
                      + 16
                      * (v35
                       & (0x100000001B3LL
                        * (v11
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v12
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v14 != v34[1] )
      {
        if ( L == *(_QWORD *)(v14 + 16) )
          goto LABEL_20;
        while ( v14 != *(_QWORD *)(v34[3]
                                 + 16
                                 * (v35
                                  & (0x100000001B3LL
                                   * (v11
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v12
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v14 = *(_QWORD *)(v14 + 8);
          if ( L == *(_QWORD *)(v14 + 16) )
            goto LABEL_20;
        }
      }
      v14 = 0;
LABEL_20:
      v15 = v34[1];
      if ( v14 != 0 )
        v15 = v14;
      if ( v15 != v34[1] )
        v10 = *(_QWORD **)(v15 + 24);
      if ( v6 != 0 )
      {
        v16 = v6 - 1;
        if ( v16 != 0 )
        {
          if ( v16 == 1 )
          {
            v17 = *(_QWORD *)(L + 88);
            if ( v17 >= *(_QWORD *)(L + 96) )
              v17 = qword_180999D30;
            v18 = *(_DWORD *)(v17 + 12);
            if ( v18 == 8 )
            {
              v19 = *(_QWORD *)v17 + 16LL;
            }
            else if ( v18 == 2 )
            {
              v19 = *(_QWORD *)v17;
            }
            else
            {
              v19 = 0;
            }
            if ( *(_QWORD *)v19 == 0 || (v9 = *(_QWORD *)(*(_QWORD *)v19 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v20 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v20 >= *(_QWORD *)(L + 96) )
            v20 = (__int64 *)qword_180999D30;
          if ( v20 == (__int64 *)qword_180999D30 )
            v20 = nullptr;
          v9 = *v20;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v10[7] - v10[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v9 = **(_QWORD **)(v10[7] - 48LL * v7 + 8);
      }
      sub_18025B110(&v34[3]);
      sub_180323C30(&v34[1]);
      if ( *(_BYTE *)(v9 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v21 = *(_QWORD *)(v9 + 24);
      v22 = *(int *)(v21 + 164);
      lua_createtable(L, 0, 0);
      if ( (int)v22 > 0 )
      {
        v23 = v22;
        v24 = 1;
        do
        {
          sub_1803B1EE0(L, *(_QWORD *)(*(_QWORD *)(v21 + 72) + 8 * v8), v9);
          v25 = *(_QWORD *)(L + 96);
          v26 = *(_QWORD *)(v25 - 32);
          if ( *(_BYTE *)(v26 + 4) != 0 )
            sub_1802C0D00(L);
          *(_OWORD *)sub_1802CED20(L, v26, v24) = *(_OWORD *)(v25 - 16);
          v27 = *(_QWORD *)(L + 96);
          if ( *(int *)(v27 - 4) >= 5 )
          {
            v28 = *(_QWORD *)(v25 - 32);
            if ( (*(_BYTE *)v28 & 4) != 0 )
            {
              v29 = *(_BYTE **)(v27 - 16);
              if ( (*v29 & 3) != 0 )
              {
                v30 = *(_QWORD *)(L + 72);
                if ( *(_BYTE *)(v30 + 70) == 2 )
                {
                  sub_1802C2780(v30, v29);
                }
                else
                {
                  *(_BYTE *)v28 &= ~4u;
                  *(_QWORD *)(v28 + 40) = *(_QWORD *)(v30 + 48);
                  *(_QWORD *)(v30 + 48) = v28;
                }
              }
            }
          }
          *(_QWORD *)(L + 96) -= 16LL;
          ++v24;
          ++v8;
        }
        while ( v8 < v23 );
      }
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getstack(lua_State *L)
{
  __int64 v2;
  int v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  unsigned __int64 v8;
  __int64 v9;
  unsigned int v10;
  int v11;
  __int64 v12;
  unsigned __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  unsigned __int64 v16;
  int v17;
  int v18;
  int v19;
  unsigned __int64 v20;
  unsigned __int8 v21;
  __int64 v22;
  __int64 v23;
  __int64 v24;
  int v25;
  __int64 v26;
  int v27;
  _DWORD *v28;
  int v29;
  unsigned int v30;
  _OWORD *v31;
  int v32;
  __int64 v33;
  unsigned __int64 v34;
  __int64 v35;
  __int64 v36;
  _OWORD *v37;
  __int64 v38;
  __int64 v39;
  __int64 v40;
  __int64 v41;
  _BYTE *v42;
  __int64 v43;
  int v44;
  __int64 v45;
  __int64 v46;
  int v47;
  __int64 v48;
  unsigned __int64 v49;
  __int64 v50;
  __int64 v51;
  unsigned __int8 v53;
  unsigned __int8 v54;
  unsigned __int8 v55;
  unsigned __int8 v56;
  unsigned __int8 v57;
  unsigned __int8 v58;
  unsigned __int8 v59;
  unsigned __int8 v60;
  unsigned __int64 v61;
  unsigned __int64 v62;
  unsigned __int64 v63;
  unsigned __int64 v64;
  unsigned __int64 v65;
  unsigned __int64 v66;
  unsigned __int64 v67;
  void *v68;
  _QWORD v69[6];
  __int128 v70;

  v2 = 0;
  v3 = 0;
  v4 = *(_QWORD *)(L + 88);
  v5 = *(_QWORD *)(L + 96);
  v6 = v4;
  v7 = qword_180999D30;
  if ( v4 >= v5 )
    v6 = qword_180999D30;
  v8 = L;
  if ( v6 == qword_180999D30 )
  {
    v9 = 0;
    v10 = 1;
  }
  else
  {
    if ( *(_DWORD *)(v6 + 12) != 9 )
      goto LABEL_17;
    v3 = 1;
    if ( v4 >= v5 )
      v4 = qword_180999D30;
    v8 = 0;
    if ( *(_DWORD *)(v4 + 12) == 9 )
      v8 = *(_QWORD *)v4;
    if ( (__int64)(*(_QWORD *)(v8 + 64) - *(_QWORD *)(v8 + 96)) <= 16 )
    {
      v11 = *(_DWORD *)(v8 + 40) - (v8 + 40);
      if ( v11 < 1 )
        v12 = (unsigned int)(v11 + 1);
      else
        v12 = (unsigned int)(2 * v11);
      luaD_growstack(v8, v12, 0);
      v7 = qword_180999D30;
    }
    v13 = *(_QWORD *)(v8 + 96) + 16LL;
    v14 = *(_QWORD *)(v8 + 56);
    if ( *(_QWORD *)(v14 + 16) < v13 )
    {
      *(_QWORD *)(v14 + 16) = v13;
      v10 = 2;
    }
    else
    {
LABEL_17:
      v10 = v3 + 1;
    }
    v9 = (unsigned int)v3;
  }
  v15 = *(_QWORD *)(L + 88) + 16LL * (unsigned int)v9;
  if ( v15 >= *(_QWORD *)(L + 96) )
    v15 = v7;
  if ( v15 == v7 || *(_DWORD *)(v15 + 12) != 3 )
    tag_error(L, v10, 3);
  if ( v10 != 0 )
  {
    v16 = 16LL * (unsigned int)v9 + *(_QWORD *)(L + 88);
    if ( v16 >= *(_QWORD *)(L + 96) )
      v16 = v7;
  }
  else
  {
    v16 = *(_QWORD *)(L + 96);
  }
  if ( v16 != v7 )
  {
    v17 = *(_DWORD *)(v16 + 12);
    if ( v17 == 7 )
    {
      v18 = 1;
LABEL_36:
      v19 = 0;
      goto LABEL_37;
    }
    if ( v17 == 3 )
    {
      v19 = lua_tointegerx(L, v10, 0);
      if ( v19 < 1 )
        luaL_argerrorL(L, v10, "Stack level must be positive");
      v18 = 0;
LABEL_37:
      v20 = L;
      v61 = HIBYTE(L);
      v67 = HIWORD(L);
      v66 = L >> 40;
      v65 = HIDWORD(L);
      v64 = L >> 24;
      v63 = L >> 16;
      v62 = L >> 8;
      v53 = BYTE1(L);
      v60 = L;
      v54 = BYTE2(L);
      v55 = BYTE3(L);
      v56 = BYTE4(L);
      v57 = BYTE5(L);
      v58 = BYTE6(L);
      v59 = HIBYTE(L);
      if ( v8 != 0 )
      {
        v20 = v8;
        v21 = L;
        v53 = BYTE1(L);
        v60 = L;
        v62 = L >> 8;
        v54 = BYTE2(L);
        v63 = L >> 16;
        v55 = BYTE3(L);
        v64 = L >> 24;
        v56 = BYTE4(L);
        v65 = HIDWORD(L);
        v57 = BYTE5(L);
        v66 = L >> 40;
        v58 = BYTE6(L);
        v67 = HIWORD(L);
        v59 = HIBYTE(L);
        v61 = HIBYTE(L);
      }
      else
      {
        v21 = L;
      }
      memset(v69, 0, sizeof(v69));
      v70 = 0;
      v22 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v68 = operator new(0x4C0u);
        memset(v68, 0, 0x4C0u);
        memset(v68, 0, 0x4C0u);
        v22 = sub_180319940(v68);
        qword_18099F340 = v22;
        v21 = v60;
        v53 = v62;
        v54 = v63;
        v55 = v64;
        v56 = v65;
        v57 = v66;
        v58 = v67;
        v59 = v61;
      }
      sub_180323C90(v69, v22 + 1024);
      v23 = *(_QWORD *)(v69[3]
                      + 16
                      * (v70
                       & (0x100000001B3LL
                        * (v59
                         ^ (0x100000001B3LL
                          * (v58
                           ^ (0x100000001B3LL
                            * (v57
                             ^ (0x100000001B3LL
                              * (v56
                               ^ (0x100000001B3LL
                                * (v55
                                 ^ (0x100000001B3LL
                                  * (v54 ^ (0x100000001B3LL * (v53 ^ (0x100000001B3LL * (v21 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v23 != v69[1] )
      {
        if ( L == *(_QWORD *)(v23 + 16) )
          goto LABEL_48;
        while ( v23 != *(_QWORD *)(v69[3]
                                 + 16
                                 * (v70
                                  & (0x100000001B3LL
                                   * (v59
                                    ^ (0x100000001B3LL
                                     * (v58
                                      ^ (0x100000001B3LL
                                       * (v57
                                        ^ (0x100000001B3LL
                                         * (v56
                                          ^ (0x100000001B3LL
                                           * (v55
                                            ^ (0x100000001B3LL
                                             * (v54
                                              ^ (0x100000001B3LL
                                               * (v53 ^ (0x100000001B3LL * (v21 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v23 = *(_QWORD *)(v23 + 8);
          if ( L == *(_QWORD *)(v23 + 16) )
            goto LABEL_48;
        }
      }
      v23 = 0;
LABEL_48:
      v24 = v69[1];
      if ( v23 != 0 )
        v24 = v23;
      if ( v24 != v69[1] )
        v20 = *(_QWORD *)(v24 + 24);
      if ( v18 != 0 )
      {
        v25 = v18 - 1;
        if ( v25 != 0 )
        {
          if ( v25 == 1 )
          {
            v26 = sub_180323720(L, v10);
            if ( v26 == 0 || *(_QWORD *)(v26 + 24) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else if ( (int)v10 <= -10000 )
        {
          index2addr(L, v10);
        }
      }
      else
      {
        if ( v19 >= (unsigned int)((*(_QWORD *)(v20 + 56) - *(_QWORD *)(v20 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v2 = *(_QWORD *)(v20 + 56) - 48LL * v19;
      }
      sub_18025B110(&v69[3]);
      sub_180323C30(&v69[1]);
      if ( v2 == 0 )
        luaL_argerrorL(L, 1, "Stack level must be valid");
      v27 = v3 + 2;
      if ( v3 + 2 <= 0 )
      {
        if ( v27 <= -10000 )
          v28 = (_DWORD *)index2addr(L, (unsigned int)v27);
        else
          v28 = (_DWORD *)(*(_QWORD *)(L + 96) + 16 * (v3 + 2LL));
      }
      else
      {
        v28 = (_DWORD *)(16LL * (v3 + 1) + *(_QWORD *)(L + 88));
        if ( (unsigned __int64)v28 >= *(_QWORD *)(L + 96) )
          v28 = (_DWORD *)qword_180999D30;
      }
      v29 = v28[3];
      if ( v29 == 3 || v29 == 5 && (unsigned int)sub_1802C66E0((char *)(*(_QWORD *)v28 + 24LL)) != 0 )
      {
        v44 = lua_tointegerx(L, (unsigned int)v27, 0);
        v45 = *(_QWORD *)(v2 + 24);
        if ( v44 - 1 >= (int)((*(_QWORD *)(v2 + 16) - v45) >> 4) || v44 - 1 < 0 )
          luaL_argerrorL(L, 2, "Stack index out of range.");
        v46 = 2LL * v44;
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v47 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v47 < 1 )
            v48 = (unsigned int)(v47 + 1);
          else
            v48 = (unsigned int)(2 * v47);
          luaD_growstack(L, v48, 0);
        }
        v49 = *(_QWORD *)(L + 96) + 16LL;
        v50 = *(_QWORD *)(L + 56);
        if ( *(_QWORD *)(v50 + 16) < v49 )
          *(_QWORD *)(v50 + 16) = v49;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v51 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v51 + 48);
          *(_QWORD *)(v51 + 48) = L;
        }
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_116;
        }
        *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(v45 + 8 * v46 - 16);
        *(_QWORD *)(L + 96) += 16LL;
      }
      else
      {
        v30 = 1;
        lua_createtable(L, 0, 0);
        v31 = *(_OWORD **)(v2 + 24);
        if ( (unsigned __int64)v31 < *(_QWORD *)(v2 + 16) )
        {
          while ( 1 )
          {
            if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
            {
              v32 = *(_DWORD *)(L + 40) - (L + 40);
              if ( v32 < 1 )
                v33 = (unsigned int)(v32 + 1);
              else
                v33 = (unsigned int)(2 * v32);
              luaD_growstack(L, v33, 0);
            }
            v34 = *(_QWORD *)(L + 96) + 16LL;
            v35 = *(_QWORD *)(L + 56);
            if ( *(_QWORD *)(v35 + 16) < v34 )
              *(_QWORD *)(v35 + 16) = v34;
            if ( (*(_BYTE *)L & 4) != 0 )
            {
              *(_BYTE *)L &= ~4u;
              v36 = *(_QWORD *)(L + 72);
              *(_QWORD *)(L + 8) = *(_QWORD *)(v36 + 48);
              *(_QWORD *)(v36 + 48) = L;
            }
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              break;
            }
            *(_OWORD *)*(_QWORD *)(L + 96) = *v31;
            v37 = *(_OWORD **)(L + 96);
            *(_QWORD *)(L + 96) = v37 + 1;
            v38 = v30++;
            v39 = *((_QWORD *)v37 - 2);
            if ( *(_BYTE *)(v39 + 4) != 0 )
              sub_1802C0D00(L);
            *(_OWORD *)sub_1802CED20(L, v39, v38) = *v37;
            v40 = *(_QWORD *)(L + 96);
            if ( *(int *)(v40 - 4) >= 5 )
            {
              v41 = *((_QWORD *)v37 - 2);
              if ( (*(_BYTE *)v41 & 4) != 0 )
              {
                v42 = *(_BYTE **)(v40 - 16);
                if ( (*v42 & 3) != 0 )
                {
                  v43 = *(_QWORD *)(L + 72);
                  if ( *(_BYTE *)(v43 + 70) == 2 )
                  {
                    sub_1802C2780(v43, v42);
                  }
                  else
                  {
                    *(_BYTE *)v41 &= ~4u;
                    *(_QWORD *)(v41 + 40) = *(_QWORD *)(v43 + 48);
                    *(_QWORD *)(v43 + 48) = v41;
                  }
                }
              }
            }
            *(_QWORD *)(L + 96) -= 16LL;
            if ( (unsigned __int64)++v31 >= *(_QWORD *)(v2 + 16) )
              return 1;
          }
LABEL_116:
          luaG_pusherror(L, "stack overflow");
          lua_error(L);
        }
      }
      return 1;
    }
  }
  LOBYTE(v9) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, v10, v9) == 0 )
    luaL_argerrorL(L, v10, "Expected function, stack level, or ProtoProxy");
  v18 = 2;
  goto LABEL_36;
}

int getstackcount(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  int v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  unsigned __int8 v21;
  void *v22;
  _QWORD v23[6];
  __int128 v24;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  if ( v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 3 )
    tag_error(L, 1, 3);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  if ( v2 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v2 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_15:
      v8 = 0;
      v7 = 0;
      goto LABEL_16;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = 0;
      v6 = 0;
LABEL_16:
      v9 = (_QWORD *)L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v23, 0, sizeof(v23));
      v24 = 0;
      v21 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v22 = operator new(0x4C0u);
        memset(v22, 0, 0x4C0u);
        memset(v22, 0, 0x4C0u);
        v12 = sub_180319940(v22);
        qword_18099F340 = v12;
        v21 = L;
        LOBYTE(v11) = BYTE5(L);
      }
      sub_180323C90(v23, v12 + 1024);
      v13 = *(_QWORD *)(v23[3]
                      + 16
                      * (v24
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v21 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v23[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_24;
        while ( v13 != *(_QWORD *)(v23[3]
                                 + 16
                                 * (v24
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v21 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_24;
        }
      }
      v13 = 0;
LABEL_24:
      v14 = v23[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v23[1] )
        v9 = *(_QWORD **)(v14 + 24);
      if ( v6 != 0 )
      {
        if ( v6 == 2 )
        {
          v15 = *(_QWORD *)(L + 88);
          if ( v15 >= *(_QWORD *)(L + 96) )
            v15 = qword_180999D30;
          v16 = *(_DWORD *)(v15 + 12);
          if ( v16 == 8 )
          {
            v17 = *(_QWORD *)v15 + 16LL;
          }
          else if ( v16 == 2 )
          {
            v17 = *(_QWORD *)v15;
          }
          else
          {
            v17 = 0;
          }
          if ( *(_QWORD *)v17 == 0 || *(_QWORD *)(*(_QWORD *)v17 + 24LL) == 0 )
            luaL_errorL(L, "Invalid ProtoProxy.");
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v9[7] - v9[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = v9[7] - 48LL * v7;
      }
      sub_18025B110(&v23[3]);
      sub_180323C30(&v23[1]);
      if ( v8 == 0 )
        luaL_argerrorL(L, 1, "Stack level must be valid");
      v18 = (__int64)(*(_QWORD *)(v8 + 16) - *(_QWORD *)(v8 + 24)) >> 4;
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v19 = *(_QWORD *)(L + 96);
      *(double *)v19 = (double)(int)v18;
      *(_DWORD *)(v19 + 12) = 3;
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(v3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, v3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_15;
}

int getupvalue(lua_State *L)
{
  int v2;
  __int64 v3;
  __int64 v4;
  unsigned __int64 v5;
  int v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  int v14;
  unsigned __int64 v15;
  int v16;
  __int64 v17;
  __int64 *v18;
  _DWORD *v19;
  int v21;
  __int64 v22;
  unsigned __int64 v23;
  __int64 v24;
  __int64 v25;
  unsigned __int8 v26;
  void *v27;
  _QWORD v28[6];
  __int128 v29;

  v2 = 2;
  v4 = (int)luaL_checkinteger(L, 2);
  v5 = *(_QWORD *)(L + 88);
  if ( v5 >= *(_QWORD *)(L + 96) )
    v5 = qword_180999D30;
  if ( v5 != qword_180999D30 )
  {
    v6 = *(_DWORD *)(v5 + 12);
    if ( v6 == 7 )
    {
      v2 = 1;
LABEL_10:
      v7 = 0;
      goto LABEL_11;
    }
    if ( v6 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v2 = 0;
LABEL_11:
      v8 = 0;
      v9 = L;
      v10 = HIBYTE(L);
      memset(v28, 0, sizeof(v28));
      v29 = 0;
      v26 = L;
      v11 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v27 = operator new(0x4C0u);
        memset(v27, 0, 0x4C0u);
        memset(v27, 0, 0x4C0u);
        v11 = sub_180319940(v27);
        qword_18099F340 = v11;
        v26 = L;
        v10 = HIBYTE(L);
      }
      sub_180323C90(v28, v11 + 1024);
      v12 = *(_QWORD *)(v28[3]
                      + 16
                      * (v29
                       & (0x100000001B3LL
                        * ((unsigned __int8)v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v26 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v12 != v28[1] )
      {
        if ( L == *(_QWORD *)(v12 + 16) )
          goto LABEL_19;
        while ( v12 != *(_QWORD *)(v28[3]
                                 + 16
                                 * (v29
                                  & (0x100000001B3LL
                                   * ((unsigned __int8)v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v26 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v12 = *(_QWORD *)(v12 + 8);
          if ( L == *(_QWORD *)(v12 + 16) )
            goto LABEL_19;
        }
      }
      v12 = 0;
LABEL_19:
      v13 = v28[1];
      if ( v12 != 0 )
        v13 = v12;
      if ( v13 != v28[1] )
        v9 = *(_QWORD *)(v13 + 24);
      if ( v2 != 0 )
      {
        v14 = v2 - 1;
        if ( v14 != 0 )
        {
          if ( v14 == 1 )
          {
            v15 = *(_QWORD *)(L + 88);
            if ( v15 >= *(_QWORD *)(L + 96) )
              v15 = qword_180999D30;
            v16 = *(_DWORD *)(v15 + 12);
            if ( v16 == 8 )
            {
              v17 = *(_QWORD *)v15 + 16LL;
            }
            else if ( v16 == 2 )
            {
              v17 = *(_QWORD *)v15;
            }
            else
            {
              v17 = 0;
            }
            if ( *(_QWORD *)v17 == 0 || (v8 = *(_QWORD *)(*(_QWORD *)v17 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v18 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v18 >= *(_QWORD *)(L + 96) )
            v18 = (__int64 *)qword_180999D30;
          if ( v18 == (__int64 *)qword_180999D30 )
            v18 = nullptr;
          v8 = *v18;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v28[3]);
      sub_180323C30(&v28[1]);
      if ( (int)v4 < 1 || (int)v4 > *(unsigned __int8 *)(v8 + 6) )
        luaL_errorL(L, "Upvalue index out of range.");
      if ( *(_BYTE *)(v8 + 3) != 0 )
      {
        v19 = (_DWORD *)(v8 + 16 * ((int)v4 - 1 + 3LL));
      }
      else if ( (int)v4 > *(unsigned __int8 *)(*(_QWORD *)(v8 + 24) + 6LL) )
      {
        v19 = v27;
      }
      else
      {
        v19 = (_DWORD *)(v8 + 16 * (v4 + 1));
        if ( v19[3] == 15 )
          v19 = *(_DWORD **)(*(_QWORD *)v19 + 8LL);
      }
      if ( v19 != nullptr )
      {
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v21 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v21 < 1 )
            v22 = (unsigned int)(v21 + 1);
          else
            v22 = (unsigned int)(2 * v21);
          luaD_growstack(L, v22, 0);
        }
        v23 = *(_QWORD *)(L + 96) + 16LL;
        v24 = *(_QWORD *)(L + 56);
        if ( *(_QWORD *)(v24 + 16) < v23 )
          *(_QWORD *)(v24 + 16) = v23;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v25 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v25 + 48);
          *(_QWORD *)(v25 + 48) = L;
        }
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          || (unsigned int)luaD_checkstack(L, 1) != 0 )
        {
          *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)v19;
          goto LABEL_55;
        }
LABEL_73:
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_73;
      }
      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
LABEL_55:
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(v3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, v3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  goto LABEL_10;
}

int getupvaluecount(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  __int64 v21;
  unsigned __int8 v23;
  void *v24;
  _QWORD v25[6];
  __int128 v26;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = 0;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = 0;
      v6 = 0;
LABEL_12:
      v9 = (_QWORD *)L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v25, 0, sizeof(v25));
      v26 = 0;
      v23 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v24 = operator new(0x4C0u);
        memset(v24, 0, 0x4C0u);
        memset(v24, 0, 0x4C0u);
        v12 = sub_180319940(v24);
        qword_18099F340 = v12;
        v23 = L;
        v11 = L >> 40;
      }
      sub_180323C90(v25, v12 + 1024);
      v13 = *(_QWORD *)(v25[3]
                      + 16
                      * (v26
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v25[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v25[3]
                                 + 16
                                 * (v26
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v25[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v25[1] )
        v9 = *(_QWORD **)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v8 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v8 = *(_QWORD *)v16;
            }
            v18 = *(_QWORD *)v8;
            if ( v18 == 0 || (v8 = *(_QWORD *)(v18 + 24)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v9[7] - v9[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(v9[7] - 48LL * v7 + 8);
      }
      sub_18025B110(&v25[3]);
      sub_180323C30(&v25[1]);
      v20 = *(unsigned __int8 *)(v8 + 6);
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v21 = *(_QWORD *)(L + 96);
      *(double *)v21 = (double)v20;
      *(_DWORD *)(v21 + 12) = 3;
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int getupvalues(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  int v21;
  _DWORD *v22;
  _OWORD *v23;
  int v24;
  __int64 v25;
  unsigned __int64 v26;
  __int64 v27;
  __int64 v28;
  _OWORD *v29;
  __int64 v30;
  __int64 v31;
  __int64 v32;
  _BYTE *v33;
  __int64 v34;
  unsigned __int8 v36;
  void *v37;
  _QWORD v38[6];
  __int128 v39;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = 0;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = 0;
      v6 = 0;
LABEL_12:
      v9 = L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v38, 0, sizeof(v38));
      v39 = 0;
      v36 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v37 = operator new(0x4C0u);
        memset(v37, 0, 0x4C0u);
        memset(v37, 0, 0x4C0u);
        v12 = sub_180319940(v37);
        qword_18099F340 = v12;
        v36 = L;
        LOBYTE(v11) = BYTE5(L);
      }
      sub_180323C90(v38, v12 + 1024);
      v13 = *(_QWORD *)(v38[3]
                      + 16
                      * (v39
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v36 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v38[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v38[3]
                                 + 16
                                 * (v39
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v36 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v38[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v38[1] )
        v9 = *(_QWORD *)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v8 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v8 = *(_QWORD *)v16;
            }
            v18 = *(_QWORD *)v8;
            if ( v18 == 0 || (v8 = *(_QWORD *)(v18 + 24)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v38[3]);
      sub_180323C30(&v38[1]);
      lua_createtable(L, 0, 0);
      v20 = 1;
      LOBYTE(v21) = *(_BYTE *)(v8 + 6);
      if ( (_BYTE)v21 != 0 )
      {
        v22 = (_DWORD *)(v8 + 32);
        do
        {
          if ( *(_BYTE *)(v8 + 3) != 0 )
          {
            if ( v20 >= 1 && v20 <= (unsigned __int8)v21 )
            {
              v23 = (_OWORD *)(v8 + 16 * (v20 - 1 + 3LL));
              goto LABEL_54;
            }
          }
          else if ( v20 >= 1 && v20 <= *(unsigned __int8 *)(*(_QWORD *)(v8 + 24) + 6LL) )
          {
            if ( v22[3] == 15 )
              v23 = *(_OWORD **)(*(_QWORD *)v22 + 8LL);
            else
              v23 = v22;
LABEL_54:
            if ( v23 != nullptr )
            {
              if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
              {
                v24 = *(_DWORD *)(L + 40) - (L + 40);
                if ( v24 < 1 )
                  v25 = (unsigned int)(v24 + 1);
                else
                  v25 = (unsigned int)(2 * v24);
                luaD_growstack(L, v25, 0);
              }
              v26 = *(_QWORD *)(L + 96) + 16LL;
              v27 = *(_QWORD *)(L + 56);
              if ( *(_QWORD *)(v27 + 16) < v26 )
                *(_QWORD *)(v27 + 16) = v26;
              if ( (*(_BYTE *)L & 4) != 0 )
              {
                *(_BYTE *)L &= ~4u;
                v28 = *(_QWORD *)(L + 72);
                *(_QWORD *)(L + 8) = *(_QWORD *)(v28 + 48);
                *(_QWORD *)(v28 + 48) = L;
              }
              if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                && (unsigned int)luaD_checkstack(L, 1) == 0 )
              {
                luaG_pusherror(L, "stack overflow");
                lua_error(L);
              }
              *(_OWORD *)*(_QWORD *)(L + 96) = *v23;
              v29 = *(_OWORD **)(L + 96);
              *(_QWORD *)(L + 96) = v29 + 1;
              v30 = *((_QWORD *)v29 - 2);
              if ( *(_BYTE *)(v30 + 4) != 0 )
                sub_1802C0D00(L);
              *(_OWORD *)sub_1802CED20(L, v30, (unsigned int)v20) = *v29;
              v31 = *(_QWORD *)(L + 96);
              if ( *(int *)(v31 - 4) >= 5 )
              {
                v32 = *((_QWORD *)v29 - 2);
                if ( (*(_BYTE *)v32 & 4) != 0 )
                {
                  v33 = *(_BYTE **)(v31 - 16);
                  if ( (*v33 & 3) != 0 )
                  {
                    v34 = *(_QWORD *)(L + 72);
                    if ( *(_BYTE *)(v34 + 70) == 2 )
                    {
                      sub_1802C2780(v34, v33);
                    }
                    else
                    {
                      *(_BYTE *)v32 &= ~4u;
                      *(_QWORD *)(v32 + 40) = *(_QWORD *)(v34 + 48);
                      *(_QWORD *)(v34 + 48) = v32;
                    }
                  }
                }
              }
              *(_QWORD *)(L + 96) -= 16LL;
            }
          }
          ++v20;
          v22 += 4;
          v21 = *(unsigned __int8 *)(v8 + 6);
        }
        while ( v20 <= v21 );
      }
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int ishiddenstack(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 *v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 **v19;
  int v20;
  _DWORD *v21;
  unsigned __int8 v23;
  void *v24;
  _QWORD v25[6];
  __int128 v26;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = nullptr;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = nullptr;
      v6 = 0;
LABEL_12:
      v9 = (_QWORD *)L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v25, 0, sizeof(v25));
      v26 = 0;
      v23 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v24 = operator new(0x4C0u);
        memset(v24, 0, 0x4C0u);
        memset(v24, 0, 0x4C0u);
        v12 = sub_180319940(v24);
        qword_18099F340 = v12;
        v23 = L;
        v11 = L >> 40;
      }
      sub_180323C90(v25, v12 + 1024);
      v13 = *(_QWORD *)(v25[3]
                      + 16
                      * (v26
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v25[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v25[3]
                                 + 16
                                 * (v26
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v25[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v25[1] )
        v9 = *(_QWORD **)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v8 = (__int64 *)(*(_QWORD *)v16 + 16LL);
            }
            else if ( v17 == 2 )
            {
              v8 = *(__int64 **)v16;
            }
            v18 = *v8;
            if ( v18 == 0 || (v8 = *(__int64 **)(v18 + 24)) == nullptr )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 ***)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 **)qword_180999D30;
          if ( v19 == (__int64 **)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v9[7] - v9[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(__int64 ***)(v9[7] - 48LL * v7 + 8);
      }
      sub_18025B110(&v25[3]);
      sub_180323C30(&v25[1]);
      v20 = (unsigned __int8)sub_18031F910(v8);
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v21 = *(_DWORD **)(L + 96);
      *v21 = v20;
      v21[3] = 1;
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int setconstant(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  int v21;
  __int64 v22;
  int v23;
  __int64 v24;
  __int64 v25;
  int v26;
  unsigned __int64 v27;
  __int64 v28;
  __int64 v29;
  char v30;
  unsigned __int8 v32;
  void *v33;
  _QWORD v34[6];
  __int128 v35;

  v2 = *(_QWORD *)(L + 88);
  v3 = v2 + 32;
  v4 = *(_QWORD *)(L + 96);
  if ( v2 + 32 >= v4 )
    v3 = qword_180999D30;
  if ( v3 == qword_180999D30 || *(_DWORD *)(v3 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 3);
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  if ( v2 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v2 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_15:
      v7 = 0;
      goto LABEL_16;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v6 = 0;
LABEL_16:
      v8 = 0;
      v9 = (_QWORD *)L;
      v10 = HIBYTE(L);
      v11 = HIWORD(L);
      memset(v34, 0, sizeof(v34));
      v35 = 0;
      v32 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v33 = operator new(0x4C0u);
        memset(v33, 0, 0x4C0u);
        memset(v33, 0, 0x4C0u);
        v12 = sub_180319940(v33);
        qword_18099F340 = v12;
        v32 = L;
        LOBYTE(v11) = BYTE6(L);
      }
      sub_180323C90(v34, v12 + 1024);
      v13 = *(_QWORD *)(v34[3]
                      + 16
                      * (v35
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v11
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v34[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_24;
        while ( v13 != *(_QWORD *)(v34[3]
                                 + 16
                                 * (v35
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v11
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v32 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_24;
        }
      }
      v13 = 0;
LABEL_24:
      v14 = v34[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v34[1] )
        v9 = *(_QWORD **)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v18 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v18 = *(_QWORD *)v16;
            }
            else
            {
              v18 = 0;
            }
            if ( *(_QWORD *)v18 == 0 || (v8 = *(_QWORD *)(*(_QWORD *)v18 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((v9[7] - v9[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(_QWORD **)(v9[7] - 48LL * v7 + 8);
      }
      sub_18025B110(&v34[3]);
      sub_180323C30(&v34[1]);
      if ( *(_BYTE *)(v8 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v20 = luaL_checkinteger(L, 2);
      v21 = v20 - 1;
      v22 = *(_QWORD *)(v8 + 24);
      v23 = *(_DWORD *)(v22 + 168);
      if ( v23 <= 0 )
        luaL_argerrorL(L, 1, "Closure has no constants.");
      if ( v21 < 0 || v21 >= v23 )
        luaL_argerrorL(L, 2, "Stack index out of range.");
      v24 = 2LL * v20;
      v25 = *(_QWORD *)(v22 + 112);
      v26 = *(_DWORD *)(v25 + 8 * v24 - 4);
      if ( v26 != 7 && v26 != 6 )
      {
        v27 = *(_QWORD *)(L + 88) + 32LL;
        if ( v27 >= *(_QWORD *)(L + 96) )
          v27 = qword_180999D30;
        if ( v27 == qword_180999D30 )
          v27 = 0;
        if ( v26 != *(_DWORD *)(v27 + 12) )
          luaL_argerrorL(L, 3, "Toset value cant have different type.");
        *(_OWORD *)(v25 + 8 * v24 - 16) = *(_OWORD *)v27;
        if ( *(int *)(v27 + 12) >= 5 && (*(_BYTE *)v22 & 4) != 0 )
        {
          v28 = *(_QWORD *)v27;
          if ( (**(_BYTE **)v27 & 3) != 0 )
          {
            v29 = *(_QWORD *)(L + 72);
            v30 = *(_BYTE *)(v29 + 70);
            if ( v30 == 1 || (unsigned __int8)(v30 - 2) <= 1u )
              sub_1802C2780(v29, v28);
            else
              *(_BYTE *)v22 = *(_BYTE *)v22 & 0xF8 | *(_BYTE *)(v29 + 68) & 3;
          }
        }
      }
      return 0;
    }
  }
  LOBYTE(v4) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, v4) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_15;
}

int sethiddenstack(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  int v7;
  __int64 *v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 **v19;
  _DWORD *v20;
  unsigned __int64 v21;
  __int64 v22;
  __int64 v23;
  int v24;
  unsigned __int8 v26;
  void *v27;
  _QWORD v28[6];
  __int128 v29;

  v4 = *(_QWORD *)(L + 88);
  if ( v4 >= *(_QWORD *)(L + 96) )
    v4 = qword_180999D30;
  if ( v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(v4 + 12);
    if ( v5 == 7 )
    {
      v6 = 1;
LABEL_11:
      v8 = nullptr;
      v7 = 0;
      goto LABEL_12;
    }
    if ( v5 == 3 )
    {
      v7 = lua_tointegerx(L, 1, 0);
      if ( v7 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v8 = nullptr;
      v6 = 0;
LABEL_12:
      v9 = L;
      v10 = HIBYTE(L);
      v11 = L >> 40;
      memset(v28, 0, sizeof(v28));
      v29 = 0;
      v26 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v27 = operator new(0x4C0u);
        memset(v27, 0, 0x4C0u);
        memset(v27, 0, 0x4C0u);
        v12 = sub_180319940(v27);
        qword_18099F340 = v12;
        v26 = L;
        v11 = L >> 40;
      }
      sub_180323C90(v28, v12 + 1024);
      v13 = *(_QWORD *)(v28[3]
                      + 16
                      * (v29
                       & (0x100000001B3LL
                        * (v10
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v11
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v26 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v28[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_20;
        while ( v13 != *(_QWORD *)(v28[3]
                                 + 16
                                 * (v29
                                  & (0x100000001B3LL
                                   * (v10
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v11
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v26 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_20;
        }
      }
      v13 = 0;
LABEL_20:
      v14 = v28[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v28[1] )
        v9 = *(_QWORD *)(v14 + 24);
      if ( v6 != 0 )
      {
        v15 = v6 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v8 = (__int64 *)(*(_QWORD *)v16 + 16LL);
            }
            else if ( v17 == 2 )
            {
              v8 = *(__int64 **)v16;
            }
            v18 = *v8;
            if ( v18 == 0 || (v8 = *(__int64 **)(v18 + 24)) == nullptr )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 ***)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 **)qword_180999D30;
          if ( v19 == (__int64 **)qword_180999D30 )
            v19 = nullptr;
          v8 = *v19;
        }
      }
      else
      {
        if ( v7 >= (unsigned int)((*(_QWORD *)(v9 + 56) - *(_QWORD *)(v9 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v8 = **(__int64 ***)(*(_QWORD *)(v9 + 56) - 48LL * v7 + 8);
      }
      sub_18025B110(&v28[3]);
      sub_180323C30(&v28[1]);
      v20 = (_DWORD *)(*(_QWORD *)(L + 88) + 16LL);
      v21 = *(_QWORD *)(L + 96);
      v22 = (__int64)v20;
      if ( (unsigned __int64)v20 >= v21 )
        v22 = qword_180999D30;
      if ( v22 == qword_180999D30 || *(int *)(v22 + 12) <= 0 )
        goto LABEL_57;
      v23 = *(_QWORD *)(L + 88) + 16LL;
      if ( (unsigned __int64)v20 >= v21 )
        v23 = qword_180999D30;
      if ( v23 == qword_180999D30 || *(_DWORD *)(v23 + 12) != 1 )
        tag_error(L, 2, 1);
      if ( (unsigned __int64)v20 >= v21 )
        v20 = (_DWORD *)qword_180999D30;
      v24 = v20[3];
      if ( v24 != 0 && (v24 != 1 || *v20 != 0) )
LABEL_57:
        sub_18031FA50(v8);
      else
        sub_18031FC00(v8);
      return 0;
    }
  }
  LOBYTE(a3) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, a3) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  v6 = 2;
  goto LABEL_11;
}

int setstack(lua_State *L)
{
  int v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  unsigned __int64 v7;
  int v8;
  unsigned int v9;
  unsigned int v10;
  unsigned int v11;
  int v12;
  __int64 v13;
  unsigned __int64 v14;
  __int64 v15;
  unsigned __int64 v16;
  __int64 v17;
  unsigned __int64 v18;
  int v19;
  int v20;
  __int64 v21;
  unsigned __int64 v22;
  unsigned __int8 v23;
  __int64 v24;
  __int64 v25;
  __int64 v26;
  int v27;
  __int64 v28;
  int v29;
  int v30;
  unsigned __int64 v31;
  __int64 v32;
  __int64 v33;
  __int64 v34;
  unsigned __int8 v36;
  unsigned __int8 v37;
  unsigned __int8 v38;
  unsigned __int8 v39;
  unsigned __int8 v40;
  unsigned __int8 v41;
  unsigned __int8 v42;
  unsigned __int8 v43;
  unsigned __int64 v44;
  unsigned __int64 v45;
  unsigned __int64 v46;
  unsigned __int64 v47;
  unsigned __int64 v48;
  unsigned __int64 v49;
  unsigned __int64 v50;
  void *v51;
  _QWORD v52[6];
  __int128 v53;

  v2 = 0;
  v3 = *(_QWORD *)(L + 88);
  v4 = *(_QWORD *)(L + 96);
  v5 = v3;
  v6 = qword_180999D30;
  if ( v3 >= v4 )
    v5 = qword_180999D30;
  v7 = L;
  v8 = 1;
  if ( v5 == qword_180999D30 )
  {
    v9 = 0;
    v10 = 1;
    v11 = 1;
  }
  else
  {
    if ( *(_DWORD *)(v5 + 12) != 9 )
      goto LABEL_17;
    v2 = 1;
    if ( v3 >= v4 )
      v3 = qword_180999D30;
    v7 = 0;
    if ( *(_DWORD *)(v3 + 12) == 9 )
      v7 = *(_QWORD *)v3;
    if ( (__int64)(*(_QWORD *)(v7 + 64) - *(_QWORD *)(v7 + 96)) <= 16 )
    {
      v12 = *(_DWORD *)(v7 + 40) - (v7 + 40);
      if ( v12 < 1 )
        v13 = (unsigned int)(v12 + 1);
      else
        v13 = (unsigned int)(2 * v12);
      luaD_growstack(v7, v13, 0);
      v6 = qword_180999D30;
    }
    v14 = *(_QWORD *)(v7 + 96) + 16LL;
    v15 = *(_QWORD *)(v7 + 56);
    if ( *(_QWORD *)(v15 + 16) < v14 )
    {
      *(_QWORD *)(v15 + 16) = v14;
      v9 = 1;
      v10 = 2;
    }
    else
    {
LABEL_17:
      v9 = v2;
      v10 = v2 + 1;
    }
    v11 = v10;
  }
  v16 = *(_QWORD *)(L + 88) + 16LL * v9;
  if ( v16 >= *(_QWORD *)(L + 96) )
    v16 = v6;
  if ( v16 == v6 || *(_DWORD *)(v16 + 12) != 3 )
    tag_error(L, v11, 3);
  luaL_checkany(L, (unsigned int)(v2 + 3));
  if ( v10 != 0 )
  {
    v18 = 16LL * v9 + *(_QWORD *)(L + 88);
    if ( v18 >= *(_QWORD *)(L + 96) )
      v18 = qword_180999D30;
  }
  else
  {
    v18 = *(_QWORD *)(L + 96);
  }
  if ( v18 != qword_180999D30 )
  {
    v19 = *(_DWORD *)(v18 + 12);
    if ( v19 == 7 )
    {
LABEL_35:
      v20 = 0;
      goto LABEL_36;
    }
    if ( v19 == 3 )
    {
      v20 = lua_tointegerx(L, v10, 0);
      if ( v20 < 1 )
        luaL_argerrorL(L, v10, "Stack level must be positive");
      v8 = 0;
LABEL_36:
      v21 = 0;
      v22 = L;
      v44 = HIBYTE(L);
      v50 = HIWORD(L);
      v49 = L >> 40;
      v48 = HIDWORD(L);
      v47 = L >> 24;
      v46 = L >> 16;
      v45 = L >> 8;
      v36 = BYTE1(L);
      v43 = L;
      v37 = BYTE2(L);
      v38 = BYTE3(L);
      v39 = BYTE4(L);
      v40 = BYTE5(L);
      v41 = BYTE6(L);
      v42 = HIBYTE(L);
      if ( v7 != 0 )
      {
        v22 = v7;
        v36 = BYTE1(L);
        v43 = L;
        v45 = L >> 8;
        v37 = BYTE2(L);
        v46 = L >> 16;
        v38 = BYTE3(L);
        v47 = L >> 24;
        v39 = BYTE4(L);
        v48 = HIDWORD(L);
        v40 = BYTE5(L);
        v49 = L >> 40;
        v41 = BYTE6(L);
        v50 = HIWORD(L);
        v42 = HIBYTE(L);
        v44 = HIBYTE(L);
      }
      v23 = L;
      memset(v52, 0, sizeof(v52));
      v53 = 0;
      v24 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v51 = operator new(0x4C0u);
        memset(v51, 0, 0x4C0u);
        memset(v51, 0, 0x4C0u);
        v24 = sub_180319940(v51);
        qword_18099F340 = v24;
        v23 = v43;
        v36 = v45;
        v37 = v46;
        v38 = v47;
        v39 = v48;
        v40 = v49;
        v41 = v50;
        v42 = v44;
      }
      sub_180323C90(v52, v24 + 1024);
      v25 = *(_QWORD *)(v52[3]
                      + 16
                      * (v53
                       & (0x100000001B3LL
                        * (v42
                         ^ (0x100000001B3LL
                          * (v41
                           ^ (0x100000001B3LL
                            * (v40
                             ^ (0x100000001B3LL
                              * (v39
                               ^ (0x100000001B3LL
                                * (v38
                                 ^ (0x100000001B3LL
                                  * (v37 ^ (0x100000001B3LL * (v36 ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v25 == v52[1] )
      {
LABEL_41:
        v25 = 0;
        goto LABEL_45;
      }
      if ( L != *(_QWORD *)(v25 + 16) )
      {
        while ( v25 != *(_QWORD *)(v52[3]
                                 + 16
                                 * (v53
                                  & (0x100000001B3LL
                                   * (v42
                                    ^ (0x100000001B3LL
                                     * (v41
                                      ^ (0x100000001B3LL
                                       * (v40
                                        ^ (0x100000001B3LL
                                         * (v39
                                          ^ (0x100000001B3LL
                                           * (v38
                                            ^ (0x100000001B3LL
                                             * (v37
                                              ^ (0x100000001B3LL
                                               * (v36 ^ (0x100000001B3LL * (v23 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v25 = *(_QWORD *)(v25 + 8);
          if ( L == *(_QWORD *)(v25 + 16) )
            goto LABEL_45;
        }
        goto LABEL_41;
      }
LABEL_45:
      v26 = v52[1];
      if ( v25 != 0 )
        v26 = v25;
      if ( v26 != v52[1] )
        v22 = *(_QWORD *)(v26 + 24);
      if ( v8 != 0 )
      {
        v27 = v8 - 1;
        if ( v27 != 0 )
        {
          if ( v27 == 1 )
          {
            v28 = sub_180323720(L, v10);
            if ( v28 == 0 || *(_QWORD *)(v28 + 24) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else if ( (int)v10 <= -10000 )
        {
          index2addr(L, v10);
        }
      }
      else
      {
        if ( v20 >= (unsigned int)((*(_QWORD *)(v22 + 56) - *(_QWORD *)(v22 + 112)) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v21 = *(_QWORD *)(v22 + 56) - 48LL * v20;
      }
      sub_18025B110(&v52[3]);
      sub_180323C30(&v52[1]);
      if ( v21 == 0 )
        luaL_argerrorL(L, v10, "Stack level must be valid");
      v29 = luaL_checkinteger(L, (unsigned int)(v2 + 2));
      v30 = v29 - 1;
      v31 = 16LL * (unsigned int)(v2 + 3) + *(_QWORD *)(L + 88) - 16LL;
      if ( v31 >= *(_QWORD *)(L + 96) )
        v31 = qword_180999D30;
      if ( v31 == qword_180999D30 )
        v31 = 0;
      if ( v30 < 0 || (v32 = *(_QWORD *)(v21 + 24), v30 >= (int)((*(_QWORD *)(v21 + 16) - v32) >> 4)) )
        luaL_errorL(L, "Stack index out of range.", v31);
      v33 = v32 + 16LL * v29;
      if ( *(_DWORD *)(v33 - 4) != *(_DWORD *)(v31 + 12) )
        luaL_errorL(L, "Value type mismatch with destination slot.");
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v34 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v34 + 48);
        *(_QWORD *)(v34 + 48) = L;
      }
      *(_OWORD *)(v33 - 16) = *(_OWORD *)v31;
      return 0;
    }
  }
  LOBYTE(v17) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, v10, v17) == 0 )
    luaL_argerrorL(L, v10, "Expected function, stack level, or ProtoProxy");
  v8 = 2;
  goto LABEL_35;
}

int setupvalue(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  __int64 v4;
  __int64 v5;
  unsigned __int64 v6;
  int v7;
  int v8;
  __int64 v9;
  _QWORD *v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  unsigned __int64 v16;
  int v17;
  __int64 v18;
  __int64 *v19;
  int v20;
  _DWORD *v21;
  unsigned __int64 v22;
  __int64 v23;
  __int64 v24;
  char v25;
  unsigned __int8 v27;
  void *v28;
  _QWORD v29[6];
  __int128 v30;

  v2 = *(_QWORD *)(L + 88) + 32LL;
  if ( v2 >= *(_QWORD *)(L + 96) )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 3);
  v3 = 2;
  v5 = (int)luaL_checkinteger(L, 2);
  v6 = *(_QWORD *)(L + 88);
  if ( v6 >= *(_QWORD *)(L + 96) )
    v6 = qword_180999D30;
  if ( v6 != qword_180999D30 )
  {
    v7 = *(_DWORD *)(v6 + 12);
    if ( v7 == 7 )
    {
      v3 = 1;
LABEL_14:
      v8 = 0;
      goto LABEL_15;
    }
    if ( v7 == 3 )
    {
      v8 = lua_tointegerx(L, 1, 0);
      if ( v8 < 1 )
        luaL_argerrorL(L, 1, "Stack level must be positive");
      v3 = 0;
LABEL_15:
      v9 = 0;
      v10 = (_QWORD *)L;
      v11 = HIBYTE(L);
      memset(v29, 0, sizeof(v29));
      v30 = 0;
      v27 = L;
      v12 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v28 = operator new(0x4C0u);
        memset(v28, 0, 0x4C0u);
        memset(v28, 0, 0x4C0u);
        v12 = sub_180319940(v28);
        qword_18099F340 = v12;
        v27 = L;
        v11 = HIBYTE(L);
      }
      sub_180323C90(v29, v12 + 1024);
      v13 = *(_QWORD *)(v29[3]
                      + 16
                      * (v30
                       & (0x100000001B3LL
                        * ((unsigned __int8)v11
                         ^ (0x100000001B3LL
                          * (BYTE6(L)
                           ^ (0x100000001B3LL
                            * (BYTE5(L)
                             ^ (0x100000001B3LL
                              * (BYTE4(L)
                               ^ (0x100000001B3LL
                                * (BYTE3(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(L)
                                   ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v27 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      if ( v13 != v29[1] )
      {
        if ( L == *(_QWORD *)(v13 + 16) )
          goto LABEL_23;
        while ( v13 != *(_QWORD *)(v29[3]
                                 + 16
                                 * (v30
                                  & (0x100000001B3LL
                                   * ((unsigned __int8)v11
                                    ^ (0x100000001B3LL
                                     * (BYTE6(L)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(L)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(L)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(L)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(L)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(L) ^ (0x100000001B3LL * (v27 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v13 = *(_QWORD *)(v13 + 8);
          if ( L == *(_QWORD *)(v13 + 16) )
            goto LABEL_23;
        }
      }
      v13 = 0;
LABEL_23:
      v14 = v29[1];
      if ( v13 != 0 )
        v14 = v13;
      if ( v14 != v29[1] )
        v10 = *(_QWORD **)(v14 + 24);
      if ( v3 != 0 )
      {
        v15 = v3 - 1;
        if ( v15 != 0 )
        {
          if ( v15 == 1 )
          {
            v16 = *(_QWORD *)(L + 88);
            if ( v16 >= *(_QWORD *)(L + 96) )
              v16 = qword_180999D30;
            v17 = *(_DWORD *)(v16 + 12);
            if ( v17 == 8 )
            {
              v18 = *(_QWORD *)v16 + 16LL;
            }
            else if ( v17 == 2 )
            {
              v18 = *(_QWORD *)v16;
            }
            else
            {
              v18 = 0;
            }
            if ( *(_QWORD *)v18 == 0 || (v9 = *(_QWORD *)(*(_QWORD *)v18 + 24LL)) == 0 )
              luaL_errorL(L, "Invalid ProtoProxy.");
          }
        }
        else
        {
          v19 = *(__int64 **)(L + 88);
          if ( (unsigned __int64)v19 >= *(_QWORD *)(L + 96) )
            v19 = (__int64 *)qword_180999D30;
          if ( v19 == (__int64 *)qword_180999D30 )
            v19 = nullptr;
          v9 = *v19;
        }
      }
      else
      {
        if ( v8 >= (unsigned int)((v10[7] - v10[14]) / 48LL) )
          luaL_errorL(L, "No Lua closure found at the specified level.");
        v9 = **(_QWORD **)(v10[7] - 48LL * v8 + 8);
      }
      sub_18025B110(&v29[3]);
      sub_180323C30(&v29[1]);
      if ( *(_BYTE *)(v9 + 3) != 0 )
        luaL_argerrorL(L, 1, "Closure cannot be a C closure.");
      v20 = *(unsigned __int8 *)(v9 + 6);
      if ( (_BYTE)v20 == 0 )
        luaL_argerrorL(L, 1, "Closure has no upvalues.");
      if ( (int)v5 < 1 || (int)v5 > v20 )
        luaL_errorL(L, "Upvalue index out of range.");
      if ( (int)v5 <= *(unsigned __int8 *)(*(_QWORD *)(v9 + 24) + 6LL) )
      {
        v21 = (_DWORD *)(v9 + 16 * (v5 + 1));
        if ( v21[3] == 15 )
          v21 = *(_DWORD **)(*(_QWORD *)v21 + 8LL);
        if ( v21 != nullptr )
        {
          v22 = *(_QWORD *)(L + 88) + 32LL;
          if ( v22 >= *(_QWORD *)(L + 96) )
            v22 = qword_180999D30;
          if ( v22 == qword_180999D30 )
            v22 = 0;
          *(_OWORD *)v21 = *(_OWORD *)v22;
          if ( *(int *)(v22 + 12) >= 5 && (*(_BYTE *)v9 & 4) != 0 )
          {
            v23 = *(_QWORD *)v22;
            if ( (**(_BYTE **)v22 & 3) != 0 )
            {
              v24 = *(_QWORD *)(L + 72);
              v25 = *(_BYTE *)(v24 + 70);
              if ( v25 == 1 || (unsigned __int8)(v25 - 2) <= 1u )
                sub_1802C2780(v24, v23);
              else
                *(_BYTE *)v9 = *(_BYTE *)v9 & 0xF8 | *(_BYTE *)(v24 + 68) & 3;
            }
          }
        }
      }
      return 0;
    }
  }
  LOBYTE(v4) = 3;
  if ( (unsigned __int8)sub_18039DF70(L, 1, v4) == 0 )
    luaL_argerrorL(L, 1, "Expected function, stack level, or ProtoProxy");
  goto LABEL_14;
}

int validlevel(lua_State *L)
{
  int v2;
  unsigned __int64 v3;
  int v4;
  _QWORD *v5;
  _QWORD *v6;
  _QWORD *v7;
  int v8;
  int *v9;

  v2 = luaL_checkinteger(L, 1);
  v3 = L[12];
  v4 = v2;
  v5 = L;
  v6 = (_QWORD *)(L[11] + 16LL);
  if ( (unsigned __int64)v6 < v3 && v6 != (_QWORD *)qword_180999D30 )
  {
    v7 = L + 12;
    if ( *(_DWORD *)(L[11] + 28LL) != 9 )
      goto LABEL_6;
    v5 = (_QWORD *)*v6;
  }
  v7 = L + 12;
LABEL_6:
  if ( v4 < 0 )
  {
LABEL_10:
    v8 = 0;
    goto LABEL_11;
  }
  if ( v4 >= (unsigned int)((v5[7] - v5[14]) / 48LL) )
  {
    v7 = L + 12;
    goto LABEL_10;
  }
  v8 = 1;
LABEL_11:
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v9 = (int *)L[12];
  *v9 = v8;
  v9[3] = 1;
  *v7 = L[12] + 16LL;
  return 1;
}

