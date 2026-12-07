#include <lua.h>

int cloneref(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  int v4;
  __int64 *v5;
  __int64 v6;
  __int64 v7;
  volatile signed __int32 *v8;
  __int64 v9;
  _QWORD *v10;
  __int64 v11;
  _OWORD *v12;
  __int64 v13;
  _OWORD *v14;
  __int64 v15;
  __int64 v16;
  _BYTE *v17;
  __int64 v18;
  void (*v19)(__int64, __m128i *);
  __int64 v20;
  _OWORD *v21;
  __int64 v22;
  _OWORD *v23;
  __int64 v24;
  __int64 v25;
  _BYTE *v26;
  __int64 v27;
  __m128i v29;
  __m128i v30;

  v2 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v2 >= *(_QWORD *)(L + 96) )
    v2 = (_DWORD *)qword_180999D30;
  if ( v2[3] != 8 || *(_BYTE *)(*(_QWORD *)v2 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  lua_getfield(L, 4294957296LL, "Instance");
  lua_setmetatable(L, 1);
  v30 = 0;
  v3 = *(_QWORD *)(L + 88);
  if ( v3 >= *(_QWORD *)(L + 96) )
    v3 = qword_180999D30;
  v4 = *(_DWORD *)(v3 + 12);
  if ( v4 == 8 )
  {
    v5 = (__int64 *)(*(_QWORD *)v3 + 16LL);
  }
  else if ( v4 == 2 )
  {
    v5 = *(__int64 **)v3;
  }
  else
  {
    v5 = nullptr;
  }
  v6 = v5[1];
  if ( v6 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v6 + 8));
  v7 = *v5;
  v30.m128i_i64[0] = *v5;
  v8 = (volatile signed __int32 *)v5[1];
  v30.m128i_i64[1] = (__int64)v8;
  sub_1802B3430(L, qword_18099CD50);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v9 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
    *(_QWORD *)(v9 + 48) = L;
  }
  v10 = (_QWORD *)index2addr(L, 4294957296LL);
  *(_OWORD *)(*(_QWORD *)(L + 96) - 16LL) = *(_OWORD *)sub_1802CE8F0(*v10, *(_QWORD *)(L + 96) - 16LL);
  sub_1802B3430(L, v7);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v11 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
    *(_QWORD *)(v11 + 48) = L;
  }
  *(_OWORD *)(*(_QWORD *)(L + 96) - 16LL) = *(_OWORD *)sub_1802CE8F0(
                                                          *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL),
                                                          *(_QWORD *)(L + 96) - 16LL);
  sub_1802B3430(L, v7);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    || (unsigned int)luaD_checkstack(L, 1) != 0 )
  {
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    v12 = *(_OWORD **)(L + 96);
    *(_QWORD *)(L + 96) = v12 + 1;
    v13 = *((_QWORD *)v12 - 6);
    if ( *(_BYTE *)(v13 + 4) != 0 )
      goto LABEL_49;
    v14 = (_OWORD *)sub_1802CE8F0(*((_QWORD *)v12 - 6), v12 - 1);
    *(_BYTE *)(v13 + 6) = 0;
    if ( v14 == (_OWORD *)qword_18099B658 )
      v14 = (_OWORD *)sub_1802CEC10(L, v13, v12 - 1);
    *v14 = *v12;
    v15 = *(_QWORD *)(L + 96);
    if ( *(int *)(v15 - 4) >= 5 )
    {
      v16 = *((_QWORD *)v12 - 6);
      if ( (*(_BYTE *)v16 & 4) != 0 )
      {
        v17 = *(_BYTE **)(v15 - 16);
        if ( (*v17 & 3) != 0 )
        {
          v18 = *(_QWORD *)(L + 72);
          if ( *(_BYTE *)(v18 + 70) == 2 )
          {
            sub_1802C2780(v18, v17);
          }
          else
          {
            *(_BYTE *)v16 &= ~4u;
            *(_QWORD *)(v16 + 40) = *(_QWORD *)(v18 + 48);
            *(_QWORD *)(v18 + 48) = v16;
          }
        }
      }
    }
    *(_QWORD *)(L + 96) -= 32LL;
    v19 = (void (*)(__int64, __m128i *))qword_18099CD50;
    v29 = 0;
    if ( v8 != nullptr )
      _InterlockedIncrement(v8 + 2);
    v29 = v30;
    v19(L, &v29);
    sub_1802B3430(L, v7);
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v20 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v20 + 48);
      *(_QWORD *)(v20 + 48) = L;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 48LL);
      v21 = *(_OWORD **)(L + 96);
      *(_QWORD *)(L + 96) = v21 + 1;
      v22 = *((_QWORD *)v21 - 8);
      if ( *(_BYTE *)(v22 + 4) != 0 )
LABEL_49:
        sub_1802C0D00(L);
      v23 = (_OWORD *)sub_1802CE8F0(*((_QWORD *)v21 - 8), v21 - 1);
      *(_BYTE *)(v22 + 6) = 0;
      if ( v23 == (_OWORD *)qword_18099B658 )
        v23 = (_OWORD *)sub_1802CEC10(L, v22, v21 - 1);
      *v23 = *v21;
      v24 = *(_QWORD *)(L + 96);
      if ( *(int *)(v24 - 4) >= 5 )
      {
        v25 = *((_QWORD *)v21 - 8);
        if ( (*(_BYTE *)v25 & 4) != 0 )
        {
          v26 = *(_BYTE **)(v24 - 16);
          if ( (*v26 & 3) != 0 )
          {
            v27 = *(_QWORD *)(L + 72);
            if ( *(_BYTE *)(v27 + 70) == 2 )
            {
              sub_1802C2780(v27, v26);
            }
            else
            {
              *(_BYTE *)v25 &= ~4u;
              *(_QWORD *)(v25 + 40) = *(_QWORD *)(v27 + 48);
              *(_QWORD *)(v27 + 48) = v25;
            }
          }
        }
      }
      *(_QWORD *)(L + 96) -= 32LL;
      if ( v8 != nullptr && _InterlockedExchangeAdd(v8 + 2, 0xFFFFFFFF) == 1 )
      {
        (**(void (***)(volatile signed __int32 *))v8)(v8);
        if ( _InterlockedExchangeAdd(v8 + 3, 0xFFFFFFFF) == 1 )
          (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v8 + 8LL))(v8);
      }
      return 1;
    }
  }
  luaG_pusherror(L, "stack overflow");
  lua_error(L);
}

int compareinstances(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  _DWORD *v6;
  int v7;
  int v8;
  __int64 *v9;
  __int64 v10;
  int v11;
  __int64 *v12;
  __int64 v13;
  _DWORD *v14;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v5 = v2 + 16;
  v6 = (_DWORD *)(v2 + 16);
  if ( v2 + 16 >= v4 )
    v6 = (_DWORD *)qword_180999D30;
  if ( v6[3] != 8 || *(_BYTE *)(*(_QWORD *)v6 + 3LL) != 25 )
    luaL_typeerrorL(L, 2, "Instance");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v7 = 0;
  v8 = *(_DWORD *)(v2 + 12);
  if ( v8 == 8 )
  {
    v9 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v8 == 2 )
  {
    v9 = *(__int64 **)v2;
  }
  else
  {
    v9 = nullptr;
  }
  v10 = *v9;
  if ( v5 >= v4 )
    v5 = qword_180999D30;
  v11 = *(_DWORD *)(v5 + 12);
  if ( v11 == 8 )
  {
    v12 = (__int64 *)(*(_QWORD *)v5 + 16LL);
  }
  else if ( v11 == 2 )
  {
    v12 = *(__int64 **)v5;
  }
  else
  {
    v12 = nullptr;
  }
  v13 = *v12;
  if ( v4 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v14 = (_DWORD *)L[12];
  LOBYTE(v7) = v10 == v13;
  *v14 = v7;
  v14[3] = 1;
  L[12] += 16LL;
  return 1;
}

int getcallbackvalue(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  char v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  _DWORD *v13;
  __int64 v14;
  int v15;
  __int64 v16;
  int v17;
  __int64 v18;
  unsigned int v19;
  unsigned int v20;
  int v21;
  __int64 v22;
  _DWORD *v23;
  __int128 v24;
  int v25;
  __int64 v26;
  __int64 v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  __int64 v32;
  __int64 v33;
  _QWORD *v34;
  __int64 v35;
  int v36;
  __int64 v37;
  __int64 v38;
  _QWORD v39[4];

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 + 16 >= v3 || v2 + 16 == qword_180999D30 || *(_DWORD *)(v2 + 28) != 5 )
    tag_error(L, 2, 5);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  v6 = 0;
  if ( v5 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v5 == 2 )
  {
    v7 = *(__int64 **)v2;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  v38 = *v7;
  v37 = 0;
  v9 = lua_tolstring(L, 2, &v37);
  memset(v39, 0, sizeof(v39));
  sub_18025BD60(v39);
  v10 = qword_18099D0D8(v9, v37);
  v11 = L[12];
  if ( v10 != 0 )
  {
    v13 = (_DWORD *)(L[11] + 32LL);
    v14 = qword_180999D30;
    if ( (unsigned __int64)v13 < v11 && v13 != (_DWORD *)qword_180999D30 )
    {
      v15 = *(_DWORD *)(L[11] + 44LL);
      if ( v15 > 0 )
      {
        if ( v15 != 1 )
          tag_error(L, 3, 1);
        if ( *v13 != 0 )
          v6 = 1;
      }
    }
    v16 = *(_QWORD *)(v8 + 24);
    v17 = *(_DWORD *)(v16 + 516);
    v18 = *(unsigned int *)(v16 + 512);
    v19 = (-1640531535 * (unsigned int)(v10 >> 3)) >> (32 - v17);
    v20 = v19 & 0xFFFFFFF0;
LABEL_28:
    v21 = 0;
    while ( 1 )
    {
      v22 = *(unsigned int *)(*(_QWORD *)(v16 + 496)
                            + 4LL
                            * (v20
                             + (((_BYTE)v19 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v21)))
                              & 0xF)));
      if ( (_DWORD)v22 == -1 )
        break;
      if ( ((((-1640531535 * (unsigned int)(v10 >> 3)) << *(_DWORD *)(v16 + 516)) ^ (unsigned int)v22) & ~(_DWORD)v18) == 0 )
      {
        v23 = (_DWORD *)(*(_QWORD *)(v16 + 504) + 16 * (v18 & v22));
        v24 = *(_OWORD *)v23;
        if ( v10 == *(_QWORD *)(*(_QWORD *)v23 + 8LL) )
        {
          v25 = v23[2];
          v26 = v24;
          goto LABEL_36;
        }
      }
      if ( (unsigned int)++v21 >= 0x10 )
      {
        v20 = (v20 + 16) & ((1 << v17) - 1);
        goto LABEL_28;
      }
    }
    v26 = 0;
    v25 = 5;
LABEL_36:
    if ( v25 != 4 )
      luaL_errorL(L, "pls provide a callback property ");
    v27 = 0;
    if ( *(_WORD *)(v16 + 448) == 648 )
      v27 = 496;
    v28 = *(_QWORD *)(v26 + 136) - v27;
    if ( *(_QWORD *)(v28 + v38 + 24) != 0
      && (v29 = *(_QWORD *)(v28 + v38)) != 0
      && (v30 = *(_QWORD *)(v29 + 16)) != 0
      && *(_QWORD *)v30 != 0
      && (v31 = *(_QWORD *)(*(_QWORD *)v30 + 16LL)) != 0 )
    {
      v32 = *(_QWORD *)(v31 + 40);
      if ( (*(_BYTE *)v32 & 4) != 0 )
      {
        *(_BYTE *)v32 &= ~4u;
        v33 = *(_QWORD *)(v32 + 72);
        *(_QWORD *)(v32 + 8) = *(_QWORD *)(v33 + 48);
        *(_QWORD *)(v33 + 48) = v32;
      }
      if ( (unsigned __int64)(*(_QWORD *)(v32 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v32 + 56) + 16LL) )
      {
        if ( (unsigned int)luaD_checkstack(v32, 1) == 0 )
        {
          luaG_pusherror(v32, "stack overflow");
          lua_error(v32);
        }
        v14 = qword_180999D30;
      }
      v34 = (_QWORD *)index2addr(v32, 4294957296LL);
      *(_OWORD *)*(_QWORD *)(v32 + 96) = *(_OWORD *)sub_1802CE710(*v34);
      v35 = *(_QWORD *)(v32 + 96);
      *(_QWORD *)(v32 + 96) = v35 + 16;
      if ( v35 != v14 )
      {
        v36 = *(_DWORD *)(v35 + 12);
        if ( v36 != -1 && (v6 != 0 || v35 != v14 && v36 == 7) )
        {
          sub_1802B2350(v32, L, 1);
          goto LABEL_20;
        }
      }
      *(_QWORD *)(v32 + 96) = v35;
      if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
        goto LABEL_42;
    }
    else if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
LABEL_42:
      *(_DWORD *)(L[12] + 12LL) = 0;
      goto LABEL_19;
    }
LABEL_62:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( v11 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_62;
  *(_DWORD *)(L[12] + 12LL) = 0;
LABEL_19:
  L[12] += 16LL;
LABEL_20:
  sub_18025EA80(v39);
  return 1;
}

int geteventmember(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  _QWORD *v6;
  _QWORD *v7;
  __int64 v8;
  unsigned __int64 v9;
  unsigned __int64 v10;
  __int64 v11;
  int v12;
  __int64 v13;
  unsigned __int64 v14;
  unsigned int v15;
  int v16;
  unsigned int v17;
  int v18;
  __int64 v19;
  _DWORD *v20;
  __int128 v21;
  int v22;
  __int64 v23;
  void (*v24)(__m128i *, __int64, _QWORD, _QWORD *);
  __int64 v25;
  __m128i v27;
  _QWORD v28[4];

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 + 16 >= v3 || v2 + 16 == qword_180999D30 || *(_DWORD *)(v2 + 28) != 5 )
    tag_error(L, 2, 5);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  if ( v5 == 8 )
  {
    v6 = (_QWORD *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v5 == 2 )
  {
    v6 = *(_QWORD **)v2;
  }
  else
  {
    v6 = nullptr;
  }
  v7 = (_QWORD *)*v6;
  v27.m128i_i64[0] = 0;
  v8 = lua_tolstring(L, 2, &v27);
  memset(v28, 0, sizeof(v28));
  sub_18025BD60(v28);
  v9 = qword_18099D0D8(v8, v27.m128i_i64[0]);
  v10 = v9;
  if ( v9 == 0 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
LABEL_18:
      *(_DWORD *)(L[12] + 12LL) = 0;
      L[12] += 16LL;
      goto LABEL_35;
    }
LABEL_37:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v11 = v7[3];
  v12 = *(_DWORD *)(v11 + 516);
  v13 = *(unsigned int *)(v11 + 512);
  v14 = v9 >> 3;
  v15 = (unsigned int)(-1640531535 * v14) >> (32 - v12);
  v16 = (-1640531535 * (_DWORD)v14) << v12;
  v17 = v15 & 0xFFFFFFF0;
LABEL_20:
  v18 = 0;
  while ( 1 )
  {
    v19 = *(unsigned int *)(*(_QWORD *)(v11 + 496)
                          + 4LL
                          * (v17
                           + (((_BYTE)v15 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v18))) & 0xF)));
    if ( (_DWORD)v19 == -1 )
      break;
    if ( ((v16 ^ (unsigned int)v19) & ~(_DWORD)v13) == 0 )
    {
      v20 = (_DWORD *)(*(_QWORD *)(v11 + 504) + 16 * (v13 & v19));
      v21 = *(_OWORD *)v20;
      if ( v10 == *(_QWORD *)(*(_QWORD *)v20 + 8LL) )
      {
        v22 = v20[2];
        v23 = v21;
        goto LABEL_28;
      }
    }
    if ( (unsigned int)++v18 >= 0x10 )
    {
      v17 = (v17 + 16) & ((1 << v12) - 1);
      goto LABEL_20;
    }
  }
  v23 = 0;
  v22 = 5;
LABEL_28:
  if ( v22 != 1 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
      goto LABEL_18;
    goto LABEL_37;
  }
  v24 = (void (*)(__m128i *, __int64, _QWORD, _QWORD *))qword_18099D018;
  v27 = 0;
  v25 = v7[2];
  if ( v25 != 0 )
  {
    v27.m128i_i64[0] = v7[1];
    v27.m128i_i64[1] = v25;
    _InterlockedIncrement((volatile signed __int32 *)(v25 + 12));
  }
  v24(&v27, v23, 0, L);
LABEL_35:
  sub_18025EA80(v28);
  return 1;
}

int gethiddenproperties(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  _QWORD *v8;
  __int64 v9;
  __int64 v10;
  volatile signed __int32 *v11;
  __int64 v12;
  void *v13;
  _QWORD *v14;
  unsigned __int64 v15;
  unsigned __int64 v16;
  _DWORD *v17;
  int v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;
  __int128 *v23;
  __int64 v24;
  unsigned __int64 i;
  __int64 v26;
  char v27;
  __int64 v28;
  __int128 *v29;
  __int64 v30;
  int v31;
  char v32;
  __int64 v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  _QWORD *v37;
  __int64 v38;
  _OWORD *v39;
  _OWORD *v40;
  __int128 *v41;
  int v42;
  int v43;
  _QWORD *v44;
  __int64 v45;
  __int64 v46;
  __int64 v47;
  void (*v48)(__int64, __m128i *);
  __int64 v49;
  char v50;
  _DWORD *v51;
  int v52;
  __int64 v53;
  double v54;
  __int64 v55;
  __int64 v56;
  _QWORD *v57;
  _QWORD *v58;
  __int64 v59;
  void (*v60)(__int64, __m128i *);
  volatile signed __int32 *v61;
  __int64 v62;
  __m128i *v63;
  const char *v64;
  __int64 v65;
  _QWORD *v66;
  __int64 v67;
  __int64 v68;
  _DWORD *v69;
  __int64 v70;
  __int64 v71;
  __int64 v72;
  __m128i *v73;
  __int64 v74;
  _OWORD *v75;
  _OWORD *v76;
  _OWORD *v77;
  __int64 v78;
  __int64 v79;
  __int64 v80;
  __int64 v81;
  __int64 v82;
  __m128 v83;
  __m128 v84;
  float v85;
  __int64 v86;
  __int64 v87;
  _QWORD *v88;
  __int64 v89;
  __m128i *v90;
  __int64 v91;
  __int64 v92;
  __int64 v93;
  __int64 v94;
  __int64 v95;
  __int64 v96;
  __m128i *v97;
  __int64 v98;
  __m128i v99;
  __int128 v100;
  __int64 v101;
  __int64 v102;
  __int64 v103;
  __int64 v104;
  __int64 v105;
  __int64 v106;
  _QWORD *v107;
  __int64 v108;
  _OWORD *v109;
  _OWORD *v110;
  __int128 *v111;
  int v112;
  int v113;
  _QWORD *v114;
  int v115;
  int v116;
  __int64 v118;
  _QWORD *v119;
  _QWORD *v120;
  __int128 v121;
  void *v122;
  char v123[16];
  char v124[16];
  char v125[16];
  char v126[16];
  char v127[16];
  char v128[16];
  char v129[16];
  char v130[16];
  char v131[16];
  __m128i v132;
  __int16 v133;
  unsigned __int8 v134;
  __int128 v135;
  unsigned __int64 v136;
  unsigned __int64 v137;
  __m128i v138;
  __int128 v139;
  __int128 v140;
  __int64 v141;
  int v142;
  int v143;
  __int16 v144;
  __int64 v145;
  int v146;
  __int64 v147;
  int v148;
  __int64 v149;
  int v150;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 >= v3 )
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
  v118 = *v6;
  v7 = *(_QWORD *)(v118 + 24);
  lua_createtable(L, 0, 0);
  v8 = *(_QWORD **)(v7 + 64);
  v119 = v8;
  v120 = &v8[2 * *(unsigned int *)(v7 + 72)];
  while ( v8 != v120 )
  {
    v121 = 0;
    v9 = v8[1];
    if ( v9 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v9 + 8));
    v10 = *v8;
    *(_QWORD *)&v121 = *v8;
    v11 = (volatile signed __int32 *)v8[1];
    *((_QWORD *)&v121 + 1) = v11;
    v12 = qword_18099F340;
    v132.m128i_i64[0] = qword_18099F340;
    if ( qword_18099F340 == 0 )
    {
      v13 = operator new(0x4C0u);
      v122 = v13;
      memset(v13, 0, 0x4C0u);
      memset(v13, 0, 0x4C0u);
      v12 = sub_180319940(v13);
      v132.m128i_i64[0] = v12;
      qword_18099F340 = v12;
    }
    v14 = *(_QWORD **)(v10 + 8);
    v135 = 0;
    v136 = 0;
    v137 = 0;
    v15 = v14[2];
    if ( v14[3] > 0xFu )
      v14 = (_QWORD *)*v14;
    if ( v15 > 0x7FFFFFFFFFFFFFFFLL )
      sub_18023DBD0(v8, 0x7FFFFFFFFFFFFFFFLL, 22);
    if ( v15 > 0xF )
    {
      v16 = v15 | 0xF;
      if ( (v15 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
      {
        if ( v16 < 0x16 )
          v16 = 22;
      }
      else
      {
        v16 = 0x7FFFFFFFFFFFFFFFLL;
      }
      *(_QWORD *)&v135 = sub_180262340(v16 + 1);
      v136 = v15;
      v137 = v16;
      memcpy((void *)v135, v14, v15 + 1);
    }
    else
    {
      v136 = v15;
      v137 = 15;
      v135 = *(_OWORD *)v14;
    }
    if ( _Mtx_lock((_Mtx_t)(v12 + 208)) != 0 )
    {
LABEL_170:
      std::_Throw_Cpp_error(5);
      return 1;
    }
    v17 = (_DWORD *)(v12 + 284);
    v18 = *(_DWORD *)(v12 + 284);
    if ( v18 == 0x7FFFFFFF )
      goto LABEL_169;
    v19 = *(_QWORD *)(v12 + 168);
    v20 = *(_QWORD *)(v19
                    + 16
                    * (*(_QWORD *)(v12 + 192)
                     & (0x100000001B3LL
                      * (HIBYTE(v118)
                       ^ (0x100000001B3LL
                        * (BYTE6(v118)
                         ^ (0x100000001B3LL
                          * (BYTE5(v118)
                           ^ (0x100000001B3LL
                            * (BYTE4(v118)
                             ^ (0x100000001B3LL
                              * (BYTE3(v118)
                               ^ (0x100000001B3LL
                                * (BYTE2(v118)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v118) ^ (0x100000001B3LL * ((unsigned __int8)v118 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    v21 = *(_QWORD *)(v12 + 152);
    if ( v20 != v21 )
    {
      if ( v118 == *(_QWORD *)(v20 + 16) )
        goto LABEL_35;
      while ( v20 != *(_QWORD *)(v19
                               + 16
                               * (*(_QWORD *)(v12 + 192)
                                & (0x100000001B3LL
                                 * (HIBYTE(v118)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v118)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v118)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v118)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v118)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v118)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v118)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v118 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v20 = *(_QWORD *)(v20 + 8);
        if ( v118 == *(_QWORD *)(v20 + 16) )
          goto LABEL_35;
      }
    }
    v20 = 0;
LABEL_35:
    if ( v20 == 0 || v20 == v21 )
      goto LABEL_44;
    v22 = v20 + 24;
    v23 = &v135;
    if ( v137 > 0xF )
      v23 = (__int128 *)v135;
    v24 = 0xCBF29CE484222325uLL;
    for ( i = 0; i < v136; ++i )
      v24 = 0x100000001B3LL * (*((unsigned __int8 *)v23 + i) ^ (unsigned __int64)v24);
    v26 = *(_QWORD *)(sub_1802611C0(v22, v123, &v135) + 8);
    if ( v26 == 0 || v26 == *(_QWORD *)(v22 + 8) )
LABEL_44:
      v27 = (*(_DWORD *)(v10 + 180) & 0x10) != 0;
    else
      v27 = *(_BYTE *)(v26 + 48);
    _Mtx_unlock((_Mtx_t)(v12 + 208));
    if ( v27 == 1 )
      goto LABEL_162;
    v28 = *(unsigned int *)(*(_QWORD *)(v10 + 112) + 48LL);
    v29 = &v135;
    if ( v137 > 0xF )
      v29 = (__int128 *)v135;
    lua_pushlstring(L, v29, v136);
    if ( (_DWORD)v28 == 33 )
    {
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v30 = *(_QWORD *)(L + 16);
      v31 = *(_DWORD *)(v30 + 64);
      if ( v30 != 0 && (*(_BYTE *)(v30 + 56) & 0x40) != 0 )
      {
        v32 = 1;
        v33 = 0x203FFFFFFFFFFF7FLL;
      }
      else
      {
        v32 = 0;
        v33 = 0x203FFFFFFFFFFF3FLL;
      }
      *(_DWORD *)(v30 + 64) = 8;
      *(_QWORD *)(v30 + 56) = v33;
      v34 = qword_18099F098(*(_QWORD *)qword_18099F080);
      if ( v34 != 0 )
      {
        *(_DWORD *)v34 = 8;
        *(_QWORD *)(v34 + 40) = v33;
      }
      v35 = v132.m128i_i64[0];
      v36 = v132.m128i_i64[0] + 208;
      v132.m128i_i64[0] = v36;
      if ( _Mtx_lock((_Mtx_t)v36) != 0 )
        goto LABEL_170;
      v18 = *(_DWORD *)(v36 + 76);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_168;
      v37 = (_QWORD *)sub_180376F40(v35 + 144, v124, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v37 + 24LL, v125, &v135) + 48LL) = 1;
      _Mtx_unlock((_Mtx_t)v36);
      lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v38 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v38 + 48);
        *(_QWORD *)(v38 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_176;
      }
      v39 = *(_OWORD **)(L + 88);
      v40 = *(_OWORD **)(L + 96);
      if ( v39 >= v40 )
        v39 = (_OWORD *)qword_180999D30;
      *v40 = *v39;
      *(_QWORD *)(L + 96) += 16LL;
      v41 = &v135;
      if ( v137 > 0xF )
        v41 = (__int128 *)v135;
      lua_pushlstring(L, v41, v136);
      if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
      {
        LOBYTE(v43) = 1;
        sub_1803B6D20(v42, L, v31, v43, v32);
        *(_QWORD *)(L + 96) -= 16LL;
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_176;
        }
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
        *(_QWORD *)(L + 96) += 16LL;
      }
      v36 = v35 + 208;
      v132.m128i_i64[0] = v35 + 208;
      if ( _Mtx_lock((_Mtx_t)(v35 + 208)) != 0 )
        goto LABEL_170;
      v18 = *(_DWORD *)(v35 + 284);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_168;
      v44 = (_QWORD *)sub_180376F40(v35 + 144, v126, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v44 + 24LL, v127, &v135) + 48LL) = v27;
    }
    else
    {
      if ( (_DWORD)v28 == 51 )
      {
        v45 = *(_QWORD *)(v10 + 192);
        if ( (*(unsigned __int8 (**)(void))(*(_QWORD *)v45 + 16LL))() != 0 )
        {
          *(_QWORD *)(L + 96) -= 16LL;
          goto LABEL_162;
        }
        v46 = (*(__int64 (**)(__int64, __int64))(*(_QWORD *)v45 + 24LL))(v45, v118);
        v47 = v46;
        if ( v46 != 0 )
        {
          v48 = (void (*)(__int64, __m128i *))qword_18099D0D0;
          v138 = 0;
          v49 = *(_QWORD *)(v46 + 16);
          if ( v49 != 0 )
            _InterlockedIncrement((volatile signed __int32 *)(v49 + 8));
          v138 = *(__m128i *)(v47 + 8);
          v48(L, &v138);
        }
        else
        {
          lua_pushnil(L);
        }
        goto LABEL_161;
      }
      if ( (*(unsigned __int8 (**)(void))(**(_QWORD **)(v10 + 184) + 16LL))() != 0 )
      {
        *(_QWORD *)(L + 96) -= 16LL;
        goto LABEL_162;
      }
      if ( (unsigned int)v28 <= 0x5C )
      {
        switch ( v28 )
        {
          case 0LL:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_176;
            }
            *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_161;
          case 1LL:
            v50 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_176;
            }
            v51 = *(_DWORD **)(L + 96);
            *v51 = v50 != 0;
            v51[3] = 1;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_161;
          case 2LL:
            v52 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_176;
            }
            v53 = *(_QWORD *)(L + 96);
            *(double *)v53 = (double)v52;
            *(_DWORD *)(v53 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_161;
          case 3LL:
            v54 = (double)(*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                            *(_QWORD *)(v10 + 184),
                            v118);
            goto LABEL_96;
          case 4LL:
            v54 = (*(float (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(*(_QWORD *)(v10 + 184), v118);
            goto LABEL_96;
          case 5LL:
            v54 = (*(double (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
LABEL_96:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              || (unsigned int)luaD_checkstack(L, 1) != 0 )
            {
              goto LABEL_98;
            }
            goto LABEL_176;
          case 6LL:
          case 30LL:
            v56 = *(_QWORD *)(v10 + 184);
            v57 = (_QWORD *)qword_18099D038(32);
            (*(void (**)(__int64, _QWORD *, __int64))(*(_QWORD *)v56 + 24LL))(v56, v57, v118);
            v58 = v57;
            if ( v57[3] > 0xFu )
              v58 = (_QWORD *)*v57;
            lua_pushlstring(L, v58, v57[2]);
            qword_18099D120(v57);
            goto LABEL_161;
          case 7LL:
          case 63LL:
            v96 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v96 + 24LL))(v96, &v132, v118);
            sub_18025BB90(&v138, v132.m128i_i64[0] + 24);
            v97 = &v138;
            if ( *((_QWORD *)&v139 + 1) > 0xFu )
              v97 = (__m128i *)v138.m128i_i64[0];
            lua_pushlstring(L, v97, v139);
            sub_18025EA80(&v138);
            goto LABEL_161;
          case 8LL:
            v59 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v59 + 24LL))(v59, &v138, v118);
            v60 = (void (*)(__int64, __m128i *))qword_18099D0D0;
            v132 = 0;
            if ( v138.m128i_i64[1] != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v138.m128i_i64[1] + 8));
            v132 = v138;
            v60(L, &v132);
            v61 = (volatile signed __int32 *)v138.m128i_i64[1];
            if ( v138.m128i_i64[1] != 0
              && _InterlockedExchangeAdd((volatile signed __int32 *)(v138.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
            {
              (**(void (***)(volatile signed __int32 *))v61)(v61);
              if ( _InterlockedExchangeAdd(v61 + 3, 0xFFFFFFFF) == 1 )
                (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v61 + 8LL))(v61);
            }
            goto LABEL_161;
          case 9LL:
          case 21LL:
          case 22LL:
          case 25LL:
          case 26LL:
          case 27LL:
          case 28LL:
          case 31LL:
          case 32LL:
          case 33LL:
          case 34LL:
          case 35LL:
          case 36LL:
          case 37LL:
          case 38LL:
          case 39LL:
          case 40LL:
          case 41LL:
          case 42LL:
          case 43LL:
          case 44LL:
          case 45LL:
          case 46LL:
          case 47LL:
          case 48LL:
          case 49LL:
          case 50LL:
          case 51LL:
          case 52LL:
          case 53LL:
          case 54LL:
          case 55LL:
          case 56LL:
          case 57LL:
          case 58LL:
          case 59LL:
          case 60LL:
          case 61LL:
          case 62LL:
          case 64LL:
          case 65LL:
          case 66LL:
          case 67LL:
          case 68LL:
          case 69LL:
          case 70LL:
          case 72LL:
          case 73LL:
          case 74LL:
          case 75LL:
          case 76LL:
          case 77LL:
          case 78LL:
          case 79LL:
          case 80LL:
          case 81LL:
          case 82LL:
          case 83LL:
          case 84LL:
          case 85LL:
          case 86LL:
          case 87LL:
          case 88LL:
          case 89LL:
          case 90LL:
          case 91LL:
            goto LABEL_135;
          case 10LL:
            v62 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            *(_QWORD *)&v139 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v62 + 24LL))(v62, &v138, v118);
            v63 = (__m128i *)lua_newuserdatatagged(L, 24, 20);
            *v63 = v138;
            v63[1].m128i_i64[0] = v139;
            v64 = "Ray";
            goto LABEL_111;
          case 11LL:
            v65 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v65 + 24LL))(v65, &v132, v118);
            v66 = (_QWORD *)lua_newuserdatatagged(L, 8, 9);
            *v66 = v132.m128i_i64[0];
            v64 = "Vector2";
            goto LABEL_111;
          case 12LL:
            v67 = *(_QWORD *)(v10 + 184);
            v145 = 0;
            v146 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v67 + 24LL))(v67, &v145, v118);
            sub_1802B3090(L);
            goto LABEL_161;
          case 13LL:
            v68 = *(_QWORD *)(v10 + 184);
            v132.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v68 + 24LL))(v68, &v132, v118);
            v69 = (_DWORD *)lua_newuserdatatagged(L, 4, 29);
            *v69 = v132.m128i_i32[0];
            v64 = "Vector2int16";
            goto LABEL_111;
          case 14LL:
            v70 = *(_QWORD *)(v10 + 184);
            v143 = 0;
            v144 = 0;
            (*(void (**)(__int64, int *, __int64))(*(_QWORD *)v70 + 24LL))(v70, &v143, v118);
            v71 = lua_newuserdatatagged(L, 6, 14);
            *(_DWORD *)v71 = v143;
            *(_WORD *)(v71 + 4) = v144;
            v64 = "Vector3int16";
            goto LABEL_111;
          case 15LL:
            v72 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v72 + 24LL))(v72, &v138, v118);
            v73 = (__m128i *)lua_newuserdatatagged(L, 16, 11);
            *v73 = v138;
            v64 = "Rect";
            goto LABEL_111;
          case 16LL:
            v78 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            v140 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v78 + 24LL))(v78, &v138, v118);
            v79 = lua_newuserdatatagged(L, 48, 4);
            *(__m128i *)v79 = v138;
            *(_OWORD *)(v79 + 16) = v139;
            *(_OWORD *)(v79 + 32) = v140;
            v64 = "CFrame";
            goto LABEL_111;
          case 17LL:
            v80 = *(_QWORD *)(v10 + 184);
            v147 = 0;
            v148 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v80 + 24LL))(v80, &v147, v118);
            v81 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v81 = v147;
            *(_DWORD *)(v81 + 8) = v148;
            v64 = "Color3";
            goto LABEL_111;
          case 18LL:
            v82 = *(_QWORD *)(v10 + 184);
            v133 = 0;
            v134 = 0;
            (*(void (**)(__int64, __int16 *, __int64))(*(_QWORD *)v82 + 24LL))(v82, &v133, v118);
            v83 = (__m128)COERCE_UNSIGNED_INT((float)(unsigned __int8)v133);
            v83.m128_f32[0] = v83.m128_f32[0] / 255.0;
            v84 = (__m128)COERCE_UNSIGNED_INT((float)HIBYTE(v133));
            v84.m128_f32[0] = v84.m128_f32[0] / 255.0;
            v85 = (float)v134 / 255.0;
            v86 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v86 = _mm_unpacklo_ps(v83, v84).m128_u64[0];
            *(float *)(v86 + 8) = v85;
            v64 = "Color3";
            goto LABEL_111;
          case 19LL:
            v87 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v87 + 24LL))(v87, &v132, v118);
            v88 = (_QWORD *)lua_newuserdatatagged(L, 8, 30);
            *v88 = v132.m128i_i64[0];
            v64 = "UDim";
            goto LABEL_111;
          case 20LL:
            v89 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v89 + 24LL))(v89, &v138, v118);
            v90 = (__m128i *)lua_newuserdatatagged(L, 16, 7);
            *v90 = v138;
            v64 = "UDim2";
            goto LABEL_111;
          case 23LL:
            v91 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            v140 = 0;
            v141 = 0;
            v142 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v91 + 24LL))(v91, &v138, v118);
            v92 = lua_newuserdatatagged(L, 16, 15);
            *(__m128i *)v92 = v138;
            *(_OWORD *)(v92 + 16) = v139;
            *(_OWORD *)(v92 + 32) = v140;
            *(_QWORD *)(v92 + 48) = v141;
            *(_DWORD *)(v92 + 56) = v142;
            v64 = "Region3";
            goto LABEL_111;
          case 24LL:
            v93 = *(_QWORD *)(v10 + 184);
            v149 = 0;
            v150 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v93 + 24LL))(v93, &v149, v118);
            v94 = lua_newuserdatatagged(L, 16, 13);
            *(_QWORD *)v94 = v149;
            *(_DWORD *)(v94 + 8) = v150;
            v64 = "Region3int16";
            goto LABEL_111;
          case 29LL:
            v95 = *(_QWORD *)(v10 + 184);
            v132.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v95 + 24LL))(v95, &v132, v118);
            v54 = (double)v132.m128i_i32[0];
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              luaG_pusherror(L, "stack overflow");
              lua_error(L);
            }
LABEL_98:
            v55 = *(_QWORD *)(L + 96);
            *(double *)v55 = v54;
            *(_DWORD *)(v55 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_161;
          case 71LL:
            v74 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v74 + 24LL))(v74, &v132, v118);
            v75 = (_OWORD *)(v132.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL);
            if ( (v132.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL) != 0 )
            {
              v77 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v77 = *v75;
              v77[1] = v75[1];
              v77[2] = v75[2];
            }
            else
            {
              v76 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v76 = 0;
              v76[1] = 0;
              v76[2] = 0;
            }
            v64 = "CFrame";
            goto LABEL_111;
          case 92LL:
            v98 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            *(_QWORD *)&v140 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v98 + 24LL))(v98, &v138, v118);
            v99 = v138;
            v100 = v139;
            v101 = v140;
            v102 = lua_newuserdatatagged(L, 8, 53);
            *(__m128i *)v102 = v99;
            *(_OWORD *)(v102 + 16) = v100;
            *(_QWORD *)(v102 + 32) = v101;
            v64 = "Content";
LABEL_111:
            lua_getfield(L, 4294957296LL, v64);
            lua_setmetatable(L, 4294967294LL);
            break;
          default:
            abort();
        }
        goto LABEL_161;
      }
LABEL_135:
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v103 = *(_QWORD *)(L + 16);
      v31 = *(_DWORD *)(v103 + 64);
      if ( v103 != 0 && (*(_BYTE *)(v103 + 56) & 0x40) != 0 )
      {
        v32 = 1;
        v104 = 0x203FFFFFFFFFFF7FLL;
      }
      else
      {
        v32 = 0;
        v104 = 0x203FFFFFFFFFFF3FLL;
      }
      *(_DWORD *)(v103 + 64) = 8;
      *(_QWORD *)(v103 + 56) = v104;
      v105 = qword_18099F098(*(_QWORD *)qword_18099F080);
      if ( v105 != 0 )
      {
        *(_DWORD *)v105 = 8;
        *(_QWORD *)(v105 + 40) = v104;
      }
      v106 = v132.m128i_i64[0];
      v36 = v132.m128i_i64[0] + 208;
      v132.m128i_i64[0] = v36;
      if ( _Mtx_lock((_Mtx_t)v36) != 0 )
        goto LABEL_170;
      v18 = *(_DWORD *)(v36 + 76);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_168;
      v107 = (_QWORD *)sub_180376F40(v106 + 144, v128, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v107 + 24LL, v129, &v135) + 48LL) = 1;
      _Mtx_unlock((_Mtx_t)v36);
      lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v108 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v108 + 48);
        *(_QWORD *)(v108 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
LABEL_176:
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v109 = *(_OWORD **)(L + 88);
      v110 = *(_OWORD **)(L + 96);
      if ( v109 >= v110 )
        v109 = (_OWORD *)qword_180999D30;
      *v110 = *v109;
      *(_QWORD *)(L + 96) += 16LL;
      v111 = &v135;
      if ( v137 > 0xF )
        v111 = (__int128 *)v135;
      lua_pushlstring(L, v111, v136);
      if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
      {
        LOBYTE(v113) = 1;
        sub_1803B6D20(v112, L, v31, v113, v32);
        *(_QWORD *)(L + 96) -= 16LL;
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_176;
        }
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
        *(_QWORD *)(L + 96) += 16LL;
      }
      v36 = v106 + 208;
      v132.m128i_i64[0] = v106 + 208;
      if ( _Mtx_lock((_Mtx_t)(v106 + 208)) != 0 )
        goto LABEL_170;
      v18 = *(_DWORD *)(v106 + 284);
      if ( v18 == 0x7FFFFFFF )
      {
LABEL_168:
        v17 = (_DWORD *)(v36 + 76);
LABEL_169:
        *v17 = v18 - 1;
        std::_Throw_Cpp_error(6);
        __debugbreak();
      }
      v114 = (_QWORD *)sub_180376F40(v106 + 144, v130, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v114 + 24LL, v131, &v135) + 48LL) = v27;
    }
    _Mtx_unlock((_Mtx_t)v36);
    LOBYTE(v115) = 1;
    sub_1803B6D20(v116, L, v31, v115, v32);
LABEL_161:
    luaV_settable(L, *(_QWORD *)(L + 96) - 48LL, *(_QWORD *)(L + 96) - 32LL);
    *(_QWORD *)(L + 96) -= 32LL;
LABEL_162:
    sub_18025EA80(&v135);
    if ( v11 != nullptr && _InterlockedExchangeAdd(v11 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v11)(v11);
      if ( _InterlockedExchangeAdd(v11 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v11 + 8LL))(v11);
    }
    v8 = v119 + 2;
    v119 = v8;
  }
  return 1;
}

int gethiddenproperty(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 v6;
  int v7;
  int v8;
  __int64 *v9;
  __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  int v14;
  __int64 v15;
  unsigned int v16;
  __int64 v17;
  int v18;
  unsigned int v19;
  __int64 v20;
  __int64 v21;
  int v22;
  __int64 v23;
  __int64 v24;
  _DWORD *v25;
  int v26;
  __int64 v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  __int128 *v32;
  unsigned __int64 i;
  __int64 v34;
  int v35;
  __int64 v36;
  __int64 v37;
  __int64 v38;
  _QWORD *v39;
  __int64 v40;
  _OWORD *v41;
  _OWORD *v42;
  __int64 v43;
  __int64 v44;
  _OWORD *v45;
  _OWORD *v46;
  int v47;
  int v48;
  __int64 v49;
  __int64 v50;
  __int64 v51;
  void (*v52)(__int64, __m128i *);
  __int64 v53;
  char v54;
  _DWORD *v55;
  int v56;
  __int64 v57;
  double v58;
  __int64 v59;
  __int64 v60;
  _QWORD *v61;
  _QWORD *v62;
  __int64 v63;
  void (*v64)(__int64, __m128i *);
  volatile signed __int32 *v65;
  __int64 v66;
  __int64 v67;
  const char *v68;
  __int64 v69;
  _QWORD *v70;
  __int64 v71;
  __int64 v72;
  _DWORD *v73;
  __int64 v74;
  __int64 v75;
  __int64 v76;
  __m128i *v77;
  __int64 v78;
  _OWORD *v79;
  _OWORD *v80;
  _OWORD *v81;
  __int64 v82;
  _OWORD *v83;
  __int64 v84;
  __int64 v85;
  __int64 v86;
  __m128 v87;
  __m128 v88;
  float v89;
  __int64 v90;
  __int64 v91;
  _QWORD *v92;
  __int64 v93;
  __m128i *v94;
  __int64 v95;
  __int64 v96;
  __int64 v97;
  __int64 v98;
  __int64 v99;
  __int64 v100;
  _QWORD *v101;
  unsigned __int64 v102;
  unsigned __int64 v103;
  void *v104;
  __int128 *v105;
  __int64 v106;
  __int128 v107;
  __int128 v108;
  __int64 v109;
  __int64 v110;
  __int64 v111;
  __int64 v112;
  __int64 v113;
  _QWORD *v114;
  __int64 v115;
  _OWORD *v116;
  _OWORD *v117;
  __int64 v118;
  __int64 v119;
  _OWORD *v120;
  _OWORD *v121;
  int v122;
  int v123;
  __int64 v124;
  _QWORD *v125;
  int v126;
  int v127;
  _DWORD *v128;
  __int64 v130;
  __m128i v131;
  __m128i v132;
  __int128 v133;
  __int128 v134;
  __int128 v135;
  __int64 v136;
  int v137;
  __int128 v138;
  unsigned __int64 v139;
  unsigned __int64 v140;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
  {
    v5 = (_DWORD *)v2;
    if ( v2 >= v3 )
      v5 = (_DWORD *)qword_180999D30;
    if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 67 )
      luaL_typeerrorL(L, 1, "Instance or Object");
  }
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 5 )
LABEL_182:
    tag_error(L, 2, 5);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v7 = *(_DWORD *)(v2 + 12);
  v8 = 0;
  if ( v7 == 8 )
  {
    v9 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v7 == 2 )
  {
    v9 = *(__int64 **)v2;
  }
  else
  {
    v9 = nullptr;
  }
  v130 = *v9;
  v131.m128i_i64[0] = 0;
  v10 = lua_tolstring(L, 2, &v131);
  v138 = 0;
  v139 = 0;
  v140 = 0;
  sub_18025BD60(&v138);
  v11 = qword_18099D0D8(v10, v131.m128i_i64[0]);
  if ( v11 != 0 )
  {
    v12 = *(_QWORD *)(v130 + 24);
    LODWORD(v13) = *(_DWORD *)(v12 + 516);
    v14 = *(_DWORD *)(v12 + 512);
    v15 = (-1640531535 * (unsigned int)(v11 >> 3)) >> (32 - v13);
    v16 = ((-1640531535 * (unsigned int)(v11 >> 3)) >> (32 - v13)) & 0xFFFFFFF0;
    v17 = *(_QWORD *)(v12 + 496);
LABEL_22:
    v18 = 0;
    while ( 1 )
    {
      v19 = *(_DWORD *)(v17
                      + 4LL
                      * (v16
                       + (((_BYTE)v15 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v18))) & 0xF)));
      if ( v19 == -1 )
        break;
      if ( ((((-1640531535 * (unsigned int)(v11 >> 3)) << *(_DWORD *)(v12 + 516)) ^ v19) & ~v14) == 0 )
      {
        v20 = 2LL * (v14 & v19);
        v21 = *(_QWORD *)(v12 + 504);
        if ( v11 == *(_QWORD *)(*(_QWORD *)(v21 + 8 * v20) + 8LL) )
        {
          v22 = *(_DWORD *)(v21 + 8 * v20 + 8);
          v23 = *(_QWORD *)(v21 + 8 * v20);
          goto LABEL_30;
        }
      }
      if ( (unsigned int)++v18 >= 0x10 )
      {
        v16 = (v16 + 16) & ((1 << v13) - 1);
        goto LABEL_22;
      }
    }
    v23 = 0;
    v22 = 5;
LABEL_30:
    if ( v22 == 0 )
    {
      v24 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v15 = (__int64)operator new(0x4C0u);
        v131.m128i_i64[0] = v15;
        memset((void *)v15, 0, 0x4C0u);
        memset((void *)v15, 0, 0x4C0u);
        v24 = sub_180319940(v15);
        qword_18099F340 = v24;
      }
      if ( _Mtx_lock((_Mtx_t)(v24 + 208)) != 0 )
        goto LABEL_181;
      v25 = (_DWORD *)(v24 + 284);
      v26 = *(_DWORD *)(v24 + 284);
      if ( v26 == 0x7FFFFFFF )
      {
LABEL_176:
        *v25 = v26 - 1;
        std::_Throw_Cpp_error(6);
LABEL_177:
        v125 = (_QWORD *)sub_180376F40(v24 + 144, &v133, &v130);
        *(_BYTE *)(*(_QWORD *)sub_180377250(*v125 + 24LL, &v132, &v138) + 48LL) = v13;
        _Mtx_unlock((_Mtx_t)v15);
        LOBYTE(v126) = 1;
        sub_1803B6D20(v127, L, v17, v126, v23);
        goto LABEL_178;
      }
      v27 = 0xCBF29CE484222325uLL;
      v28 = *(_QWORD *)(v24 + 168);
      v29 = *(_QWORD *)(v28
                      + 16
                      * (*(_QWORD *)(v24 + 192)
                       & (0x100000001B3LL
                        * (HIBYTE(v130)
                         ^ (0x100000001B3LL
                          * (BYTE6(v130)
                           ^ (0x100000001B3LL
                            * (BYTE5(v130)
                             ^ (0x100000001B3LL
                              * (BYTE4(v130)
                               ^ (0x100000001B3LL
                                * (BYTE3(v130)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(v130)
                                   ^ (0x100000001B3LL
                                    * (BYTE1(v130) ^ (0x100000001B3LL * ((unsigned __int8)v130 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      v30 = *(_QWORD *)(v24 + 152);
      if ( v29 != v30 )
      {
        if ( v130 == *(_QWORD *)(v29 + 16) )
          goto LABEL_41;
        while ( v29 != *(_QWORD *)(v28
                                 + 16
                                 * (*(_QWORD *)(v24 + 192)
                                  & (0x100000001B3LL
                                   * (HIBYTE(v130)
                                    ^ (0x100000001B3LL
                                     * (BYTE6(v130)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(v130)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(v130)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(v130)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(v130)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(v130)
                                                ^ (0x100000001B3LL * ((unsigned __int8)v130 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v29 = *(_QWORD *)(v29 + 8);
          if ( v130 == *(_QWORD *)(v29 + 16) )
            goto LABEL_41;
        }
      }
      v29 = 0;
LABEL_41:
      if ( v29 == 0 || v29 == v30 )
        goto LABEL_50;
      v31 = v29 + 24;
      v32 = &v138;
      if ( v140 > 0xF )
        v32 = (__int128 *)v138;
      for ( i = 0; i < v139; ++i )
        v27 = 0x100000001B3LL * (*((unsigned __int8 *)v32 + i) ^ (unsigned __int64)v27);
      v13 = *(_QWORD *)(sub_1802611C0(v31, &v132, &v138) + 8);
      if ( v13 == 0 || v13 == *(_QWORD *)(v31 + 8) )
LABEL_50:
        LOBYTE(v13) = (*(_DWORD *)(v23 + 180) & 0x10) != 0;
      else
        LOBYTE(v13) = *(_BYTE *)(v13 + 48);
      _Mtx_unlock((_Mtx_t)(v24 + 208));
      v34 = *(_QWORD *)(v23 + 112);
      v35 = *(_DWORD *)(v34 + 48);
      if ( v35 == 33 )
      {
        if ( qword_18099F348 == 0 )
          qword_18099F348 = (__int64)operator new(1u);
        v36 = *(_QWORD *)(L + 16);
        LODWORD(v17) = *(_DWORD *)(v36 + 64);
        if ( v36 != 0 && (*(_BYTE *)(v36 + 56) & 0x40) != 0 )
        {
          LOBYTE(v23) = 1;
          v37 = 0x203FFFFFFFFFFF7FLL;
        }
        else
        {
          LOBYTE(v23) = 0;
          v37 = 0x203FFFFFFFFFFF3FLL;
        }
        *(_DWORD *)(v36 + 64) = 8;
        *(_QWORD *)(v36 + 56) = v37;
        v38 = qword_18099F098(*(_QWORD *)qword_18099F080);
        if ( v38 != 0 )
        {
          *(_DWORD *)v38 = 8;
          *(_QWORD *)(v38 + 40) = v37;
        }
        v15 = v24 + 208;
        v131.m128i_i64[0] = v24 + 208;
        if ( _Mtx_lock((_Mtx_t)(v24 + 208)) == 0 )
        {
          v26 = *(_DWORD *)(v24 + 284);
          if ( v26 == 0x7FFFFFFF )
          {
LABEL_175:
            v25 = (_DWORD *)(v15 + 76);
            goto LABEL_176;
          }
          v39 = (_QWORD *)sub_180376F40(v24 + 144, &v132, &v130);
          *(_BYTE *)(*(_QWORD *)sub_180377250(*v39 + 24LL, &v133, &v138) + 48LL) = 1;
          _Mtx_unlock((_Mtx_t)(v24 + 208));
          lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v40 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v40 + 48);
            *(_QWORD *)(v40 + 48) = L;
          }
          if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
            || (unsigned int)luaD_checkstack(L, 1) != 0 )
          {
            v41 = *(_OWORD **)(L + 88);
            v42 = *(_OWORD **)(L + 96);
            v43 = qword_180999D30;
            if ( v41 >= v42 )
              v41 = (_OWORD *)qword_180999D30;
            *v42 = *v41;
            *(_QWORD *)(L + 96) += 16LL;
            if ( (*(_BYTE *)L & 4) != 0 )
            {
              *(_BYTE *)L &= ~4u;
              v44 = *(_QWORD *)(L + 72);
              *(_QWORD *)(L + 8) = *(_QWORD *)(v44 + 48);
              *(_QWORD *)(v44 + 48) = L;
            }
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
            {
              if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
                goto LABEL_187;
              v43 = qword_180999D30;
            }
            v45 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
            v46 = *(_OWORD **)(L + 96);
            if ( v45 >= v46 )
              v45 = (_OWORD *)v43;
            *v46 = *v45;
            *(_QWORD *)(L + 96) += 16LL;
            if ( (unsigned int)sub_1802B3EA0(L, 2, 1) == 0 )
            {
LABEL_79:
              v15 = v24 + 208;
              v131.m128i_i64[0] = v24 + 208;
              if ( _Mtx_lock((_Mtx_t)(v24 + 208)) == 0 )
              {
                v26 = *(_DWORD *)(v24 + 284);
                if ( v26 != 0x7FFFFFFF )
                  goto LABEL_177;
                goto LABEL_175;
              }
              goto LABEL_181;
            }
            LOBYTE(v48) = 1;
            sub_1803B6D20(v47, L, v17, v48, v23);
            v49 = *(_QWORD *)(L + 96) - 16LL;
            *(_QWORD *)(L + 96) = v49;
            if ( (unsigned __int64)(v49 + 16) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              || (unsigned int)luaD_checkstack(L, 1) != 0 )
            {
              *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
              *(_QWORD *)(L + 96) += 16LL;
              goto LABEL_79;
            }
          }
LABEL_187:
          luaG_pusherror(L, "stack overflow");
          lua_error(L);
        }
LABEL_181:
        std::_Throw_Cpp_error(5);
        goto LABEL_182;
      }
      if ( v35 != 51 )
      {
        switch ( *(_DWORD *)(v34 + 48) )
        {
          case 0:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_187;
            }
            *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_178;
          case 1:
            v54 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 184) + 24LL))(
                    *(_QWORD *)(v23 + 184),
                    v130);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_187;
            }
            v55 = *(_DWORD **)(L + 96);
            *v55 = v54 != 0;
            v55[3] = 1;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_178;
          case 2:
            v56 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 184) + 24LL))(
                    *(_QWORD *)(v23 + 184),
                    v130);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_187;
            }
            v57 = *(_QWORD *)(L + 96);
            *(double *)v57 = (double)v56;
            *(_DWORD *)(v57 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_178;
          case 3:
            v58 = (double)(*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 184) + 24LL))(
                            *(_QWORD *)(v23 + 184),
                            v130);
            goto LABEL_98;
          case 4:
            v58 = (*(float (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 184) + 24LL))(*(_QWORD *)(v23 + 184), v130);
            goto LABEL_98;
          case 5:
            v58 = (*(double (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 184) + 24LL))(
                    *(_QWORD *)(v23 + 184),
                    v130);
LABEL_98:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              || (unsigned int)luaD_checkstack(L, 1) != 0 )
            {
              goto LABEL_100;
            }
            goto LABEL_187;
          case 6:
          case 0x1E:
            v60 = *(_QWORD *)(v23 + 184);
            v61 = (_QWORD *)qword_18099D038(32);
            (*(void (**)(__int64, _QWORD *, __int64))(*(_QWORD *)v60 + 24LL))(v60, v61, v130);
            v62 = v61;
            if ( v61[3] > 0xFu )
              v62 = (_QWORD *)*v61;
            lua_pushlstring(L, v62, v61[2]);
            qword_18099D120(v61);
            goto LABEL_178;
          case 7:
          case 0x3F:
            v100 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v100 + 24LL))(v100, &v131, v130);
            v101 = (_QWORD *)(v131.m128i_i64[0] + 24);
            v133 = 0;
            v134 = 0u;
            v102 = *(_QWORD *)(v131.m128i_i64[0] + 40);
            if ( *(_QWORD *)(v131.m128i_i64[0] + 48) > 0xFu )
              v101 = (_QWORD *)*v101;
            v103 = 0x7FFFFFFFFFFFFFFFLL;
            if ( v102 > 0x7FFFFFFFFFFFFFFFLL )
              sub_18023DBD0();
            if ( v102 > 0xF )
            {
              if ( (v102 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
              {
                v103 = v102 | 0xF;
                if ( (v102 | 0xF) < 0x16 )
                  v103 = 22;
              }
              v104 = (void *)sub_180262340(v103 + 1);
              *(_QWORD *)&v133 = v104;
              *(_QWORD *)&v134 = v102;
              *((_QWORD *)&v134 + 1) = v103;
              memcpy(v104, v101, v102 + 1);
            }
            else
            {
              *(_QWORD *)&v134 = *(_QWORD *)(v131.m128i_i64[0] + 40);
              v103 = 15;
              *((_QWORD *)&v134 + 1) = 15;
              v133 = *(_OWORD *)v101;
              v104 = (void *)v133;
            }
            v105 = &v133;
            if ( v103 > 0xF )
              v105 = (__int128 *)v104;
            lua_pushlstring(L, v105, v102);
            sub_18025EA80(&v133);
            goto LABEL_178;
          case 8:
            v63 = *(_QWORD *)(v23 + 184);
            v132 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v63 + 24LL))(v63, &v132, v130);
            v64 = (void (*)(__int64, __m128i *))qword_18099D0D0;
            v131 = 0;
            if ( v132.m128i_i64[1] != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v132.m128i_i64[1] + 8));
            v131 = v132;
            v64(L, &v131);
            v65 = (volatile signed __int32 *)v132.m128i_i64[1];
            if ( v132.m128i_i64[1] != 0
              && _InterlockedExchangeAdd((volatile signed __int32 *)(v132.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
            {
              (**(void (***)(volatile signed __int32 *))v65)(v65);
              if ( _InterlockedExchangeAdd(v65 + 3, 0xFFFFFFFF) == 1 )
                (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v65 + 8LL))(v65);
            }
            goto LABEL_178;
          case 0xA:
            v66 = *(_QWORD *)(v23 + 184);
            v133 = 0;
            *(_QWORD *)&v134 = 0;
            (*(void (**)(__int64, __int128 *, __int64))(*(_QWORD *)v66 + 24LL))(v66, &v133, v130);
            v67 = lua_newuserdatatagged(L, 24, 20);
            *(_OWORD *)v67 = v133;
            *(_QWORD *)(v67 + 16) = v134;
            v68 = "Ray";
            goto LABEL_113;
          case 0xB:
            v69 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v69 + 24LL))(v69, &v131, v130);
            v70 = (_QWORD *)lua_newuserdatatagged(L, 8, 9);
            *v70 = v131.m128i_i64[0];
            v68 = "Vector2";
            goto LABEL_113;
          case 0xC:
            v71 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            v131.m128i_i32[2] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v71 + 24LL))(v71, &v131, v130);
            sub_1802B3090(L);
            goto LABEL_178;
          case 0xD:
            v72 = *(_QWORD *)(v23 + 184);
            v131.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v72 + 24LL))(v72, &v131, v130);
            v73 = (_DWORD *)lua_newuserdatatagged(L, 4, 29);
            *v73 = v131.m128i_i32[0];
            v68 = "Vector2int16";
            goto LABEL_113;
          case 0xE:
            v74 = *(_QWORD *)(v23 + 184);
            v131.m128i_i32[0] = 0;
            v131.m128i_i16[2] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v74 + 24LL))(v74, &v131, v130);
            v75 = lua_newuserdatatagged(L, 6, 14);
            *(_DWORD *)v75 = v131.m128i_i32[0];
            *(_WORD *)(v75 + 4) = v131.m128i_i16[2];
            v68 = "Vector3int16";
            goto LABEL_113;
          case 0xF:
            v76 = *(_QWORD *)(v23 + 184);
            v132 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v76 + 24LL))(v76, &v132, v130);
            v77 = (__m128i *)lua_newuserdatatagged(L, 16, 11);
            *v77 = v132;
            v68 = "Rect";
            goto LABEL_113;
          case 0x10:
            v82 = *(_QWORD *)(v23 + 184);
            v133 = 0;
            v134 = 0;
            v135 = 0;
            (*(void (**)(__int64, __int128 *, __int64))(*(_QWORD *)v82 + 24LL))(v82, &v133, v130);
            v83 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
            *v83 = v133;
            v83[1] = v134;
            v83[2] = v135;
            v68 = "CFrame";
            goto LABEL_113;
          case 0x11:
            v84 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            v131.m128i_i32[2] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v84 + 24LL))(v84, &v131, v130);
            v85 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v85 = v131.m128i_i64[0];
            *(_DWORD *)(v85 + 8) = v131.m128i_i32[2];
            v68 = "Color3";
            goto LABEL_113;
          case 0x12:
            v86 = *(_QWORD *)(v23 + 184);
            v131.m128i_i16[0] = 0;
            v131.m128i_i8[2] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v86 + 24LL))(v86, &v131, v130);
            v87 = (__m128)COERCE_UNSIGNED_INT((float)v131.m128i_u8[0]);
            v87.m128_f32[0] = v87.m128_f32[0] / 255.0;
            v88 = (__m128)COERCE_UNSIGNED_INT((float)v131.m128i_u8[1]);
            v88.m128_f32[0] = v88.m128_f32[0] / 255.0;
            v89 = (float)v131.m128i_u8[2] / 255.0;
            v90 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v90 = _mm_unpacklo_ps(v87, v88).m128_u64[0];
            *(float *)(v90 + 8) = v89;
            v68 = "Color3";
            goto LABEL_113;
          case 0x13:
            v91 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v91 + 24LL))(v91, &v131, v130);
            v92 = (_QWORD *)lua_newuserdatatagged(L, 8, 30);
            *v92 = v131.m128i_i64[0];
            v68 = "UDim";
            goto LABEL_113;
          case 0x14:
            v93 = *(_QWORD *)(v23 + 184);
            v132 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v93 + 24LL))(v93, &v132, v130);
            v94 = (__m128i *)lua_newuserdatatagged(L, 16, 7);
            *v94 = v132;
            v68 = "UDim2";
            goto LABEL_113;
          case 0x17:
            v95 = *(_QWORD *)(v23 + 184);
            v133 = 0;
            v134 = 0;
            v135 = 0;
            v136 = 0;
            v137 = 0;
            (*(void (**)(__int64, __int128 *, __int64))(*(_QWORD *)v95 + 24LL))(v95, &v133, v130);
            v96 = lua_newuserdatatagged(L, 16, 15);
            *(_OWORD *)v96 = v133;
            *(_OWORD *)(v96 + 16) = v134;
            *(_OWORD *)(v96 + 32) = v135;
            *(_QWORD *)(v96 + 48) = v136;
            *(_DWORD *)(v96 + 56) = v137;
            v68 = "Region3";
            goto LABEL_113;
          case 0x18:
            v97 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            v131.m128i_i32[2] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v97 + 24LL))(v97, &v131, v130);
            v98 = lua_newuserdatatagged(L, 16, 13);
            *(_QWORD *)v98 = v131.m128i_i64[0];
            *(_DWORD *)(v98 + 8) = v131.m128i_i32[2];
            v68 = "Region3int16";
            goto LABEL_113;
          case 0x1D:
            v99 = *(_QWORD *)(v23 + 184);
            v131.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v99 + 24LL))(v99, &v131, v130);
            v58 = (double)v131.m128i_i32[0];
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              luaG_pusherror(L, "stack overflow");
              lua_error(L);
            }
LABEL_100:
            v59 = *(_QWORD *)(L + 96);
            *(double *)v59 = v58;
            *(_DWORD *)(v59 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_178;
          case 0x47:
            v78 = *(_QWORD *)(v23 + 184);
            v131.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v78 + 24LL))(v78, &v131, v130);
            v79 = (_OWORD *)(v131.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL);
            if ( (v131.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL) != 0 )
            {
              v81 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v81 = *v79;
              v81[1] = v79[1];
              v81[2] = v79[2];
            }
            else
            {
              v80 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v80 = 0;
              v80[1] = 0;
              v80[2] = 0;
            }
            v68 = "CFrame";
            goto LABEL_113;
          case 0x5C:
            v106 = *(_QWORD *)(v23 + 184);
            v133 = 0;
            v134 = 0;
            *(_QWORD *)&v135 = 0;
            (*(void (**)(__int64, __int128 *, __int64))(*(_QWORD *)v106 + 24LL))(v106, &v133, v130);
            v107 = v133;
            v108 = v134;
            v109 = v135;
            v110 = lua_newuserdatatagged(L, 8, 53);
            *(_OWORD *)v110 = v107;
            *(_OWORD *)(v110 + 16) = v108;
            *(_QWORD *)(v110 + 32) = v109;
            v68 = "Content";
LABEL_113:
            lua_getfield(L, 4294957296LL, v68);
            lua_setmetatable(L, 4294967294LL);
            goto LABEL_178;
          default:
            if ( qword_18099F348 == 0 )
              qword_18099F348 = (__int64)operator new(1u);
            v111 = *(_QWORD *)(L + 16);
            LODWORD(v17) = *(_DWORD *)(v111 + 64);
            if ( v111 != 0 && (*(_BYTE *)(v111 + 56) & 0x40) != 0 )
            {
              LOBYTE(v23) = 1;
              v112 = 0x203FFFFFFFFFFF7FLL;
            }
            else
            {
              LOBYTE(v23) = 0;
              v112 = 0x203FFFFFFFFFFF3FLL;
            }
            *(_DWORD *)(v111 + 64) = 8;
            *(_QWORD *)(v111 + 56) = v112;
            v113 = qword_18099F098(*(_QWORD *)qword_18099F080);
            if ( v113 != 0 )
            {
              *(_DWORD *)v113 = 8;
              *(_QWORD *)(v113 + 40) = v112;
            }
            v15 = v24 + 208;
            v131.m128i_i64[0] = v24 + 208;
            if ( _Mtx_lock((_Mtx_t)(v24 + 208)) != 0 )
              goto LABEL_181;
            v26 = *(_DWORD *)(v24 + 284);
            if ( v26 == 0x7FFFFFFF )
              goto LABEL_175;
            v114 = (_QWORD *)sub_180376F40(v24 + 144, &v133, &v130);
            *(_BYTE *)(*(_QWORD *)sub_180377250(*v114 + 24LL, &v132, &v138) + 48LL) = 1;
            _Mtx_unlock((_Mtx_t)(v24 + 208));
            lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
            if ( (*(_BYTE *)L & 4) != 0 )
            {
              *(_BYTE *)L &= ~4u;
              v115 = *(_QWORD *)(L + 72);
              *(_QWORD *)(L + 8) = *(_QWORD *)(v115 + 48);
              *(_QWORD *)(v115 + 48) = L;
            }
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_187;
            }
            v116 = *(_OWORD **)(L + 88);
            v117 = *(_OWORD **)(L + 96);
            v118 = qword_180999D30;
            if ( v116 >= v117 )
              v116 = (_OWORD *)qword_180999D30;
            *v117 = *v116;
            *(_QWORD *)(L + 96) += 16LL;
            if ( (*(_BYTE *)L & 4) != 0 )
            {
              *(_BYTE *)L &= ~4u;
              v119 = *(_QWORD *)(L + 72);
              *(_QWORD *)(L + 8) = *(_QWORD *)(v119 + 48);
              *(_QWORD *)(v119 + 48) = L;
            }
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
            {
              if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
                goto LABEL_187;
              v118 = qword_180999D30;
            }
            v120 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
            v121 = *(_OWORD **)(L + 96);
            if ( v120 >= v121 )
              v120 = (_OWORD *)v118;
            *v121 = *v120;
            *(_QWORD *)(L + 96) += 16LL;
            if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
            {
              LOBYTE(v123) = 1;
              sub_1803B6D20(v122, L, v17, v123, v23);
              v124 = *(_QWORD *)(L + 96) - 16LL;
              *(_QWORD *)(L + 96) = v124;
              if ( (unsigned __int64)(v124 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                && (unsigned int)luaD_checkstack(L, 1) == 0 )
              {
                goto LABEL_187;
              }
              *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
              *(_QWORD *)(L + 96) += 16LL;
            }
            v15 = v24 + 208;
            v131.m128i_i64[0] = v24 + 208;
            if ( _Mtx_lock((_Mtx_t)(v24 + 208)) != 0 )
              goto LABEL_181;
            v26 = *(_DWORD *)(v24 + 284);
            if ( v26 == 0x7FFFFFFF )
              goto LABEL_175;
            goto LABEL_177;
        }
      }
      v50 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v23 + 192) + 24LL))(*(_QWORD *)(v23 + 192), v130);
      v51 = v50;
      if ( v50 != 0 )
      {
        v52 = (void (*)(__int64, __m128i *))qword_18099D0D0;
        v132 = 0;
        v53 = *(_QWORD *)(v50 + 16);
        if ( v53 != 0 )
          _InterlockedIncrement((volatile signed __int32 *)(v53 + 8));
        v132 = *(__m128i *)(v51 + 8);
        v52(L, &v132);
      }
      else
      {
        lua_pushnil(L);
      }
LABEL_178:
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_187;
      }
      v128 = *(_DWORD **)(L + 96);
      LOBYTE(v8) = (_BYTE)v13 == 0;
      *v128 = v8;
      v128[3] = 1;
      *(_QWORD *)(L + 96) += 16LL;
      sub_18025EA80(&v138);
      return 2;
    }
  }
  luaL_argerrorL(L, 1, "invalid property");
}

int gethui(lua_State *L)
{
  __int64 *v2;
  __int64 v3;
  void *v4;
  void *v5;
  __int64 v6;
  __int64 v7;
  _QWORD *v8;
  _DWORD *v9;
  int v10;
  __int64 v11;
  volatile signed __int32 *v12;
  void (*v13)(__int64, __m128i *);
  __m128i v15;
  __m128i v16;

  v2 = nullptr;
  v3 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v4 = operator new(0x440u, 0x40u);
    v5 = v4;
    v15.m128i_i64[0] = (__int64)v4;
    if ( v4 != nullptr )
    {
      memset(v4, 0, 0x440u);
      memset(v5, 0, 0x440u);
      v3 = sub_180303020(v5);
    }
    else
    {
      v3 = 0;
    }
    qword_18099F2F8 = v3;
  }
  v6 = *(_QWORD *)(v3 + 1024);
  if ( (*(_BYTE *)v6 & 4) != 0 )
  {
    *(_BYTE *)v6 &= ~4u;
    v7 = *(_QWORD *)(v6 + 72);
    *(_QWORD *)(v6 + 8) = *(_QWORD *)(v7 + 48);
    *(_QWORD *)(v7 + 48) = v6;
  }
  if ( (unsigned __int64)(*(_QWORD *)(v6 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v6 + 56) + 16LL)
    && (unsigned int)luaD_checkstack(v6, 1) == 0 )
  {
    luaG_pusherror(v6, "stack overflow");
    lua_error(v6);
  }
  v8 = (_QWORD *)index2addr(v6, 4294957296LL);
  *(_OWORD *)*(_QWORD *)(v6 + 96) = *(_OWORD *)sub_1802CE710(*v8);
  v9 = *(_DWORD **)(v6 + 96);
  *(_QWORD *)(v6 + 96) = v9 + 4;
  v16 = 0;
  v10 = v9[3];
  if ( v10 == 8 )
  {
    v2 = (__int64 *)(*(_QWORD *)v9 + 16LL);
  }
  else if ( v10 == 2 )
  {
    v2 = *(__int64 **)v9;
  }
  v11 = v2[1];
  if ( v11 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v11 + 8));
  v16.m128i_i64[0] = *v2;
  v12 = (volatile signed __int32 *)v2[1];
  v16.m128i_i64[1] = (__int64)v12;
  *(_QWORD *)(v6 + 96) -= 16LL;
  v13 = (void (*)(__int64, __m128i *))qword_18099CD50;
  v15 = 0;
  if ( v12 != nullptr )
    _InterlockedIncrement(v12 + 2);
  v15 = v16;
  v13(L, &v15);
  if ( v12 != nullptr && _InterlockedExchangeAdd(v12 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v12)(v12);
    if ( _InterlockedExchangeAdd(v12 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v12 + 8LL))(v12);
  }
  return 1;
}

int getidentity(lua_State *L)
{
  int v2;
  __int64 v3;

  v2 = *(_DWORD *)(L[2] + 64LL);
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = L[12];
  *(_DWORD *)(v3 + 12) = 3;
  *(double *)v3 = (double)v2;
  L[12] += 16LL;
  return 1;
}

int getpcd(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _QWORD *v9;
  _QWORD *v10;
  _QWORD v12[4];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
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
  v7 = *(_QWORD *)v6;
  v8 = *(_QWORD *)(*(_QWORD *)v6 + 24LL);
  if ( *(_WORD *)(v8 + 448) != 499 && (*(_QWORD *)(v8 + 440) == 0 || (unsigned __int8)sub_180376F10() == 0) )
    luaL_errorL(L, "TriangleMeshPart only");
  v9 = (_QWORD *)qword_18099D108(v7);
  sub_18025BB90(v12, *v9 + 24LL);
  v10 = v12;
  if ( v12[3] > 0xFu )
    v10 = (_QWORD *)v12[0];
  lua_pushlstring(L, v10, v12[2]);
  sub_18025EA80(v12);
  return 1;
}

int getproperties(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  _QWORD *v8;
  __int64 v9;
  __int64 v10;
  volatile signed __int32 *v11;
  __int64 v12;
  void *v13;
  _QWORD *v14;
  unsigned __int64 v15;
  unsigned __int64 v16;
  _DWORD *v17;
  int v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;
  __int128 *v23;
  __int64 v24;
  unsigned __int64 i;
  __int64 v26;
  char v27;
  __int64 v28;
  __int128 *v29;
  __int64 v30;
  int v31;
  char v32;
  __int64 v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  _QWORD *v37;
  __int64 v38;
  _OWORD *v39;
  _OWORD *v40;
  __int128 *v41;
  int v42;
  int v43;
  _QWORD *v44;
  __int64 v45;
  __int64 v46;
  __int64 v47;
  void (*v48)(__int64, __m128i *);
  __int64 v49;
  char v50;
  _DWORD *v51;
  int v52;
  __int64 v53;
  double v54;
  __int64 v55;
  __int64 v56;
  _QWORD *v57;
  _QWORD *v58;
  __int64 v59;
  void (*v60)(__int64, __m128i *);
  volatile signed __int32 *v61;
  __int64 v62;
  __m128i *v63;
  const char *v64;
  __int64 v65;
  _QWORD *v66;
  __int64 v67;
  __int64 v68;
  _DWORD *v69;
  __int64 v70;
  __int64 v71;
  __int64 v72;
  __m128i *v73;
  __int64 v74;
  _OWORD *v75;
  _OWORD *v76;
  _OWORD *v77;
  __int64 v78;
  __int64 v79;
  __int64 v80;
  __int64 v81;
  __int64 v82;
  __m128 v83;
  __m128 v84;
  float v85;
  __int64 v86;
  __int64 v87;
  _QWORD *v88;
  __int64 v89;
  __m128i *v90;
  __int64 v91;
  __int64 v92;
  __int64 v93;
  __int64 v94;
  __int64 v95;
  __int64 v96;
  __m128i *v97;
  __int64 v98;
  __m128i v99;
  __int128 v100;
  __int64 v101;
  __int64 v102;
  __int64 v103;
  __int64 v104;
  __int64 v105;
  __int64 v106;
  _QWORD *v107;
  __int64 v108;
  _OWORD *v109;
  _OWORD *v110;
  __int128 *v111;
  int v112;
  int v113;
  _QWORD *v114;
  int v115;
  int v116;
  __int64 v118;
  _QWORD *v119;
  _QWORD *v120;
  __int128 v121;
  void *v122;
  char v123[16];
  char v124[16];
  char v125[16];
  char v126[16];
  char v127[16];
  char v128[16];
  char v129[16];
  char v130[16];
  char v131[16];
  __m128i v132;
  __int16 v133;
  unsigned __int8 v134;
  __int128 v135;
  unsigned __int64 v136;
  unsigned __int64 v137;
  __m128i v138;
  __int128 v139;
  __int128 v140;
  __int64 v141;
  int v142;
  int v143;
  __int16 v144;
  __int64 v145;
  int v146;
  __int64 v147;
  int v148;
  __int64 v149;
  int v150;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v2 >= v3 )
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
  v118 = *v6;
  v7 = *(_QWORD *)(v118 + 24);
  lua_createtable(L, 0, 0);
  v8 = *(_QWORD **)(v7 + 64);
  v119 = v8;
  v120 = &v8[2 * *(unsigned int *)(v7 + 72)];
  while ( v8 != v120 )
  {
    v121 = 0;
    v9 = v8[1];
    if ( v9 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v9 + 8));
    v10 = *v8;
    *(_QWORD *)&v121 = *v8;
    v11 = (volatile signed __int32 *)v8[1];
    *((_QWORD *)&v121 + 1) = v11;
    v12 = qword_18099F340;
    v132.m128i_i64[0] = qword_18099F340;
    if ( qword_18099F340 == 0 )
    {
      v13 = operator new(0x4C0u);
      v122 = v13;
      memset(v13, 0, 0x4C0u);
      memset(v13, 0, 0x4C0u);
      v12 = sub_180319940(v13);
      v132.m128i_i64[0] = v12;
      qword_18099F340 = v12;
    }
    v14 = *(_QWORD **)(v10 + 8);
    v135 = 0;
    v136 = 0;
    v137 = 0;
    v15 = v14[2];
    if ( v14[3] > 0xFu )
      v14 = (_QWORD *)*v14;
    if ( v15 > 0x7FFFFFFFFFFFFFFFLL )
      sub_18023DBD0(v8, 0x7FFFFFFFFFFFFFFFLL, 22);
    if ( v15 > 0xF )
    {
      v16 = v15 | 0xF;
      if ( (v15 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
      {
        if ( v16 < 0x16 )
          v16 = 22;
      }
      else
      {
        v16 = 0x7FFFFFFFFFFFFFFFLL;
      }
      *(_QWORD *)&v135 = sub_180262340(v16 + 1);
      v136 = v15;
      v137 = v16;
      memcpy((void *)v135, v14, v15 + 1);
    }
    else
    {
      v136 = v15;
      v137 = 15;
      v135 = *(_OWORD *)v14;
    }
    if ( _Mtx_lock((_Mtx_t)(v12 + 208)) != 0 )
    {
LABEL_169:
      std::_Throw_Cpp_error(5);
      return 1;
    }
    v17 = (_DWORD *)(v12 + 284);
    v18 = *(_DWORD *)(v12 + 284);
    if ( v18 == 0x7FFFFFFF )
      goto LABEL_168;
    v19 = *(_QWORD *)(v12 + 168);
    v20 = *(_QWORD *)(v19
                    + 16
                    * (*(_QWORD *)(v12 + 192)
                     & (0x100000001B3LL
                      * (HIBYTE(v118)
                       ^ (0x100000001B3LL
                        * (BYTE6(v118)
                         ^ (0x100000001B3LL
                          * (BYTE5(v118)
                           ^ (0x100000001B3LL
                            * (BYTE4(v118)
                             ^ (0x100000001B3LL
                              * (BYTE3(v118)
                               ^ (0x100000001B3LL
                                * (BYTE2(v118)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v118) ^ (0x100000001B3LL * ((unsigned __int8)v118 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    v21 = *(_QWORD *)(v12 + 152);
    if ( v20 != v21 )
    {
      if ( v118 == *(_QWORD *)(v20 + 16) )
        goto LABEL_35;
      while ( v20 != *(_QWORD *)(v19
                               + 16
                               * (*(_QWORD *)(v12 + 192)
                                & (0x100000001B3LL
                                 * (HIBYTE(v118)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v118)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v118)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v118)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v118)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v118)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v118)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v118 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v20 = *(_QWORD *)(v20 + 8);
        if ( v118 == *(_QWORD *)(v20 + 16) )
          goto LABEL_35;
      }
    }
    v20 = 0;
LABEL_35:
    if ( v20 == 0 || v20 == v21 )
      goto LABEL_44;
    v22 = v20 + 24;
    v23 = &v135;
    if ( v137 > 0xF )
      v23 = (__int128 *)v135;
    v24 = 0xCBF29CE484222325uLL;
    for ( i = 0; i < v136; ++i )
      v24 = 0x100000001B3LL * (*((unsigned __int8 *)v23 + i) ^ (unsigned __int64)v24);
    v26 = *(_QWORD *)(sub_1802611C0(v22, v123, &v135) + 8);
    if ( v26 == 0 || v26 == *(_QWORD *)(v22 + 8) )
LABEL_44:
      v27 = (*(_DWORD *)(v10 + 180) & 0x10) != 0;
    else
      v27 = *(_BYTE *)(v26 + 48);
    _Mtx_unlock((_Mtx_t)(v12 + 208));
    v28 = *(unsigned int *)(*(_QWORD *)(v10 + 112) + 48LL);
    v29 = &v135;
    if ( v137 > 0xF )
      v29 = (__int128 *)v135;
    lua_pushlstring(L, v29, v136);
    if ( (_DWORD)v28 == 33 )
    {
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v30 = *(_QWORD *)(L + 16);
      v31 = *(_DWORD *)(v30 + 64);
      if ( v30 != 0 && (*(_BYTE *)(v30 + 56) & 0x40) != 0 )
      {
        v32 = 1;
        v33 = 0x203FFFFFFFFFFF7FLL;
      }
      else
      {
        v32 = 0;
        v33 = 0x203FFFFFFFFFFF3FLL;
      }
      *(_DWORD *)(v30 + 64) = 8;
      *(_QWORD *)(v30 + 56) = v33;
      v34 = qword_18099F098(*(_QWORD *)qword_18099F080);
      if ( v34 != 0 )
      {
        *(_DWORD *)v34 = 8;
        *(_QWORD *)(v34 + 40) = v33;
      }
      v35 = v132.m128i_i64[0];
      v36 = v132.m128i_i64[0] + 208;
      v132.m128i_i64[0] = v36;
      if ( _Mtx_lock((_Mtx_t)v36) != 0 )
        goto LABEL_169;
      v18 = *(_DWORD *)(v36 + 76);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_167;
      v37 = (_QWORD *)sub_180376F40(v35 + 144, v124, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v37 + 24LL, v125, &v135) + 48LL) = 1;
      _Mtx_unlock((_Mtx_t)v36);
      lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v38 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v38 + 48);
        *(_QWORD *)(v38 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_175;
      }
      v39 = *(_OWORD **)(L + 88);
      v40 = *(_OWORD **)(L + 96);
      if ( v39 >= v40 )
        v39 = (_OWORD *)qword_180999D30;
      *v40 = *v39;
      *(_QWORD *)(L + 96) += 16LL;
      v41 = &v135;
      if ( v137 > 0xF )
        v41 = (__int128 *)v135;
      lua_pushlstring(L, v41, v136);
      if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
      {
        LOBYTE(v43) = 1;
        sub_1803B6D20(v42, L, v31, v43, v32);
        *(_QWORD *)(L + 96) -= 16LL;
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_175;
        }
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
        *(_QWORD *)(L + 96) += 16LL;
      }
      v36 = v35 + 208;
      v132.m128i_i64[0] = v35 + 208;
      if ( _Mtx_lock((_Mtx_t)(v35 + 208)) != 0 )
        goto LABEL_169;
      v18 = *(_DWORD *)(v35 + 284);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_167;
      v44 = (_QWORD *)sub_180376F40(v35 + 144, v126, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v44 + 24LL, v127, &v135) + 48LL) = v27;
    }
    else
    {
      if ( (_DWORD)v28 == 51 )
      {
        v45 = *(_QWORD *)(v10 + 192);
        if ( (*(unsigned __int8 (**)(void))(*(_QWORD *)v45 + 16LL))() != 0 )
        {
          *(_QWORD *)(L + 96) -= 16LL;
          goto LABEL_161;
        }
        v46 = (*(__int64 (**)(__int64, __int64))(*(_QWORD *)v45 + 24LL))(v45, v118);
        v47 = v46;
        if ( v46 != 0 )
        {
          v48 = (void (*)(__int64, __m128i *))qword_18099D0D0;
          v138 = 0;
          v49 = *(_QWORD *)(v46 + 16);
          if ( v49 != 0 )
            _InterlockedIncrement((volatile signed __int32 *)(v49 + 8));
          v138 = *(__m128i *)(v47 + 8);
          v48(L, &v138);
        }
        else
        {
          lua_pushnil(L);
        }
        goto LABEL_160;
      }
      if ( (*(unsigned __int8 (**)(void))(**(_QWORD **)(v10 + 184) + 16LL))() != 0 )
      {
        *(_QWORD *)(L + 96) -= 16LL;
        goto LABEL_161;
      }
      if ( (unsigned int)v28 <= 0x5C )
      {
        switch ( v28 )
        {
          case 0LL:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_175;
            }
            *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_160;
          case 1LL:
            v50 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_175;
            }
            v51 = *(_DWORD **)(L + 96);
            *v51 = v50 != 0;
            v51[3] = 1;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_160;
          case 2LL:
            v52 = (*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_175;
            }
            v53 = *(_QWORD *)(L + 96);
            *(double *)v53 = (double)v52;
            *(_DWORD *)(v53 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_160;
          case 3LL:
            v54 = (double)(*(__int64 (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                            *(_QWORD *)(v10 + 184),
                            v118);
            goto LABEL_95;
          case 4LL:
            v54 = (*(float (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(*(_QWORD *)(v10 + 184), v118);
            goto LABEL_95;
          case 5LL:
            v54 = (*(double (**)(_QWORD, __int64))(**(_QWORD **)(v10 + 184) + 24LL))(
                    *(_QWORD *)(v10 + 184),
                    v118);
LABEL_95:
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              || (unsigned int)luaD_checkstack(L, 1) != 0 )
            {
              goto LABEL_97;
            }
            goto LABEL_175;
          case 6LL:
          case 30LL:
            v56 = *(_QWORD *)(v10 + 184);
            v57 = (_QWORD *)qword_18099D038(32);
            (*(void (**)(__int64, _QWORD *, __int64))(*(_QWORD *)v56 + 24LL))(v56, v57, v118);
            v58 = v57;
            if ( v57[3] > 0xFu )
              v58 = (_QWORD *)*v57;
            lua_pushlstring(L, v58, v57[2]);
            qword_18099D120(v57);
            goto LABEL_160;
          case 7LL:
          case 63LL:
            v96 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v96 + 24LL))(v96, &v132, v118);
            sub_18025BB90(&v138, v132.m128i_i64[0] + 24);
            v97 = &v138;
            if ( *((_QWORD *)&v139 + 1) > 0xFu )
              v97 = (__m128i *)v138.m128i_i64[0];
            lua_pushlstring(L, v97, v139);
            sub_18025EA80(&v138);
            goto LABEL_160;
          case 8LL:
            v59 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v59 + 24LL))(v59, &v138, v118);
            v60 = (void (*)(__int64, __m128i *))qword_18099D0D0;
            v132 = 0;
            if ( v138.m128i_i64[1] != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v138.m128i_i64[1] + 8));
            v132 = v138;
            v60(L, &v132);
            v61 = (volatile signed __int32 *)v138.m128i_i64[1];
            if ( v138.m128i_i64[1] != 0
              && _InterlockedExchangeAdd((volatile signed __int32 *)(v138.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
            {
              (**(void (***)(volatile signed __int32 *))v61)(v61);
              if ( _InterlockedExchangeAdd(v61 + 3, 0xFFFFFFFF) == 1 )
                (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v61 + 8LL))(v61);
            }
            goto LABEL_160;
          case 9LL:
          case 21LL:
          case 22LL:
          case 25LL:
          case 26LL:
          case 27LL:
          case 28LL:
          case 31LL:
          case 32LL:
          case 33LL:
          case 34LL:
          case 35LL:
          case 36LL:
          case 37LL:
          case 38LL:
          case 39LL:
          case 40LL:
          case 41LL:
          case 42LL:
          case 43LL:
          case 44LL:
          case 45LL:
          case 46LL:
          case 47LL:
          case 48LL:
          case 49LL:
          case 50LL:
          case 51LL:
          case 52LL:
          case 53LL:
          case 54LL:
          case 55LL:
          case 56LL:
          case 57LL:
          case 58LL:
          case 59LL:
          case 60LL:
          case 61LL:
          case 62LL:
          case 64LL:
          case 65LL:
          case 66LL:
          case 67LL:
          case 68LL:
          case 69LL:
          case 70LL:
          case 72LL:
          case 73LL:
          case 74LL:
          case 75LL:
          case 76LL:
          case 77LL:
          case 78LL:
          case 79LL:
          case 80LL:
          case 81LL:
          case 82LL:
          case 83LL:
          case 84LL:
          case 85LL:
          case 86LL:
          case 87LL:
          case 88LL:
          case 89LL:
          case 90LL:
          case 91LL:
            goto LABEL_134;
          case 10LL:
            v62 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            *(_QWORD *)&v139 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v62 + 24LL))(v62, &v138, v118);
            v63 = (__m128i *)lua_newuserdatatagged(L, 24, 20);
            *v63 = v138;
            v63[1].m128i_i64[0] = v139;
            v64 = "Ray";
            goto LABEL_110;
          case 11LL:
            v65 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v65 + 24LL))(v65, &v132, v118);
            v66 = (_QWORD *)lua_newuserdatatagged(L, 8, 9);
            *v66 = v132.m128i_i64[0];
            v64 = "Vector2";
            goto LABEL_110;
          case 12LL:
            v67 = *(_QWORD *)(v10 + 184);
            v145 = 0;
            v146 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v67 + 24LL))(v67, &v145, v118);
            sub_1802B3090(L);
            goto LABEL_160;
          case 13LL:
            v68 = *(_QWORD *)(v10 + 184);
            v132.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v68 + 24LL))(v68, &v132, v118);
            v69 = (_DWORD *)lua_newuserdatatagged(L, 4, 29);
            *v69 = v132.m128i_i32[0];
            v64 = "Vector2int16";
            goto LABEL_110;
          case 14LL:
            v70 = *(_QWORD *)(v10 + 184);
            v143 = 0;
            v144 = 0;
            (*(void (**)(__int64, int *, __int64))(*(_QWORD *)v70 + 24LL))(v70, &v143, v118);
            v71 = lua_newuserdatatagged(L, 6, 14);
            *(_DWORD *)v71 = v143;
            *(_WORD *)(v71 + 4) = v144;
            v64 = "Vector3int16";
            goto LABEL_110;
          case 15LL:
            v72 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v72 + 24LL))(v72, &v138, v118);
            v73 = (__m128i *)lua_newuserdatatagged(L, 16, 11);
            *v73 = v138;
            v64 = "Rect";
            goto LABEL_110;
          case 16LL:
            v78 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            v140 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v78 + 24LL))(v78, &v138, v118);
            v79 = lua_newuserdatatagged(L, 48, 4);
            *(__m128i *)v79 = v138;
            *(_OWORD *)(v79 + 16) = v139;
            *(_OWORD *)(v79 + 32) = v140;
            v64 = "CFrame";
            goto LABEL_110;
          case 17LL:
            v80 = *(_QWORD *)(v10 + 184);
            v147 = 0;
            v148 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v80 + 24LL))(v80, &v147, v118);
            v81 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v81 = v147;
            *(_DWORD *)(v81 + 8) = v148;
            v64 = "Color3";
            goto LABEL_110;
          case 18LL:
            v82 = *(_QWORD *)(v10 + 184);
            v133 = 0;
            v134 = 0;
            (*(void (**)(__int64, __int16 *, __int64))(*(_QWORD *)v82 + 24LL))(v82, &v133, v118);
            v83 = (__m128)COERCE_UNSIGNED_INT((float)(unsigned __int8)v133);
            v83.m128_f32[0] = v83.m128_f32[0] / 255.0;
            v84 = (__m128)COERCE_UNSIGNED_INT((float)HIBYTE(v133));
            v84.m128_f32[0] = v84.m128_f32[0] / 255.0;
            v85 = (float)v134 / 255.0;
            v86 = lua_newuserdatatagged(L, 12, 12);
            *(_QWORD *)v86 = _mm_unpacklo_ps(v83, v84).m128_u64[0];
            *(float *)(v86 + 8) = v85;
            v64 = "Color3";
            goto LABEL_110;
          case 19LL:
            v87 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v87 + 24LL))(v87, &v132, v118);
            v88 = (_QWORD *)lua_newuserdatatagged(L, 8, 30);
            *v88 = v132.m128i_i64[0];
            v64 = "UDim";
            goto LABEL_110;
          case 20LL:
            v89 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v89 + 24LL))(v89, &v138, v118);
            v90 = (__m128i *)lua_newuserdatatagged(L, 16, 7);
            *v90 = v138;
            v64 = "UDim2";
            goto LABEL_110;
          case 23LL:
            v91 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            v140 = 0;
            v141 = 0;
            v142 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v91 + 24LL))(v91, &v138, v118);
            v92 = lua_newuserdatatagged(L, 16, 15);
            *(__m128i *)v92 = v138;
            *(_OWORD *)(v92 + 16) = v139;
            *(_OWORD *)(v92 + 32) = v140;
            *(_QWORD *)(v92 + 48) = v141;
            *(_DWORD *)(v92 + 56) = v142;
            v64 = "Region3";
            goto LABEL_110;
          case 24LL:
            v93 = *(_QWORD *)(v10 + 184);
            v149 = 0;
            v150 = 0;
            (*(void (**)(__int64, __int64 *, __int64))(*(_QWORD *)v93 + 24LL))(v93, &v149, v118);
            v94 = lua_newuserdatatagged(L, 16, 13);
            *(_QWORD *)v94 = v149;
            *(_DWORD *)(v94 + 8) = v150;
            v64 = "Region3int16";
            goto LABEL_110;
          case 29LL:
            v95 = *(_QWORD *)(v10 + 184);
            v132.m128i_i32[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v95 + 24LL))(v95, &v132, v118);
            v54 = (double)v132.m128i_i32[0];
            if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              luaG_pusherror(L, "stack overflow");
              lua_error(L);
            }
LABEL_97:
            v55 = *(_QWORD *)(L + 96);
            *(double *)v55 = v54;
            *(_DWORD *)(v55 + 12) = 3;
            *(_QWORD *)(L + 96) += 16LL;
            goto LABEL_160;
          case 71LL:
            v74 = *(_QWORD *)(v10 + 184);
            v132.m128i_i64[0] = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v74 + 24LL))(v74, &v132, v118);
            v75 = (_OWORD *)(v132.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL);
            if ( (v132.m128i_i64[0] & 0xFFFFFFFFFFFFFFFCuLL) != 0 )
            {
              v77 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v77 = *v75;
              v77[1] = v75[1];
              v77[2] = v75[2];
            }
            else
            {
              v76 = (_OWORD *)lua_newuserdatatagged(L, 48, 4);
              *v76 = 0;
              v76[1] = 0;
              v76[2] = 0;
            }
            v64 = "CFrame";
            goto LABEL_110;
          case 92LL:
            v98 = *(_QWORD *)(v10 + 184);
            v138 = 0;
            v139 = 0;
            *(_QWORD *)&v140 = 0;
            (*(void (**)(__int64, __m128i *, __int64))(*(_QWORD *)v98 + 24LL))(v98, &v138, v118);
            v99 = v138;
            v100 = v139;
            v101 = v140;
            v102 = lua_newuserdatatagged(L, 8, 53);
            *(__m128i *)v102 = v99;
            *(_OWORD *)(v102 + 16) = v100;
            *(_QWORD *)(v102 + 32) = v101;
            v64 = "Content";
LABEL_110:
            lua_getfield(L, 4294957296LL, v64);
            lua_setmetatable(L, 4294967294LL);
            break;
          default:
            abort();
        }
        goto LABEL_160;
      }
LABEL_134:
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v103 = *(_QWORD *)(L + 16);
      v31 = *(_DWORD *)(v103 + 64);
      if ( v103 != 0 && (*(_BYTE *)(v103 + 56) & 0x40) != 0 )
      {
        v32 = 1;
        v104 = 0x203FFFFFFFFFFF7FLL;
      }
      else
      {
        v32 = 0;
        v104 = 0x203FFFFFFFFFFF3FLL;
      }
      *(_DWORD *)(v103 + 64) = 8;
      *(_QWORD *)(v103 + 56) = v104;
      v105 = qword_18099F098(*(_QWORD *)qword_18099F080);
      if ( v105 != 0 )
      {
        *(_DWORD *)v105 = 8;
        *(_QWORD *)(v105 + 40) = v104;
      }
      v106 = v132.m128i_i64[0];
      v36 = v132.m128i_i64[0] + 208;
      v132.m128i_i64[0] = v36;
      if ( _Mtx_lock((_Mtx_t)v36) != 0 )
        goto LABEL_169;
      v18 = *(_DWORD *)(v36 + 76);
      if ( v18 == 0x7FFFFFFF )
        goto LABEL_167;
      v107 = (_QWORD *)sub_180376F40(v106 + 144, v128, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v107 + 24LL, v129, &v135) + 48LL) = 1;
      _Mtx_unlock((_Mtx_t)v36);
      lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v108 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v108 + 48);
        *(_QWORD *)(v108 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
LABEL_175:
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v109 = *(_OWORD **)(L + 88);
      v110 = *(_OWORD **)(L + 96);
      if ( v109 >= v110 )
        v109 = (_OWORD *)qword_180999D30;
      *v110 = *v109;
      *(_QWORD *)(L + 96) += 16LL;
      v111 = &v135;
      if ( v137 > 0xF )
        v111 = (__int128 *)v135;
      lua_pushlstring(L, v111, v136);
      if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
      {
        LOBYTE(v113) = 1;
        sub_1803B6D20(v112, L, v31, v113, v32);
        *(_QWORD *)(L + 96) -= 16LL;
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_175;
        }
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
        *(_QWORD *)(L + 96) += 16LL;
      }
      v36 = v106 + 208;
      v132.m128i_i64[0] = v106 + 208;
      if ( _Mtx_lock((_Mtx_t)(v106 + 208)) != 0 )
        goto LABEL_169;
      v18 = *(_DWORD *)(v106 + 284);
      if ( v18 == 0x7FFFFFFF )
      {
LABEL_167:
        v17 = (_DWORD *)(v36 + 76);
LABEL_168:
        *v17 = v18 - 1;
        std::_Throw_Cpp_error(6);
        __debugbreak();
      }
      v114 = (_QWORD *)sub_180376F40(v106 + 144, v130, &v118);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v114 + 24LL, v131, &v135) + 48LL) = v27;
    }
    _Mtx_unlock((_Mtx_t)v36);
    LOBYTE(v115) = 1;
    sub_1803B6D20(v116, L, v31, v115, v32);
LABEL_160:
    luaV_settable(L, *(_QWORD *)(L + 96) - 48LL, *(_QWORD *)(L + 96) - 32LL);
    *(_QWORD *)(L + 96) -= 32LL;
LABEL_161:
    sub_18025EA80(&v135);
    if ( v11 != nullptr && _InterlockedExchangeAdd(v11 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v11)(v11);
      if ( _InterlockedExchangeAdd(v11 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v11 + 8LL))(v11);
    }
    v8 = v119 + 2;
    v119 = v8;
  }
  return 1;
}

int getrendersteppedlist(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  __int64 ***v8;
  __int64 *v9;
  _QWORD *v10;
  _QWORD *v11;
  __int64 v12;
  __int64 v13;
  int v14;
  __int64 v15;
  unsigned __int64 v16;
  unsigned __int64 v17;
  _QWORD *v18;
  __int64 v19;
  unsigned __int64 v20;
  __int64 v21;
  __int64 v22;
  __int64 v23;
  _DWORD *v24;
  unsigned __int64 v25;
  unsigned __int64 v26;
  unsigned __int64 v27;
  __int64 v28;
  _QWORD *v29;
  unsigned __int64 v30;
  __int64 v31;
  __int64 **v32;
  __int64 *j;
  __int64 *k;
  const char *v36;
  unsigned int v37;
  _QWORD *i;

  lua_createtable(L, 0, 0);
  lua_getfield(L, 4294957294LL, "game");
  lua_getfield(L, 0xFFFFFFFFLL, "GetService");
  v2 = *(_QWORD *)(L + 96) - 16LL;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 7 )
  {
    sub_1802B2680(L, 4294967293LL);
    luaL_errorL(L, "'game:GetService' is not a function");
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v3 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_83:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushlstring(L, "RunService", 10);
  if ( (unsigned int)sub_1802B3EA0(L, 2, 1) != 0 )
  {
    v36 = (const char *)lua_tolstring(L, 0xFFFFFFFFLL, 0);
    luaL_errorL(L, "Failed to call 'game:GetService(\"RunService\")': %s", v36);
  }
  v4 = *(_QWORD *)(L + 96);
  v5 = *(_DWORD *)(v4 - 4);
  if ( v5 == 8 )
  {
    v6 = (__int64 *)(*(_QWORD *)(v4 - 16) + 16LL);
  }
  else if ( v5 == 2 )
  {
    v6 = *(__int64 **)(v4 - 16);
  }
  else
  {
    v6 = nullptr;
  }
  v7 = *v6;
  *(_QWORD *)(L + 96) = v4 - 32;
  v8 = (__int64 ***)(v7 + 272);
  if ( v8 == nullptr )
    luaL_errorL(L, "cannot find renderSteppedEarlyCallbackMap");
  v37 = 1;
  v9 = **v8;
  while ( *((_BYTE *)v9 + 25) == 0 )
  {
    v10 = (_QWORD *)v9[6];
    v11 = (_QWORD *)v9[5];
    for ( i = v10; v11 != v10; v11 += 10 )
    {
      v12 = v11[6];
      if ( v12 != 0 && *(_QWORD *)(v12 + 40) != 0 )
      {
        lua_createtable(L, 0, 0);
        v13 = (__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4;
        lua_pushlstring(L, "Priority", 8);
        v14 = *((_DWORD *)v9 + 8);
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_83;
        }
        v15 = *(_QWORD *)(L + 96);
        *(_DWORD *)(v15 + 12) = 3;
        *(double *)v15 = (double)v14;
        v16 = *(_QWORD *)(L + 96) + 16LL;
        *(_QWORD *)(L + 96) = v16;
        if ( (int)v13 <= 0 )
        {
          v17 = (int)v13 <= -10000 ? index2addr(L, (unsigned int)v13) : v16 + 16LL * (int)v13;
        }
        else
        {
          v17 = 16LL * ((int)v13 - 1) + *(_QWORD *)(L + 88);
          if ( v17 >= v16 )
            v17 = qword_180999D30;
        }
        luaV_settable(L, v17, *(_QWORD *)(L + 96) - 32LL);
        *(_QWORD *)(L + 96) -= 32LL;
        lua_pushlstring(L, "Name", 4);
        v18 = v11;
        if ( v11[3] > 0xFu )
          v18 = (_QWORD *)*v11;
        if ( v18 != nullptr )
        {
          v19 = -1;
          do
            ++v19;
          while ( *((_BYTE *)v18 + v19) != 0 );
          lua_pushlstring(L, v18, v19);
        }
        else
        {
          lua_pushnil(L);
        }
        if ( (int)v13 <= 0 )
        {
          v20 = (int)v13 <= -10000 ? index2addr(L, (unsigned int)v13) : *(_QWORD *)(L + 96) + 16LL * (int)v13;
        }
        else
        {
          v20 = 16LL * ((int)v13 - 1) + *(_QWORD *)(L + 88);
          if ( v20 >= *(_QWORD *)(L + 96) )
            v20 = qword_180999D30;
        }
        luaV_settable(L, v20, *(_QWORD *)(L + 96) - 32LL);
        *(_QWORD *)(L + 96) -= 32LL;
        v21 = *(_QWORD *)(v12 + 40);
        v22 = *(_QWORD *)(*(_QWORD *)(L + 72) + 112LL);
        v23 = *(_QWORD *)(*(_QWORD *)(v21 + 72) + 112LL);
        lua_pushlstring(L, "Foreign", 7);
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_83;
        }
        v24 = *(_DWORD **)(L + 96);
        *v24 = v23 != v22;
        v24[3] = 1;
        v25 = *(_QWORD *)(L + 96) + 16LL;
        *(_QWORD *)(L + 96) = v25;
        if ( (int)v13 <= 0 )
        {
          if ( (int)v13 <= -10000 )
            v26 = index2addr(L, (unsigned int)v13);
          else
            v26 = v25 + 16LL * (int)v13;
        }
        else
        {
          v26 = 16LL * ((int)v13 - 1) + *(_QWORD *)(L + 88);
          if ( v26 >= v25 )
            v26 = qword_180999D30;
        }
        luaV_settable(L, v26, *(_QWORD *)(L + 96) - 32LL);
        *(_QWORD *)(L + 96) -= 32LL;
        lua_pushlstring(L, "Thread", 6);
        lua_pushthread(v21);
        sub_1802B2350(v21, L, 1);
        if ( (int)v13 <= 0 )
        {
          if ( (int)v13 <= -10000 )
            v27 = index2addr(L, (unsigned int)v13);
          else
            v27 = *(_QWORD *)(L + 96) + 16LL * (int)v13;
        }
        else
        {
          v27 = 16LL * ((int)v13 - 1) + *(_QWORD *)(L + 88);
          if ( v27 >= *(_QWORD *)(L + 96) )
            v27 = qword_180999D30;
        }
        luaV_settable(L, v27, *(_QWORD *)(L + 96) - 32LL);
        *(_QWORD *)(L + 96) -= 32LL;
        lua_pushlstring(L, "Function", 8);
        if ( (*(_BYTE *)v21 & 4) != 0 )
        {
          v28 = *(_QWORD *)(v21 + 72);
          *(_BYTE *)v21 &= ~4u;
          *(_QWORD *)(v21 + 8) = *(_QWORD *)(v28 + 48);
          *(_QWORD *)(v28 + 48) = v21;
        }
        if ( (unsigned __int64)(*(_QWORD *)(v21 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v21 + 56) + 16LL)
          && (unsigned int)luaD_checkstack(v21, 1) == 0 )
        {
          luaG_pusherror(v21, "stack overflow");
          lua_error(v21);
        }
        v29 = (_QWORD *)index2addr(v21, 4294957296LL);
        *(_OWORD *)*(_QWORD *)(v21 + 96) = *(_OWORD *)sub_1802CE710(*v29);
        *(_QWORD *)(v21 + 96) += 16LL;
        sub_1802B2350(v21, L, 1);
        if ( (int)v13 <= 0 )
        {
          if ( (int)v13 <= -10000 )
            v30 = index2addr(L, (unsigned int)v13);
          else
            v30 = *(_QWORD *)(L + 96) + 16LL * (int)v13;
        }
        else
        {
          v30 = 16LL * ((int)v13 - 1) + *(_QWORD *)(L + 88);
          if ( v30 >= *(_QWORD *)(L + 96) )
            v30 = qword_180999D30;
        }
        luaV_settable(L, v30, *(_QWORD *)(L + 96) - 32LL);
        *(_QWORD *)(L + 96) -= 32LL;
        v31 = v37++;
        sub_1802B3BD0(L, 1, v31);
        v10 = i;
      }
    }
    v32 = (__int64 **)v9[2];
    if ( *((_BYTE *)v32 + 25) != 0 )
    {
      for ( j = (__int64 *)v9[1]; *((_BYTE *)j + 25) == 0; j = (__int64 *)j[1] )
      {
        if ( v9 != (__int64 *)j[2] )
          break;
        v9 = j;
      }
      v9 = j;
    }
    else
    {
      v9 = (__int64 *)v9[2];
      for ( k = *v32; *((_BYTE *)k + 25) == 0; k = (__int64 *)*k )
        v9 = k;
    }
  }
  return 1;
}

int isnetworkowner(lua_State *L)
{
  unsigned __int64 v5;
  _DWORD *v6;
  unsigned __int64 v7;
  int v8;
  __int64 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  int v13;
  __int64 v14;
  __int64 v15;
  int *v16;
  int v18;

  v5 = L[11];
  v6 = (_DWORD *)v5;
  v7 = L[12];
  if ( v5 >= v7 )
    v6 = (_DWORD *)qword_180999D30;
  if ( v6[3] != 8 || *(_BYTE *)(*(_QWORD *)v6 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v5 >= v7 )
    v5 = qword_180999D30;
  v8 = *(_DWORD *)(v5 + 12);
  if ( v8 == 8 )
  {
    v9 = *(_QWORD *)v5 + 16LL;
  }
  else if ( v8 == 2 )
  {
    v9 = *(_QWORD *)v5;
  }
  else
  {
    v9 = 0;
  }
  v10 = *(_QWORD *)v9;
  v11 = *(_QWORD *)(*(_QWORD *)v9 + 24LL);
  if ( *(_WORD *)(v11 + 448) != 488 )
  {
    v12 = *(_QWORD *)(v11 + 440);
    if ( v12 == 0 || (unsigned __int8)sub_18032AA10(v12, v7, qword_180999D30, a4) == 0 )
      luaL_errorL(L, "excepted basepart");
  }
  qword_18099CE88(&v18, v10);
  v13 = 0;
  if ( v18 != -1 && v18 != 2 )
  {
    v14 = *(_QWORD *)(v10 + 376);
    if ( v14 != 0 )
    {
      v15 = 600;
      if ( *(_BYTE *)qword_18099CDC0 != 1 )
        v15 = 476;
      if ( v18 == *(_DWORD *)(v15 + v14) )
        v13 = 1;
    }
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v16 = (int *)L[12];
  *v16 = v13;
  v16[3] = 1;
  L[12] += 16LL;
  return 1;
}

int isscriptable(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 v6;
  int v7;
  int v8;
  __int64 *v9;
  __int64 v10;
  __int64 v11;
  unsigned __int64 v12;
  unsigned __int64 v13;
  __int64 v14;
  int v15;
  __int64 v16;
  unsigned int v17;
  unsigned int v18;
  unsigned int v19;
  int v20;
  __int64 v21;
  _DWORD *v22;
  int v23;
  __int64 v24;
  __int64 v25;
  void *v26;
  struct _Mtx_internal_imp_t *v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  __int64 v32;
  __int128 *v33;
  unsigned __int64 i;
  __int64 v35;
  char v36;
  _DWORD *v37;
  __int64 v39;
  _QWORD v40[2];
  __int128 v41;
  unsigned __int64 v42;
  unsigned __int64 v43;

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
  {
    v5 = (_DWORD *)v2;
    if ( v2 >= v3 )
      v5 = (_DWORD *)qword_180999D30;
    if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 67 )
      luaL_typeerrorL(L, 1, "Instance or Object");
  }
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 5 )
    tag_error(L, 2, 5);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v7 = *(_DWORD *)(v2 + 12);
  v8 = 0;
  if ( v7 == 8 )
  {
    v9 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v7 == 2 )
  {
    v9 = *(__int64 **)v2;
  }
  else
  {
    v9 = nullptr;
  }
  v10 = *v9;
  v39 = *v9;
  v40[0] = 0;
  v11 = lua_tolstring(L, 2, v40);
  v41 = 0;
  v42 = 0;
  v43 = 0;
  sub_18025BD60(&v41);
  v12 = qword_18099D0D8(v11, v40[0]);
  v13 = v12;
  if ( v12 != 0 )
  {
    v14 = *(_QWORD *)(v10 + 24);
    v15 = *(_DWORD *)(v14 + 516);
    v16 = *(unsigned int *)(v14 + 512);
    v17 = (-1640531535 * (unsigned int)(v12 >> 3)) >> (32 - v15);
    v18 = (-1640531535 * (unsigned int)(v12 >> 3)) << v15;
    v19 = v17 & 0xFFFFFFF0;
LABEL_22:
    v20 = 0;
    while ( 1 )
    {
      v21 = *(unsigned int *)(*(_QWORD *)(v14 + 496)
                            + 4LL
                            * (v19
                             + (((_BYTE)v17 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v20)))
                              & 0xF)));
      if ( (_DWORD)v21 == -1 )
        break;
      if ( ((v18 ^ (unsigned int)v21) & ~(_DWORD)v16) == 0 )
      {
        v22 = (_DWORD *)(*(_QWORD *)(v14 + 504) + 16 * (v16 & v21));
        if ( v13 == *(_QWORD *)(*(_QWORD *)v22 + 8LL) )
        {
          v23 = v22[2];
          v24 = *(_QWORD *)v22;
          goto LABEL_30;
        }
      }
      if ( (unsigned int)++v20 >= 0x10 )
      {
        v19 = (v19 + 16) & ((1 << v15) - 1);
        goto LABEL_22;
      }
    }
    v24 = 0;
    v23 = 5;
LABEL_30:
    if ( v23 == 0 )
    {
      v25 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v26 = operator new(0x4C0u);
        v40[0] = v26;
        memset(v26, 0, 0x4C0u);
        memset(v26, 0, 0x4C0u);
        v25 = sub_180319940(v26);
        qword_18099F340 = v25;
      }
      v27 = (struct _Mtx_internal_imp_t *)(v25 + 208);
      if ( _Mtx_lock((_Mtx_t)(v25 + 208)) != 0 )
      {
        std::_Throw_Cpp_error(5);
        __debugbreak();
      }
      if ( *(_DWORD *)(v25 + 284) == 0x7FFFFFFF )
      {
        *(_DWORD *)(v25 + 284) = 2147483646;
        std::_Throw_Cpp_error(6);
        __debugbreak();
      }
      v28 = 0xCBF29CE484222325uLL;
      v29 = *(_QWORD *)(v25 + 168);
      v30 = *(_QWORD *)(v29
                      + 16
                      * (*(_QWORD *)(v25 + 192)
                       & (0x100000001B3LL
                        * (HIBYTE(v39)
                         ^ (0x100000001B3LL
                          * (BYTE6(v39)
                           ^ (0x100000001B3LL
                            * (BYTE5(v39)
                             ^ (0x100000001B3LL
                              * (BYTE4(v39)
                               ^ (0x100000001B3LL
                                * (BYTE3(v39)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(v39)
                                   ^ (0x100000001B3LL
                                    * (BYTE1(v39) ^ (0x100000001B3LL * ((unsigned __int8)v10 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      v31 = *(_QWORD *)(v25 + 152);
      if ( v30 != v31 )
      {
        if ( v10 == *(_QWORD *)(v30 + 16) )
          goto LABEL_43;
        while ( v30 != *(_QWORD *)(v29
                                 + 16
                                 * (*(_QWORD *)(v25 + 192)
                                  & (0x100000001B3LL
                                   * (HIBYTE(v39)
                                    ^ (0x100000001B3LL
                                     * (BYTE6(v39)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(v39)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(v39)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(v39)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(v39)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(v39)
                                                ^ (0x100000001B3LL * ((unsigned __int8)v10 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v30 = *(_QWORD *)(v30 + 8);
          if ( v10 == *(_QWORD *)(v30 + 16) )
            goto LABEL_43;
        }
      }
      v30 = 0;
LABEL_43:
      if ( v30 == 0 || v30 == v31 )
        goto LABEL_52;
      v32 = v30 + 24;
      v33 = &v41;
      if ( v43 > 0xF )
        v33 = (__int128 *)v41;
      for ( i = 0; i < v42; ++i )
        v28 = 0x100000001B3LL * (*((unsigned __int8 *)v33 + i) ^ (unsigned __int64)v28);
      v35 = *(_QWORD *)(sub_1802611C0(v32, v40, &v41) + 8);
      if ( v35 == 0 || v35 == *(_QWORD *)(v32 + 8) )
LABEL_52:
        v36 = (*(_DWORD *)(v24 + 180) & 0x10) != 0;
      else
        v36 = *(_BYTE *)(v35 + 48);
      _Mtx_unlock(v27);
      if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v37 = (_DWORD *)L[12];
      LOBYTE(v8) = v36 != 0;
      *v37 = v8;
      v37[3] = 1;
      L[12] += 16LL;
      sub_18025EA80(&v41);
      return 1;
    }
  }
  luaL_argerrorL(L, 1, "invalid property");
}

int printuserdatatag(lua_State *L)
{
  void *v1;
  _DWORD *v3;
  __int64 v4;
  __int64 v5;
  _BYTE v7[40];

  v1 = (void *)qword_18099F330;
  if ( qword_18099F330 == 0 )
  {
    v1 = operator new(1u);
    qword_18099F330 = (__int64)v1;
  }
  v3 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v3 >= *(_QWORD *)(L + 96) )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] == 8 )
    v4 = *(unsigned __int8 *)(*(_QWORD *)v3 + 3LL);
  else
    v4 = 0xFFFFFFFFLL;
  v5 = sub_180286F20(v7, v4);
  sub_180317290(v1, v5);
  return 0;
}

int sethiddenproperty(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 v6;
  __int64 v7;
  int v8;
  int v9;
  __int64 *v10;
  __int64 v11;
  unsigned __int64 v12;
  unsigned __int64 v13;
  __int64 v14;
  int v15;
  __int64 v16;
  unsigned __int64 v17;
  unsigned int v18;
  unsigned int v19;
  int v20;
  __int64 v21;
  _DWORD *v22;
  int v23;
  __int64 v24;
  __int64 v25;
  _DWORD *v26;
  int v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  __int64 v32;
  __int128 *v33;
  unsigned __int64 i;
  __int64 v35;
  __int64 v36;
  __int64 v37;
  _QWORD *v38;
  __int64 v39;
  _OWORD *v40;
  _OWORD *v41;
  _QWORD *v42;
  int v43;
  int v44;
  _DWORD *v45;
  __int64 v47;
  _QWORD v48[2];
  __int64 v49;
  _BYTE v50[16];
  _BYTE v51[16];
  __int128 v52;
  unsigned __int64 v53;
  unsigned __int64 v54;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
  {
    v5 = (_DWORD *)v2;
    if ( v2 >= v3 )
      v5 = (_DWORD *)qword_180999D30;
    if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 67 )
      luaL_typeerrorL(L, 1, "Instance or Object");
  }
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 5 )
LABEL_79:
    tag_error(L, 2, 5);
  v7 = v2 + 32;
  if ( v2 + 32 >= v3 )
    v7 = qword_180999D30;
  if ( v7 == qword_180999D30 || *(_DWORD *)(v7 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 3);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v8 = *(_DWORD *)(v2 + 12);
  v9 = 0;
  if ( v8 == 8 )
  {
    v10 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v8 == 2 )
  {
    v10 = *(__int64 **)v2;
  }
  else
  {
    v10 = nullptr;
  }
  v47 = *v10;
  v48[0] = 0;
  v11 = lua_tolstring(L, 2, v48);
  v49 = v11;
  v52 = 0;
  v53 = 0;
  v54 = 0;
  sub_18025BD60(&v52);
  v12 = qword_18099D0D8(v11, v48[0]);
  v13 = v12;
  if ( v12 != 0 )
  {
    v14 = *(_QWORD *)(v47 + 24);
    v15 = *(_DWORD *)(v14 + 516);
    v16 = *(unsigned int *)(v14 + 512);
    v17 = (-1640531535 * (unsigned int)(v12 >> 3)) >> (32 - v15);
    v18 = (-1640531535 * (unsigned int)(v12 >> 3)) << v15;
    v19 = ((-1640531535 * (unsigned int)(v12 >> 3)) >> (32 - v15)) & 0xFFFFFFF0;
LABEL_26:
    v20 = 0;
    while ( 1 )
    {
      v21 = *(unsigned int *)(*(_QWORD *)(v14 + 496)
                            + 4LL
                            * (v19
                             + (((_BYTE)v17 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v20)))
                              & 0xF)));
      if ( (_DWORD)v21 == -1 )
        break;
      if ( ((v18 ^ (unsigned int)v21) & ~(_DWORD)v16) == 0 )
      {
        v22 = (_DWORD *)(*(_QWORD *)(v14 + 504) + 16 * (v16 & v21));
        if ( v13 == *(_QWORD *)(*(_QWORD *)v22 + 8LL) )
        {
          v23 = v22[2];
          v24 = *(_QWORD *)v22;
          goto LABEL_34;
        }
      }
      if ( (unsigned int)++v20 >= 0x10 )
      {
        v19 = (v19 + 16) & ((1 << v15) - 1);
        goto LABEL_26;
      }
    }
    v24 = 0;
    v23 = 5;
LABEL_34:
    if ( v23 == 0 )
    {
      v25 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v17 = (unsigned __int64)operator new(0x4C0u);
        v48[0] = v17;
        memset((void *)v17, 0, 0x4C0u);
        memset((void *)v17, 0, 0x4C0u);
        v25 = sub_180319940(v17);
        qword_18099F340 = v25;
      }
      if ( _Mtx_lock((_Mtx_t)(v25 + 208)) != 0 )
      {
LABEL_78:
        std::_Throw_Cpp_error(5);
        goto LABEL_79;
      }
      v26 = (_DWORD *)(v25 + 284);
      v27 = *(_DWORD *)(v25 + 284);
      if ( v27 == 0x7FFFFFFF )
      {
LABEL_74:
        *v26 = v27 - 1;
        std::_Throw_Cpp_error(6);
        goto LABEL_75;
      }
      v28 = 0xCBF29CE484222325uLL;
      v29 = *(_QWORD *)(v25 + 168);
      v30 = *(_QWORD *)(v29
                      + 16
                      * (*(_QWORD *)(v25 + 192)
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
                                    * (BYTE1(v47) ^ (0x100000001B3LL * ((unsigned __int8)v47 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      v31 = *(_QWORD *)(v25 + 152);
      if ( v30 == v31 )
        goto LABEL_44;
      if ( v47 != *(_QWORD *)(v30 + 16) )
      {
        while ( v30 != *(_QWORD *)(v29
                                 + 16
                                 * (*(_QWORD *)(v25 + 192)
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
                                                ^ (0x100000001B3LL * ((unsigned __int8)v47 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v30 = *(_QWORD *)(v30 + 8);
          if ( v47 == *(_QWORD *)(v30 + 16) )
            goto LABEL_45;
        }
LABEL_44:
        v30 = 0;
      }
LABEL_45:
      if ( v30 == 0 || v30 == v31 )
        goto LABEL_54;
      v32 = v30 + 24;
      v33 = &v52;
      if ( v54 > 0xF )
        v33 = (__int128 *)v52;
      for ( i = 0; i < v53; ++i )
        v28 = 0x100000001B3LL * (*((unsigned __int8 *)v33 + i) ^ (unsigned __int64)v28);
      v14 = *(_QWORD *)(sub_1802611C0(v32, v48, &v52) + 8);
      if ( v14 == 0 || v14 == *(_QWORD *)(v32 + 8) )
LABEL_54:
        LOBYTE(v14) = (*(_DWORD *)(v24 + 180) & 0x10) != 0;
      else
        LOBYTE(v14) = *(_BYTE *)(v14 + 48);
      _Mtx_unlock((_Mtx_t)(v25 + 208));
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v35 = *(_QWORD *)(L + 16);
      v15 = *(_DWORD *)(v35 + 64);
      if ( v35 != 0 && (*(_BYTE *)(v35 + 56) & 0x40) != 0 )
      {
        LOBYTE(v24) = 1;
        v36 = 0x203FFFFFFFFFFF7FLL;
      }
      else
      {
        LOBYTE(v24) = 0;
        v36 = 0x203FFFFFFFFFFF3FLL;
      }
      *(_DWORD *)(v35 + 64) = 8;
      *(_QWORD *)(v35 + 56) = v36;
      v37 = qword_18099F098(*(_QWORD *)qword_18099F080);
      if ( v37 != 0 )
      {
        *(_DWORD *)v37 = 8;
        *(_QWORD *)(v37 + 40) = v36;
      }
      v17 = v25 + 208;
      v48[0] = v25 + 208;
      if ( _Mtx_lock((_Mtx_t)(v25 + 208)) != 0 )
        goto LABEL_78;
      v27 = *(_DWORD *)(v25 + 284);
      if ( v27 == 0x7FFFFFFF )
      {
LABEL_73:
        v26 = (_DWORD *)(v17 + 76);
        goto LABEL_74;
      }
      v38 = (_QWORD *)sub_180376F40(v25 + 144, v50, &v47);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v38 + 24LL, v51, &v52) + 48LL) = 1;
      _Mtx_unlock((_Mtx_t)(v25 + 208));
      lua_pushcclosurek(L, (unsigned int)sub_180372A90, 0, 0, 0);
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v39 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v39 + 48);
        *(_QWORD *)(v39 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
LABEL_81:
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v40 = (_OWORD *)(*(_QWORD *)(L + 88) + 32LL);
      v41 = *(_OWORD **)(L + 96);
      if ( v40 >= v41 )
        v40 = (_OWORD *)qword_180999D30;
      *v41 = *v40;
      *(_QWORD *)(L + 96) += 16LL;
      lua_setfield(L, 1, v49);
      v17 = v25 + 208;
      v49 = v25 + 208;
      if ( _Mtx_lock((_Mtx_t)(v25 + 208)) != 0 )
        goto LABEL_78;
      v27 = *(_DWORD *)(v25 + 284);
      if ( v27 == 0x7FFFFFFF )
        goto LABEL_73;
LABEL_75:
      v42 = (_QWORD *)sub_180376F40(v25 + 144, v51, &v47);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v42 + 24LL, v50, &v52) + 48LL) = v14;
      _Mtx_unlock((_Mtx_t)v17);
      LOBYTE(v43) = 1;
      sub_1803B6D20(v44, L, v15, v43, v24);
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_81;
      }
      v45 = *(_DWORD **)(L + 96);
      LOBYTE(v9) = (_BYTE)v14 == 0;
      *v45 = v9;
      v45[3] = 1;
      *(_QWORD *)(L + 96) += 16LL;
      sub_18025EA80(&v52);
      return 1;
    }
  }
  luaL_argerrorL(L, 1, "invalid property");
}

int setidentity(lua_State *L)
{
  int v2;
  int v3;
  __int64 v4;
  char v5;

  v2 = luaL_checkinteger(L, 1);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v4 = *(_QWORD *)(L + 16);
  v5 = v4 != 0 && (*(_BYTE *)(v4 + 56) & 0x40) != 0;
  LOBYTE(v3) = 1;
  sub_1803B6D20(v4, L, v2, v3, v5);
  return 0;
}

int setscriptable(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 v6;
  __int64 v7;
  int v8;
  int v9;
  __int64 *v10;
  __int64 v11;
  void *v12;
  _DWORD *v13;
  int v14;
  unsigned __int64 v15;
  unsigned __int64 v16;
  __int64 v17;
  int v18;
  __int64 v19;
  unsigned int v20;
  unsigned int v21;
  unsigned int v22;
  int v23;
  __int64 v24;
  _DWORD *v25;
  int v26;
  __int64 v27;
  __int64 v28;
  void *v29;
  struct _Mtx_internal_imp_t *v30;
  __int64 v31;
  __int64 v32;
  __int64 v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  __int128 *v37;
  unsigned __int64 i;
  __int64 v39;
  char v40;
  _QWORD *v41;
  _DWORD *v42;
  bool v44;
  __int64 v45;
  void *v46;
  _BYTE v47[16];
  char v48[16];
  __int128 v49;
  unsigned __int64 v50;
  unsigned __int64 v51;

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
  {
    v5 = (_DWORD *)v2;
    if ( v2 >= v3 )
      v5 = (_DWORD *)qword_180999D30;
    if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 67 )
      luaL_typeerrorL(L, 1, "Instance or Object");
  }
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 5 )
    tag_error(L, 2, 5);
  v7 = v2 + 32;
  if ( v2 + 32 >= v3 )
    v7 = qword_180999D30;
  if ( v7 == qword_180999D30 || *(_DWORD *)(v7 + 12) != 1 )
    tag_error(L, 3, 1);
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v8 = *(_DWORD *)(v2 + 12);
  v9 = 0;
  if ( v8 == 8 )
  {
    v10 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v8 == 2 )
  {
    v10 = *(__int64 **)v2;
  }
  else
  {
    v10 = nullptr;
  }
  v45 = *v10;
  v46 = nullptr;
  v11 = lua_tolstring(L, 2, &v46);
  v49 = 0;
  v50 = 0;
  v51 = 0;
  v12 = v46;
  sub_18025BD60(&v49);
  v13 = (_DWORD *)(L[11] + 32LL);
  if ( (unsigned __int64)v13 >= L[12] )
    v13 = (_DWORD *)qword_180999D30;
  v14 = v13[3];
  v44 = v14 != 0 && (v14 != 1 || *v13 != 0);
  v15 = qword_18099D0D8(v11, v12);
  v16 = v15;
  if ( v15 != 0 )
  {
    v17 = *(_QWORD *)(v45 + 24);
    v18 = *(_DWORD *)(v17 + 516);
    v19 = *(unsigned int *)(v17 + 512);
    v20 = (-1640531535 * (unsigned int)(v15 >> 3)) >> (32 - v18);
    v21 = (-1640531535 * (unsigned int)(v15 >> 3)) << v18;
    v22 = v20 & 0xFFFFFFF0;
LABEL_33:
    v23 = 0;
    while ( 1 )
    {
      v24 = *(unsigned int *)(*(_QWORD *)(v17 + 496)
                            + 4LL
                            * (v22
                             + (((_BYTE)v20 + (unsigned __int8)(0x4D72EB980136AF5CuLL >> (4 * (unsigned __int8)v23)))
                              & 0xF)));
      if ( (_DWORD)v24 == -1 )
        break;
      if ( ((v21 ^ (unsigned int)v24) & ~(_DWORD)v19) == 0 )
      {
        v25 = (_DWORD *)(*(_QWORD *)(v17 + 504) + 16 * (v19 & v24));
        if ( v16 == *(_QWORD *)(*(_QWORD *)v25 + 8LL) )
        {
          v26 = v25[2];
          v27 = *(_QWORD *)v25;
          goto LABEL_41;
        }
      }
      if ( (unsigned int)++v23 >= 0x10 )
      {
        v22 = (v22 + 16) & ((1 << v18) - 1);
        goto LABEL_33;
      }
    }
    v27 = 0;
    v26 = 5;
LABEL_41:
    if ( v26 == 0 )
    {
      v28 = qword_18099F340;
      if ( qword_18099F340 == 0 )
      {
        v29 = operator new(0x4C0u);
        v46 = v29;
        memset(v29, 0, 0x4C0u);
        memset(v29, 0, 0x4C0u);
        v28 = sub_180319940(v29);
        qword_18099F340 = v28;
      }
      v30 = (struct _Mtx_internal_imp_t *)(v28 + 208);
      v46 = (void *)(v28 + 208);
      if ( _Mtx_lock((_Mtx_t)(v28 + 208)) != 0 )
      {
        std::_Throw_Cpp_error(5);
        __debugbreak();
      }
      if ( *(_DWORD *)(v28 + 284) == 0x7FFFFFFF )
      {
        *(_DWORD *)(v28 + 284) = 2147483646;
        std::_Throw_Cpp_error(6);
      }
      v31 = v28 + 144;
      v32 = 0xCBF29CE484222325uLL;
      v33 = *(_QWORD *)(v28 + 168);
      v34 = *(_QWORD *)(v33
                      + 16
                      * (*(_QWORD *)(v28 + 192)
                       & (0x100000001B3LL
                        * (HIBYTE(v45)
                         ^ (0x100000001B3LL
                          * (BYTE6(v45)
                           ^ (0x100000001B3LL
                            * (BYTE5(v45)
                             ^ (0x100000001B3LL
                              * (BYTE4(v45)
                               ^ (0x100000001B3LL
                                * (BYTE3(v45)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(v45)
                                   ^ (0x100000001B3LL
                                    * (BYTE1(v45) ^ (0x100000001B3LL * ((unsigned __int8)v45 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      v35 = *(_QWORD *)(v28 + 152);
      if ( v34 != v35 )
      {
        if ( v45 == *(_QWORD *)(v34 + 16) )
          goto LABEL_54;
        while ( v34 != *(_QWORD *)(v33
                                 + 16
                                 * (*(_QWORD *)(v28 + 192)
                                  & (0x100000001B3LL
                                   * (HIBYTE(v45)
                                    ^ (0x100000001B3LL
                                     * (BYTE6(v45)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(v45)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(v45)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(v45)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(v45)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(v45)
                                                ^ (0x100000001B3LL * ((unsigned __int8)v45 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v34 = *(_QWORD *)(v34 + 8);
          if ( v45 == *(_QWORD *)(v34 + 16) )
            goto LABEL_54;
        }
      }
      v34 = 0;
LABEL_54:
      if ( v34 == 0 || v34 == v35 )
        goto LABEL_63;
      v36 = v34 + 24;
      v37 = &v49;
      if ( v51 > 0xF )
        v37 = (__int128 *)v49;
      for ( i = 0; i < v50; ++i )
        v32 = 0x100000001B3LL * (*((unsigned __int8 *)v37 + i) ^ (unsigned __int64)v32);
      v39 = *(_QWORD *)(sub_1802611C0(v36, v47, &v49) + 8);
      if ( v39 == 0 || v39 == *(_QWORD *)(v36 + 8) )
LABEL_63:
        v40 = (*(_DWORD *)(v27 + 180) & 0x10) != 0;
      else
        v40 = *(_BYTE *)(v39 + 48);
      v41 = (_QWORD *)sub_180376F40(v31, v47, &v45);
      *(_BYTE *)(*(_QWORD *)sub_180377250(*v41 + 24LL, v48, &v49) + 48LL) = v44;
      _Mtx_unlock(v30);
      if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      v42 = (_DWORD *)L[12];
      LOBYTE(v9) = v40 != 0;
      *v42 = v9;
      v42[3] = 1;
      L[12] += 16LL;
      sub_18025EA80(&v49);
      return 1;
    }
  }
  luaL_argerrorL(L, 1, "invalid property");
}

int getinstanceindex(lua_State *L);

