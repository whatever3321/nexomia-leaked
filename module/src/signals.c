#include <lua.h>

int Signal_new(lua_State *L)
{
  __int128 v2;
  volatile signed __int32 *v3;
  _QWORD *v4;
  __int64 v5;
  __int128 v7;

  v7 = 0;
  sub_1803692C0(&v7);
  v2 = v7;
  if ( *((_QWORD *)&v7 + 1) != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(*((_QWORD *)&v7 + 1) + 8LL));
  *(_QWORD *)(v2 + 16) = v2;
  v3 = *(volatile signed __int32 **)(v2 + 24);
  *(_QWORD *)(v2 + 24) = *((_QWORD *)&v2 + 1);
  if ( v3 != nullptr && _InterlockedExchangeAdd(v3 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v3)(v3);
    if ( _InterlockedExchangeAdd(v3 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v3 + 8LL))(v3);
  }
  if ( *((_QWORD *)&v2 + 1) != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 8LL));
  v4 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
  *v4 = 0;
  v4[1] = 0;
  if ( *((_QWORD *)&v2 + 1) != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 8LL));
  *(_OWORD *)v4 = v2;
  v5 = (*(__int64 (**)(_QWORD))(*(_QWORD *)v2 + 8LL))(v2);
  lua_getfield(L, 4294957296LL, v5);
  lua_setmetatable(L, 4294967294LL);
  if ( *((_QWORD *)&v2 + 1) != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 8LL), 0xFFFFFFFF) == 1 )
  {
    (***((void (****)(_QWORD))&v2 + 1))(*((_QWORD *)&v2 + 1));
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 12LL), 0xFFFFFFFF) == 1 )
      (*(void (**)(_QWORD))(**((_QWORD **)&v2 + 1) + 8LL))(*((_QWORD *)&v2 + 1));
  }
  if ( *((_QWORD *)&v2 + 1) != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 8LL), 0xFFFFFFFF) == 1 )
  {
    (***((void (****)(_QWORD))&v2 + 1))(*((_QWORD *)&v2 + 1));
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)(*((_QWORD *)&v2 + 1) + 12LL), 0xFFFFFFFF) == 1 )
      (*(void (**)(_QWORD))(**((_QWORD **)&v2 + 1) + 8LL))(*((_QWORD *)&v2 + 1));
  }
  return 1;
}

int cansignalreplicate(lua_State *L)
{
  _DWORD *v2;
  __int64 v3;
  int v4;
  char v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  _OWORD *v10;
  _OWORD *v11;
  _OWORD *v12;
  int v13;
  int v14;
  unsigned __int64 v15;
  int v16;
  int v17;
  __int64 *v18;
  __int64 v19;
  _DWORD *v20;
  unsigned __int64 v22;
  int v23;
  __int64 v24;
  __int64 (*v25)(__int64, __int64);
  __int64 v26;
  __int64 v27;
  signed __int32 v28;
  signed __int32 v29;
  volatile signed __int32 *v30;
  char v31;
  char v32;
  _DWORD *v33;
  __int64 v34;

  v2 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v2 >= *(_QWORD *)(L + 96) )
    v2 = (_DWORD *)qword_180999D30;
  if ( v2[3] != 8 || *(_BYTE *)(*(_QWORD *)v2 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v3 = *(_QWORD *)(L + 16);
  v4 = *(_DWORD *)(v3 + 64);
  if ( v3 != 0 && (*(_BYTE *)(v3 + 56) & 0x40) != 0 )
  {
    v5 = 1;
    v6 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v5 = 0;
    v6 = 0x203FFFFFFFFFFF3FLL;
  }
  *(_DWORD *)(v3 + 64) = 8;
  *(_QWORD *)(v3 + 56) = v6;
  v7 = qword_18099F098(*(_QWORD *)qword_18099F080);
  if ( v7 != 0 )
  {
    *(_DWORD *)v7 = 8;
    *(_QWORD *)(v7 + 40) = v6;
  }
  lua_getfield(L, 4294957294LL, "game");
  lua_getfield(L, 0xFFFFFFFFLL, "GetService");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v8 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v8 + 48);
    *(_QWORD *)(v8 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_53;
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushlstring(L, "NetworkClient", 13);
  sub_1802B3EA0(L, 2, 1);
  lua_getfield(L, 4294957294LL, "cloneref");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v9 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
    *(_QWORD *)(v9 + 48) = L;
  }
  v10 = *(_OWORD **)(L + 96);
  v11 = v10 - 2;
  if ( (unsigned __int64)v10 >= 0x20 )
  {
    v12 = v10 - 1;
    do
      *v10-- = *v12--;
    while ( v10 > v11 );
  }
  *v11 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802C1410(L, *(_QWORD *)(L + 96) - 32LL, 1, 0);
  lua_getfield(L, 0xFFFFFFFFLL, "ClientReplicator");
  LOBYTE(v13) = 1;
  sub_1803B6D20(v14, L, v4, v13, v5);
  v15 = *(_QWORD *)(L + 96);
  v16 = *(_DWORD *)(v15 - 4);
  v17 = 0;
  if ( v16 == 8 )
  {
    v18 = (__int64 *)(*(_QWORD *)(v15 - 16) + 16LL);
  }
  else if ( v16 == 2 )
  {
    v18 = *(__int64 **)(v15 - 16);
  }
  else
  {
    v18 = nullptr;
  }
  v19 = *v18;
  if ( *v18 == 0 )
  {
    if ( v15 + 16 <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v20 = *(_DWORD **)(L + 96);
      *v20 = 0;
      v20[3] = 1;
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
LABEL_53:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v22 = *(_QWORD *)(L + 88);
  if ( v22 >= v15 )
    v22 = qword_180999D30;
  v23 = *(_DWORD *)(v22 + 12);
  if ( v23 == 8 )
  {
    v24 = *(_QWORD *)v22 + 16LL;
  }
  else if ( v23 == 2 )
  {
    v24 = *(_QWORD *)v22;
  }
  else
  {
    v24 = 0;
  }
  v25 = *(__int64 (**)(__int64, __int64))(*(_QWORD *)v19 + 960LL);
  v26 = *(_QWORD *)v24;
  v27 = *(_QWORD *)(*(_QWORD *)v24 + 32LL);
  if ( v27 != 0 && (v28 = *(_DWORD *)(v27 + 8)) != 0 )
  {
    while ( 1 )
    {
      v29 = v28;
      v28 = _InterlockedCompareExchange((volatile signed __int32 *)(v27 + 8), v28 + 1, v28);
      if ( v29 == v28 )
        break;
      if ( v28 == 0 )
        goto LABEL_43;
    }
    v34 = *(_QWORD *)(v26 + 24);
    v30 = *(volatile signed __int32 **)(v26 + 32);
    v31 = v25(v19, v34);
  }
  else
  {
LABEL_43:
    v30 = nullptr;
    v31 = v25(v19, 0);
  }
  v32 = v31;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v33 = *(_DWORD **)(L + 96);
  LOBYTE(v17) = v32 != 0;
  *v33 = v17;
  v33[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  if ( v30 != nullptr && _InterlockedExchangeAdd(v30 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(volatile signed __int32 *))v30)(v30);
    if ( _InterlockedExchangeAdd(v30 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v30 + 8LL))(v30);
  }
  return 1;
}

int cfiresignal(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  __int64 v5;
  int v6;
  __int64 **v7;
  __int64 *v8;
  __int64 v9;
  __int64 v10;
  unsigned __int64 v11;
  void *v12;
  unsigned int v13;
  __int64 v14;
  __int64 i;
  __int64 v16;
  int v17;
  int v18;
  int v19;
  double v20;
  int v21;
  float v22;
  _OWORD *v23;
  void (*v24)(__int64, __int64, void **);
  __int64 *v25;
  __int64 v26;
  __int64 v27;
  signed __int32 v28;
  signed __int32 v29;
  __int64 v30;
  volatile signed __int32 *v31;
  __int64 v32;
  __int64 v33;
  void *v34;
  int v36;
  int v37;
  __int128 v38;
  __int128 v39;
  __int128 v40;
  __int128 v41;
  __int128 v42;
  void *Src[2];
  void *v44;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  v5 = (__int64)(v3 - v2) >> 4;
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 **)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 ***)v2;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  v9 = **v7;
  if ( v9 == 0 )
    luaL_errorL(L, "no bitch");
  v10 = (unsigned int)(v5 - 1);
  if ( (int)v10 != (*(_QWORD *)(v9 + 104) - *(_QWORD *)(v9 + 96)) / 112LL )
  {
    v36 = sub_180381250(v9 + 96);
    luaL_errorL(L, "Excepted %d args, got %d args", v36, v37);
  }
  *(__m128i *)Src = 0;
  v44 = nullptr;
  v11 = (*(_QWORD *)(v9 + 104) - *(_QWORD *)(v9 + 96)) / 112LL;
  if ( v11 != 0 )
  {
    if ( v11 > 0x333333333333333LL )
      sub_180261660();
    v12 = (void *)sub_180262340(80 * v11);
    memmove(v12, Src[0], (char *)Src[1] - (char *)Src[0]);
    sub_1803817A0(Src, v12, 0, v11);
  }
  v13 = 2;
  v14 = *(_QWORD *)(v9 + 96);
  for ( i = *(_QWORD *)(v9 + 104); v14 != i; v14 += 112 )
  {
    v38 = 0;
    v39 = 0;
    v40 = 0;
    v41 = 0;
    v42 = 0;
    LOBYTE(v10) = 1;
    qword_18099D280(L, v13, &v38, v10, 0);
    v16 = *(_QWORD *)(v14 + 8);
    if ( (_QWORD)v38 == 0 || *(_DWORD *)(v38 + 48) != *(_DWORD *)(v16 + 48) )
    {
      v17 = *(_DWORD *)(v16 + 48);
      if ( v17 == 2 )
      {
        v18 = *(_DWORD *)(v38 + 48);
        if ( v18 != 2 && (unsigned int)(v18 - 4) > 1 )
          goto LABEL_51;
        *(_QWORD *)&v38 = *(_QWORD *)(v14 + 8);
        LODWORD(v39) = (int)lua_tonumberx(L, v13, 0);
      }
      else if ( v17 == 3 )
      {
        v19 = *(_DWORD *)(v38 + 48);
        if ( v19 != 2 && (unsigned int)(v19 - 4) > 1 )
          goto LABEL_51;
        *(_QWORD *)&v38 = *(_QWORD *)(v14 + 8);
        v20 = lua_tonumberx(L, v13, 0);
        *(_QWORD *)&v39 = llround(v20);
      }
      else
      {
        if ( v17 != 4 || (v21 = *(_DWORD *)(v38 + 48)) != 2 && (unsigned int)(v21 - 4) > 1 )
LABEL_51:
          luaL_errorL(L, "Unsupported argument type");
        *(_QWORD *)&v38 = *(_QWORD *)(v14 + 8);
        v22 = lua_tonumberx(L, v13, 0);
        *(float *)&v39 = v22;
      }
    }
    v23 = Src[1];
    if ( Src[1] == v44 )
    {
      sub_180381620(Src, Src[1], &v38);
    }
    else
    {
      *(_OWORD *)Src[1] = v38;
      v23[1] = v39;
      v23[2] = v40;
      v23[3] = v41;
      v23[4] = v42;
      Src[1] = (char *)Src[1] + 80;
    }
    ++v13;
  }
  v24 = *(void (**)(__int64, __int64, void **))(*(_QWORD *)*v8 + 56LL);
  v25 = *v7;
  v26 = 0;
  v27 = (*v7)[4];
  if ( v27 != 0 )
  {
    v28 = *(_DWORD *)(v27 + 8);
    if ( v28 != 0 )
    {
      while ( 1 )
      {
        v29 = v28;
        v28 = _InterlockedCompareExchange((volatile signed __int32 *)(v27 + 8), v28 + 1, v28);
        if ( v29 == v28 )
          break;
        if ( v28 == 0 )
          goto LABEL_45;
      }
      v30 = v25[3];
      v31 = (volatile signed __int32 *)v25[4];
      v26 = v30;
      if ( v31 != nullptr && _InterlockedExchangeAdd(v31 + 2, 0xFFFFFFFF) == 1 )
      {
        (**(void (***)(volatile signed __int32 *))v31)(v31);
        v26 = v30;
        if ( _InterlockedExchangeAdd(v31 + 3, 0xFFFFFFFF) == 1 )
        {
          (*(void (**)(volatile signed __int32 *, __int64, __int64, __int64))(*(_QWORD *)v31 + 8LL))(
            v31,
            v32,
            v33,
            v30);
          v26 = v30;
        }
      }
    }
  }
LABEL_45:
  v24(*v8, v26, Src);
  v34 = Src[0];
  if ( Src[0] != nullptr )
  {
    if ( (unsigned __int64)(80 * ((signed __int64)((__int64)v44 - (unsigned __int64)Src[0]) / 80)) >= 0x1000 )
    {
      v34 = *((void **)Src[0] - 1);
      if ( (unsigned __int64)((char *)Src[0] - (char *)v34 - 8) > 0x1F )
        invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    j_j_free_0(v34);
  }
  return 0;
}

int defersignal(lua_State *L)
{
  __int64 v1;
  __int64 v3;
  __int64 *v4;
  __int64 v5;
  _OWORD *v6;
  _OWORD *v7;
  __int64 v8;
  int v9;
  __int64 v10;
  __int64 v11;
  int v12;

  v1 = (__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4;
  lua_pushcclosurek(L, (unsigned int)getsignals, 0, 0, 0);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v3 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  v4 = (__int64 *)(L + 96);
  v5 = L + 56;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_27;
    v4 = (__int64 *)(L + 96);
    v5 = L + 56;
  }
  v6 = *(_OWORD **)(L + 88);
  v7 = *(_OWORD **)(L + 96);
  if ( v6 >= v7 )
    v6 = (_OWORD *)qword_180999D30;
  *v7 = *v6;
  *v4 += 16;
  sub_1802B3EA0(L, 1, 1);
  if ( (unsigned __int64)(*v4 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
LABEL_27:
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v5 = L + 56;
  }
  *(_DWORD *)(*v4 + 12) = 0;
  for ( *v4 += 16; ; *v4 -= 16 )
  {
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      v8 = *(_QWORD *)(L + 72);
      *(_BYTE *)L &= ~4u;
      *(_QWORD *)(L + 8) = *(_QWORD *)(v8 + 48);
      *(_QWORD *)(v8 + 48) = L;
    }
    if ( (unsigned __int64)(*v4 + 16) > *(_QWORD *)(*(_QWORD *)v5 + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_27;
    v9 = sub_1802CD800(L, *(_QWORD *)(*v4 - 32), *v4 - 16);
    v10 = *v4;
    if ( v9 == 0 )
      break;
    *v4 = v10 + 16;
    if ( (unsigned int)lua_getfield(L, 0xFFFFFFFFLL, "Defer") == 7 )
    {
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v11 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
        *(_QWORD *)(v11 + 48) = L;
      }
      if ( (unsigned __int64)(*v4 + 16) > *(_QWORD *)(*(_QWORD *)v5 + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_27;
      v12 = 2;
      *(_OWORD *)*v4 = *(_OWORD *)(*v4 - 32);
      *v4 += 16;
      if ( (int)v1 >= 2 )
      {
        do
          sub_1802B29B0(L, (unsigned int)v12++);
        while ( v12 <= (int)v1 );
      }
      sub_1802B3EA0(L, (unsigned int)v1, 0);
    }
  }
  *v4 = v10 - 16;
  return 0;
}

int firesignal(lua_State *L)
{
  __int64 v1;
  __int64 v3;
  _QWORD *v4;
  _OWORD *v5;
  _OWORD *v6;
  __int64 v7;
  _QWORD *v8;
  __int64 v9;
  int v10;
  _OWORD *v11;
  __int64 v12;
  int v13;

  v1 = (__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4;
  lua_pushcclosurek(L, (unsigned int)getsignals, 0, 0, 0);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v3 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  v4 = (_QWORD *)(L + 96);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_30;
    v4 = (_QWORD *)(L + 96);
  }
  v5 = *(_OWORD **)(L + 88);
  v6 = *(_OWORD **)(L + 96);
  if ( v5 >= v6 )
    v5 = (_OWORD *)qword_180999D30;
  *v6 = *v5;
  *v4 += 16LL;
  sub_1802B3EA0(L, 1, 1);
  v7 = *v4 - 16LL;
  if ( v7 == qword_180999D30 || *(_DWORD *)(v7 + 12) != 6 )
    luaL_errorL(L, "failed to get connections");
  v8 = v4;
  if ( (unsigned __int64)(*v4 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
LABEL_30:
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v8 = (_QWORD *)(L + 96);
  }
  *(_DWORD *)(*v4 + 12LL) = 0;
  for ( *v8 += 16LL; ; *v8 -= 16LL )
  {
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      v9 = *(_QWORD *)(L + 72);
      *(_BYTE *)L &= ~4u;
      *(_QWORD *)(L + 8) = *(_QWORD *)(v9 + 48);
      *(_QWORD *)(v9 + 48) = L;
    }
    if ( (unsigned __int64)(*v8 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      goto LABEL_30;
    }
    v10 = sub_1802CD800(L, *(_QWORD *)(*v8 - 32LL), *v8 - 16LL);
    v11 = (_OWORD *)*v8;
    if ( v10 == 0 )
      break;
    *v8 = v11 + 1;
    if ( (unsigned int)lua_getfield(L, 0xFFFFFFFFLL, "Fire") == 7 )
    {
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v12 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v12 + 48);
        *(_QWORD *)(v12 + 48) = L;
      }
      if ( (unsigned __int64)(*v8 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_30;
      }
      v13 = 2;
      *(_OWORD *)*v8 = *(_OWORD *)(*v8 - 32LL);
      *v8 += 16LL;
      if ( (int)v1 >= 2 )
      {
        do
          sub_1802B29B0(L, (unsigned int)v13++);
        while ( v13 <= (int)v1 );
      }
      sub_1802B3EA0(L, (unsigned int)v1, 0);
    }
  }
  *v8 = v11 - 1;
  return 0;
}

int getconnectionfunction(lua_State *L)
{
  _DWORD *v2;
  _DWORD *v3;
  unsigned __int64 v4;
  __int64 v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  _DWORD *v9;
  int v10;
  bool v11;
  _QWORD *v12;
  _QWORD *v13;
  __int64 v14;
  __int64 v15;
  _QWORD *v16;
  _OWORD *v17;
  __int64 v18;
  __int64 v19;
  int v20;

  v2 = (_DWORD *)L[11];
  v3 = v2;
  v4 = L[12];
  if ( (unsigned __int64)v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
  v5 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v4 )
    v5 = qword_180999D30;
  v6 = *(_DWORD *)(v5 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 *)(*(_QWORD *)v5 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 **)v5;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  v9 = v2 + 4;
  if ( (unsigned __int64)(v2 + 4) >= v4 || v9 == (_DWORD *)qword_180999D30 || (v10 = v2[7]) <= 0 )
  {
    v11 = false;
  }
  else
  {
    if ( v10 != 1 )
      tag_error(L, 2, 1);
    v11 = *v9 != 0;
  }
  v12 = *(_QWORD **)(v8 + 56);
  v13 = *(_QWORD **)(v8 + 48);
  if ( IsBadReadPtr(v13, 0x10u)
    || IsBadReadPtr(v12, 0x40u)
    || (_QWORD *)v12[2] == v13
    || (_QWORD *)v12[3] == v13
    || (_QWORD *)v12[7] == v13 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
      goto LABEL_40;
    goto LABEL_47;
  }
  if ( v13 != v12 + 3 )
    v13 = *(_QWORD **)(v8 + 56);
  if ( *v13 == qword_18099D368 )
  {
LABEL_38:
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
LABEL_40:
      *(_DWORD *)(L[12] + 12LL) = 0;
      L[12] += 16LL;
      return 1;
    }
LABEL_47:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v14 = *(_QWORD *)(v13[13] + 40LL);
  if ( (*(_BYTE *)v14 & 4) != 0 )
  {
    v15 = *(_QWORD *)(v14 + 72);
    *(_BYTE *)v14 &= ~4u;
    *(_QWORD *)(v14 + 8) = *(_QWORD *)(v15 + 48);
    *(_QWORD *)(v15 + 48) = v14;
  }
  if ( (unsigned __int64)(*(_QWORD *)(v14 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v14 + 56) + 16LL)
    && (unsigned int)luaD_checkstack(v14, 1) == 0 )
  {
    luaG_pusherror(v14, "stack overflow");
    lua_error(v14);
  }
  v16 = (_QWORD *)index2addr(v14, 4294957296LL);
  v17 = (_OWORD *)sub_1802CE710(*v16);
  v18 = qword_180999D30;
  *(_OWORD *)*(_QWORD *)(v14 + 96) = *v17;
  v19 = *(_QWORD *)(v14 + 96);
  *(_QWORD *)(v14 + 96) = v19 + 16;
  if ( v19 == v18 || (v20 = *(_DWORD *)(v19 + 12)) == -1 || !v11 && (v19 == v18 || v20 != 7) )
  {
    *(_QWORD *)(v14 + 96) = v19;
    goto LABEL_38;
  }
  sub_1802B2350(v14, L, 1);
  return 1;
}

int getconnectionthread(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  __int64 v6;
  __int64 v7;
  char *v8;
  _QWORD *v9;
  __int128 v10;
  __int64 v11;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
  if ( v2 >= v4 )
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
  v8 = *(char **)(*(_QWORD *)v6 + 48LL);
  v9 = *(_QWORD **)(*(_QWORD *)v6 + 56LL);
  if ( IsBadReadPtr(v8, 0x10u)
    || IsBadReadPtr(v9, 0x40u)
    || (char *)v9[2] == v8
    || (char *)v9[3] == v8
    || (char *)v9[7] == v8 )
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
    if ( v8 != (char *)(v9 + 3) )
      v8 = *(char **)(v7 + 56);
    if ( *(_QWORD *)v8 == qword_18099D368 )
      v10 = *(_OWORD *)(v8 + 56);
    else
      v10 = *(_OWORD *)(v8 + 104);
    v11 = *(_QWORD *)(v10 + 40);
    lua_pushthread(v11);
    sub_1802B2350(v11, L, 1);
  }
  return 1;
}

int getsignalarguments(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  unsigned int v6;
  _QWORD **v7;
  __int64 v8;
  __int64 i;
  _QWORD *v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  _BYTE *v16;
  __int64 v17;
  __int64 v19;
  __int64 v20;
  _BYTE v21[24];

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  v6 = 0;
  if ( v5 == 8 )
  {
    v7 = (_QWORD **)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v5 == 2 )
  {
    v7 = *(_QWORD ***)v2;
  }
  else
  {
    v7 = nullptr;
  }
  sub_18037F2F0(&v19, **v7 + 96LL);
  lua_createtable(L, 0, 0);
  v8 = v19;
  for ( i = v20; v8 != i; v8 += 112 )
  {
    v10 = *(_QWORD **)(*(_QWORD *)(v8 + 8) + 8LL);
    v11 = v10[2];
    if ( v10[3] > 0xFu )
      v10 = (_QWORD *)*v10;
    lua_pushlstring(L, v10, v11);
    ++v6;
    v12 = L[12];
    v13 = *(_QWORD *)(v12 - 32);
    if ( *(_BYTE *)(v13 + 4) != 0 )
      sub_1802C0D00(L);
    *(_OWORD *)sub_1802CED20(L, v13, v6) = *(_OWORD *)(v12 - 16);
    v14 = L[12];
    if ( *(int *)(v14 - 4) >= 5 )
    {
      v15 = *(_QWORD *)(v12 - 32);
      if ( (*(_BYTE *)v15 & 4) != 0 )
      {
        v16 = *(_BYTE **)(v14 - 16);
        if ( (*v16 & 3) != 0 )
        {
          v17 = L[9];
          if ( *(_BYTE *)(v17 + 70) == 2 )
          {
            sub_1802C2780(v17, v16);
          }
          else
          {
            *(_BYTE *)v15 &= ~4u;
            *(_QWORD *)(v15 + 40) = *(_QWORD *)(v17 + 48);
            *(_QWORD *)(v17 + 48) = v15;
          }
        }
      }
    }
    L[12] -= 16LL;
  }
  sub_18025E580(v21);
  sub_180381560(&v19);
  return 1;
}

int getsignalargumentsinfo(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  _QWORD **v6;
  unsigned int v7;
  __m128i *v8;
  __m128i *i;
  _QWORD *v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  __int64 v17;
  _BYTE *v18;
  __int64 v19;
  __m128i v21;
  __m128i *v22;
  __m128i *v23;
  char v24[24];

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v5 = *(_DWORD *)(v2 + 12);
  if ( v5 == 8 )
  {
    v6 = (_QWORD **)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v5 == 2 )
  {
    v6 = *(_QWORD ***)v2;
  }
  else
  {
    v6 = nullptr;
  }
  sub_18037F2F0(&v22, **v6 + 96LL);
  lua_createtable(L, 0, 0);
  v7 = 1;
  v8 = v22;
  for ( i = v23; v8 != i; v8 += 7 )
  {
    v21 = *v8;
    lua_createtable(L, 0, 0);
    v10 = *(_QWORD **)(_mm_srli_si128(v21, 8).m128i_u64[0] + 8);
    v11 = v10[2];
    if ( v10[3] > 0xFu )
      v10 = (_QWORD *)*v10;
    lua_pushlstring(L, v10, v11);
    lua_setfield(L, 4294967294LL, "Type");
    v12 = v21.m128i_i64[0];
    if ( *(_QWORD *)(v21.m128i_i64[0] + 24) > 0xFu )
      v12 = *(_QWORD *)v21.m128i_i64[0];
    lua_pushlstring(L, v12, *(_QWORD *)(v21.m128i_i64[0] + 16));
    lua_setfield(L, 4294967294LL, "Name");
    v13 = v7++;
    v14 = L[12];
    v15 = *(_QWORD *)(v14 - 32);
    if ( *(_BYTE *)(v15 + 4) != 0 )
      sub_1802C0D00(L);
    *(_OWORD *)sub_1802CED20(L, v15, v13) = *(_OWORD *)(v14 - 16);
    v16 = L[12];
    if ( *(int *)(v16 - 4) >= 5 )
    {
      v17 = *(_QWORD *)(v14 - 32);
      if ( (*(_BYTE *)v17 & 4) != 0 )
      {
        v18 = *(_BYTE **)(v16 - 16);
        if ( (*v18 & 3) != 0 )
        {
          v19 = L[9];
          if ( *(_BYTE *)(v19 + 70) == 2 )
          {
            sub_1802C2780(v19, v18);
          }
          else
          {
            *(_BYTE *)v17 &= ~4u;
            *(_QWORD *)(v17 + 40) = *(_QWORD *)(v19 + 48);
            *(_QWORD *)(v19 + 48) = v17;
          }
        }
      }
    }
    L[12] -= 16LL;
  }
  sub_18025E580(v24);
  sub_180381560(&v22);
  return 1;
}

int getsignals(lua_State *L)
{
  _DWORD *v1;
  __int64 v3;
  void *v4;
  unsigned __int64 v5;
  unsigned int v6;
  int v7;
  __int64 v8;
  __int64 v9;
  char v10;
  int v11;
  char v12;
  __int64 v13;
  __int64 (*v14)(_QWORD);
  __int64 v15;
  __int64 v16;
  _OWORD *v17;
  _OWORD *v18;
  __int64 v19;
  int v20;
  __int64 v21;
  __int64 v22;
  __int64 v23;
  _OWORD *v24;
  _OWORD *v25;
  __int128 *v26;
  __int128 v27;
  int v28;
  unsigned __int64 v29;
  unsigned __int64 v30;
  __int128 *v31;
  __int128 v32;
  __int64 v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  _BYTE *v37;
  __int64 v38;

  v1 = *(_DWORD **)(L + 88);
  v3 = qword_180999D30;
  if ( (unsigned __int64)v1 >= *(_QWORD *)(L + 96) )
    v1 = (_DWORD *)qword_180999D30;
  if ( v1[3] != 8 || *(_BYTE *)(*(_QWORD *)v1 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  if ( qword_18099F348 == 0 )
  {
    v4 = operator new(1u);
    v3 = qword_180999D30;
    qword_18099F348 = (__int64)v4;
  }
  v5 = *(_QWORD *)(L + 88);
  if ( v5 >= *(_QWORD *)(L + 96) )
    v5 = v3;
  v6 = 0;
  v7 = *(_DWORD *)(v5 + 12);
  if ( v7 == 8 )
  {
    v8 = *(_QWORD *)v5 + 16LL;
  }
  else if ( v7 == 2 )
  {
    v8 = *(_QWORD *)v5;
  }
  else
  {
    v8 = 0;
  }
  v9 = *(_QWORD *)(L + 16);
  v10 = *(_BYTE *)(v8 + 24);
  v11 = *(_DWORD *)(v9 + 64);
  if ( v9 != 0 && (*(_BYTE *)(v9 + 56) & 0x40) != 0 )
  {
    v12 = 1;
    v13 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v12 = 0;
    v13 = 0x203FFFFFFFFFFF3FLL;
  }
  v14 = qword_18099F098;
  *(_DWORD *)(v9 + 64) = 8;
  *(_QWORD *)(v9 + 56) = v13;
  v15 = v14(*(_QWORD *)qword_18099F080);
  if ( v15 != 0 )
  {
    *(_DWORD *)v15 = 8;
    *(_QWORD *)(v15 + 40) = v13;
  }
  *(_BYTE *)(v8 + 24) = 1;
  lua_getfield(L, 1, "Connect");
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
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v17 = *(_OWORD **)(L + 88);
  v18 = *(_OWORD **)(L + 96);
  if ( v17 >= v18 )
    v17 = (_OWORD *)qword_180999D30;
  *v18 = *v17;
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushcclosurek(L, (unsigned int)__call, (unsigned int)Src, 0, 0);
  sub_1802B3EA0(L, 2, 1);
  v19 = *(_QWORD *)(L + 96);
  v20 = *(_DWORD *)(v19 - 4);
  if ( v20 == 8 )
  {
    v21 = *(_QWORD *)(v19 - 16) + 16LL;
  }
  else if ( v20 == 2 )
  {
    v21 = *(_QWORD *)(v19 - 16);
  }
  else
  {
    v21 = 0;
  }
  v22 = *(_QWORD *)(*(_QWORD *)v21 + 16LL);
  lua_getfield(L, 0xFFFFFFFFLL, "Disconnect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v23 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v23 + 48);
    *(_QWORD *)(v23 + 48) = L;
  }
  v24 = *(_OWORD **)(L + 96);
  v25 = v24 - 2;
  if ( (unsigned __int64)v24 >= 0x20 )
  {
    v26 = v24 - 1;
    do
    {
      v27 = *v26--;
      *v24-- = v27;
    }
    while ( v24 > v25 );
  }
  *v25 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802B3EA0(L, 1, 0);
  v29 = *(_QWORD *)(L + 88);
  v30 = *(_QWORD *)(L + 96);
  if ( v29 >= v30 )
    v29 = qword_180999D30;
  v31 = (__int128 *)(v29 + 16);
  if ( v29 + 16 < v30 )
  {
    do
    {
      v32 = *v31++;
      v29 += 16LL;
      *(_OWORD *)(v29 - 16) = v32;
      v30 = *(_QWORD *)(L + 96);
    }
    while ( (unsigned __int64)v31 < v30 );
  }
  *(_QWORD *)(L + 96) = v30 - 16;
  LOBYTE(v28) = 1;
  *(_BYTE *)(v8 + 24) = v10 != 0;
  sub_1803B6D20(v29, L, v11, v28, v12);
  lua_createtable(L, 0, 0);
  for ( ; v22 != 0; v22 = *(_QWORD *)(v22 + 16) )
  {
    if ( (unsigned int)sub_18037C540(L, v22) != 0 )
    {
      v33 = *(_QWORD *)(L + 96);
      ++v6;
      v34 = *(_QWORD *)(v33 - 32);
      if ( *(_BYTE *)(v34 + 4) != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v34, v6) = *(_OWORD *)(v33 - 16);
      v35 = *(_QWORD *)(L + 96);
      if ( *(int *)(v35 - 4) >= 5 )
      {
        v36 = *(_QWORD *)(v33 - 32);
        if ( (*(_BYTE *)v36 & 4) != 0 )
        {
          v37 = *(_BYTE **)(v35 - 16);
          if ( (*v37 & 3) != 0 )
          {
            v38 = *(_QWORD *)(L + 72);
            if ( *(_BYTE *)(v38 + 70) == 2 )
            {
              sub_1802C2780(v38, v37);
            }
            else
            {
              *(_BYTE *)v36 &= ~4u;
              *(_QWORD *)(v36 + 40) = *(_QWORD *)(v38 + 48);
              *(_QWORD *)(v38 + 48) = v36;
            }
          }
        }
      }
      *(_QWORD *)(L + 96) -= 16LL;
    }
  }
  return 1;
}

int getsignalwhitelist(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  _OWORD *v4;
  _OWORD *v5;
  _OWORD *v6;
  __int64 v7;
  int v8;
  __int64 *v9;
  __int64 v10;
  __int64 v11;
  _QWORD *v12;
  unsigned int v13;
  _QWORD *i;
  __int64 v15;
  __int64 v16;
  _QWORD *v17;
  _QWORD *v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;
  __int64 v23;
  _BYTE *v24;
  __int64 v25;
  _QWORD v27[4];
  _QWORD v28[4];

  lua_getfield(L, 4294957294LL, "game");
  lua_getfield(L, 0xFFFFFFFFLL, "GetService");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v2 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v2 + 48);
    *(_QWORD *)(v2 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushlstring(L, "NetworkClient", 13);
  sub_1802B3EA0(L, 2, 1);
  lua_getfield(L, 4294957294LL, "cloneref");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v3 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v3 + 48);
    *(_QWORD *)(v3 + 48) = L;
  }
  v4 = *(_OWORD **)(L + 96);
  v5 = v4 - 2;
  if ( (unsigned __int64)v4 >= 0x20 )
  {
    v6 = v4 - 1;
    do
      *v4-- = *v6--;
    while ( v4 > v5 );
  }
  *v5 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802C1410(L, *(_QWORD *)(L + 96) - 32LL, 1, 0);
  v7 = *(_QWORD *)(L + 96);
  v8 = *(_DWORD *)(v7 - 4);
  if ( v8 == 8 )
  {
    v9 = (__int64 *)(*(_QWORD *)(v7 - 16) + 16LL);
  }
  else if ( v8 == 2 )
  {
    v9 = *(__int64 **)(v7 - 16);
  }
  else
  {
    v9 = nullptr;
  }
  v10 = *v9;
  lua_createtable(L, 0, 0);
  if ( v10 != 0 )
  {
    v11 = *(_QWORD *)(v10 + 384);
    if ( v11 != 0 )
    {
      v12 = *(_QWORD **)(v11 + 8);
      v13 = 1;
      for ( i = (_QWORD *)*v12; i != v12; i = (_QWORD *)*i )
      {
        v15 = i[2];
        if ( v15 != 0 )
        {
          v16 = *(_QWORD *)(v15 + 48);
          if ( v16 != 0 )
          {
            sub_18025BB90(v28, *(_QWORD *)(v16 + 8));
            sub_18025BB90(v27, *(_QWORD *)(v15 + 8));
            lua_createtable(L, 0, 0);
            lua_pushlstring(L, "Event", 5);
            v17 = v27;
            if ( v27[3] > 0xFu )
              v17 = (_QWORD *)v27[0];
            lua_pushlstring(L, v17, v27[2]);
            luaV_settable(L, *(_QWORD *)(L + 96) - 48LL, *(_QWORD *)(L + 96) - 32LL);
            *(_QWORD *)(L + 96) -= 32LL;
            lua_pushlstring(L, "Parent", 6);
            v18 = v28;
            if ( v28[3] > 0xFu )
              v18 = (_QWORD *)v28[0];
            lua_pushlstring(L, v18, v28[2]);
            luaV_settable(L, *(_QWORD *)(L + 96) - 48LL, *(_QWORD *)(L + 96) - 32LL);
            v19 = *(_QWORD *)(L + 96) - 32LL;
            *(_QWORD *)(L + 96) = v19;
            v20 = v13++;
            v21 = *(_QWORD *)(v19 - 32);
            if ( *(_BYTE *)(v21 + 4) != 0 )
              sub_1802C0D00(L);
            *(_OWORD *)sub_1802CED20(L, v21, v20) = *(_OWORD *)(v19 - 16);
            v22 = *(_QWORD *)(L + 96);
            if ( *(int *)(v22 - 4) >= 5 )
            {
              v23 = *(_QWORD *)(v19 - 32);
              if ( (*(_BYTE *)v23 & 4) != 0 )
              {
                v24 = *(_BYTE **)(v22 - 16);
                if ( (*v24 & 3) != 0 )
                {
                  v25 = *(_QWORD *)(L + 72);
                  if ( *(_BYTE *)(v25 + 70) == 2 )
                  {
                    sub_1802C2780(v25, v24);
                  }
                  else
                  {
                    *(_BYTE *)v23 &= ~4u;
                    *(_QWORD *)(v23 + 40) = *(_QWORD *)(v25 + 48);
                    *(_QWORD *)(v25 + 48) = v23;
                  }
                }
              }
            }
            *(_QWORD *)(L + 96) -= 16LL;
            sub_18025EA80(v27);
            sub_18025EA80(v28);
          }
        }
      }
    }
  }
  return 1;
}

int hooksignal(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  _DWORD *v4;
  __int64 v5;
  unsigned int v6;
  unsigned __int64 v7;
  unsigned int v8;
  int v9;
  __int64 v10;
  __int64 v11;
  char v12;
  int v13;
  char v14;
  __int64 v15;
  __int64 (*v16)(_QWORD);
  __int64 v17;
  __int64 v18;
  _OWORD *v19;
  _OWORD *v20;
  __int64 v21;
  int v22;
  __int64 v23;
  __int64 v24;
  __int64 v25;
  _OWORD *v26;
  _OWORD *v27;
  __int128 *v28;
  __int128 v29;
  int v30;
  unsigned __int64 v31;
  unsigned __int64 v32;
  __int128 *v33;
  __int128 v34;
  __int64 v35;

  v1 = *(_DWORD **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v1;
  if ( (unsigned __int64)v1 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  v5 = (__int64)(v1 + 4);
  if ( (unsigned __int64)(v1 + 4) >= v3 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 || *(_DWORD *)(v5 + 12) != 7 )
    tag_error(L, 2, 7);
  v6 = sub_1802B4910(L, 2);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v7 = *(_QWORD *)(L + 88);
  if ( v7 >= *(_QWORD *)(L + 96) )
    v7 = qword_180999D30;
  v8 = 0;
  v9 = *(_DWORD *)(v7 + 12);
  if ( v9 == 8 )
  {
    v10 = *(_QWORD *)v7 + 16LL;
  }
  else if ( v9 == 2 )
  {
    v10 = *(_QWORD *)v7;
  }
  else
  {
    v10 = 0;
  }
  v11 = *(_QWORD *)(L + 16);
  v12 = *(_BYTE *)(v10 + 24);
  v13 = *(_DWORD *)(v11 + 64);
  if ( v11 != 0 && (*(_BYTE *)(v11 + 56) & 0x40) != 0 )
  {
    v14 = 1;
    v15 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v14 = 0;
    v15 = 0x203FFFFFFFFFFF3FLL;
  }
  v16 = qword_18099F098;
  *(_DWORD *)(v11 + 64) = 8;
  *(_QWORD *)(v11 + 56) = v15;
  v17 = v16(*(_QWORD *)qword_18099F080);
  if ( v17 != 0 )
  {
    *(_DWORD *)v17 = 8;
    *(_QWORD *)(v17 + 40) = v15;
  }
  *(_BYTE *)(v10 + 24) = 1;
  lua_getfield(L, 1, "Connect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v18 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v18 + 48);
    *(_QWORD *)(v18 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v19 = *(_OWORD **)(L + 88);
  v20 = *(_OWORD **)(L + 96);
  if ( v19 >= v20 )
    v19 = (_OWORD *)qword_180999D30;
  *v20 = *v19;
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushcclosurek(L, (unsigned int)__call, (unsigned int)Src, 0, 0);
  sub_1802B3EA0(L, 2, 1);
  v21 = *(_QWORD *)(L + 96);
  v22 = *(_DWORD *)(v21 - 4);
  if ( v22 == 8 )
  {
    v23 = *(_QWORD *)(v21 - 16) + 16LL;
  }
  else if ( v22 == 2 )
  {
    v23 = *(_QWORD *)(v21 - 16);
  }
  else
  {
    v23 = 0;
  }
  v24 = *(_QWORD *)(*(_QWORD *)v23 + 16LL);
  lua_getfield(L, 0xFFFFFFFFLL, "Disconnect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v25 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v25 + 48);
    *(_QWORD *)(v25 + 48) = L;
  }
  v26 = *(_OWORD **)(L + 96);
  v27 = v26 - 2;
  if ( (unsigned __int64)v26 >= 0x20 )
  {
    v28 = v26 - 1;
    do
    {
      v29 = *v28--;
      *v26-- = v29;
    }
    while ( v26 > v27 );
  }
  *v27 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802B3EA0(L, 1, 0);
  v31 = *(_QWORD *)(L + 88);
  v32 = *(_QWORD *)(L + 96);
  if ( v31 >= v32 )
    v31 = qword_180999D30;
  v33 = (__int128 *)(v31 + 16);
  if ( v31 + 16 < v32 )
  {
    do
    {
      v34 = *v33++;
      v31 += 16LL;
      *(_OWORD *)(v31 - 16) = v34;
      v32 = *(_QWORD *)(L + 96);
    }
    while ( (unsigned __int64)v33 < v32 );
  }
  *(_QWORD *)(L + 96) = v32 - 16;
  LOBYTE(v30) = 1;
  *(_BYTE *)(v10 + 24) = v12 != 0;
  sub_1803B6D20(v31, L, v13, v30, v14);
  for ( ; v24 != 0; v24 = *(_QWORD *)(v24 + 16) )
  {
    v35 = v8++;
    sub_18037CD30(L, v24, v35, v6);
  }
  return 0;
}

int isconnectionenabled(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  int v6;
  __int64 v7;
  __int64 (__fastcall *v8)();
  _DWORD *v9;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v5 = 0;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v6 == 2 )
  {
    v7 = *(_QWORD *)v2;
  }
  else
  {
    v7 = 0;
  }
  v8 = *(__int64 (__fastcall **)())(*(_QWORD *)v7 + 8LL);
  if ( v4 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v9 = (_DWORD *)L[12];
  LOBYTE(v5) = v8 != guard_check_icall_nop;
  *v9 = v5;
  v9[3] = 1;
  L[12] += 16LL;
  return 1;
}

int isgamescriptconnection(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 v6;
  __int64 v7;
  _QWORD *v8;
  _QWORD *v9;
  _QWORD *v10;
  __int128 v11;
  __int64 v12;
  __int64 v13;
  _DWORD *v14;
  volatile signed __int32 *v16;
  signed __int32 v17;
  signed __int32 v18;
  _DWORD *v19;
  _DWORD *v20;

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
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
  v8 = *(_QWORD **)(*(_QWORD *)v6 + 48LL);
  v9 = *(_QWORD **)(*(_QWORD *)v6 + 56LL);
  if ( IsBadReadPtr(v8, 0x10u)
    || IsBadReadPtr(v9, 0x40u)
    || (v10 = v9 + 3, (_QWORD *)v9[2] == v8)
    || (_QWORD *)*v10 == v8
    || (_QWORD *)v9[7] == v8 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v20 = (_DWORD *)L[12];
      *v20 = 1;
      v20[3] = 1;
      goto LABEL_29;
    }
LABEL_54:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( v8 != v10 )
    v8 = *(_QWORD **)(v7 + 56);
  if ( *v8 == qword_18099D368 )
    v11 = *(_OWORD *)(v8 + 7);
  else
    v11 = *(_OWORD *)(v8 + 13);
  v12 = *(_QWORD *)(v11 + 40);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v13 = *(_QWORD *)(v12 + 16);
  if ( v13 != 0 && (*(_BYTE *)(v13 + 56) & 0x40) != 0 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v14 = (_DWORD *)L[12];
      *v14 = 0;
      v14[3] = 1;
LABEL_29:
      L[12] += 16LL;
      return 1;
    }
    goto LABEL_54;
  }
  v16 = *(volatile signed __int32 **)(v13 + 128);
  if ( v16 != nullptr )
    _InterlockedIncrement(v16 + 3);
  else
    v16 = nullptr;
  if ( v16 == nullptr || *((_DWORD *)v16 + 2) == 0 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v19 = (_DWORD *)L[12];
      *v19 = 1;
      goto LABEL_48;
    }
LABEL_56:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v17 = *((_DWORD *)v16 + 2);
  if ( v17 != 0 )
  {
    while ( 1 )
    {
      v18 = v17;
      v17 = _InterlockedCompareExchange(v16 + 2, v17 + 1, v17);
      if ( v18 == v17 )
        break;
      if ( v17 == 0 )
        goto LABEL_39;
    }
    if ( _InterlockedExchangeAdd(v16 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v16)(v16);
      if ( _InterlockedExchangeAdd(v16 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v16 + 8LL))(v16);
    }
  }
LABEL_39:
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_56;
  v19 = (_DWORD *)L[12];
  *v19 = 0;
LABEL_48:
  v19[3] = 1;
  L[12] += 16LL;
  if ( v16 != nullptr && _InterlockedExchangeAdd(v16 + 3, 0xFFFFFFFF) == 1 )
    (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v16 + 8LL))(v16);
  return 1;
}

int isluaconnection(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  BOOL v8;
  const void *v9;
  _QWORD *v10;
  BOOL *v11;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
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
  v8 = false;
  v9 = *(const void **)(v7 + 48);
  v10 = *(_QWORD **)(v7 + 56);
  if ( !IsBadReadPtr(v9, 0x10u) && !IsBadReadPtr(v10, 0x40u) && (const void *)v10[2] != v9 && (const void *)v10[3] != v9 )
    v8 = v10[7] != (_QWORD)v9;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v11 = (BOOL *)L[12];
  *v11 = v8;
  v11[3] = true;
  L[12] += 16LL;
  return 1;
}

int issignalhooked(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  int v4;
  __int64 v5;
  char v6;
  __int64 v7;
  int v8;
  char v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  _OWORD *v13;
  _OWORD *v14;
  __int64 v15;
  int v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  _OWORD *v20;
  _OWORD *v21;
  _OWORD *v22;
  int v23;
  _OWORD *v24;
  unsigned __int64 v25;
  _OWORD *i;
  __int64 v28;
  __int64 v29;
  _QWORD *v30;
  _QWORD *v31;
  _DWORD *v32;
  _DWORD *v33;
  void *v34;

  v2 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v2 >= *(_QWORD *)(L + 96) )
    v2 = (_DWORD *)qword_180999D30;
  if ( v2[3] != 8 || *(_BYTE *)(*(_QWORD *)v2 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  sub_1802B4910(L, 2);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v3 = *(_QWORD *)(L + 88);
  if ( v3 >= *(_QWORD *)(L + 96) )
    v3 = qword_180999D30;
  v4 = *(_DWORD *)(v3 + 12);
  if ( v4 == 8 )
  {
    v5 = *(_QWORD *)v3 + 16LL;
  }
  else if ( v4 == 2 )
  {
    v5 = *(_QWORD *)v3;
  }
  else
  {
    v5 = 0;
  }
  v6 = *(_BYTE *)(v5 + 24);
  v7 = *(_QWORD *)(L + 16);
  v8 = *(_DWORD *)(v7 + 64);
  if ( v7 != 0 && (*(_BYTE *)(v7 + 56) & 0x40) != 0 )
  {
    v9 = 1;
    v10 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v9 = 0;
    v10 = 0x203FFFFFFFFFFF3FLL;
  }
  *(_DWORD *)(v7 + 64) = 8;
  *(_QWORD *)(v7 + 56) = v10;
  v11 = qword_18099F098(*(_QWORD *)qword_18099F080);
  if ( v11 != 0 )
  {
    *(_DWORD *)v11 = 8;
    *(_QWORD *)(v11 + 40) = v10;
  }
  *(_BYTE *)(v5 + 24) = 1;
  lua_getfield(L, 1, "Connect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v12 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v12 + 48);
    *(_QWORD *)(v12 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_54;
  }
  v13 = *(_OWORD **)(L + 88);
  v14 = *(_OWORD **)(L + 96);
  if ( v13 >= v14 )
    v13 = (_OWORD *)qword_180999D30;
  *v14 = *v13;
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushcclosurek(L, (unsigned int)__call, (unsigned int)Src, 0, 0);
  sub_1802B3EA0(L, 2, 1);
  v15 = *(_QWORD *)(L + 96);
  v16 = *(_DWORD *)(v15 - 4);
  if ( v16 == 8 )
  {
    v17 = *(_QWORD *)(v15 - 16) + 16LL;
  }
  else if ( v16 == 2 )
  {
    v17 = *(_QWORD *)(v15 - 16);
  }
  else
  {
    v17 = 0;
  }
  v18 = *(_QWORD *)(*(_QWORD *)v17 + 16LL);
  lua_getfield(L, 0xFFFFFFFFLL, "Disconnect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v19 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v19 + 48);
    *(_QWORD *)(v19 + 48) = L;
  }
  v20 = *(_OWORD **)(L + 96);
  v21 = v20 - 2;
  if ( (unsigned __int64)v20 >= 0x20 )
  {
    v22 = v20 - 1;
    do
      *v20-- = *v22--;
    while ( v20 > v21 );
  }
  *v21 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802B3EA0(L, 1, 0);
  v24 = *(_OWORD **)(L + 88);
  v25 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v24 >= v25 )
    v24 = (_OWORD *)qword_180999D30;
  for ( i = v24 + 1; (unsigned __int64)i < v25; v25 = *(_QWORD *)(L + 96) )
    *v24++ = *i++;
  *(_QWORD *)(L + 96) = v25 - 16;
  *(_BYTE *)(v5 + 24) = v6 != 0;
  LOBYTE(v23) = 1;
  sub_1803B6D20((_DWORD)v24, L, v8, v23, v9);
  if ( v18 == 0 )
    return 0;
  v28 = *(_QWORD *)(v18 + 32);
  v29 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v34 = operator new(0x4C0u);
    memset(v34, 0, 0x4C0u);
    memset(v34, 0, 0x4C0u);
    v29 = sub_180319940(v34);
    qword_18099F340 = v29;
  }
  v30 = *(_QWORD **)(v29 + 616);
  v31 = (_QWORD *)*v30;
  if ( (_QWORD *)*v30 != v30 )
  {
    while ( v31[6] != v28 )
    {
      v31 = (_QWORD *)*v31;
      if ( v31 == v30 )
        goto LABEL_47;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v33 = *(_DWORD **)(L + 96);
      *v33 = 1;
      v33[3] = 1;
      goto LABEL_53;
    }
LABEL_54:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_47:
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_54;
  }
  v32 = *(_DWORD **)(L + 96);
  *v32 = 0;
  v32[3] = 1;
LABEL_53:
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int iswaitingconnection(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  int v6;
  __int64 v7;
  __int64 v8;
  _QWORD *v9;
  _QWORD *v10;
  int *v11;
  _DWORD *v13;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
  if ( v2 >= v4 )
    v2 = qword_180999D30;
  v5 = 0;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v6 == 2 )
  {
    v7 = *(_QWORD *)v2;
  }
  else
  {
    v7 = 0;
  }
  v8 = *(_QWORD *)v7;
  v9 = *(_QWORD **)(*(_QWORD *)v7 + 48LL);
  v10 = *(_QWORD **)(*(_QWORD *)v7 + 56LL);
  if ( IsBadReadPtr(v9, 0x10u)
    || IsBadReadPtr(v10, 0x40u)
    || (_QWORD *)v10[2] == v9
    || (_QWORD *)v10[3] == v9
    || (_QWORD *)v10[7] == v9 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v13 = (_DWORD *)L[12];
      *v13 = 0;
      v13[3] = 1;
      goto LABEL_24;
    }
LABEL_29:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( v9 != v10 + 3 )
    v9 = *(_QWORD **)(v8 + 56);
  if ( *v9 == qword_18099D368 )
    v5 = 1;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_29;
  v11 = (int *)L[12];
  *v11 = v5;
  v11[3] = 1;
LABEL_24:
  L[12] += 16LL;
  return 1;
}

int replicatesignal(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  __int64 v5;
  int v6;
  __int64 **v7;
  __int64 *v8;
  __int64 v9;
  __int64 v10;
  unsigned __int64 v11;
  void *v12;
  unsigned int v13;
  __int64 v14;
  __int64 i;
  __int64 v16;
  int v17;
  int v18;
  int v19;
  double v20;
  int v21;
  float v22;
  _OWORD *v23;
  __int64 *v24;
  __int64 v25;
  __int64 v26;
  signed __int32 v27;
  signed __int32 v28;
  __int64 v29;
  volatile signed __int32 *v30;
  void *v31;
  int v33;
  int v34;
  _QWORD v35[2];
  __int128 v36;
  __int128 v37;
  __int128 v38;
  __int128 v39;
  __int128 v40;
  void *Src[2];
  void *v42;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  v5 = (__int64)(v3 - v2) >> 4;
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  v6 = *(_DWORD *)(v2 + 12);
  if ( v6 == 8 )
  {
    v7 = (__int64 **)(*(_QWORD *)v2 + 16LL);
  }
  else if ( v6 == 2 )
  {
    v7 = *(__int64 ***)v2;
  }
  else
  {
    v7 = nullptr;
  }
  v8 = *v7;
  v9 = **v7;
  v10 = (unsigned int)(v5 - 1);
  if ( (int)v10 != (*(_QWORD *)(v9 + 104) - *(_QWORD *)(v9 + 96)) / 112LL )
  {
    v33 = sub_180381250(v9 + 96);
    luaL_errorL(L, "Excepted %d args, got %d args", v33, v34);
  }
  *(__m128i *)Src = 0;
  v42 = nullptr;
  v11 = (*(_QWORD *)(v9 + 104) - *(_QWORD *)(v9 + 96)) / 112LL;
  if ( v11 != 0 )
  {
    if ( v11 > 0x333333333333333LL )
      sub_180261660();
    v12 = (void *)sub_180262340(80 * v11);
    memmove(v12, Src[0], (char *)Src[1] - (char *)Src[0]);
    sub_1803817A0(Src, v12, 0, v11);
  }
  v13 = 2;
  v14 = *(_QWORD *)(v9 + 96);
  for ( i = *(_QWORD *)(v9 + 104); v14 != i; v14 += 112 )
  {
    v36 = 0;
    v37 = 0;
    v38 = 0;
    v39 = 0;
    v40 = 0;
    LOBYTE(v10) = 1;
    qword_18099D280(L, v13, &v36, v10, 0);
    v16 = *(_QWORD *)(v14 + 8);
    if ( (_QWORD)v36 == 0 || *(_DWORD *)(v36 + 48) != *(_DWORD *)(v16 + 48) )
    {
      v17 = *(_DWORD *)(v16 + 48);
      if ( v17 == 2 )
      {
        v18 = *(_DWORD *)(v36 + 48);
        if ( v18 != 2 && (unsigned int)(v18 - 4) > 1 )
          goto LABEL_50;
        *(_QWORD *)&v36 = *(_QWORD *)(v14 + 8);
        LODWORD(v37) = (int)lua_tonumberx(L, v13, 0);
      }
      else if ( v17 == 3 )
      {
        v19 = *(_DWORD *)(v36 + 48);
        if ( v19 != 2 && (unsigned int)(v19 - 4) > 1 )
          goto LABEL_50;
        *(_QWORD *)&v36 = *(_QWORD *)(v14 + 8);
        v20 = lua_tonumberx(L, v13, 0);
        *(_QWORD *)&v37 = llround(v20);
      }
      else
      {
        if ( v17 != 4 || (v21 = *(_DWORD *)(v36 + 48)) != 2 && (unsigned int)(v21 - 4) > 1 )
LABEL_50:
          luaL_errorL(L, "Unsupported argument type");
        *(_QWORD *)&v36 = *(_QWORD *)(v14 + 8);
        v22 = lua_tonumberx(L, v13, 0);
        *(float *)&v37 = v22;
      }
    }
    v23 = Src[1];
    if ( Src[1] == v42 )
    {
      sub_180381620(Src, Src[1], &v36);
    }
    else
    {
      *(_OWORD *)Src[1] = v36;
      v23[1] = v37;
      v23[2] = v38;
      v23[3] = v39;
      v23[4] = v40;
      Src[1] = (char *)Src[1] + 80;
    }
    ++v13;
  }
  v35[1] = 0;
  v35[0] = 0;
  v24 = *v7;
  v25 = 0;
  v26 = (*v7)[4];
  if ( v26 != 0 )
  {
    v27 = *(_DWORD *)(v26 + 8);
    if ( v27 != 0 )
    {
      while ( 1 )
      {
        v28 = v27;
        v27 = _InterlockedCompareExchange((volatile signed __int32 *)(v26 + 8), v27 + 1, v27);
        if ( v28 == v27 )
          break;
        if ( v27 == 0 )
          goto LABEL_44;
      }
      v29 = v24[3];
      v30 = (volatile signed __int32 *)v24[4];
      v25 = v29;
      if ( v30 != nullptr && _InterlockedExchangeAdd(v30 + 2, 0xFFFFFFFF) == 1 )
      {
        (**(void (***)(volatile signed __int32 *))v30)(v30);
        v25 = v29;
        if ( _InterlockedExchangeAdd(v30 + 3, 0xFFFFFFFF) == 1 )
        {
          (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v30 + 8LL))(v30);
          v25 = v29;
        }
      }
    }
  }
LABEL_44:
  (*(void (**)(__int64, __int64, void **, _QWORD *))(*(_QWORD *)v25 + 24LL))(v25, *v8, Src, v35);
  v31 = Src[0];
  if ( Src[0] != nullptr )
  {
    if ( (unsigned __int64)(80 * ((signed __int64)((__int64)v42 - (unsigned __int64)Src[0]) / 80)) >= 0x1000 )
    {
      v31 = *((void **)Src[0] - 1);
      if ( (unsigned __int64)((char *)Src[0] - (char *)v31 - 8) > 0x1F )
        invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    j_j_free_0(v31);
  }
  return 0;
}

int restoresignal(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  int v4;
  __int64 v5;
  char v6;
  __int64 v7;
  int v8;
  char v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  _OWORD *v13;
  _OWORD *v14;
  __int64 v15;
  int v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  _OWORD *v20;
  _OWORD *v21;
  _OWORD *v22;
  int v23;
  _OWORD *v24;
  unsigned __int64 v25;
  _OWORD *i;
  __int64 v27;
  _QWORD *v28;
  _QWORD *v29;
  _QWORD *v30;
  __int64 v31;
  __int64 v32;
  _QWORD *v33;
  unsigned __int64 v34;
  _QWORD *v35;
  _QWORD *v36;
  __int64 v37;
  __int64 v38;
  void *v40;

  v2 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v2 >= *(_QWORD *)(L + 96) )
    v2 = (_DWORD *)qword_180999D30;
  if ( v2[3] != 8 || *(_BYTE *)(*(_QWORD *)v2 + 3LL) != 57 )
    luaL_typeerrorL(L, 1, "RBXSignalScript");
  sub_1802B4910(L, 2);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v3 = *(_QWORD *)(L + 88);
  if ( v3 >= *(_QWORD *)(L + 96) )
    v3 = qword_180999D30;
  v4 = *(_DWORD *)(v3 + 12);
  if ( v4 == 8 )
  {
    v5 = *(_QWORD *)v3 + 16LL;
  }
  else if ( v4 == 2 )
  {
    v5 = *(_QWORD *)v3;
  }
  else
  {
    v5 = 0;
  }
  v6 = *(_BYTE *)(v5 + 24);
  v7 = *(_QWORD *)(L + 16);
  v8 = *(_DWORD *)(v7 + 64);
  if ( v7 != 0 && (*(_BYTE *)(v7 + 56) & 0x40) != 0 )
  {
    v9 = 1;
    v10 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v9 = 0;
    v10 = 0x203FFFFFFFFFFF3FLL;
  }
  *(_DWORD *)(v7 + 64) = 8;
  *(_QWORD *)(v7 + 56) = v10;
  v11 = qword_18099F098(*(_QWORD *)qword_18099F080);
  if ( v11 != 0 )
  {
    *(_DWORD *)v11 = 8;
    *(_QWORD *)(v11 + 40) = v10;
  }
  *(_BYTE *)(v5 + 24) = 1;
  lua_getfield(L, 1, "Connect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v12 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v12 + 48);
    *(_QWORD *)(v12 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v13 = *(_OWORD **)(L + 88);
  v14 = *(_OWORD **)(L + 96);
  if ( v13 >= v14 )
    v13 = (_OWORD *)qword_180999D30;
  *v14 = *v13;
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushcclosurek(L, (unsigned int)__call, (unsigned int)Src, 0, 0);
  sub_1802B3EA0(L, 2, 1);
  v15 = *(_QWORD *)(L + 96);
  v16 = *(_DWORD *)(v15 - 4);
  if ( v16 == 8 )
  {
    v17 = *(_QWORD *)(v15 - 16) + 16LL;
  }
  else if ( v16 == 2 )
  {
    v17 = *(_QWORD *)(v15 - 16);
  }
  else
  {
    v17 = 0;
  }
  v18 = *(_QWORD *)(*(_QWORD *)v17 + 16LL);
  lua_getfield(L, 0xFFFFFFFFLL, "Disconnect");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v19 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v19 + 48);
    *(_QWORD *)(v19 + 48) = L;
  }
  v20 = *(_OWORD **)(L + 96);
  v21 = v20 - 2;
  if ( (unsigned __int64)v20 >= 0x20 )
  {
    v22 = v20 - 1;
    do
      *v20-- = *v22--;
    while ( v20 > v21 );
  }
  *v21 = *(_OWORD *)*(_QWORD *)(L + 96);
  sub_1802B3EA0(L, 1, 0);
  v24 = *(_OWORD **)(L + 88);
  v25 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v24 >= v25 )
    v24 = (_OWORD *)qword_180999D30;
  for ( i = v24 + 1; (unsigned __int64)i < v25; v25 = *(_QWORD *)(L + 96) )
    *v24++ = *i++;
  *(_QWORD *)(L + 96) = v25 - 16;
  *(_BYTE *)(v5 + 24) = v6 != 0;
  LOBYTE(v23) = 1;
  sub_1803B6D20((_DWORD)v24, L, v8, v23, v9);
  if ( v18 != 0 )
  {
    v27 = *(_QWORD *)(v18 + 32);
    v28 = (_QWORD *)qword_18099F340;
    if ( qword_18099F340 == 0 )
    {
      v40 = operator new(0x4C0u);
      memset(v40, 0, 0x4C0u);
      memset(v40, 0, 0x4C0u);
      v28 = (_QWORD *)sub_180319940(v40);
      qword_18099F340 = (__int64)v28;
    }
    v29 = (_QWORD *)v28[77];
    v30 = (_QWORD *)*v29;
    if ( (_QWORD *)*v29 != v29 )
    {
      while ( 1 )
      {
        v31 = v30[2];
        if ( v30[6] == v27 )
          break;
LABEL_60:
        v30 = (_QWORD *)*v30;
        if ( v30 == v29 )
          return 0;
      }
      *(_DWORD *)(v30[5] + 52LL) = HIDWORD(v30[3]);
      v32 = v28[79];
      v33 = *(_QWORD **)(v32
                       + 16
                       * (v28[82]
                        & (0x100000001B3LL
                         * (HIBYTE(v31)
                          ^ (0x100000001B3LL
                           * (BYTE6(v31)
                            ^ (0x100000001B3LL
                             * (BYTE5(v31)
                              ^ (0x100000001B3LL
                               * (BYTE4(v31)
                                ^ (0x100000001B3LL
                                 * (BYTE3(v31)
                                  ^ (0x100000001B3LL
                                   * (BYTE2(v31)
                                    ^ (0x100000001B3LL
                                     * (BYTE1(v31) ^ (0x100000001B3LL * ((unsigned __int8)v31 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                       + 8);
      if ( v33 != (_QWORD *)v28[77] )
      {
        if ( v31 == v33[2] )
          goto LABEL_51;
        while ( v33 != *(_QWORD **)(v32
                                  + 16
                                  * (v28[82]
                                   & (0x100000001B3LL
                                    * (HIBYTE(v31)
                                     ^ (0x100000001B3LL
                                      * (BYTE6(v31)
                                       ^ (0x100000001B3LL
                                        * (BYTE5(v31)
                                         ^ (0x100000001B3LL
                                          * (BYTE4(v31)
                                           ^ (0x100000001B3LL
                                            * (BYTE3(v31)
                                             ^ (0x100000001B3LL
                                              * (BYTE2(v31)
                                               ^ (0x100000001B3LL
                                                * (BYTE1(v31)
                                                 ^ (0x100000001B3LL * ((unsigned __int8)v31 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v33 = (_QWORD *)v33[1];
          if ( v31 == v33[2] )
            goto LABEL_51;
        }
      }
      v33 = nullptr;
LABEL_51:
      if ( v33 != nullptr )
      {
        v34 = 2
            * ((0x100000001B3LL
              * (HIBYTE(v31)
               ^ (0x100000001B3LL
                * (BYTE6(v31)
                 ^ (0x100000001B3LL
                  * (BYTE5(v31)
                   ^ (0x100000001B3LL
                    * (BYTE4(v31)
                     ^ (0x100000001B3LL
                      * (BYTE3(v31)
                       ^ (0x100000001B3LL
                        * (BYTE2(v31)
                         ^ (0x100000001B3LL
                          * (BYTE1(v31) ^ (0x100000001B3LL * ((unsigned __int8)v31 ^ 0xCBF29CE484222325uLL))))))))))))))))
             & v28[82]);
        v35 = (_QWORD *)(v32 + 8 * v34);
        v36 = (_QWORD *)*v35;
        if ( (_QWORD *)v35[1] == v33 )
        {
          if ( v36 == v33 )
          {
            v37 = v28[77];
            *(_QWORD *)(v32 + 8 * v34) = v37;
          }
          else
          {
            v37 = v33[1];
          }
          v35[1] = v37;
        }
        else if ( v36 == v33 )
        {
          *(_QWORD *)(v32 + 8 * v34) = *v33;
        }
        v38 = *v33;
        --v28[78];
        *(_QWORD *)v33[1] = v38;
        *(_QWORD *)(v38 + 8) = v33[1];
        j_j_free_0(v33);
      }
      goto LABEL_60;
    }
  }
  return 0;
}

int setconnectionenabled(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 v6;
  int v7;
  __int64 v8;
  __int64 *v9;
  int v10;
  bool v11;
  __int64 v12;
  int v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  __int64 v17;
  __int64 v19;
  void *v20;
  _BYTE v21[40];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 8 )
    luaL_typeerrorL(L, 1, "RBXConnectionScript");
  v5 = (_DWORD *)(v2 + 16);
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 1 )
    tag_error(L, 2, 1);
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
  v19 = *v9;
  if ( (unsigned __int64)v5 >= v3 )
    v5 = (_DWORD *)qword_180999D30;
  v10 = v5[3];
  v11 = v10 != 0 && (v10 != 1 || *v5 != 0);
  v12 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v20 = operator new(0x4C0u);
    memset(v20, 0, 0x4C0u);
    memset(v20, 0, 0x4C0u);
    v12 = sub_180319940(v20);
    qword_18099F340 = v12;
  }
  v20 = (void *)(v12 + 880);
  if ( _Mtx_lock((_Mtx_t)(v12 + 880)) == 0 )
  {
    v13 = *(_DWORD *)(v12 + 956);
    if ( v13 == 0x7FFFFFFF )
      goto LABEL_30;
    sub_1803455F0(v12 + 816, v21, &v19, v19 + 8);
    _Mtx_unlock((_Mtx_t)(v12 + 880));
    if ( !v11 )
    {
      *(_QWORD *)(v19 + 8) = guard_check_icall_nop;
      return 0;
    }
    if ( _Mtx_lock((_Mtx_t)(v12 + 880)) == 0 )
    {
      v13 = *(_DWORD *)(v12 + 956);
      if ( v13 == 0x7FFFFFFF )
      {
LABEL_30:
        *(_DWORD *)(v12 + 956) = v13 - 1;
        std::_Throw_Cpp_error(6);
        __debugbreak();
      }
      v14 = *(_QWORD *)(v12 + 840);
      v15 = *(_QWORD *)(v14
                      + 16
                      * (*(_QWORD *)(v12 + 864)
                       & (0x100000001B3LL
                        * (HIBYTE(v19)
                         ^ (0x100000001B3LL
                          * (BYTE6(v19)
                           ^ (0x100000001B3LL
                            * (BYTE5(v19)
                             ^ (0x100000001B3LL
                              * (BYTE4(v19)
                               ^ (0x100000001B3LL
                                * (BYTE3(v19)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(v19)
                                   ^ (0x100000001B3LL
                                    * (BYTE1(v19) ^ (0x100000001B3LL * ((unsigned __int8)v19 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                      + 8);
      v16 = *(_QWORD *)(v12 + 824);
      if ( v15 == v16 )
        goto LABEL_36;
      v17 = *(_QWORD *)(v14
                      + 16
                      * (*(_QWORD *)(v12 + 864)
                       & (0x100000001B3LL
                        * (HIBYTE(v19)
                         ^ (0x100000001B3LL
                          * (BYTE6(v19)
                           ^ (0x100000001B3LL
                            * (BYTE5(v19)
                             ^ (0x100000001B3LL
                              * (BYTE4(v19)
                               ^ (0x100000001B3LL
                                * (BYTE3(v19)
                                 ^ (0x100000001B3LL
                                  * (BYTE2(v19)
                                   ^ (0x100000001B3LL
                                    * (BYTE1(v19) ^ (0x100000001B3LL * ((unsigned __int8)v19 ^ 0xCBF29CE484222325uLL))))))))))))))))));
      if ( v19 != *(_QWORD *)(v15 + 16) )
      {
        while ( v15 != v17 )
        {
          v15 = *(_QWORD *)(v15 + 8);
          if ( v19 == *(_QWORD *)(v15 + 16) )
            goto LABEL_37;
        }
LABEL_36:
        v15 = 0;
      }
LABEL_37:
      if ( v15 != 0 )
        v16 = v15;
      if ( v16 != *(_QWORD *)(v12 + 824) )
        v8 = *(_QWORD *)(v16 + 24);
      _Mtx_unlock((_Mtx_t)(v12 + 880));
      if ( v8 != 0 )
        *(_QWORD *)(v19 + 8) = v8;
      return 0;
    }
  }
  std::_Throw_Cpp_error(5);
  __debugbreak();
}

