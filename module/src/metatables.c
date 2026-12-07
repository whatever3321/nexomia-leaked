#include <lua.h>

int __eq(lua_State *L)
{
  __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  __int64 v7;
  __int64 v8;
  int v9;
  __int64 *v10;
  __int64 v11;
  __int64 v12;
  int v13;
  __int64 v14;
  _QWORD *v15;
  __int64 v16;
  _QWORD *v17;
  size_t v18;
  bool v19;
  _DWORD *v20;

  LOBYTE(a3) = 12;
  sub_18039E060(L, 1, a3);
  LOBYTE(v4) = 12;
  sub_18039E060(L, 2, v4);
  v5 = L[11];
  v6 = L[12];
  v7 = v5;
  if ( v5 >= v6 )
    v7 = qword_180999D30;
  v8 = 0;
  v9 = *(_DWORD *)(v7 + 12);
  if ( v9 == 8 )
  {
    v10 = (__int64 *)(*(_QWORD *)v7 + 16LL);
  }
  else if ( v9 == 2 )
  {
    v10 = *(__int64 **)v7;
  }
  else
  {
    v10 = nullptr;
  }
  v11 = *v10;
  v12 = v5 + 16;
  if ( v5 + 16 >= v6 )
    v12 = qword_180999D30;
  v13 = *(_DWORD *)(v12 + 12);
  if ( v13 == 8 )
  {
    v8 = *(_QWORD *)v12 + 16LL;
  }
  else if ( v13 == 2 )
  {
    v8 = *(_QWORD *)v12;
  }
  v14 = *(_QWORD *)v8;
  v15 = (_QWORD *)(v11 + 16);
  v16 = *(_QWORD *)(*(_QWORD *)v8 + 32LL);
  v17 = (_QWORD *)(v14 + 16);
  if ( v17[3] > 0xFu )
    v17 = (_QWORD *)*v17;
  v18 = *(_QWORD *)(v11 + 32);
  if ( v15[3] > 0xFu )
    v15 = (_QWORD *)*v15;
  v19 = v18 == v16 && (v18 == 0 || memcmp(v15, v17, v18) == 0);
  if ( v6 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v20 = (_DWORD *)L[12];
  *v20 = v19;
  v20[3] = 1;
  L[12] += 16LL;
  return 1;
}

int __namecall(lua_State *L)
{
  unsigned __int64 v4;
  int v5;
  int v6;
  __int64 v7;
  void **v8;
  void **v9;
  unsigned __int64 v10;
  size_t v11;
  void **v12;
  __int64 v13;
  unsigned __int8 v14;
  int v15;
  __int64 v16;
  void **v18;
  __int64 v19;
  unsigned __int8 v20;
  int v21;
  unsigned int v22;
  unsigned int v23;
  void **v24;
  bool v25;
  int v26;
  void **v27;
  bool v28;
  void *Buf1[2];
  size_t Size;
  unsigned __int64 v31;

  LOBYTE(a3) = 1;
  sub_18039E060(L, 1, a3);
  v4 = L[11];
  if ( v4 >= L[12] )
    v4 = qword_180999D30;
  v5 = *(_DWORD *)(v4 + 12);
  v6 = 0;
  if ( v5 == 8 )
  {
    v7 = *(_QWORD *)v4 + 16LL;
  }
  else if ( v5 == 2 )
  {
    v7 = *(_QWORD *)v4;
  }
  else
  {
    v7 = 0;
  }
  if ( L[6] == 0 )
LABEL_55:
    sub_1802C0E50(L, "Unknown method");
  *(_OWORD *)Buf1 = 0;
  Size = 0;
  v31 = 0;
  sub_18025BD60(Buf1);
  v8 = Buf1;
  v9 = (void **)Buf1[0];
  v10 = v31;
  if ( v31 > 0xF )
    v8 = (void **)Buf1[0];
  v11 = Size;
  if ( Size != 7 || memcmp(v8, "Destroy", 7u) != 0 )
  {
    v12 = Buf1;
    if ( v10 > 0xF )
      v12 = v9;
    if ( v11 != 6 )
      goto LABEL_23;
    v13 = 0;
    while ( 1 )
    {
      v14 = *((_BYTE *)v12 + v13++);
      if ( v14 != aRemove_0[v13 - 1] )
        break;
      if ( v13 == 6 )
      {
        v15 = 0;
        goto LABEL_21;
      }
    }
    v15 = v14 < (unsigned __int8)aRemove_0[v13 - 1] ? -1 : 1;
LABEL_21:
    if ( v15 != 0 )
    {
LABEL_23:
      if ( *(_BYTE *)(*(_QWORD *)v7 + 16LL) != 7 )
      {
LABEL_54:
        sub_18025BAA0(Buf1);
        goto LABEL_55;
      }
      v18 = Buf1;
      if ( v10 > 0xF )
        v18 = v9;
      if ( v11 == 6 )
      {
        v19 = 0;
        while ( 1 )
        {
          v20 = *((_BYTE *)v18 + v19++);
          if ( v20 != aCreate_0[v19 - 1] )
            break;
          if ( v19 == 6 )
          {
            v21 = 0;
            goto LABEL_32;
          }
        }
        v21 = v20 < (unsigned __int8)aCreate_0[v19 - 1] ? -1 : 1;
LABEL_32:
        if ( v21 == 0 )
        {
          v22 = sub_1803A1540(L);
LABEL_34:
          v23 = v22;
          sub_18025EA80(Buf1);
          return v23;
        }
      }
      v24 = Buf1;
      if ( v10 > 0xF )
        v24 = v9;
      if ( v11 == 3 )
      {
        v25 = *(_BYTE *)v24 < 0x53u;
        if ( *(_BYTE *)v24 == 83
          && (v25 = *((_BYTE *)v24 + 1) < 0x65u, *((_BYTE *)v24 + 1) == 101)
          && (v25 = *((_BYTE *)v24 + 2) < 0x74u, *((_BYTE *)v24 + 2) == 116) )
        {
          v26 = 0;
        }
        else
        {
          v26 = v25 ? -1 : 1;
        }
        if ( v26 == 0 )
        {
          v22 = sub_1803A1850(L);
          goto LABEL_34;
        }
      }
      v27 = Buf1;
      if ( v10 > 0xF )
        v27 = v9;
      if ( v11 == 3 )
      {
        v28 = *(_BYTE *)v27 < 0x47u;
        if ( *(_BYTE *)v27 != 71
          || (v28 = *((_BYTE *)v27 + 1) < 0x65u, *((_BYTE *)v27 + 1) != 101)
          || (v28 = *((_BYTE *)v27 + 2) < 0x74u, *((_BYTE *)v27 + 2) != 116) )
        {
          v6 = v28 ? -1 : 1;
        }
        if ( v6 == 0 )
        {
          v22 = sub_1803A1C00(L);
          goto LABEL_34;
        }
      }
      goto LABEL_54;
    }
  }
  v16 = sub_180312C60();
  sub_180389570(v16, v7);
  sub_18025EA80(Buf1);
  return 0;
}

int __newindex(lua_State *L)
{
  unsigned __int64 v4;
  unsigned __int64 v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int128 *v9;
  __int64 v10;
  void **v11;
  __int64 v13;
  __int64 v14;
  _QWORD v15[2];
  _BYTE v16[32];
  void *Src[2];
  size_t Size;
  unsigned __int64 v19;
  __int128 v20;
  __int64 v21;
  unsigned __int64 v22;

  LOBYTE(a3) = 12;
  sub_18039E060(L, 1, a3);
  v4 = *(_QWORD *)(L + 88);
  v5 = *(_QWORD *)(L + 96);
  if ( v4 + 16 >= v5 || v4 + 16 == qword_180999D30 || *(_DWORD *)(v4 + 28) != 5 )
    tag_error(L, 2, 5);
  if ( v4 + 32 >= v5 || v4 + 32 == qword_180999D30 || *(_DWORD *)(v4 + 44) == -1 )
    luaL_errorL(L, "missing argument #%d", 3);
  if ( v4 >= v5 )
    v4 = qword_180999D30;
  v6 = *(_DWORD *)(v4 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v4 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 **)v4;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  lua_tolstring(L, 2, v15);
  v20 = 0;
  v21 = 0;
  v22 = 0;
  sub_18025BD60(&v20);
  v9 = &v20;
  if ( v22 > 0xF )
    v9 = (__int128 *)v20;
  if ( v21 == 14 )
  {
    v10 = *(_QWORD *)v9 - 0x6C6C6163656D614ELL;
    if ( *(_QWORD *)v9 == 0x6C6C6163656D614ELL )
    {
      v10 = *((unsigned int *)v9 + 2) - 1752458573LL;
      if ( *((_DWORD *)v9 + 2) == 1752458573 )
        v10 = *((unsigned __int16 *)v9 + 6) - 25711LL;
    }
    if ( v10 == 0 )
    {
      if ( lua_tolstring(L, 3, v15) == 0 )
        tag_error(L, 3, 5);
      *(_OWORD *)Src = 0;
      Size = 0;
      v19 = 0;
      sub_18025BD60(Src);
      if ( (void **)(v8 + 16) != Src )
      {
        v11 = Src;
        if ( v19 > 0xF )
          v11 = (void **)Src[0];
        sub_18025EB00((void *)(v8 + 16), v11, Size);
      }
      sub_18025EA80(Src);
      sub_18025EA80(&v20);
      return 0;
    }
  }
  v15[0] = "Unknown newindex method: {}";
  v15[1] = 27;
  v13 = sub_1803A4A60(v16, v15, &v20);
  v14 = sub_18025B7E0(v13);
  luaL_argerrorL(L, 1, v14);
}

int __tostring(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  int v4;
  _QWORD *v5;
  _QWORD Src[4];

  v2 = 0;
  sub_18039E060(L, 1, 0);
  v3 = *(_QWORD *)(L + 88);
  if ( v3 >= *(_QWORD *)(L + 96) )
    v3 = qword_180999D30;
  v4 = *(_DWORD *)(v3 + 12);
  if ( v4 == 8 )
  {
    v2 = *(_QWORD *)v3 + 16LL;
  }
  else if ( v4 == 2 )
  {
    v2 = *(_QWORD *)v3;
  }
  sub_1803A0410(*(unsigned __int8 *)(*(_QWORD *)v2 + 8LL));
  sub_1803451F0(Src);
  v5 = Src;
  if ( Src[3] > 0xFu )
    v5 = (_QWORD *)Src[0];
  lua_pushlstring(L, v5, Src[2]);
  sub_18025EA80(Src);
  return 1;
}

int getrawmetatable(lua_State *L)
{
  unsigned __int64 v1;
  _QWORD *v3;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  if ( (unsigned int)sub_1802B38C0(L, 1) == 0 )
  {
    v3 = L + 12;
    if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
    {
      if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v3 = L + 12;
    }
    *(_DWORD *)(L[12] + 12LL) = 0;
    *v3 += 16LL;
  }
  return 1;
}

int isreadonly(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  char v4;
  _DWORD *v5;

  v1 = (_DWORD *)L[11];
  v3 = L[12];
  if ( (unsigned __int64)v1 >= v3 || v1 == (_DWORD *)qword_180999D30 || v1[3] != 6 )
    tag_error(L, 1, 6);
  v4 = *(_BYTE *)(*(_QWORD *)v1 + 4LL);
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = (_DWORD *)L[12];
  *v5 = v4 != 0;
  v5[3] = 1;
  L[12] += 16LL;
  return 1;
}

int isuntouched(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  int v4;
  int v5;
  char v6;
  _DWORD *v7;
  int v8;
  char v9;
  _DWORD *v10;

  v1 = (_DWORD *)L[11];
  v3 = L[12];
  if ( (unsigned __int64)v1 >= v3 || v1 == (_DWORD *)qword_180999D30 )
    goto LABEL_20;
  v4 = v1[3];
  switch ( v4 )
  {
    case 6:
      v5 = 0;
      if ( v1 == (_DWORD *)qword_180999D30 )
        v1 = nullptr;
      v6 = *(_BYTE *)(*(_QWORD *)v1 + 3LL);
      if ( v3 + 16 <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
        goto LABEL_8;
LABEL_21:
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    case 7:
      v8 = 0;
      if ( v1 == (_DWORD *)qword_180999D30 )
        v1 = nullptr;
      v9 = *(_BYTE *)(*(_QWORD *)(*(_QWORD *)v1 + 16LL) + 3LL);
      if ( v3 + 16 <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
      {
        v10 = (_DWORD *)L[12];
        LOBYTE(v8) = v9 != 0;
        *v10 = v8;
        v10[3] = 1;
        goto LABEL_19;
      }
      goto LABEL_21;
    case 9:
      v6 = *(_BYTE *)(*(_QWORD *)(*(_QWORD *)v1 + 120LL) + 3LL);
      if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_21;
      v5 = 0;
LABEL_8:
      v7 = (_DWORD *)L[12];
      LOBYTE(v5) = v6 != 0;
      *v7 = v5;
      v7[3] = 1;
LABEL_19:
      L[12] += 16LL;
      return 1;
    default:
LABEL_20:
      luaL_argerrorL(L, 1, "Function, thread or table expected.");
  }
}

int makereadonly(lua_State *L)
{
  unsigned __int64 v3;

  v3 = *(_QWORD *)(L + 88);
  if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(_DWORD *)(v3 + 12) != 6 )
    tag_error(L, 1, 6);
  LOBYTE(a3) = 1;
  lua_setreadonly(L, *(_QWORD *)v3, a3);
  return 0;
}

int makewritable(lua_State *L)
{
  unsigned __int64 v1;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 6 )
    tag_error(L, 1, 6);
  lua_setreadonly(L, *(_QWORD *)v1, 0);
  return 0;
}

int setrawmetatable(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  int v4;
  unsigned __int64 v5;
  _QWORD *v6;
  __int64 v7;
  __int64 result;
  __int64 v9;
  _OWORD *v10;
  _OWORD *v11;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v1 >= v3 || v1 == qword_180999D30 || (v4 = *(_DWORD *)(v1 + 12)) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  v5 = v1 + 16;
  if ( v1 + 16 >= v3
    || (v5 == qword_180999D30 || *(_DWORD *)(v1 + 28) != 6)
    && (v5 >= v3 || v5 == qword_180999D30 || *(_DWORD *)(v1 + 28) != 0) )
  {
    luaL_argerrorL(L, 2, "Table or nil.");
  }
  if ( v1 == qword_180999D30 || v4 != 6 )
  {
    lua_setmetatable(L, 1);
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      v9 = *(_QWORD *)(L + 72);
      *(_BYTE *)L &= ~4u;
      *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
      *(_QWORD *)(v9 + 48) = L;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v10 = *(_OWORD **)(L + 88);
    result = 1;
    v11 = *(_OWORD **)(L + 96);
    if ( v10 >= v11 )
      v10 = (_OWORD *)qword_180999D30;
    *v11 = *v10;
    *(_QWORD *)(L + 96) += 16LL;
  }
  else if ( *(_BYTE *)(*(_QWORD *)v1 + 4LL) != 0 )
  {
    lua_setreadonly(L, *(_QWORD *)v1, 0);
    lua_setmetatable(L, 1);
    v6 = *(_QWORD **)(L + 88);
    LOBYTE(v7) = 1;
    if ( (unsigned __int64)v6 >= *(_QWORD *)(L + 96) )
      v6 = (_QWORD *)qword_180999D30;
    lua_setreadonly(L, *v6, v7);
    sub_1802B29B0(L, 1);
    return 1;
  }
  else
  {
    lua_setmetatable(L, 1);
    sub_1802B29B0(L, 1);
    return 1;
  }
  return result;
}

int setreadonly(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;
  __int64 v3;
  _DWORD *v4;

  v1 = *(_QWORD *)(L + 88);
  v2 = *(_QWORD *)(L + 96);
  if ( v1 >= v2 || (v3 = qword_180999D30, v1 == qword_180999D30) || *(_DWORD *)(v1 + 12) != 6 )
    tag_error(L, 1, 6);
  v4 = (_DWORD *)(v1 + 16);
  if ( v1 + 16 >= v2 || v4 == (_DWORD *)qword_180999D30 || *(_DWORD *)(v1 + 28) != 1 )
    tag_error(L, 2, 1);
  LOBYTE(v3) = *v4 != 0;
  lua_setreadonly(L, *(_QWORD *)v1, v3);
  return 0;
}

int setuntouched(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  int v4;
  _DWORD *v5;
  bool v6;

  v1 = *(_DWORD **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v1 >= v3 || v1 == (_DWORD *)qword_180999D30 )
    v4 = -1;
  else
    v4 = v1[3];
  v5 = v1 + 4;
  if ( (unsigned __int64)(v1 + 4) >= v3 || v5 == (_DWORD *)qword_180999D30 || v1[7] != 1 )
    tag_error(L, 2, 1);
  v6 = *v5 != 0;
  switch ( v4 )
  {
    case 6:
      if ( (unsigned __int64)v1 >= v3 )
        v1 = (_DWORD *)qword_180999D30;
      if ( v1 == (_DWORD *)qword_180999D30 )
        v1 = nullptr;
      *(_BYTE *)(*(_QWORD *)v1 + 3LL) = v6;
      return 0;
    case 7:
      if ( (unsigned __int64)v1 >= v3 )
        v1 = (_DWORD *)qword_180999D30;
      if ( v1 == (_DWORD *)qword_180999D30 )
        v1 = nullptr;
      *(_BYTE *)(*(_QWORD *)(*(_QWORD *)v1 + 16LL) + 3LL) = v6;
      return 0;
    case 9:
      if ( (unsigned __int64)v1 >= v3 )
        v1 = (_DWORD *)qword_180999D30;
      if ( v1[3] == 9 )
        *(_BYTE *)(*(_QWORD *)(*(_QWORD *)v1 + 120LL) + 3LL) = v6;
      else
        *(_BYTE *)(MEMORY[0x78] + 3LL) = v6;
      return 0;
    default:
      luaL_argerrorL(L, 1, "Function, thread or table expected.");
  }
}

int __index(lua_State *L);
int __index_1803a21b0(lua_State *L);
int __newindex_1803a3250(lua_State *L);
int __index_1803a5200(lua_State *L);
int __newindex_1803a54a0(lua_State *L);
int __eq_1803a5a70(lua_State *L);
int __index_1803a60c0(lua_State *L);
int __newindex_1803a62d0(lua_State *L);
int __eq_1803a64b0(lua_State *L);
int __index_1803a6800(lua_State *L);
int __newindex_1803a6aa0(lua_State *L);
int __eq_1803a6cb0(lua_State *L);
int __index_1803a6ff0(lua_State *L);
int __newindex_1803a71d0(lua_State *L);
int __eq_1803a73c0(lua_State *L);
int __index_1803a7720(lua_State *L);
int __newindex_1803a90f0(lua_State *L);
int __namecall_1803a9110(lua_State *L);
int __eq_1803aa180(lua_State *L);
int __index_1803aa4c0(lua_State *L);
int __newindex_1803aa740(lua_State *L);
int __eq_1803aa9e0(lua_State *L);
int __index_1803aaf30(lua_State *L);
int __index_1803ab880(lua_State *L);
int __newindex_1803aba20(lua_State *L);
int __eq_1803ac130(lua_State *L);
int __index_1803ac680(lua_State *L);
int __newindex_1803aca20(lua_State *L);
int __eq_1803aca40(lua_State *L);
int __index_1803ad080(lua_State *L);
int __namecall_1803ad2c0(lua_State *L);
int __newindex_1803ad400(lua_State *L);
int __index_1803adad0(lua_State *L);
int __namecall_1803addb0(lua_State *L);
int __newindex_1803ae6f0(lua_State *L);
int __eq_1803ae710(lua_State *L);
int __index_1803b04d0(lua_State *L);
int __newindex_1803b0750(lua_State *L);
int __eq_1803b09f0(lua_State *L);
int __index_1803b0f30(lua_State *L);
int __newindex_1803b11b0(lua_State *L);
int __eq_1803b1450(lua_State *L);
int __index_1803b1990(lua_State *L);
int __newindex_1803b1b70(lua_State *L);
int __eq_1803b1b90(lua_State *L);
int __index_1803b20a0(lua_State *L);
int __namecall_1803b24f0(lua_State *L);
int __newindex_1803b2810(lua_State *L);

