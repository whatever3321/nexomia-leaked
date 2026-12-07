#include <lua.h>

int get_current_actor(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  volatile signed __int32 *v4;
  _QWORD *v5;
  _QWORD *v6;
  __int64 v7;
  void (*v9)(_QWORD *, __m128i *);
  __int64 v10;
  __m128i v11;
  __int128 v12;

  v12 = 0;
  v2 = L[2];
  v3 = *(_QWORD *)(v2 + 32);
  if ( v3 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v3 + 8));
  *(_QWORD *)&v12 = *(_QWORD *)(v2 + 24);
  v4 = *(volatile signed __int32 **)(v2 + 32);
  *((_QWORD *)&v12 + 1) = v4;
  v5 = *(_QWORD **)(*(_QWORD *)(v12 + 40) + 424LL);
  v6 = (_QWORD *)*v5;
  if ( (_QWORD *)*v5 == v5 )
  {
LABEL_7:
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
    while ( 1 )
    {
      v7 = v6[2];
      if ( v6[3] == *(_QWORD *)(v12 + 32) || *(_QWORD *)(v7 + 96) != 0 )
        break;
      v6 = (_QWORD *)*v6;
      if ( v6 == v5 )
        goto LABEL_7;
    }
    v9 = (void (*)(_QWORD *, __m128i *))qword_18099CF98;
    v11 = 0;
    v10 = *(_QWORD *)(v7 + 16);
    if ( v10 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v10 + 8));
    v11 = *(__m128i *)(v7 + 8);
    v9(L, &v11);
  }
  if ( v4 != nullptr && _InterlockedExchangeAdd(v4 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v4)(v4);
    if ( _InterlockedExchangeAdd(v4 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v4 + 8LL))(v4);
  }
  return 1;
}

int getactorfromstate(lua_State *L)
{
  _DWORD *v2;
  int v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _QWORD *v9;
  _QWORD *v10;
  __int64 v11;
  __int64 v13;
  void (*v14)(_QWORD *, __m128i *);
  __int64 v15;
  volatile signed __int32 *v16;
  __m128i v17;

  v2 = (_DWORD *)L[11];
  if ( (unsigned __int64)v2 >= L[12] || v2 == (_DWORD *)qword_180999D30 || (v3 = v2[3]) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  if ( v3 == 9 )
  {
    v4 = *(_QWORD *)v2;
  }
  else
  {
    if ( v3 != 8
      || *(_BYTE *)(*(_QWORD *)v2 + 3LL) != 127
      || *(_BYTE *)((v5 = *(_QWORD *)(*(_QWORD *)v2 + 16LL)) + 8) != 4 )
    {
LABEL_36:
      luaL_errorL(L, "provide a valid thread type");
    }
    v4 = *(_QWORD *)(v5 + 32);
  }
  if ( v4 == 0 )
    goto LABEL_36;
  v6 = *(_QWORD *)(v4 + 16);
  v7 = *(_QWORD *)(v6 + 32);
  if ( v7 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v7 + 8));
  v8 = *(_QWORD *)(v6 + 24);
  v16 = *(volatile signed __int32 **)(v6 + 32);
  v9 = *(_QWORD **)(*(_QWORD *)(v8 + 40) + 424LL);
  v10 = (_QWORD *)*v9;
  if ( (_QWORD *)*v9 == v9 )
  {
LABEL_17:
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      *(_DWORD *)(L[12] + 12LL) = 0;
      L[12] += 16LL;
      if ( v16 != nullptr && _InterlockedExchangeAdd(v16 + 2, 0xFFFFFFFF) == 1 )
      {
        (**(void (***)(volatile signed __int32 *))v16)(v16);
        if ( _InterlockedExchangeAdd(v16 + 3, 0xFFFFFFFF) == 1 )
          (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v16 + 8LL))(v16);
      }
      return 1;
    }
    goto LABEL_38;
  }
  v11 = *(_QWORD *)(v8 + 32);
  while ( v10[3] != v11 )
  {
    v10 = (_QWORD *)*v10;
    if ( v10 == v9 )
      goto LABEL_17;
  }
  v13 = v10[2];
  if ( v13 == 0 || *(_QWORD *)(v13 + 96) == 0 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      *(_DWORD *)(L[12] + 12LL) = 0;
      L[12] += 16LL;
      goto LABEL_32;
    }
LABEL_38:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v14 = (void (*)(_QWORD *, __m128i *))qword_18099CF98;
  v17 = 0;
  v15 = *(_QWORD *)(v13 + 16);
  if ( v15 != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v15 + 8));
  v17 = *(__m128i *)(v13 + 8);
  v14(L, &v17);
LABEL_32:
  if ( v16 == nullptr )
    return 1;
  if ( _InterlockedExchangeAdd(v16 + 2, 0xFFFFFFFF) != 1 )
    return 1;
  (**(void (***)(volatile signed __int32 *))v16)(v16);
  if ( _InterlockedExchangeAdd(v16 + 3, 0xFFFFFFFF) != 1 )
    return 1;
  (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v16 + 8LL))(v16);
  return 1;
}

int getactors(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  _QWORD *v4;
  _QWORD **v5;
  _QWORD *i;
  _QWORD *v7;
  _QWORD *j;
  __int64 v9;
  void (*v10)(_QWORD *, __m128i *);
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  _BYTE *v17;
  __int64 v18;
  __m128i v20;
  __int128 v21;
  __int128 v22;
  __m128i v23;
  __int128 v24;

  lua_createtable(L, 0, 0);
  v2 = 1;
  v21 = 0;
  v22 = 0;
  v23 = 0;
  v24 = 0;
  v3 = *(_QWORD *)(*(_QWORD *)(L[2] + 24LL) + 40LL);
  LODWORD(v21) = *(_DWORD *)(v3 + 416);
  *(_QWORD *)&v22 = 0;
  v4 = operator new(0x20u);
  *v4 = v4;
  v4[1] = v4;
  *((_QWORD *)&v21 + 1) = v4;
  *((_QWORD *)&v22 + 1) = 0;
  v23 = 0;
  v24 = *(_OWORD *)(v3 + 464);
  sub_1802612F0((char *)&v22 + 8, (__int64)(*(_QWORD *)(v3 + 448) - *(_QWORD *)(v3 + 440)) >> 3, v4);
  v5 = *(_QWORD ***)(v3 + 424);
  for ( i = *v5; i != v5; i = (_QWORD *)*i )
    sub_1803709A0(&v21, &v20, i + 2);
  v7 = *((_QWORD **)&v21 + 1);
  for ( j = **((_QWORD ***)&v21 + 1); j != v7; j = (_QWORD *)*j )
  {
    v9 = j[2];
    if ( *(_QWORD *)(v9 + 96) != 0 )
    {
      v10 = (void (*)(_QWORD *, __m128i *))qword_18099CF98;
      v20 = 0;
      v11 = *(_QWORD *)(v9 + 16);
      if ( v11 != 0 )
        _InterlockedIncrement((volatile signed __int32 *)(v11 + 8));
      v20 = *(__m128i *)(v9 + 8);
      v10(L, &v20);
      v12 = v2++;
      v13 = L[12];
      v14 = *(_QWORD *)(v13 - 32);
      if ( *(_BYTE *)(v14 + 4) != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v14, v12) = *(_OWORD *)(v13 - 16);
      v15 = L[12];
      if ( *(int *)(v15 - 4) >= 5 )
      {
        v16 = *(_QWORD *)(v13 - 32);
        if ( (*(_BYTE *)v16 & 4) != 0 )
        {
          v17 = *(_BYTE **)(v15 - 16);
          if ( (*v17 & 3) != 0 )
          {
            v18 = L[9];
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
      L[12] -= 16LL;
    }
  }
  sub_18025B110((char *)&v22 + 8);
  sub_1802A5990((char *)&v21 + 8);
  return 1;
}

int getactorstates(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  __int64 v4;
  __int64 i;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  _BYTE *v11;
  __int64 v12;

  lua_createtable(L, 0, 0);
  v2 = 1;
  v3 = *(_QWORD *)(*(_QWORD *)(L[2] + 24LL) + 40LL);
  v4 = *(_QWORD *)(v3 + 392);
  for ( i = *(_QWORD *)(v3 + 400); v4 != i; v4 += 8 )
  {
    sub_1803ACD60(L);
    v6 = L[12];
    v7 = v2++;
    v8 = *(_QWORD *)(v6 - 32);
    if ( *(_BYTE *)(v8 + 4) != 0 )
      sub_1802C0D00(L);
    *(_OWORD *)sub_1802CED20(L, v8, v7) = *(_OWORD *)(v6 - 16);
    v9 = L[12];
    if ( *(int *)(v9 - 4) >= 5 )
    {
      v10 = *(_QWORD *)(v6 - 32);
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
  }
  return 1;
}

int getdeletedactors(lua_State *L)
{
  unsigned int v2;
  _QWORD *v3;
  _QWORD *i;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  _BYTE *v10;
  __int64 v11;

  lua_createtable(L, 0, 0);
  v2 = 1;
  v3 = *(_QWORD **)(*(_QWORD *)(*(_QWORD *)(L[2] + 24LL) + 40LL) + 424LL);
  for ( i = (_QWORD *)*v3; i != v3; i = (_QWORD *)*i )
  {
    if ( *(_QWORD *)(i[2] + 96LL) == 0 )
    {
      sub_1803ACD60(L);
      v5 = L[12];
      v6 = v2++;
      v7 = *(_QWORD *)(v5 - 32);
      if ( *(_BYTE *)(v7 + 4) != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v7, v6) = *(_OWORD *)(v5 - 16);
      v8 = L[12];
      if ( *(int *)(v8 - 4) >= 5 )
      {
        v9 = *(_QWORD *)(v5 - 32);
        if ( (*(_BYTE *)v9 & 4) != 0 )
        {
          v10 = *(_BYTE **)(v8 - 16);
          if ( (*v10 & 3) != 0 )
          {
            v11 = L[9];
            if ( *(_BYTE *)(v11 + 70) == 2 )
            {
              sub_1802C2780(v11, v10);
            }
            else
            {
              *(_BYTE *)v9 &= ~4u;
              *(_QWORD *)(v9 + 40) = *(_QWORD *)(v11 + 48);
              *(_QWORD *)(v11 + 48) = v9;
            }
          }
        }
      }
      L[12] -= 16LL;
    }
  }
  return 1;
}

int getgamestate(lua_State *L)
{
  void *v2;
  void *v3;

  if ( qword_18099F2F8 == 0 )
  {
    v2 = operator new(0x440u, 0x40u);
    v3 = v2;
    if ( v2 != nullptr )
    {
      memset(v2, 0, 0x440u);
      memset(v3, 0, 0x440u);
      v2 = (void *)sub_180303020(v3);
    }
    qword_18099F2F8 = (__int64)v2;
  }
  sub_1803ACD60(L);
  return 1;
}

int getluastate(lua_State *L)
{
  __int64 v1;
  unsigned __int64 v3;
  _DWORD *v4;
  unsigned __int64 v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  void *v9;
  __int64 v10;
  unsigned __int64 v11;
  _DWORD *v12;
  int v13;
  __int64 *v14;
  __int64 v15;
  _QWORD *v16;
  __int64 v17;
  _QWORD *v18;
  _QWORD *v19;
  _QWORD *v20;

  v1 = qword_180999D30;
  v3 = L[11];
  v4 = (_DWORD *)v3;
  v5 = L[12];
  if ( v3 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
  {
    v11 = (unsigned __int64)L;
    goto LABEL_41;
  }
  if ( v3 >= v5 )
    v3 = qword_180999D30;
  v6 = *(_DWORD *)(v3 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v3 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 **)v3;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  if ( qword_18099F380 == 0 )
  {
    v9 = operator new(1u);
    v1 = qword_180999D30;
    qword_18099F380 = (__int64)v9;
  }
  v10 = *(unsigned __int16 *)(*(_QWORD *)(v8 + 24) + 448LL);
  switch ( (_DWORD)v10 )
  {
    case 0x1B3:
      LOBYTE(v5) = 0;
      v11 = sub_18036E6B0(v10, L, v5, v8);
      goto LABEL_41;
    case 0x1B4:
      LOBYTE(v5) = 1;
      v11 = sub_18036E6B0(v10, L, v5, v8);
      goto LABEL_41;
    case 0x1B1:
      LOBYTE(v5) = 2;
      v11 = sub_18036E6B0(v10, L, v5, v8);
      goto LABEL_41;
    default:
      break;
  }
  if ( (_WORD)v10 != 434 )
  {
    if ( (_WORD)v10 != 510 )
      goto LABEL_42;
    v12 = (_DWORD *)L[11];
    if ( (unsigned __int64)v12 >= L[12] )
      v12 = (_DWORD *)v1;
    v13 = v12[3];
    if ( v13 == 8 )
    {
      v14 = (__int64 *)(*(_QWORD *)v12 + 16LL);
    }
    else if ( v13 == 2 )
    {
      v14 = *(__int64 **)v12;
    }
    else
    {
      v14 = nullptr;
    }
    v15 = *v14;
    v16 = *(_QWORD **)(*(_QWORD *)(L[2] + 24LL) + 40LL);
    v17 = v16[55];
    v18 = (_QWORD *)v16[53];
    v19 = *(_QWORD **)(v17
                     + 16
                     * (v16[58]
                      & (0x100000001B3LL
                       * (HIBYTE(v15)
                        ^ (0x100000001B3LL
                         * (BYTE6(v15)
                          ^ (0x100000001B3LL
                           * (BYTE5(v15)
                            ^ (0x100000001B3LL
                             * (BYTE4(v15)
                              ^ (0x100000001B3LL
                               * (BYTE3(v15)
                                ^ (0x100000001B3LL
                                 * (BYTE2(v15)
                                  ^ (0x100000001B3LL
                                   * (BYTE1(v15) ^ (0x100000001B3LL * ((unsigned __int8)v15 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                     + 8);
    if ( v19 != v18 )
    {
      v20 = *(_QWORD **)(v17
                       + 16
                       * (v16[58]
                        & (0x100000001B3LL
                         * (HIBYTE(v15)
                          ^ (0x100000001B3LL
                           * (BYTE6(v15)
                            ^ (0x100000001B3LL
                             * (BYTE5(v15)
                              ^ (0x100000001B3LL
                               * (BYTE4(v15)
                                ^ (0x100000001B3LL
                                 * (BYTE3(v15)
                                  ^ (0x100000001B3LL
                                   * (BYTE2(v15)
                                    ^ (0x100000001B3LL
                                     * (BYTE1(v15) ^ (0x100000001B3LL * ((unsigned __int8)v15 ^ 0xCBF29CE484222325uLL))))))))))))))))));
      if ( v15 == v19[2] )
        goto LABEL_37;
      while ( v19 != v20 )
      {
        v19 = (_QWORD *)v19[1];
        if ( v15 == v19[2] )
          goto LABEL_37;
      }
    }
    v19 = nullptr;
LABEL_37:
    if ( v19 == nullptr || v19 == v18 )
      goto LABEL_42;
    v11 = (unsigned int)(*(_DWORD *)(v19[3] + 472LL) - (*((_DWORD *)v19 + 6) + 472))
        | ((unsigned __int64)(unsigned int)(*(_DWORD *)(v19[3] + 476LL) - (*((_DWORD *)v19 + 6) + 472)) << 32);
    goto LABEL_41;
  }
  if ( *(_DWORD *)(v8 + 280) == 2 )
  {
    LOBYTE(v5) = 3;
    v11 = sub_18036E6B0(v10, L, v5, v8);
LABEL_41:
    if ( v11 != 0 )
    {
      sub_1803ACD60(L);
      return 1;
    }
  }
LABEL_42:
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(L[12] + 12LL) = 0;
  L[12] += 16LL;
  return 1;
}

int isparallel(lua_State *L)
{
  __int64 v2;
  BOOL v3;
  BOOL *v4;

  v2 = *(_QWORD *)(*(_QWORD *)(*(_QWORD *)(L[2] + 24LL) + 40LL) + 256LL);
  v3 = v2 != 0 && *(_BYTE *)(v2 + 1373) != 0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v4 = (BOOL *)L[12];
  *v4 = v3;
  v4[3] = true;
  L[12] += 16LL;
  return 1;
}

int runonactor(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  unsigned __int64 v7;
  _DWORD *v8;
  __int64 v9;
  int v10;
  __int64 v11;
  int v12;
  _DWORD *v13;
  int v14;
  __int64 *v15;
  __int64 v16;
  __int64 v17;
  _QWORD *v18;
  __int64 v19;
  _QWORD *v20;
  _QWORD *v21;
  _QWORD *v22;
  __int64 v23;
  int v24;
  __m128i *v25;
  __int64 v26;
  __int64 v27;
  volatile signed __int32 *v28;
  unsigned __int64 v29;
  int v30;
  __int64 v31;
  __int64 v32;
  __int64 v33;
  __int64 v34;
  void *v35;
  __int64 v36;
  __int64 v37;
  __int64 v38;
  __int64 v39;
  __int64 v40;
  __int64 v41;
  __int64 v42;
  __int64 v43;
  __int64 v44;
  __int64 v45;
  __int64 v46;
  __int64 v47;
  __int64 v48;
  __int64 v49;
  _DWORD *v50;
  __int64 v51;
  __int64 v52;
  void *v53;
  __int64 v54;
  _QWORD *v55;
  int v56;
  __int64 v57;
  __int64 v58;
  unsigned int v59;
  int v60;
  unsigned __int64 v61;
  int v62;
  __int64 v63;
  unsigned __int64 v64;
  __int64 v65;
  __int64 v66;
  __int64 v67;
  int v68;
  __int64 v69;
  unsigned __int64 v70;
  __int64 v71;
  __int64 v72;
  const char *v74;
  __int64 v75;
  _DWORD v76[6];
  __int64 v77;
  __m128i v78;
  _DWORD v79[4];
  __int64 v80;
  unsigned __int64 v81;
  _QWORD v82[10];

  v2 = *(_DWORD **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  v5 = qword_180999D30;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  v6 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v6 = qword_180999D30;
  if ( v6 != qword_180999D30 && *(_DWORD *)(v6 + 12) == 9 )
  {
    if ( (unsigned __int64)v2 >= v3 )
      v2 = (_DWORD *)qword_180999D30;
    if ( v2[3] == 9 )
      v7 = *(_QWORD *)v2;
    else
      v7 = 0;
    goto LABEL_66;
  }
  v8 = v2;
  if ( (unsigned __int64)v2 >= v3 )
    v8 = (_DWORD *)qword_180999D30;
  if ( v8[3] == 8 && *(_BYTE *)(*(_QWORD *)v8 + 3LL) == 127 )
  {
    v9 = (__int64)v2;
    if ( (unsigned __int64)v2 >= v3 )
      v9 = qword_180999D30;
    v10 = *(_DWORD *)(v9 + 12);
    if ( v10 == 8 )
      v11 = *(_QWORD *)v9 + 16LL;
    else
      v11 = v10 == 2 ? *(_QWORD *)v9 : 0LL;
    if ( *(_BYTE *)(*(_QWORD *)v11 + 8LL) == 4 )
    {
      if ( (unsigned __int64)v2 >= v3 )
        v2 = (_DWORD *)qword_180999D30;
      v12 = v2[3];
      if ( v12 == 8 )
      {
        v7 = *(_QWORD *)(*(_QWORD *)(*(_QWORD *)v2 + 16LL) + 32LL);
      }
      else if ( v12 == 2 )
      {
        v7 = *(_QWORD *)(**(_QWORD **)v2 + 32LL);
      }
      else
      {
        v7 = *(_QWORD *)(MEMORY[0] + 32LL);
      }
      goto LABEL_66;
    }
  }
  v13 = v2;
  if ( (unsigned __int64)v2 >= v3 )
    v13 = (_DWORD *)qword_180999D30;
  if ( v13[3] != 8 || *(_BYTE *)(*(_QWORD *)v13 + 3LL) != 25 )
    goto LABEL_131;
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (_DWORD *)qword_180999D30;
  v14 = v2[3];
  if ( v14 == 8 )
    v15 = (__int64 *)(*(_QWORD *)v2 + 16LL);
  else
    v15 = v14 == 2 ? *(__int64 **)v2 : nullptr;
  v16 = *v15;
  if ( *(_WORD *)(*(_QWORD *)(v16 + 24) + 448LL) != 510 )
    goto LABEL_131;
  v17 = *(_QWORD *)(*(_QWORD *)(L + 16) + 24LL);
  v18 = *(_QWORD **)(v17 + 40);
  v19 = v18[55];
  v20 = *(_QWORD **)(v19
                   + 16
                   * (v18[58]
                    & (0x100000001B3LL
                     * (HIBYTE(v16)
                      ^ (0x100000001B3LL
                       * (BYTE6(v16)
                        ^ (0x100000001B3LL
                         * (BYTE5(v16)
                          ^ (0x100000001B3LL
                           * (BYTE4(v16)
                            ^ (0x100000001B3LL
                             * (BYTE3(v16)
                              ^ (0x100000001B3LL
                               * (BYTE2(v16)
                                ^ (0x100000001B3LL
                                 * (BYTE1(v16) ^ (0x100000001B3LL * ((unsigned __int8)v16 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                   + 8);
  v21 = (_QWORD *)v18[53];
  if ( v20 == v21 )
    goto LABEL_50;
  v22 = *(_QWORD **)(v19
                   + 16
                   * (v18[58]
                    & (0x100000001B3LL
                     * (HIBYTE(v16)
                      ^ (0x100000001B3LL
                       * (BYTE6(v16)
                        ^ (0x100000001B3LL
                         * (BYTE5(v16)
                          ^ (0x100000001B3LL
                           * (BYTE4(v16)
                            ^ (0x100000001B3LL
                             * (BYTE3(v16)
                              ^ (0x100000001B3LL
                               * (BYTE2(v16)
                                ^ (0x100000001B3LL
                                 * (BYTE1(v16) ^ (0x100000001B3LL * ((unsigned __int8)v16 ^ 0xCBF29CE484222325uLL))))))))))))))))));
  if ( v16 != v20[2] )
  {
    while ( v20 != v22 )
    {
      v20 = (_QWORD *)v20[1];
      if ( v16 == v20[2] )
        goto LABEL_51;
    }
LABEL_50:
    v20 = nullptr;
  }
LABEL_51:
  if ( v20 == nullptr
    || v20 == v21
    || (v7 = (unsigned int)(*(_DWORD *)(v20[3] + 472LL) - (*((_DWORD *)v20 + 6) + 472))
           | ((unsigned __int64)(unsigned int)(*(_DWORD *)(v20[3] + 476LL) - (*((_DWORD *)v20 + 6) + 472)) << 32)) == 0 )
  {
    v76[0] = 2;
    *(__m128i *)&v76[2] = 0;
    lua_getfield(L, 4294957294LL, "Instance");
    lua_getfield(L, 0xFFFFFFFFLL, "new");
    lua_pushlstring(L, "LocalScript", 11);
    sub_1802C1410(L, *(_QWORD *)(L + 96) - 32LL, 1, 0);
    v78 = 0;
    v23 = *(_QWORD *)(L + 96);
    v24 = *(_DWORD *)(v23 - 4);
    if ( v24 == 8 )
    {
      v25 = (__m128i *)(*(_QWORD *)(v23 - 16) + 16LL);
    }
    else if ( v24 == 2 )
    {
      v25 = *(__m128i **)(v23 - 16);
    }
    else
    {
      v25 = nullptr;
    }
    v78 = 0;
    v26 = v25->m128i_i64[1];
    if ( v26 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v26 + 8));
    v78 = *v25;
    v27 = v78.m128i_i64[0];
    *(_QWORD *)(L + 96) -= 32LL;
    *(_QWORD *)(v27 + 96) = v16;
    v7 = qword_18099CF08(*(_QWORD *)(v17 + 40), v76, &v78);
    v28 = (volatile signed __int32 *)v78.m128i_i64[1];
    if ( v78.m128i_i64[1] != 0
      && _InterlockedExchangeAdd((volatile signed __int32 *)(v78.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v28)(v28);
      if ( _InterlockedExchangeAdd(v28 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v28 + 8LL))(v28);
    }
    v5 = qword_180999D30;
LABEL_66:
    if ( v7 != 0 )
      goto LABEL_67;
LABEL_131:
    luaL_errorL(L, "the actor / provided argument aint have a thread");
  }
LABEL_67:
  v29 = *(_QWORD *)(L + 88) + 16LL;
  if ( v29 >= *(_QWORD *)(L + 96) )
    v29 = v5;
  if ( v29 == v5 || *(_DWORD *)(v29 + 12) != 5 )
    tag_error(L, 2, 5);
  v75 = 0;
  lua_tolstring(L, 2, &v75);
  v30 = ((__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4) - 2;
  v31 = lua_newthread(v7);
  sub_1802B4910(v7, 0xFFFFFFFFLL);
  *(_QWORD *)(v7 + 96) -= 16LL;
  sub_1802C2940(v31);
  lua_createtable(v31, 0, 0);
  lua_setfield(v31, 4294957294LL, "_G");
  lua_createtable(v31, 0, 0);
  lua_setfield(v31, 4294957294LL, "shared");
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v32 = *(_QWORD *)(v31 + 16);
  *(_DWORD *)(v32 + 64) = 8;
  *(_QWORD *)(v32 + 56) = 0x203FFFFFFFFFFF7FLL;
  v33 = qword_18099F098(*(_QWORD *)qword_18099F080);
  if ( v33 != 0 )
  {
    *(_DWORD *)v33 = 8;
    *(_QWORD *)(v33 + 40) = 0x203FFFFFFFFFFF7FLL;
  }
  if ( qword_180999C40 == 0 )
    qword_180999C40 = *(_QWORD *)(*(_QWORD *)(v31 + 72) + 1688LL);
  *(_QWORD *)(*(_QWORD *)(v31 + 72) + 1688LL) = sub_1803B6C00;
  v34 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v35 = operator new(0x4C0u);
    v78.m128i_i64[0] = (__int64)v35;
    memset(v35, 0, 0x4C0u);
    memset(v35, 0, 0x4C0u);
    v34 = sub_180319940(v35);
    qword_18099F340 = v34;
  }
  sub_180329C90(v34, v31);
  sub_180331920(v36, v31);
  sub_180376A40(v37, v31);
  sub_180358130(v38, v31);
  sub_180365200(v34, v31);
  sub_180382710(v39, v31);
  sub_18037B7A0(v34, v31);
  sub_180341420(v34, v31);
  sub_180318670(v40, v31);
  sub_180325A20(v41, v31);
  sub_1803807D0(v42, v31);
  sub_180381D00(v43, v31);
  sub_180382A70(v44, v31);
  sub_18036FDB0(v34, v31);
  sub_18036E630(v45, v31);
  sub_180322820(v34, v31);
  sub_180386E60(v46, v31);
  sub_1803B5C90(v47, v31);
  v48 = *(_QWORD *)(v31 + 72);
  memset((void *)(v48 + 2352), 0, 0x2490u);
  memset((void *)(v48 + 20584), 0, 0x410u);
  sub_18039E490(v31);
  if ( qword_18099F360 == 0 )
    qword_18099F360 = (__int64)operator new(1u);
  memset(v76, 0, sizeof(v76));
  v77 = 0;
  sub_18025BD60(v76);
  sub_180302E70(v49, v79, v76);
  sub_18025EA80(v76);
  v50 = v79;
  if ( v81 > 0xF )
    LODWORD(v50) = v79[0];
  if ( (unsigned int)sub_1802D75A0(v31, (unsigned int)"@", (_DWORD)v50, v80, 0) != 0 )
  {
    v74 = (const char *)lua_tolstring(v31, 0xFFFFFFFFLL, 0);
    sub_1802B2680(v31, 4294967294LL);
    luaL_errorL(L, "%s", v74);
  }
  v51 = *(_QWORD *)(v31 + 96) - 16LL;
  if ( v51 == qword_180999D30 )
    v51 = 0;
  v52 = *(_QWORD *)v51;
  if ( *(_QWORD *)(*(_QWORD *)v51 + 24LL) != 0 )
  {
    v53 = (void *)qword_18099F358;
    if ( qword_18099F358 == 0 )
    {
      v53 = operator new(1u);
      qword_18099F358 = (__int64)v53;
    }
    v54 = *(_QWORD *)(v52 + 24);
    *(_QWORD *)(v54 + 24) = (unsigned __int64)&unk_180982778 ^ (v54 + 24);
    v55 = *(_QWORD **)(v54 + 72);
    if ( *(int *)(v54 + 164) > 0 )
    {
      do
      {
        sub_1803B68C0(v53, *v55);
        v55 = (_QWORD *)(v57 + 8);
      }
      while ( v56 + 1 < *(_DWORD *)(v58 + 164) );
    }
  }
  if ( v30 >= 1 )
  {
    v59 = 3;
    do
    {
      if ( v59 >= 0xFFFFD8F1 || v59 == 0 )
        v60 = v59 + ((__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4) + 1;
      else
        v60 = v59;
      if ( v60 <= 0 )
      {
        if ( v60 <= -10000 )
          v61 = index2addr(L, (unsigned int)v60);
        else
          v61 = *(_QWORD *)(L + 96) + 16LL * v60;
      }
      else
      {
        v61 = 16LL * (v60 - 1) + *(_QWORD *)(L + 88);
        if ( v61 >= *(_QWORD *)(L + 96) )
          v61 = qword_180999D30;
      }
      if ( v61 == qword_180999D30 || *(_DWORD *)(v61 + 12) != 0 )
      {
        if ( (__int64)(*(_QWORD *)(v31 + 64) - *(_QWORD *)(v31 + 96)) <= 16 )
        {
          v62 = *(_DWORD *)(v31 + 40) - (v31 + 40);
          if ( v62 < 1 )
            v63 = (unsigned int)(v62 + 1);
          else
            v63 = (unsigned int)(2 * v62);
          luaD_growstack(v31, v63, 0);
        }
        v64 = *(_QWORD *)(v31 + 96) + 16LL;
        v65 = *(_QWORD *)(v31 + 56);
        if ( *(_QWORD *)(v65 + 16) < v64 )
          *(_QWORD *)(v65 + 16) = v64;
        if ( (*(_BYTE *)v31 & 4) != 0 )
        {
          *(_BYTE *)v31 &= ~4u;
          v66 = *(_QWORD *)(v31 + 72);
          *(_QWORD *)(v31 + 8) = *(_QWORD *)(v66 + 48);
          *(_QWORD *)(v66 + 48) = v31;
        }
        if ( (unsigned __int8)sub_18039DF00(L, (unsigned int)v60) != 0 )
        {
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v68 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v68 < 1 )
              v69 = (unsigned int)(v68 + 1);
            else
              v69 = (unsigned int)(2 * v68);
            luaD_growstack(L, v69, 0);
          }
          v70 = *(_QWORD *)(L + 96) + 16LL;
          v71 = *(_QWORD *)(L + 56);
          if ( *(_QWORD *)(v71 + 16) < v70 )
            *(_QWORD *)(v71 + 16) = v70;
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v72 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v72 + 48);
            *(_QWORD *)(v72 + 48) = L;
          }
          sub_1802B29B0(L, (unsigned int)v60);
          sub_1802B2350(L, v31, 1);
        }
        else
        {
          memset(v82, 0, sizeof(v82));
          LOBYTE(v67) = 1;
          qword_18099CEE0(L, (unsigned int)v60, v82, v67, 0);
          qword_18099CFD8(v82, v31);
        }
      }
      else
      {
        if ( (unsigned __int64)(*(_QWORD *)(v31 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v31 + 56) + 16LL)
          && (unsigned int)luaD_checkstack(v31, 1) == 0 )
        {
          luaG_pusherror(v31, "stack overflow");
          lua_error(v31);
        }
        *(_DWORD *)(*(_QWORD *)(v31 + 96) + 12LL) = 0;
        *(_QWORD *)(v31 + 96) += 16LL;
      }
      ++v59;
    }
    while ( (int)(v59 - 2) <= v30 );
  }
  qword_18099CFD0(v31);
  *(_QWORD *)(v31 + 96) -= 16LL;
  sub_18025EA80(v79);
  return 0;
}

