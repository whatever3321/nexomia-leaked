#include <lua.h>

int bit_arshift(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  __int64 v5;
  double v7;
  double v8;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L[11] + 16LL;
  v8 = v3 + 6755399441055744.0;
  if ( v4 >= L[12] || v4 == qword_180999D30 || *(_DWORD *)(L[11] + 28LL) != 3 )
    tag_error(L, 2, 3);
  v7 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = L[12];
  *(_DWORD *)(v5 + 12) = 3;
  *(double *)v5 = (double)(SLODWORD(v8) >> (LOBYTE(v7) & 0x1F));
  L[12] += 16LL;
  return 1;
}

int bit_badd(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 += sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_band(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 &= sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_bdiv(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  unsigned int v7;
  __int64 v8;
  double v10;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v10 = v3 + 6755399441055744.0;
  v6 = LODWORD(v10);
  if ( (int)v5 > 1 )
  {
    do
    {
      v7 = sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
      v6 /= v7;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v8 = L[12];
  *(_DWORD *)(v8 + 12) = 3;
  *(double *)v8 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_bmul(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 *= (unsigned int)sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_bnot(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v3;
  double v5;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v5 = lua_tonumberx(L, 1, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = L[12];
  *(_DWORD *)(v3 + 12) = 3;
  *(double *)v3 = (double)~LODWORD(v5);
  L[12] += 16LL;
  return 1;
}

int bit_bor(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 |= sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_bsub(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 -= sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_bswap(lua_State *L)
{
  unsigned __int64 v1;
  int v3;
  __int64 v4;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = _byteswap_ulong(COERCE_UNSIGNED_INT64(lua_tonumberx(L, 1, 0) + 6755399441055744.0));
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v4 = L[12];
  *(_DWORD *)(v4 + 12) = 3;
  *(double *)v4 = (double)v3;
  L[12] += 16LL;
  return 1;
}

int bit_bxor(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  _QWORD *v4;
  __int64 v5;
  int v6;
  __int64 v7;
  double v9;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L + 12;
  v5 = (__int64)(L[12] - L[11]) >> 4;
  v9 = v3 + 6755399441055744.0;
  v6 = LODWORD(v9);
  if ( (int)v5 > 1 )
  {
    do
    {
      v6 ^= sub_180315090(L, (unsigned int)v5);
      LODWORD(v5) = v5 - 1;
    }
    while ( (int)v5 > 1 );
    v4 = L + 12;
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v4 = L + 12;
  }
  v7 = L[12];
  *(_DWORD *)(v7 + 12) = 3;
  *(double *)v7 = (double)v6;
  *v4 += 16LL;
  return 1;
}

int bit_lshift(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  __int64 v5;
  double v7;
  double v8;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L[11] + 16LL;
  v8 = v3 + 6755399441055744.0;
  if ( v4 >= L[12] || v4 == qword_180999D30 || *(_DWORD *)(L[11] + 28LL) != 3 )
    tag_error(L, 2, 3);
  v7 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = L[12];
  *(_DWORD *)(v5 + 12) = 3;
  *(double *)v5 = (double)(int)(LODWORD(v8) << (LOBYTE(v7) & 0x1F));
  L[12] += 16LL;
  return 1;
}

int bit_rol(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  __int64 v5;
  double v7;
  double v8;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L[11] + 16LL;
  v8 = v3 + 6755399441055744.0;
  if ( v4 >= L[12] || v4 == qword_180999D30 || *(_DWORD *)(L[11] + 28LL) != 3 )
    tag_error(L, 2, 3);
  v7 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = L[12];
  *(_DWORD *)(v5 + 12) = 3;
  *(double *)v5 = (double)(int)__ROL4__(LODWORD(v8), LOBYTE(v7) & 0x1F);
  L[12] += 16LL;
  return 1;
}

int bit_ror(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  __int64 v5;
  double v7;
  double v8;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L[11] + 16LL;
  v8 = v3 + 6755399441055744.0;
  if ( v4 >= L[12] || v4 == qword_180999D30 || *(_DWORD *)(L[11] + 28LL) != 3 )
    tag_error(L, 2, 3);
  v7 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = L[12];
  *(_DWORD *)(v5 + 12) = 3;
  *(double *)v5 = (double)(int)__ROR4__(LODWORD(v8), LOBYTE(v7) & 0x1F);
  L[12] += 16LL;
  return 1;
}

int bit_rshift(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  __int64 v5;
  double v7;
  double v8;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = L[11] + 16LL;
  v8 = v3 + 6755399441055744.0;
  if ( v4 >= L[12] || v4 == qword_180999D30 || *(_DWORD *)(L[11] + 28LL) != 3 )
    tag_error(L, 2, 3);
  v7 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = L[12];
  *(_DWORD *)(v5 + 12) = 3;
  *(double *)v5 = (double)(int)(LODWORD(v8) >> (LOBYTE(v7) & 0x1F));
  L[12] += 16LL;
  return 1;
}

int bit_tobit(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v3;
  double v5;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v5 = lua_tonumberx(L, 1, 0) + 6755399441055744.0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = L[12];
  *(_DWORD *)(v3 + 12) = 3;
  *(double *)v3 = (double)SLODWORD(v5);
  L[12] += 16LL;
  return 1;
}

int bit_tohex(lua_State *L)
{
  unsigned __int64 v1;
  double v3;
  unsigned __int64 v4;
  unsigned int v5;
  int v6;
  int v7;
  const char *v8;
  __int64 i;
  char v10;
  __int64 v11;
  __int64 v12;
  double v14;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tonumberx(L, 1, 0);
  v4 = *(_QWORD *)(L + 88) + 16LL;
  v14 = v3 + 6755399441055744.0;
  v5 = LODWORD(v14);
  if ( v4 >= *(_QWORD *)(L + 96) || v4 == qword_180999D30 || (v6 = *(_DWORD *)(v4 + 12)) <= 0 )
  {
    v7 = 8;
    v8 = "0123456789abcdef";
  }
  else
  {
    if ( v6 != 3 )
      tag_error(L, 2, 3);
    v14 = lua_tonumberx(L, 2, 0) + 6755399441055744.0;
    v7 = LODWORD(v14);
    if ( SLODWORD(v14) < 0 )
      v7 = -LODWORD(v14);
    v8 = "0123456789ABCDEF";
    if ( SLODWORD(v14) >= 0 )
      v8 = "0123456789abcdef";
    if ( v7 > 8 )
      v7 = 8;
  }
  for ( i = v7 - 1; i >= 0; *((_BYTE *)&v14 + i--) = v8[v10 & 0xF] )
  {
    v10 = v5;
    v5 >>= 4;
  }
  if ( *(_QWORD *)(*(_QWORD *)(L + 72) + 8LL) >= **(_QWORD **)(L + 72) )
  {
    LOBYTE(v8) = 1;
    qword_18099AB90(L, v8);
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v11 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
    *(_QWORD *)(v11 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v12 = *(_QWORD *)(L + 96);
  *(_QWORD *)v12 = luaS_new(L, &v14, v7);
  *(_DWORD *)(v12 + 12) = 5;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int cache_invalidate(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;

  v2 = *(_QWORD *)(L + 88);
  v3 = (_DWORD *)v2;
  v4 = *(_QWORD *)(L + 96);
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  if ( v5 == 8 )
  {
    v6 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v5 == 2 )
  {
    v6 = *(__int64 **)v2;
  }
  else
  {
    v6 = nullptr;
  }
  v7 = *v6;
  sub_1802B3430(L, qword_18099CD50);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v8 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v8 + 48);
    *(_QWORD *)(v8 + 48) = L;
  }
  v9 = index2addr(L, 4294957296LL);
  luaV_gettable(L, v9, *(_QWORD *)(L + 96) - 16LL, *(_QWORD *)(L + 96) - 16LL);
  sub_1802B3430(L, v7);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  v10 = *(_QWORD *)(L + 96);
  *(_QWORD *)(L + 96) = v10 + 16;
  luaV_settable(L, v10 - 32, v10 - 16);
  *(_QWORD *)(L + 96) -= 32LL;
  return 0;
}

int cache_iscached(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  int v13;
  _DWORD *v14;

  v2 = *(_QWORD *)(L + 88);
  v3 = (_DWORD *)v2;
  v4 = *(_QWORD *)(L + 96);
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v5 = 0;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 **)v2;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  sub_1802B3430(L, qword_18099CD50);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v9 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
    *(_QWORD *)(v9 + 48) = L;
  }
  v10 = index2addr(L, 4294957296LL);
  luaV_gettable(L, v10, *(_QWORD *)(L + 96) - 16LL, *(_QWORD *)(L + 96) - 16LL);
  sub_1802B3430(L, v8);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v11 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
    *(_QWORD *)(v11 + 48) = L;
  }
  luaV_gettable(L, *(_QWORD *)(L + 96) - 32LL, *(_QWORD *)(L + 96) - 16LL, *(_QWORD *)(L + 96) - 16LL);
  v12 = *(_QWORD *)(L + 96);
  if ( v12 - 16 == qword_180999D30 )
    v13 = -1;
  else
    v13 = *(_DWORD *)(v12 - 16 + 12);
  if ( (unsigned __int64)(v12 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v14 = *(_DWORD **)(L + 96);
  LOBYTE(v5) = v13 != 0;
  *v14 = v5;
  v14[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int cache_replace(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  _DWORD *v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  __int64 v11;
  _OWORD *v12;
  _OWORD *v13;
  __int64 v14;

  v2 = *(_QWORD *)(L + 88);
  v3 = (_DWORD *)v2;
  v4 = *(_QWORD *)(L + 96);
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v5 = (_DWORD *)(v2 + 16);
  if ( v2 + 16 >= v4 )
    v5 = (_DWORD *)qword_180999D30;
  if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 25 )
    luaL_typeerrorL(L, 2, "Instance");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 **)v2;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  sub_1802B3430(L, qword_18099CD50);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v9 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
    *(_QWORD *)(v9 + 48) = L;
  }
  v10 = index2addr(L, 4294957296LL);
  luaV_gettable(L, v10, *(_QWORD *)(L + 96) - 16LL, *(_QWORD *)(L + 96) - 16LL);
  sub_1802B3430(L, v8);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v11 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
    *(_QWORD *)(v11 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v12 = *(_OWORD **)(L + 96);
  v13 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
  if ( v13 >= v12 )
    v13 = (_OWORD *)qword_180999D30;
  *v12 = *v13;
  v14 = *(_QWORD *)(L + 96);
  *(_QWORD *)(L + 96) = v14 + 16;
  luaV_settable(L, v14 - 32, v14 - 16);
  *(_QWORD *)(L + 96) -= 32LL;
  return 0;
}

int clearteleportqueue(lua_State *L)
{
  __int64 v0;
  void *v1;
  void *v2;
  __int64 v3;
  __int64 v4;

  v0 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v1 = operator new(0x440u, 0x40u);
    v2 = v1;
    if ( v1 != nullptr )
    {
      memset(v1, 0, 0x440u);
      memset(v2, 0, 0x440u);
      v0 = sub_180303020(v2);
    }
    else
    {
      v0 = 0;
    }
    qword_18099F2F8 = v0;
  }
  v3 = *(_QWORD *)(v0 + 920);
  v4 = *(_QWORD *)(v0 + 912);
  if ( v4 != v3 )
  {
    do
    {
      sub_18025EA80(v4);
      v4 += 32;
    }
    while ( v4 != v3 );
    *(_QWORD *)(v0 + 920) = *(_QWORD *)(v0 + 912);
  }
  return 0;
}

int close(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  __int64 v4;
  char **v5;
  char v6;
  _DWORD *v7;
  char v8;
  __int64 v10;
  _DWORD *v11;

  v1 = L[11];
  v3 = L[12];
  if ( v1 >= v3 )
    v1 = qword_180999D30;
  if ( *(_DWORD *)(v1 + 12) != 9 || (v4 = *(_QWORD *)v1) == 0 )
    luaL_typeerrorL(L, 1, "thread");
  if ( (_QWORD *)v4 == L )
  {
    v5 = off_1808A2080;
    goto LABEL_28;
  }
  v6 = *(_BYTE *)(v4 + 3);
  switch ( v6 )
  {
    case 1:
LABEL_21:
      if ( *(_QWORD *)(v4 + 32) != 0 )
      {
        sub_1802B2680(L, 1);
        sub_1802C1560(L, v4, 2);
        sub_1802C7880(v4);
        LOBYTE(v10) = 1;
        return sub_1802C1680(L, v10);
      }
      if ( v3 + 16 <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
      {
        v11 = (_DWORD *)L[12];
        *v11 = 1;
        v11[3] = 1;
        L[12] += 16LL;
        sub_1802C7880(v4);
        return 1;
      }
LABEL_29:
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    case 6:
LABEL_27:
      v5 = off_1808A2090;
LABEL_28:
      luaL_errorL(L, "cannot close %s coroutine", *v5);
    case 0:
      if ( *(_QWORD *)(v4 + 56) == *(_QWORD *)(v4 + 112) )
        goto LABEL_21;
      goto LABEL_27;
    default:
      break;
  }
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_29;
  v7 = (_DWORD *)L[12];
  *v7 = 0;
  v7[3] = 1;
  L[12] += 16LL;
  v8 = *(_BYTE *)(v4 + 3);
  if ( v8 == 4 )
  {
    lua_pushlstring(L, "not enough memory", 17);
  }
  else if ( v8 == 5 )
  {
    lua_pushlstring(L, "error in error handling", 23);
  }
  else if ( (unsigned int)((__int64)(*(_QWORD *)(v4 + 96) - *(_QWORD *)(v4 + 88)) >> 4) != 0 )
  {
    sub_1802B2350(v4, L, 1);
  }
  sub_1802C7880(v4);
  return 2;
}

int createcommchannel(lua_State *L)
{
  __int64 v2;
  __int64 *v3;
  __int64 v4;
  volatile signed __int32 *v5;
  __int64 v6;
  int v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  __m128i v11;
  _QWORD *v12;
  unsigned __int64 v13;
  __int64 v14;
  volatile signed __int32 *v15;
  void *v17;
  __m128i v18;
  __m128i v19;

  v19 = 0;
  sub_1803692C0(&v19);
  v2 = v19.m128i_i64[0];
  v3 = (__int64 *)(v19.m128i_i64[0] + 16);
  v4 = v19.m128i_i64[1];
  if ( v19.m128i_i64[1] != 0 )
  {
    _InterlockedIncrement((volatile signed __int32 *)(v19.m128i_i64[1] + 8));
    v4 = v19.m128i_i64[1];
    v2 = v19.m128i_i64[0];
  }
  *v3 = v2;
  v5 = (volatile signed __int32 *)v3[1];
  v3[1] = v4;
  if ( v5 != nullptr && _InterlockedExchangeAdd(v5 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v5)(v5);
    if ( _InterlockedExchangeAdd(v5 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v5 + 8LL))(v5);
  }
  v6 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v17 = operator new(0x4C0u);
    memset(v17, 0, 0x4C0u);
    memset(v17, 0, 0x4C0u);
    v6 = sub_180319940(v17);
    qword_18099F340 = v6;
  }
  v7 = *(_DWORD *)(v6 + 976) + 1;
  v17 = (void *)v7;
  ((void (*)(__int64, __m128i *, void **, __m128i *))sub_180369C50)(v6 + 960, &v18, &v17, &v19);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v8 = *(_QWORD *)(L + 96);
  *(double *)v8 = (double)v7;
  *(_DWORD *)(v8 + 12) = 3;
  *(_QWORD *)(L + 96) += 16LL;
  v9 = v19.m128i_i64[1];
  v10 = v19.m128i_i64[0];
  if ( v19.m128i_i64[1] != 0 )
  {
    _InterlockedIncrement((volatile signed __int32 *)(v19.m128i_i64[1] + 8));
    v9 = v19.m128i_i64[1];
  }
  v11 = v19;
  v18 = v19;
  v12 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
  *v12 = 0;
  v12[1] = 0;
  if ( v9 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v9 + 8));
  *v12 = v11.m128i_i64[0];
  v13 = _mm_srli_si128(v11, 8).m128i_u64[0];
  v12[1] = v13;
  v14 = (*(__int64 (**)(__int64))(*(_QWORD *)v10 + 8LL))(v10);
  lua_getfield(L, 4294957296LL, v14);
  lua_setmetatable(L, 4294967294LL);
  if ( v9 != 0 && _InterlockedExchangeAdd((volatile signed __int32 *)(v9 + 8), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(unsigned __int64))v13)(v13);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)(v9 + 12), 0xFFFFFFFF) == 1 )
      (*(void (**)(unsigned __int64))(*(_QWORD *)v13 + 8LL))(v13);
  }
  v15 = (volatile signed __int32 *)v19.m128i_i64[1];
  if ( v19.m128i_i64[1] != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(v19.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v15)(v15);
    if ( _InterlockedExchangeAdd(v15 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v15 + 8LL))(v15);
  }
  return 2;
}

int getcommchannel(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _QWORD *v4;
  __int64 v5;
  _QWORD *v6;
  _QWORD *v7;
  _QWORD *v8;
  __int64 v9;
  __int64 v10;
  volatile signed __int32 *v11;
  _QWORD *v12;
  __int64 v13;
  void *v15;

  v2 = L[11];
  if ( v2 >= L[12] )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = (int)lua_tointegerx(L, 1, 0);
  v4 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v15 = operator new(0x4C0u);
    memset(v15, 0, 0x4C0u);
    memset(v15, 0, 0x4C0u);
    v4 = (_QWORD *)sub_180319940(v15);
    qword_18099F340 = (__int64)v4;
  }
  v5 = v4[123];
  v6 = *(_QWORD **)(v5
                  + 16
                  * (v4[126]
                   & (0x100000001B3LL
                    * (HIBYTE(v3)
                     ^ (0x100000001B3LL
                      * (BYTE6(v3)
                       ^ (0x100000001B3LL
                        * (BYTE5(v3)
                         ^ (0x100000001B3LL
                          * (BYTE4(v3)
                           ^ (0x100000001B3LL
                            * (BYTE3(v3)
                             ^ (0x100000001B3LL
                              * (BYTE2(v3)
                               ^ (0x100000001B3LL
                                * ((0x100000001B3LL * ((unsigned __int8)v3 ^ 0xCBF29CE484222325uLL)) ^ BYTE1(v3))))))))))))))))
                  + 8);
  v7 = (_QWORD *)v4[121];
  if ( v6 == v7 )
  {
LABEL_12:
    v6 = nullptr;
    goto LABEL_13;
  }
  v8 = *(_QWORD **)(v5
                  + 16
                  * (v4[126]
                   & (0x100000001B3LL
                    * (HIBYTE(v3)
                     ^ (0x100000001B3LL
                      * (BYTE6(v3)
                       ^ (0x100000001B3LL
                        * (BYTE5(v3)
                         ^ (0x100000001B3LL
                          * (BYTE4(v3)
                           ^ (0x100000001B3LL
                            * (BYTE3(v3)
                             ^ (0x100000001B3LL
                              * (BYTE2(v3)
                               ^ (0x100000001B3LL
                                * ((0x100000001B3LL * ((unsigned __int8)v3 ^ 0xCBF29CE484222325uLL)) ^ BYTE1(v3)))))))))))))))));
  if ( v3 != v6[2] )
  {
    while ( v6 != v8 )
    {
      v6 = (_QWORD *)v6[1];
      if ( v3 == v6[2] )
        goto LABEL_13;
    }
    goto LABEL_12;
  }
LABEL_13:
  if ( v6 == nullptr || v6 == v7 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(L[12] + 12LL) = 0;
    L[12] += 16LL;
  }
  else
  {
    v9 = v6[4];
    if ( v9 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v9 + 8));
    v10 = v6[3];
    v11 = (volatile signed __int32 *)v6[4];
    if ( v11 != nullptr )
      _InterlockedIncrement(v11 + 2);
    v12 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
    *v12 = 0;
    v12[1] = 0;
    if ( v11 != nullptr )
      _InterlockedIncrement(v11 + 2);
    *v12 = v10;
    v12[1] = v11;
    v13 = (*(__int64 (**)(__int64))(*(_QWORD *)v10 + 8LL))(v10);
    lua_getfield(L, 4294957296LL, v13);
    lua_setmetatable(L, 4294967294LL);
    if ( v11 != nullptr && _InterlockedExchangeAdd(v11 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v11)(v11);
      if ( _InterlockedExchangeAdd(v11 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v11 + 8LL))(v11);
    }
    if ( v11 != nullptr && _InterlockedExchangeAdd(v11 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v11)(v11);
      if ( _InterlockedExchangeAdd(v11 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v11 + 8LL))(v11);
    }
  }
  return 1;
}

int getexecutorname(lua_State *L)
{
  lua_pushlstring(L, "Nexomia.win", 11);
  return 1;
}

int getexecutorversion(lua_State *L)
{
  lua_pushlstring(L, "0.0.1", 5);
  return 1;
}

int gethwid(lua_State *L)
{
  void **v1;

  v1 = &qword_18098D080;
  if ( (unsigned __int64)qword_18098D098 > 0xF )
    v1 = (void **)qword_18098D080;
  lua_pushlstring(L, v1, qword_18098D090);
  return 1;
}

int getnamecallmethod(lua_State *L)
{
  __int64 v1;

  v1 = L[6];
  if ( v1 != 0 )
  {
    lua_pushlstring(L, v1 + 24, *(unsigned int *)(v1 + 20));
    return 1;
  }
  else
  {
    if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(L[12] + 12LL) = 0;
    L[12] += 16LL;
    return 1;
  }
}

int getpid(lua_State *L)
{
  signed int CurrentProcessId;
  __int64 v3;

  CurrentProcessId = GetCurrentProcessId();
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = *(_QWORD *)(L + 96);
  *(_DWORD *)(v3 + 12) = 3;
  *(double *)v3 = (double)CurrentProcessId;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int identifyexecutor(lua_State *L)
{
  lua_pushlstring(L, "Nexomia.win", 11);
  lua_pushlstring(L, "0.5.0", 5);
  return 2;
}

int ipairs(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v3;
  __int64 *v4;
  __int64 v5;
  __int64 v6;
  __int64 *v7;
  _OWORD *v8;
  __int64 v9;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 6 )
    tag_error(L, 1, 6);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v3 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  v4 = (__int64 *)(L + 96);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_20;
    v4 = (__int64 *)(L + 96);
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)index2addr(L, 4294957293LL);
  *v4 += 16;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v6 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v6 + 48);
    *(_QWORD *)(v6 + 48) = L;
  }
  v7 = v4;
  if ( (unsigned __int64)(*v4 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_20;
    v7 = (__int64 *)(L + 96);
    v5 = L + 56;
  }
  v8 = *(_OWORD **)(L + 88);
  if ( (unsigned __int64)v8 >= *v4 )
    v8 = (_OWORD *)qword_180999D30;
  *(_OWORD *)*v4 = *v8;
  *v7 += 16;
  if ( (unsigned __int64)(*v7 + 16) > *(_QWORD *)(*(_QWORD *)v5 + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_20:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v9 = *v7;
  *(_QWORD *)v9 = 0;
  *(_DWORD *)(v9 + 12) = 3;
  *v7 += 16;
  return 3;
}

int isbeta(lua_State *L)
{
  _DWORD *v2;

  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v2 = *(_DWORD **)(L + 96);
  *v2 = 0;
  v2[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int isluau(lua_State *L)
{
  _DWORD *v2;

  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v2 = *(_DWORD **)(L + 96);
  *v2 = 1;
  v2[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int newtable(lua_State *L)
{
  int v2;
  int v3;
  int v4;
  unsigned int v5;
  _DWORD *v6;
  _OWORD *v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  _BYTE *v11;
  __int64 v12;
  int v13;
  _DWORD *v14;
  _OWORD *v15;
  __int64 v16;
  _OWORD *v17;
  bool v18;
  __int64 v19;
  __int64 v20;
  _BYTE *v21;
  __int64 v22;

  v2 = luaL_checkinteger(L, 1);
  v3 = luaL_checkinteger(L, 2);
  v4 = v3;
  if ( v2 < 0 )
    luaL_argerrorL(L, 1, "invalid array size");
  if ( v3 < 0 )
    luaL_argerrorL(L, 2, "invalid hash size");
  lua_createtable(L, (unsigned int)v2, (unsigned int)v3);
  v5 = 1;
  if ( v2 >= 1 )
  {
    while ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v6 = (_DWORD *)L[12];
      *v6 = 0;
      v6[3] = 1;
      v7 = (_OWORD *)L[12];
      L[12] = v7 + 1;
      v8 = *((_QWORD *)v7 - 2);
      if ( *(_BYTE *)(v8 + 4) != 0 )
LABEL_30:
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v8, v5) = *v7;
      v9 = L[12];
      if ( *(int *)(v9 - 4) >= 5 )
      {
        v10 = *((_QWORD *)v7 - 2);
        if ( (*(_BYTE *)v10 & 4) != 0 )
        {
          v11 = *(_BYTE **)(v9 - 16);
          if ( (*v11 & 3) != 0 )
          {
            v12 = L[9];
            if ( *(_BYTE *)(v12 + 70) == 2 )
            {
              sub_1802C2780(v12, v11);
            }
            else
            {
              *(_BYTE *)v10 &= ~4u;
              *(_QWORD *)(v10 + 40) = *(_QWORD *)(v12 + 48);
              *(_QWORD *)(v12 + 48) = v10;
            }
          }
        }
      }
      L[12] -= 16LL;
      if ( (int)++v5 > v2 )
        goto LABEL_14;
    }
LABEL_29:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_14:
  v13 = 0;
  if ( v4 > 0 )
  {
    while ( 1 )
    {
      rand();
      rand();
      rand();
      sub_1802B3090(L);
      if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_29;
      v14 = (_DWORD *)L[12];
      *v14 = 0;
      v14[3] = 1;
      v15 = (_OWORD *)L[12];
      L[12] = v15 + 1;
      v16 = *((_QWORD *)v15 - 4);
      if ( *(_BYTE *)(v16 + 4) != 0 )
        goto LABEL_30;
      v17 = (_OWORD *)sub_1802CE8F0(*((_QWORD *)v15 - 4), v15 - 1);
      v18 = v17 == (_OWORD *)qword_18099B658;
      *(_BYTE *)(v16 + 6) = 0;
      if ( v18 )
        v17 = (_OWORD *)sub_1802CEC10(L, v16, v15 - 1);
      *v17 = *v15;
      v19 = L[12];
      if ( *(int *)(v19 - 4) >= 5 )
      {
        v20 = *((_QWORD *)v15 - 4);
        if ( (*(_BYTE *)v20 & 4) != 0 )
        {
          v21 = *(_BYTE **)(v19 - 16);
          if ( (*v21 & 3) != 0 )
          {
            v22 = L[9];
            if ( *(_BYTE *)(v22 + 70) == 2 )
            {
              sub_1802C2780(v22, v21);
            }
            else
            {
              *(_BYTE *)v20 &= ~4u;
              *(_QWORD *)(v20 + 40) = *(_QWORD *)(v22 + 48);
              *(_QWORD *)(v22 + 48) = v20;
            }
          }
        }
      }
      L[12] -= 32LL;
      if ( ++v13 >= v4 )
        return 1;
    }
  }
  return 1;
}

int pairs(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v3;
  _QWORD *v4;
  __int64 v5;
  __int64 v6;
  _QWORD *v7;
  _OWORD *v8;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 6 )
    tag_error(L, 1, 6);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v3 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  v4 = (_QWORD *)(L + 96);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_20;
    v4 = (_QWORD *)(L + 96);
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)index2addr(L, 4294957293LL);
  *v4 += 16LL;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v6 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v6 + 48);
    *(_QWORD *)(v6 + 48) = L;
  }
  v7 = v4;
  if ( (unsigned __int64)(*v4 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_20;
    v7 = (_QWORD *)(L + 96);
    v5 = L + 56;
  }
  v8 = *(_OWORD **)(L + 88);
  if ( (unsigned __int64)v8 >= *v4 )
    v8 = (_OWORD *)qword_180999D30;
  *(_OWORD *)*v4 = *v8;
  *v7 += 16LL;
  if ( (unsigned __int64)(*v7 + 16LL) > *(_QWORD *)(*(_QWORD *)v5 + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_20:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*v7 + 12LL) = 0;
  *v7 += 16LL;
  return 3;
}

int pcall(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;

  v1 = *(_QWORD *)(L + 88);
  v2 = *(_QWORD *)(L + 96);
  if ( v1 >= v2 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  return sub_1802B3F70(L, (unsigned int)((__int64)(v2 - v1) >> 4) - 1, 0xFFFFFFFFLL, 0);
}

int protectgui(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  volatile signed __int32 *v9;
  __int128 v11;
  void *v12;
  _BYTE v13[32];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v11 = 0;
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  if ( v5 == 8 )
  {
    v6 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v5 == 2 )
  {
    v6 = *(_QWORD *)v2;
  }
  else
  {
    v6 = 0;
  }
  v7 = *(_QWORD *)(v6 + 8);
  if ( v7 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v7 + 8));
  v11 = *(_OWORD *)v6;
  v8 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v12 = operator new(0x4C0u);
    memset(v12, 0, 0x4C0u);
    memset(v12, 0, 0x4C0u);
    v8 = sub_180319940(v12);
    qword_18099F340 = v8;
  }
  v12 = (void *)(v8 + 64);
  if ( _Mtx_lock((_Mtx_t)(v8 + 64)) != 0 )
  {
    std::_Throw_Cpp_error(5);
    __debugbreak();
  }
  if ( *(_DWORD *)(v8 + 140) == 0x7FFFFFFF )
  {
    *(_DWORD *)(v8 + 140) = 2147483646;
    std::_Throw_Cpp_error(6);
  }
  sub_18036A0E0(v8, v13, &v11);
  _Mtx_unlock((_Mtx_t)(v8 + 64));
  v9 = *((volatile signed __int32 **)&v11 + 1);
  if ( *((_QWORD *)&v11 + 1) != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v11 + 1) + 8LL), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v9)(v9);
    if ( _InterlockedExchangeAdd(v9 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v9 + 8LL))(v9);
  }
  return 0;
}

int resume(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  unsigned int v8;
  __int64 v9;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v1;
  if ( v1 >= v3 )
    v4 = qword_180999D30;
  if ( *(_DWORD *)(v4 + 12) != 9 || (v5 = *(_QWORD *)v4) == 0 )
    luaL_typeerrorL(L, 1, "thread");
  v6 = (unsigned int)((__int64)(v3 - v1) >> 4) - 1;
  if ( byte_18098BC50 != 0 )
    return sub_1802BF890(L, v5, v6);
  v8 = sub_1802BF890(L, v5, v6);
  if ( v8 != -2 )
    return sub_1802BE6C0(L, v8);
  v9 = *(_QWORD *)(*(_QWORD *)(L + 72) + 1664LL);
  if ( v9 != 0 )
    sub_1802D4DA0(L, v9, v5);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to break across metamethod/C-call boundary");
  *(_BYTE *)(L + 3) = 6;
  return 0xFFFFFFFFLL;
}

int setnamecallmethod(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  void *v10;
  __int64 v11;
  __int64 v12;
  void *v14;
  unsigned __int64 v15;
  unsigned __int64 v16;
  unsigned __int64 v17;
  _QWORD v18[6];
  __int128 v19;

  v2 = HIBYTE(L);
  v3 = HIWORD(L);
  v4 = L >> 40;
  v5 = HIDWORD(L);
  v17 = L >> 24;
  v16 = L >> 16;
  v15 = L >> 8;
  v6 = 0;
  v14 = nullptr;
  v7 = lua_tolstring(L, 1, &v14);
  if ( v7 == 0 )
    tag_error(L, 1, 5);
  v8 = luaS_new(L, v7, v14);
  *(_QWORD *)(L + 48) = v8;
  memset(v18, 0, sizeof(v18));
  v19 = 0;
  v9 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v10 = operator new(0x4C0u);
    v14 = v10;
    memset(v10, 0, 0x4C0u);
    memset(v10, 0, 0x4C0u);
    v9 = sub_180319940(v10);
    qword_18099F340 = v9;
  }
  sub_180323C90(v18, v9 + 1024);
  v11 = *(_QWORD *)(v18[3]
                  + 16
                  * (v19
                   & (0x100000001B3LL
                    * (v2
                     ^ (0x100000001B3LL
                      * ((unsigned __int8)v3
                       ^ (0x100000001B3LL
                        * ((unsigned __int8)v4
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v5
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v17
                             ^ (0x100000001B3LL
                              * ((unsigned __int8)v16
                               ^ (0x100000001B3LL
                                * ((unsigned __int8)v15
                                 ^ (0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL)))))))))))))))))
                  + 8);
  if ( v11 != v18[1] )
  {
    if ( L == *(_QWORD *)(v11 + 16) )
    {
LABEL_8:
      v6 = v11;
    }
    else
    {
      while ( v11 != *(_QWORD *)(v18[3]
                               + 16
                               * (v19
                                & (0x100000001B3LL
                                 * (v2
                                  ^ (0x100000001B3LL
                                   * ((unsigned __int8)v3
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v4
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v5
                                        ^ (0x100000001B3LL
                                         * ((unsigned __int8)v17
                                          ^ (0x100000001B3LL
                                           * ((unsigned __int8)v16
                                            ^ (0x100000001B3LL
                                             * ((unsigned __int8)v15
                                              ^ (0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v11 = *(_QWORD *)(v11 + 8);
        if ( L == *(_QWORD *)(v11 + 16) )
          goto LABEL_8;
      }
    }
  }
  v12 = v18[1];
  if ( v6 != 0 )
    v12 = v6;
  if ( v12 != v18[1] )
    *(_QWORD *)(*(_QWORD *)(v12 + 24) + 48LL) = v8;
  sub_18025B110(&v18[3]);
  sub_180323C30(&v18[1]);
  return 0;
}

int unpack(lua_State *L)
{
  __int64 *v1;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  unsigned __int64 v6;
  int v7;
  int v8;
  _DWORD *v9;
  __int64 v10;
  unsigned __int64 v11;
  int v12;
  unsigned int v14;
  __int64 i;
  __int64 v16;
  _QWORD *v17;
  _OWORD *v18;
  _OWORD *v19;
  __int64 v20;
  _QWORD *v21;
  _OWORD *v22;
  _OWORD *v23;

  v1 = *(__int64 **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v1 >= v3
    || (v4 = qword_180999D30, v1 == (__int64 *)qword_180999D30)
    || *((_DWORD *)v1 + 3) != 6 )
  {
    tag_error(L, 1, 6);
  }
  v5 = *v1;
  v6 = (unsigned __int64)(v1 + 2);
  if ( v6 >= v3 || v6 == qword_180999D30 || *(int *)(v6 + 12) <= 0 )
  {
    v8 = 1;
  }
  else
  {
    v7 = luaL_checkinteger(L, 2);
    v4 = qword_180999D30;
    v8 = v7;
  }
  v9 = *(_DWORD **)(L + 88);
  v10 = 0;
  v11 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)(v9 + 8) >= v11 || v9 + 8 == (_DWORD *)v4 || (int)v9[11] <= 0 )
  {
    if ( (unsigned __int64)v9 >= v11 )
      v9 = (_DWORD *)v4;
    switch ( v9[3] )
    {
      case 5:
        v12 = *(_DWORD *)(*(_QWORD *)v9 + 20LL);
        break;
      case 6:
        v12 = sub_1802CEDB0(*(_QWORD *)v9);
        break;
      case 8:
      case 0xA:
        v12 = *(_DWORD *)(*(_QWORD *)v9 + 4LL);
        break;
      default:
        v12 = 0;
        break;
    }
  }
  else
  {
    v12 = luaL_checkinteger(L, 3);
  }
  if ( v8 > v12 )
    return 0;
  if ( (unsigned int)(v12 - v8) >= 0x7FFFFFFF || (v14 = v12 - v8 + 1, (unsigned int)luaD_checkstack(L, v14) == 0) )
    luaL_errorL(L, "too many results to unpack");
  if ( v8 != 1 || (signed int)v14 > *(_DWORD *)(v5 + 8) )
  {
    if ( v8 >= v12 )
    {
LABEL_41:
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v20 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v20 + 48);
        *(_QWORD *)(v20 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        || (unsigned int)luaD_checkstack(L, 1) != 0 )
      {
        v21 = *(_QWORD **)(L + 88);
        if ( (unsigned __int64)v21 >= *(_QWORD *)(L + 96) )
          v21 = (_QWORD *)qword_180999D30;
        v22 = (_OWORD *)sub_1802CE710(*v21);
        *v23 = *v22;
        *(_QWORD *)(L + 96) += 16LL;
        return v14;
      }
    }
    else
    {
      while ( 1 )
      {
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          v16 = *(_QWORD *)(L + 72);
          *(_BYTE *)L &= ~4u;
          *(_QWORD *)(L + 8) = *(_QWORD *)(v16 + 48);
          *(_QWORD *)(v16 + 48) = L;
        }
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          break;
        }
        v17 = *(_QWORD **)(L + 88);
        if ( (unsigned __int64)v17 >= *(_QWORD *)(L + 96) )
          v17 = (_QWORD *)qword_180999D30;
        v18 = (_OWORD *)sub_1802CE710(*v17);
        ++v8;
        *v19 = *v18;
        *(_QWORD *)(L + 96) += 16LL;
        if ( v8 >= v12 )
          goto LABEL_41;
      }
    }
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( (int)v14 > 0 )
  {
    for ( i = v14; i != 0; --i )
    {
      v10 += 16;
      *(_OWORD *)(v10 + *(_QWORD *)(L + 96) - 16) = *(_OWORD *)(*(_QWORD *)(v5 + 32) + v10 - 16);
    }
  }
  *(_QWORD *)(L + 96) += 16LL * v14;
  return v14;
}

int unprotectgui(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  volatile signed __int32 *v9;
  __int128 v11;
  void *v12;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v11 = 0;
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  if ( v5 == 8 )
  {
    v6 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v5 == 2 )
  {
    v6 = *(_QWORD *)v2;
  }
  else
  {
    v6 = 0;
  }
  v7 = *(_QWORD *)(v6 + 8);
  if ( v7 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v7 + 8));
  v11 = *(_OWORD *)v6;
  v8 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v12 = operator new(0x4C0u);
    memset(v12, 0, 0x4C0u);
    memset(v12, 0, 0x4C0u);
    v8 = sub_180319940(v12);
    qword_18099F340 = v8;
  }
  if ( _Mtx_lock((_Mtx_t)(v8 + 64)) != 0 )
  {
    std::_Throw_Cpp_error(5);
    __debugbreak();
  }
  if ( *(_DWORD *)(v8 + 140) == 0x7FFFFFFF )
  {
    *(_DWORD *)(v8 + 140) = 2147483646;
    std::_Throw_Cpp_error(6);
    __debugbreak();
  }
  sub_180369AC0(v8, &v11);
  _Mtx_unlock((_Mtx_t)(v8 + 64));
  v9 = *((volatile signed __int32 **)&v11 + 1);
  if ( *((_QWORD *)&v11 + 1) != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v11 + 1) + 8LL), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v9)(v9);
    if ( _InterlockedExchangeAdd(v9 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v9 + 8LL))(v9);
  }
  return 0;
}

int xpcall(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  _OWORD *v7;
  _OWORD *v8;
  __int64 v9;
  _OWORD *v10;
  _OWORD *v11;
  __int64 v12;
  unsigned __int64 v13;
  _OWORD *v14;
  __int64 v15;
  unsigned __int64 v16;
  _OWORD *v17;
  __int64 v18;

  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 >= *(_QWORD *)(L + 96)
    || (v3 = qword_180999D30, v2 == qword_180999D30)
    || *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) != 7 )
  {
    tag_error(L, 2, 7);
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v4 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v4 + 48);
    *(_QWORD *)(v4 + 48) = L;
  }
  v5 = L + 56;
  v6 = L + 56;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_28;
    v3 = qword_180999D30;
    v6 = L + 56;
  }
  v7 = *(_OWORD **)(L + 96);
  v8 = *(_OWORD **)(L + 88);
  if ( v8 >= v7 )
    v8 = (_OWORD *)v3;
  *v7 = *v8;
  *(_QWORD *)(L + 96) += 16LL;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v9 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    v5 = v6;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
    *(_QWORD *)(v9 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)v5 + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v3 = qword_180999D30;
      goto LABEL_16;
    }
LABEL_28:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_16:
  v10 = *(_OWORD **)(L + 96);
  v11 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
  if ( v11 >= v10 )
    v11 = (_OWORD *)v3;
  *v10 = *v11;
  *(_QWORD *)(L + 96) += 16LL;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v12 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v12 + 48);
    *(_QWORD *)(v12 + 48) = L;
  }
  v13 = *(_QWORD *)(L + 96);
  v14 = *(_OWORD **)(L + 88);
  if ( (unsigned __int64)v14 >= v13 )
    v14 = (_OWORD *)v3;
  *v14 = *(_OWORD *)(v13 - 16);
  *(_QWORD *)(L + 96) -= 16LL;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v15 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v15 + 48);
    *(_QWORD *)(v15 + 48) = L;
  }
  v16 = *(_QWORD *)(L + 96);
  v17 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
  if ( (unsigned __int64)v17 >= v16 )
    v17 = (_OWORD *)v3;
  *v17 = *(_OWORD *)(v16 - 16);
  v18 = *(_QWORD *)(L + 96) - 16LL;
  *(_QWORD *)(L + 96) = v18;
  return sub_1802B3F70(L, (unsigned int)((v18 - *(_QWORD *)(L + 88)) >> 4) - 2, 0xFFFFFFFFLL, 1);
}

