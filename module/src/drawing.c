#include <lua.h>

int Fonts_new(lua_State *L)
{
  void **v2;
  void **v3;
  unsigned __int64 v4;
  size_t v5;
  void **v6;
  void **v7;
  void **v8;
  void **v9;
  void **v10;
  void **v11;
  void **v12;
  __m128i v13;
  void **v14;
  void **v15;
  void **v16;
  void **v17;
  void **v18;
  void **v19;
  void **v20;
  void **v21;
  __int64 v22;
  __m128i *v23;
  __m128i *v24;
  __int64 v25;
  __m128i v27;
  __m128i v28;
  void *Buf1[2];
  size_t Size;
  unsigned __int64 v31;

  if ( lua_tolstring(L, 1, &v28) == 0 )
    tag_error(L, 1, 5);
  *(_OWORD *)Buf1 = 0;
  Size = 0;
  v31 = 0;
  sub_18025BD60(Buf1);
  v2 = Buf1;
  v3 = (void **)Buf1[0];
  v4 = v31;
  if ( v31 > 0xF )
    v2 = (void **)Buf1[0];
  v5 = Size;
  if ( Size != 4 || memcmp(v2, "Line", 4u) != 0 )
  {
    v6 = Buf1;
    if ( v4 > 0xF )
      v6 = v3;
    if ( v5 != 6 || memcmp(v6, "Circle", 6u) != 0 )
    {
      v7 = Buf1;
      if ( v4 > 0xF )
        v7 = v3;
      if ( v5 != 6 || memcmp(v7, "Shader", 6u) != 0 )
      {
        v8 = Buf1;
        if ( v4 > 0xF )
          v8 = v3;
        if ( v5 != 6 || memcmp(v8, "Square", 6u) != 0 )
        {
          v9 = Buf1;
          if ( v4 > 0xF )
            v9 = v3;
          if ( v5 != 4 || memcmp(v9, "Quad", 4u) != 0 )
          {
            v10 = Buf1;
            if ( v4 > 0xF )
              v10 = v3;
            if ( v5 != 8 || memcmp(v10, "Triangle", 8u) != 0 )
            {
              v11 = Buf1;
              if ( v4 > 0xF )
                v11 = v3;
              if ( v5 != 4 || memcmp(v11, "Text", 4u) != 0 )
              {
                v12 = Buf1;
                if ( v4 > 0xF )
                  v12 = v3;
                if ( v5 != 5 || memcmp(v12, "Image", 5u) != 0 )
                  luaL_argerrorL(L, 1, "Invalid drawing type");
              }
            }
          }
        }
      }
    }
  }
  v13.m128i_i64[1] = (__int64)operator new(0x2A8u);
  v28.m128i_i64[0] = v13.m128i_i64[1];
  *(_OWORD *)v13.m128i_i64[1] = 0;
  *(_DWORD *)(v13.m128i_i64[1] + 8) = 1;
  *(_DWORD *)(v13.m128i_i64[1] + 12) = 1;
  *(_QWORD *)v13.m128i_i64[1] = &std::_Ref_count_obj2<Latte::Objects::Drawing>::`vftable';
  v13.m128i_i64[0] = v13.m128i_i64[1] + 16;
  memset((void *)(v13.m128i_i64[1] + 16), 0, 0x298u);
  sub_180325D90(v13.m128i_i64[1] + 16);
  v27 = v13;
  *(_BYTE *)(v13.m128i_i64[1] + 68) = 0;
  *(_DWORD *)(v13.m128i_i64[1] + 64) = 1065353216;
  *(__int128 *)(v13.m128i_i64[1] + 48) = xmmword_18091AB00;
  *(_QWORD *)(v13.m128i_i64[1] + 40) = 1;
  v14 = Buf1;
  if ( v4 > 0xF )
    v14 = v3;
  if ( v5 == 4 && memcmp(v14, "Line", 4u) == 0 )
  {
    *(_BYTE *)(v13.m128i_i64[1] + 32) = 0;
    *(_DWORD *)(v13.m128i_i64[1] + 88) = 1065353216;
  }
  else
  {
    v15 = Buf1;
    if ( v4 > 0xF )
      v15 = v3;
    if ( v5 == 6 && memcmp(v15, "Circle", 6u) == 0 )
    {
      *(_BYTE *)(v13.m128i_i64[1] + 32) = 1;
      *(_DWORD *)(v13.m128i_i64[1] + 100) = 12;
      *(_DWORD *)(v13.m128i_i64[1] + 104) = 1084227584;
      *(_DWORD *)(v13.m128i_i64[1] + 92) = 1140457472;
      *(_DWORD *)(v13.m128i_i64[1] + 96) = 1140457472;
      *(_DWORD *)(v13.m128i_i64[1] + 108) = 1065353216;
      *(_BYTE *)(v13.m128i_i64[1] + 112) = 0;
    }
    else
    {
      v16 = Buf1;
      if ( v4 > 0xF )
        v16 = v3;
      if ( v5 == 6 && memcmp(v16, "Shader", 6u) == 0 )
      {
        *(_BYTE *)(v13.m128i_i64[1] + 32) = 7;
        *(_OWORD *)(v13.m128i_i64[1] + 416) = 0u;
        *(_WORD *)(v13.m128i_i64[1] + 512) = 0;
        *(_QWORD *)(v13.m128i_i64[1] + 664) = 0;
        *(_DWORD *)(v13.m128i_i64[1] + 672) = 0;
      }
      else
      {
        v17 = Buf1;
        if ( v4 > 0xF )
          v17 = v3;
        if ( v5 == 6 && memcmp(v17, "Square", 6u) == 0 )
        {
          *(_BYTE *)(v13.m128i_i64[1] + 32) = 2;
          *(_DWORD *)(v13.m128i_i64[1] + 124) = 1140457472;
          *(_DWORD *)(v13.m128i_i64[1] + 128) = 1140457472;
          *(_DWORD *)(v13.m128i_i64[1] + 116) = 1065353216;
          *(_DWORD *)(v13.m128i_i64[1] + 120) = 1065353216;
          *(_DWORD *)(v13.m128i_i64[1] + 132) = 1065353216;
          *(_BYTE *)(v13.m128i_i64[1] + 136) = 0;
        }
        else
        {
          v18 = Buf1;
          if ( v4 > 0xF )
            v18 = v3;
          if ( v5 == 4 && memcmp(v18, "Quad", 4u) == 0 )
          {
            *(_BYTE *)(v13.m128i_i64[1] + 32) = 3;
            *(_OWORD *)(v13.m128i_i64[1] + 140) = 0u;
            *(_OWORD *)(v13.m128i_i64[1] + 156) = 0u;
            *(_DWORD *)(v13.m128i_i64[1] + 172) = 1065353216;
            *(_BYTE *)(v13.m128i_i64[1] + 176) = 0;
          }
          else
          {
            v19 = Buf1;
            if ( v4 > 0xF )
              v19 = v3;
            if ( v5 == 8 && memcmp(v19, "Triangle", 8u) == 0 )
            {
              *(_BYTE *)(v13.m128i_i64[1] + 32) = 4;
              *(_OWORD *)(v13.m128i_i64[1] + 180) = 0u;
              *(_QWORD *)(v13.m128i_i64[1] + 196) = 0;
              *(_DWORD *)(v13.m128i_i64[1] + 204) = 1065353216;
              *(_BYTE *)(v13.m128i_i64[1] + 208) = 0;
            }
            else
            {
              v20 = Buf1;
              if ( v4 > 0xF )
                v20 = v3;
              if ( v5 == 4 && memcmp(v20, "Text", 4u) == 0 )
              {
                *(_BYTE *)(v13.m128i_i64[1] + 32) = 5;
                *(_BYTE *)(v13.m128i_i64[1] + 284) = 0;
                sub_18025EB00((void *)(v13.m128i_i64[1] + 216), "Hello World", 0xBu);
                *(_DWORD *)(v13.m128i_i64[1] + 264) = 1140457472;
                *(_DWORD *)(v13.m128i_i64[1] + 268) = 1140457472;
                *(_DWORD *)(v13.m128i_i64[1] + 280) = 1084227584;
                *(_WORD *)(v13.m128i_i64[1] + 285) = 0;
                *(__int128 *)(v13.m128i_i64[1] + 248) = xmmword_18091AAE0;
                *(_DWORD *)(v13.m128i_i64[1] + 288) = 1065353216;
              }
              else
              {
                v21 = Buf1;
                if ( v4 > 0xF )
                  v21 = v3;
                if ( v5 == 5 && memcmp(v21, "Image", 5u) == 0 )
                {
                  *(_BYTE *)(v13.m128i_i64[1] + 32) = 6;
                  *(_DWORD *)(v13.m128i_i64[1] + 328) = 1140457472;
                  *(_DWORD *)(v13.m128i_i64[1] + 332) = 1140457472;
                  *(_WORD *)(v13.m128i_i64[1] + 348) = 0;
                }
              }
            }
          }
        }
      }
    }
  }
  v22 = sub_180312C60();
  v28.m128i_i64[0] = v22 + 24;
  if ( _Mtx_lock((_Mtx_t)(v22 + 24)) != 0 )
  {
    std::_Throw_Cpp_error(5);
    __debugbreak();
  }
  if ( *(_DWORD *)(v22 + 100) == 0x7FFFFFFF )
  {
    *(_DWORD *)(v22 + 100) = 2147483646;
    std::_Throw_Cpp_error(6);
  }
  v23 = *(__m128i **)(v22 + 8);
  if ( v23 == *(__m128i **)(v22 + 16) )
  {
    sub_18039BF00(v22, v23, &v27);
    v13 = v27;
  }
  else
  {
    v23->m128i_i64[0] = 0;
    v23->m128i_i64[1] = 0;
    _InterlockedIncrement((volatile signed __int32 *)(v13.m128i_i64[1] + 8));
    *v23 = v13;
    *(_QWORD *)(v22 + 8) += 16LL;
  }
  _Mtx_unlock((_Mtx_t)(v22 + 24));
  if ( v13.m128i_i64[1] != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v13.m128i_i64[1] + 8));
  v28 = v27;
  v24 = (__m128i *)lua_newuserdatatagged(L, 16, 127);
  v24->m128i_i64[0] = 0;
  v24->m128i_i64[1] = 0;
  if ( v13.m128i_i64[1] != 0 )
    _InterlockedIncrement((volatile signed __int32 *)(v13.m128i_i64[1] + 8));
  *v24 = v13;
  v25 = (*(__int64 (**)(__int64))(*(_QWORD *)v13.m128i_i64[0] + 8LL))(v13.m128i_i64[0]);
  lua_getfield(L, 4294957296LL, v25);
  lua_setmetatable(L, 4294967294LL);
  if ( v13.m128i_i64[1] != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(v13.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(__int64))v13.m128i_i64[1])(v13.m128i_i64[1]);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)(v13.m128i_i64[1] + 12), 0xFFFFFFFF) == 1 )
      (*(void (**)(__int64))(*(_QWORD *)v13.m128i_i64[1] + 8LL))(v13.m128i_i64[1]);
  }
  if ( v13.m128i_i64[1] != 0
    && _InterlockedExchangeAdd((volatile signed __int32 *)(v13.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(__int64))v13.m128i_i64[1])(v13.m128i_i64[1]);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)(v13.m128i_i64[1] + 12), 0xFFFFFFFF) == 1 )
      (*(void (**)(__int64))(*(_QWORD *)v13.m128i_i64[1] + 8LL))(v13.m128i_i64[1]);
  }
  sub_18025EA80(Buf1);
  return 1;
}

int cleardrawcache(lua_State *L)
{
  __int64 v0;

  v0 = sub_180312C60();
  sub_1803896C0(v0);
  return 0;
}

int getalldrawobjects(lua_State *L)
{
  __int64 v2;
  unsigned int v3;
  __int64 *v4;
  __int64 *v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  volatile signed __int32 *v9;
  _QWORD *v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  _BYTE *v17;
  __int64 v18;

  v2 = sub_180312C60();
  v3 = 1;
  lua_createtable(L, 0, 0);
  v4 = *(__int64 **)v2;
  v5 = *(__int64 **)(v2 + 8);
  if ( *(__int64 **)v2 != v5 )
  {
    do
    {
      v6 = *v4;
      v7 = v4[1];
      if ( v7 != 0 )
        _InterlockedIncrement((volatile signed __int32 *)(v7 + 8));
      v8 = *v4;
      v9 = (volatile signed __int32 *)v4[1];
      v10 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
      *v10 = 0;
      v10[1] = 0;
      if ( v9 != nullptr )
        _InterlockedIncrement(v9 + 2);
      *v10 = v8;
      v10[1] = v9;
      v11 = (*(__int64 (**)(__int64))(*(_QWORD *)v6 + 8LL))(v6);
      lua_getfield(L, 4294957296LL, v11);
      lua_setmetatable(L, 4294967294LL);
      if ( v9 != nullptr && _InterlockedExchangeAdd(v9 + 2, 0xFFFFFFFF) == 1 )
      {
        (**(void (***)(volatile signed __int32 *))v9)(v9);
        if ( _InterlockedExchangeAdd(v9 + 3, 0xFFFFFFFF) == 1 )
          (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v9 + 8LL))(v9);
      }
      v12 = v3++;
      v13 = *(_QWORD *)(L + 96);
      v14 = *(_QWORD *)(v13 - 32);
      if ( *(_BYTE *)(v14 + 4) != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, v14, v12) = *(_OWORD *)(v13 - 16);
      v15 = *(_QWORD *)(L + 96);
      if ( *(int *)(v15 - 4) >= 5 )
      {
        v16 = *(_QWORD *)(v13 - 32);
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
      *(_QWORD *)(L + 96) -= 16LL;
      v4 += 2;
    }
    while ( v4 != v5 );
  }
  return 1;
}

int getfpscap(lua_State *L)
{
  double v2;
  __int64 v3;
  double v5;

  v2 = 0.0;
  v5 = 0.0;
  qword_18099C770(&v5);
  if ( v5 != 0.0 )
    v2 = 1.0 / v5;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = *(_QWORD *)(L + 96);
  *(double *)v3 = v2;
  *(_DWORD *)(v3 + 12) = 3;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int getrenderproperty(lua_State *L)
{
  __int64 v4;
  _OWORD *v5;
  _OWORD *v6;
  __int64 v7;

  LOBYTE(a3) = 1;
  sub_18039E060(L, 1, a3);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v4 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v4 + 48);
    *(_QWORD *)(v4 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = *(_OWORD **)(L + 88);
  v6 = *(_OWORD **)(L + 96);
  if ( v5 >= v6 )
    v5 = (_OWORD *)qword_180999D30;
  *v6 = *v5;
  *(_QWORD *)(L + 96) += 16LL;
  v7 = lua_tolstring(L, 2, 0);
  if ( v7 == 0 )
    tag_error(L, 2, 5);
  lua_getfield(L, 0xFFFFFFFFLL, v7);
  return 1;
}

int isrenderobj(lua_State *L)
{
  unsigned __int64 v2;
  _DWORD *v3;
  unsigned __int64 v4;
  int v5;
  int v6;
  __int64 v7;
  int *v8;

  v2 = L[11];
  v3 = (_DWORD *)v2;
  v4 = L[12];
  if ( v2 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  v5 = 0;
  if ( v3[3] == 8 && *(_BYTE *)(*(_QWORD *)v3 + 3LL) == 127 )
  {
    if ( v2 >= v4 )
      v2 = qword_180999D30;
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
    if ( *(_BYTE *)(*(_QWORD *)v7 + 8LL) == 1 )
      v5 = 1;
  }
  if ( v4 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v8 = (int *)L[12];
  *v8 = v5;
  v8[3] = 1;
  L[12] += 16LL;
  return 1;
}

int setrenderproperty(lua_State *L)
{
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _OWORD *v9;
  _OWORD *v10;
  __int64 v11;
  _OWORD *v12;
  _OWORD *v13;
  __int64 v14;

  LOBYTE(a3) = 1;
  sub_18039E060(L, 1, a3);
  v4 = *(_QWORD *)(L + 88) + 32LL;
  if ( v4 >= *(_QWORD *)(L + 96)
    || (v5 = qword_180999D30, v4 == qword_180999D30)
    || *(_DWORD *)(*(_QWORD *)(L + 88) + 44LL) == -1 )
  {
    luaL_errorL(L, "missing argument #%d", 3);
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v6 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v6 + 48);
    *(_QWORD *)(v6 + 48) = L;
  }
  v7 = L + 56;
  v8 = L + 56;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
      goto LABEL_21;
    v5 = qword_180999D30;
    v8 = L + 56;
  }
  v9 = *(_OWORD **)(L + 96);
  v10 = *(_OWORD **)(L + 88);
  if ( v10 >= v9 )
    v10 = (_OWORD *)v5;
  *v9 = *v10;
  *(_QWORD *)(L + 96) += 16LL;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v11 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    v7 = v8;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v11 + 48);
    *(_QWORD *)(v11 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)v7 + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v5 = qword_180999D30;
      goto LABEL_16;
    }
LABEL_21:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_16:
  v12 = *(_OWORD **)(L + 96);
  v13 = (_OWORD *)(*(_QWORD *)(L + 88) + 32LL);
  if ( v13 >= v12 )
    v13 = (_OWORD *)v5;
  *v12 = *v13;
  *(_QWORD *)(L + 96) += 16LL;
  v14 = lua_tolstring(L, 2, 0);
  if ( v14 == 0 )
    tag_error(L, 2, 5);
  lua_setfield(L, 4294967294LL, v14);
  return 0;
}

int setfpscap(lua_State *L);

