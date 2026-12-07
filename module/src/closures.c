#include <lua.h>

int AllFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  unsigned __int64 v4;
  unsigned __int64 i;
  __int64 v6;
  _QWORD *v7;
  _OWORD *v8;
  _OWORD *v9;
  _DWORD *v10;
  _QWORD *v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  int v16;
  __int64 v17;
  _QWORD *v18;
  __int64 v19;
  __int64 v20;
  _QWORD *v21;
  __int64 v22;
  __int64 v23;
  _QWORD *v24;
  __int64 v25;
  __int64 v26;
  __int64 v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  unsigned __int64 v32;
  __int64 v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  __int64 v37;
  __int64 v38;
  __int64 v40;
  __m128i v41;
  __int64 v42;
  __m128i v43;
  __int64 v44;

  v43 = 0;
  v44 = 0;
  v2 = *(_QWORD *)(L + 88);
  if ( v2 < *(_QWORD *)(L + 96) && v2 != qword_180999D30 )
  {
    v3 = *(_DWORD *)(v2 + 12);
    if ( v3 > 0 )
    {
      if ( v3 != 6 )
        tag_error(L, 1, 6);
      v4 = (int)sub_1802CEDB0(*(_QWORD *)v2);
      sub_1803440A0(&v43, v4);
      for ( i = 1; i <= v4; ++i )
      {
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v6 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v6 + 48);
          *(_QWORD *)(v6 + 48) = L;
        }
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          luaG_pusherror(L, "stack overflow");
          lua_error(L);
        }
        v7 = *(_QWORD **)(L + 88);
        if ( (unsigned __int64)v7 >= *(_QWORD *)(L + 96) )
          v7 = (_QWORD *)qword_180999D30;
        v8 = (_OWORD *)sub_1802CE710(*v7);
        *v9 = *v8;
        v10 = *(_DWORD **)(L + 96);
        *(_QWORD *)(L + 96) = v10 + 4;
        if ( v10[3] != 8 || *(_BYTE *)(*(_QWORD *)v10 + 3LL) != 127 )
          luaL_argerrorL(L, 1, "excepted native object");
        v11 = (_QWORD *)(*(_QWORD *)v10 + 16LL);
        if ( *(_BYTE *)(*v11 + 8LL) == 12 )
        {
          v12 = v43.m128i_i64[1];
          if ( v43.m128i_i64[1] == v44 )
          {
            sub_1803470A0(&v43);
          }
          else
          {
            *(_QWORD *)v43.m128i_i64[1] = 0;
            *(_QWORD *)(v12 + 8) = 0;
            v13 = v11[1];
            if ( v13 != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v13 + 8));
            *(_QWORD *)v12 = *v11;
            *(_QWORD *)(v12 + 8) = v11[1];
            *(_BYTE *)(v12 + 16) = 1;
            v43.m128i_i64[1] += 24;
          }
        }
        else if ( *(_BYTE *)(*v11 + 8LL) == 11 )
        {
          v14 = v43.m128i_i64[1];
          if ( v43.m128i_i64[1] == v44 )
          {
            sub_1803472C0(&v43);
          }
          else
          {
            *(_QWORD *)v43.m128i_i64[1] = 0;
            *(_QWORD *)(v14 + 8) = 0;
            v15 = v11[1];
            if ( v15 != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v15 + 8));
            *(_QWORD *)v14 = *v11;
            *(_QWORD *)(v14 + 8) = v11[1];
            *(_BYTE *)(v14 + 16) = 2;
            v43.m128i_i64[1] += 24;
          }
        }
        else
        {
          v16 = v10[3];
          if ( v16 == 8 )
          {
            v17 = *(_QWORD *)v10 + 16LL;
          }
          else if ( v16 == 2 )
          {
            v17 = *(_QWORD *)v10;
          }
          else
          {
            v17 = 0;
          }
          if ( *(_BYTE *)(*(_QWORD *)v17 + 8LL) == 13 )
          {
            if ( v16 == 8 )
            {
              v18 = (_QWORD *)(*(_QWORD *)v10 + 16LL);
            }
            else if ( v16 == 2 )
            {
              v18 = *(_QWORD **)v10;
            }
            else
            {
              v18 = nullptr;
            }
            v19 = v43.m128i_i64[1];
            if ( v43.m128i_i64[1] == v44 )
            {
              sub_1803474E0(&v43);
            }
            else
            {
              *(_QWORD *)v43.m128i_i64[1] = 0;
              *(_QWORD *)(v19 + 8) = 0;
              v20 = v18[1];
              if ( v20 != 0 )
                _InterlockedIncrement((volatile signed __int32 *)(v20 + 8));
              *(_QWORD *)v19 = *v18;
              *(_QWORD *)(v19 + 8) = v18[1];
              *(_BYTE *)(v19 + 16) = 3;
              v43.m128i_i64[1] += 24;
            }
          }
          else
          {
            if ( v16 != 8 )
              goto LABEL_55;
            if ( *(_BYTE *)(*(_QWORD *)v10 + 3LL) == 127
              && *(_BYTE *)(*(v21 = (_QWORD *)(*(_QWORD *)v10 + 16LL)) + 8LL) == 14 )
            {
              v22 = v43.m128i_i64[1];
              if ( v43.m128i_i64[1] == v44 )
              {
                sub_180347700(&v43);
              }
              else
              {
                *(_QWORD *)v43.m128i_i64[1] = 0;
                *(_QWORD *)(v22 + 8) = 0;
                v23 = v21[1];
                if ( v23 != 0 )
                  _InterlockedIncrement((volatile signed __int32 *)(v23 + 8));
                *(_QWORD *)v22 = *v21;
                *(_QWORD *)(v22 + 8) = v21[1];
                *(_BYTE *)(v22 + 16) = 4;
                v43.m128i_i64[1] += 24;
              }
            }
            else
            {
              v11 = *(_QWORD **)v10;
              if ( *(_BYTE *)(*(_QWORD *)v10 + 3LL) != 127 || *(_BYTE *)(v11[2] + 8LL) != 15 )
              {
LABEL_55:
                LOBYTE(v11) = 16;
                if ( (unsigned __int8)sub_18039DF70(L, 0xFFFFFFFFLL, v11) != 0 )
                {
                  v26 = sub_1802B2EE0(L, 0xFFFFFFFFLL);
                  sub_180343D80(&v43, v26);
                }
                else
                {
                  LOBYTE(v25) = 17;
                  if ( (unsigned __int8)sub_18039DF70(L, 0xFFFFFFFFLL, v25) != 0 )
                  {
                    v28 = sub_1802B2EE0(L, 0xFFFFFFFFLL);
                    sub_180343DD0(&v43, v28);
                  }
                  else
                  {
                    LOBYTE(v27) = 8;
                    if ( (unsigned __int8)sub_18039DF70(L, 0xFFFFFFFFLL, v27) != 0 )
                    {
                      v30 = sub_1802B2EE0(L, 0xFFFFFFFFLL);
                      sub_180343E20(&v43, v30);
                    }
                    else
                    {
                      LOBYTE(v29) = 10;
                      if ( (unsigned __int8)sub_18039DF70(L, 0xFFFFFFFFLL, v29) == 0 )
                        luaL_argerrorL(L, 1, "unsupported filter type.");
                      v31 = sub_1802B2EE0(L, 0xFFFFFFFFLL);
                      sub_180343E70(&v43, v31);
                    }
                  }
                }
                goto LABEL_63;
              }
              v24 = v11 + 2;
              if ( v43.m128i_i64[1] == v44 )
              {
                sub_180347920(&v43, v43.m128i_i64[1], v24);
              }
              else
              {
                sub_180343C70(v43.m128i_i64[1], v24);
                v43.m128i_i64[1] += 24;
              }
            }
          }
        }
LABEL_63:
        *(_QWORD *)(L + 96) -= 16LL;
      }
    }
  }
  v41 = 0;
  v42 = 0;
  v32 = (v43.m128i_i64[1] - v43.m128i_i64[0]) / 24;
  if ( v32 != 0 )
  {
    if ( v32 > 0xAAAAAAAAAAAAAAALL )
      sub_180261660();
    v33 = 24 * v32;
    v34 = sub_180262340(24 * v32);
    v41.m128i_i64[0] = v34;
    v41.m128i_i64[1] = v34;
    v42 = v34 + v33;
    v35 = v43.m128i_i64[0];
    if ( v43.m128i_i64[0] != v43.m128i_i64[1] )
    {
      do
      {
        *(_BYTE *)(v34 + 16) = -1;
        v40 = v34;
        sub_18034A9E0(*(char *)(v35 + 16) + 1LL, &v40);
        v34 = v36 + 24;
        v35 = v37 + 24;
      }
      while ( v35 != v38 );
    }
    v41.m128i_i64[1] = v34;
  }
  sub_1803A5E00(L, &v41);
  sub_180346610(&v43);
  return 1;
}

int ArgCountFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  char *v4;
  _QWORD *v5;
  __int64 v6;

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = lua_tointegerx(L, 1, 0);
  v4 = (char *)operator new(0x28u);
  *(_OWORD *)v4 = 0;
  *((_DWORD *)v4 + 2) = 1;
  *((_DWORD *)v4 + 3) = 1;
  *(_QWORD *)v4 = &std::_Ref_count_obj2<Latte::Objects::ArgCountFilter>::`vftable';
  *((_OWORD *)v4 + 1) = 0;
  *((_QWORD *)v4 + 4) = 0;
  v4[24] = 16;
  *((_QWORD *)v4 + 2) = &Latte::Objects::ArgCountFilter::`vftable';
  *((_DWORD *)v4 + 8) = v3;
  _InterlockedIncrement((volatile signed __int32 *)v4 + 2);
  v5 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
  *v5 = 0;
  v5[1] = 0;
  _InterlockedIncrement((volatile signed __int32 *)v4 + 2);
  *v5 = v4 + 16;
  v5[1] = v4;
  v6 = (*(__int64 (**)(char *))(*((_QWORD *)v4 + 2) + 8LL))(v4 + 16);
  lua_getfield(L, 4294957296LL, v6);
  lua_setmetatable(L, 4294967294LL);
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v4 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v4)(v4);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v4 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v4 + 8LL))(v4);
  }
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v4 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v4)(v4);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v4 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v4 + 8LL))(v4);
  }
  return 1;
}

int ArgumentFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  int v6;
  int v7;
  char *v8;
  _QWORD *v9;
  __int64 v10;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  if ( v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 3 )
    tag_error(L, 1, 3);
  v5 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 || *(_DWORD *)(v5 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 2);
  v6 = lua_tointegerx(L, 1, 0);
  v7 = sub_1802B4910(L, 2);
  v8 = (char *)operator new(0x28u);
  *(_OWORD *)v8 = 0;
  *((_DWORD *)v8 + 2) = 1;
  *((_DWORD *)v8 + 3) = 1;
  *(_QWORD *)v8 = &std::_Ref_count_obj2<Latte::Objects::ArgumentFilter>::`vftable';
  *((_OWORD *)v8 + 1) = 0;
  *((_QWORD *)v8 + 4) = 0;
  v8[24] = 15;
  *((_QWORD *)v8 + 2) = &Latte::Objects::ArgumentFilter::`vftable';
  *((_DWORD *)v8 + 9) = v7;
  *((_DWORD *)v8 + 8) = v6;
  _InterlockedIncrement((volatile signed __int32 *)v8 + 2);
  v9 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
  *v9 = 0;
  v9[1] = 0;
  _InterlockedIncrement((volatile signed __int32 *)v8 + 2);
  *v9 = v8 + 16;
  v9[1] = v8;
  v10 = (*(__int64 (**)(char *))(*((_QWORD *)v8 + 2) + 8LL))(v8 + 16);
  lua_getfield(L, 4294957296LL, v10);
  lua_setmetatable(L, 4294967294LL);
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v8 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v8)(v8);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v8 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v8 + 8LL))(v8);
  }
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v8 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v8)(v8);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v8 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v8 + 8LL))(v8);
  }
  return 1;
}

int CallerFilter_new(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  __int64 v4;
  int v5;
  bool v6;
  char *v7;
  _QWORD *v8;
  __int64 v9;

  v2 = *(_DWORD **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 1 )
    tag_error(L, 1, 1);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (_DWORD *)qword_180999D30;
  v5 = v2[3];
  v6 = v5 != 0 && (v5 != 1 || *v2 != 0);
  v7 = (char *)operator new(0x28u);
  *(_OWORD *)v7 = 0;
  *((_DWORD *)v7 + 2) = 1;
  *((_DWORD *)v7 + 3) = 1;
  *(_QWORD *)v7 = &std::_Ref_count_obj2<Latte::Objects::CallerFilter>::`vftable';
  *((_OWORD *)v7 + 1) = 0;
  *((_QWORD *)v7 + 4) = 0;
  v7[24] = 17;
  *((_QWORD *)v7 + 2) = &Latte::Objects::CallerFilter::`vftable';
  v7[32] = v6;
  _InterlockedIncrement((volatile signed __int32 *)v7 + 2);
  v8 = (_QWORD *)lua_newuserdatatagged(L, 16, 127);
  *v8 = 0;
  v8[1] = 0;
  _InterlockedIncrement((volatile signed __int32 *)v7 + 2);
  *v8 = v7 + 16;
  v8[1] = v7;
  v9 = (*(__int64 (**)(char *))(*((_QWORD *)v7 + 2) + 8LL))(v7 + 16);
  lua_getfield(L, 4294957296LL, v9);
  lua_setmetatable(L, 4294967294LL);
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v7 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v7)(v7);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v7 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v7 + 8LL))(v7);
  }
  if ( _InterlockedExchangeAdd((volatile signed __int32 *)v7 + 2, 0xFFFFFFFF) == 1 )
  {
    (**(void (***)(void *))v7)(v7);
    if ( _InterlockedExchangeAdd((volatile signed __int32 *)v7 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(char *))(*(_QWORD *)v7 + 8LL))(v7);
  }
  return 1;
}

int InstanceTypeFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned int v5;
  __int64 v6;
  __int64 v8;
  _BYTE v9[32];
  _QWORD v10[4];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v2 >= v3 || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 3 )
    tag_error(L, 1, 3);
  v4 = v2 + 16;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 5 )
    tag_error(L, 2, 5);
  v5 = lua_tointegerx(L, 1, 0);
  lua_tolstring(L, 2, &v8);
  memset(v10, 0, sizeof(v10));
  sub_18025BD60(v10);
  v6 = sub_18025BB90(v9, v10);
  sub_1803AAD40(L, v6, v5);
  sub_18025EA80(v10);
  return 1;
}

int NamecallFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v5;
  _BYTE v6[32];
  _QWORD v7[4];

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 5 )
    tag_error(L, 1, 5);
  lua_tolstring(L, 1, &v5);
  memset(v7, 0, sizeof(v7));
  sub_18025BD60(v7);
  v3 = sub_18025BB90(v6, v7);
  sub_1803AB6B0(L, v3);
  sub_18025EA80(v7);
  return 1;
}

int NotFilter_new(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  _DWORD *v4;
  _DWORD *v5;
  __int64 *v6;
  __int64 v7;
  int v8;
  __int64 v9;
  int v10;
  __int64 v11;
  __int64 v12;
  _DWORD *v13;
  __int64 v14;
  int v15;
  __int64 v16;
  int v17;
  __int64 v18;
  _DWORD *v19;
  __int64 v20;
  int v21;
  __int64 v22;
  int v23;
  __int64 v24;
  _DWORD *v25;
  __int64 v26;
  int v27;
  __int64 v28;
  int v29;
  __int64 v30;
  _DWORD *v31;
  __int64 v32;
  int v33;
  __int64 v34;
  int v35;
  __int64 v36;
  _DWORD *v37;
  __int64 v38;
  int v39;
  __int64 v40;
  int v41;
  __int64 v42;
  _DWORD *v43;
  __int64 v44;
  int v45;
  __int64 v46;
  int v47;
  __int64 v48;
  _DWORD *v49;
  __int64 v50;
  int v51;
  __int64 v52;
  int v53;
  __int64 v54;
  __m128i v56;
  char v57;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (_DWORD *)v1;
  if ( v1 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 127 )
    luaL_argerrorL(L, 1, "excepted a native object");
  v5 = *(_DWORD **)(L + 88);
  if ( v1 >= v3 )
    v5 = (_DWORD *)qword_180999D30;
  v6 = nullptr;
  if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 127 )
    goto LABEL_26;
  v7 = v1;
  if ( v1 >= v3 )
    v7 = qword_180999D30;
  v8 = *(_DWORD *)(v7 + 12);
  if ( v8 == 8 )
    v9 = *(_QWORD *)v7 + 16LL;
  else
    v9 = v8 == 2 ? *(_QWORD *)v7 : 0LL;
  if ( *(_BYTE *)(*(_QWORD *)v9 + 8LL) == 12 )
  {
    if ( v1 >= v3 )
      v1 = qword_180999D30;
    v10 = *(_DWORD *)(v1 + 12);
    if ( v10 == 8 )
    {
      v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
    }
    else if ( v10 == 2 )
    {
      v6 = *(__int64 **)v1;
    }
    v56 = 0;
    v11 = v6[1];
    if ( v11 != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v11 + 8));
    v56.m128i_i64[0] = *v6;
    v12 = v6[1];
    v57 = 1;
  }
  else
  {
LABEL_26:
    v13 = (_DWORD *)v1;
    if ( v1 >= v3 )
      v13 = (_DWORD *)qword_180999D30;
    if ( v13[3] != 8 || *(_BYTE *)(*(_QWORD *)v13 + 3LL) != 127 )
      goto LABEL_47;
    v14 = v1;
    if ( v1 >= v3 )
      v14 = qword_180999D30;
    v15 = *(_DWORD *)(v14 + 12);
    if ( v15 == 8 )
      v16 = *(_QWORD *)v14 + 16LL;
    else
      v16 = v15 == 2 ? *(_QWORD *)v14 : 0LL;
    if ( *(_BYTE *)(*(_QWORD *)v16 + 8LL) == 11 )
    {
      if ( v1 >= v3 )
        v1 = qword_180999D30;
      v17 = *(_DWORD *)(v1 + 12);
      if ( v17 == 8 )
      {
        v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
      }
      else if ( v17 == 2 )
      {
        v6 = *(__int64 **)v1;
      }
      v56 = 0;
      v18 = v6[1];
      if ( v18 != 0 )
        _InterlockedIncrement((volatile signed __int32 *)(v18 + 8));
      v56.m128i_i64[0] = *v6;
      v12 = v6[1];
      v57 = 2;
    }
    else
    {
LABEL_47:
      v19 = (_DWORD *)v1;
      if ( v1 >= v3 )
        v19 = (_DWORD *)qword_180999D30;
      if ( v19[3] != 8 || *(_BYTE *)(*(_QWORD *)v19 + 3LL) != 127 )
        goto LABEL_68;
      v20 = v1;
      if ( v1 >= v3 )
        v20 = qword_180999D30;
      v21 = *(_DWORD *)(v20 + 12);
      if ( v21 == 8 )
        v22 = *(_QWORD *)v20 + 16LL;
      else
        v22 = v21 == 2 ? *(_QWORD *)v20 : 0LL;
      if ( *(_BYTE *)(*(_QWORD *)v22 + 8LL) == 13 )
      {
        if ( v1 >= v3 )
          v1 = qword_180999D30;
        v23 = *(_DWORD *)(v1 + 12);
        if ( v23 == 8 )
        {
          v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
        }
        else if ( v23 == 2 )
        {
          v6 = *(__int64 **)v1;
        }
        v56 = 0;
        v24 = v6[1];
        if ( v24 != 0 )
          _InterlockedIncrement((volatile signed __int32 *)(v24 + 8));
        v56.m128i_i64[0] = *v6;
        v12 = v6[1];
        v57 = 3;
      }
      else
      {
LABEL_68:
        v25 = (_DWORD *)v1;
        if ( v1 >= v3 )
          v25 = (_DWORD *)qword_180999D30;
        if ( v25[3] != 8 || *(_BYTE *)(*(_QWORD *)v25 + 3LL) != 127 )
          goto LABEL_89;
        v26 = v1;
        if ( v1 >= v3 )
          v26 = qword_180999D30;
        v27 = *(_DWORD *)(v26 + 12);
        if ( v27 == 8 )
          v28 = *(_QWORD *)v26 + 16LL;
        else
          v28 = v27 == 2 ? *(_QWORD *)v26 : 0LL;
        if ( *(_BYTE *)(*(_QWORD *)v28 + 8LL) == 8 )
        {
          if ( v1 >= v3 )
            v1 = qword_180999D30;
          v29 = *(_DWORD *)(v1 + 12);
          if ( v29 == 8 )
          {
            v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
          }
          else if ( v29 == 2 )
          {
            v6 = *(__int64 **)v1;
          }
          v56 = 0;
          v30 = v6[1];
          if ( v30 != 0 )
            _InterlockedIncrement((volatile signed __int32 *)(v30 + 8));
          v56.m128i_i64[0] = *v6;
          v12 = v6[1];
          v57 = 8;
        }
        else
        {
LABEL_89:
          v31 = (_DWORD *)v1;
          if ( v1 >= v3 )
            v31 = (_DWORD *)qword_180999D30;
          if ( v31[3] != 8 || *(_BYTE *)(*(_QWORD *)v31 + 3LL) != 127 )
            goto LABEL_110;
          v32 = v1;
          if ( v1 >= v3 )
            v32 = qword_180999D30;
          v33 = *(_DWORD *)(v32 + 12);
          if ( v33 == 8 )
            v34 = *(_QWORD *)v32 + 16LL;
          else
            v34 = v33 == 2 ? *(_QWORD *)v32 : 0LL;
          if ( *(_BYTE *)(*(_QWORD *)v34 + 8LL) == 14 )
          {
            if ( v1 >= v3 )
              v1 = qword_180999D30;
            v35 = *(_DWORD *)(v1 + 12);
            if ( v35 == 8 )
            {
              v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
            }
            else if ( v35 == 2 )
            {
              v6 = *(__int64 **)v1;
            }
            v56 = 0;
            v36 = v6[1];
            if ( v36 != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v36 + 8));
            v56.m128i_i64[0] = *v6;
            v12 = v6[1];
            v57 = 4;
          }
          else
          {
LABEL_110:
            v37 = (_DWORD *)v1;
            if ( v1 >= v3 )
              v37 = (_DWORD *)qword_180999D30;
            if ( v37[3] != 8 || *(_BYTE *)(*(_QWORD *)v37 + 3LL) != 127 )
              goto LABEL_131;
            v38 = v1;
            if ( v1 >= v3 )
              v38 = qword_180999D30;
            v39 = *(_DWORD *)(v38 + 12);
            if ( v39 == 8 )
              v40 = *(_QWORD *)v38 + 16LL;
            else
              v40 = v39 == 2 ? *(_QWORD *)v38 : 0LL;
            if ( *(_BYTE *)(*(_QWORD *)v40 + 8LL) == 15 )
            {
              if ( v1 >= v3 )
                v1 = qword_180999D30;
              v41 = *(_DWORD *)(v1 + 12);
              if ( v41 == 8 )
              {
                v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
              }
              else if ( v41 == 2 )
              {
                v6 = *(__int64 **)v1;
              }
              v56 = 0;
              v42 = v6[1];
              if ( v42 != 0 )
                _InterlockedIncrement((volatile signed __int32 *)(v42 + 8));
              v56.m128i_i64[0] = *v6;
              v12 = v6[1];
              v57 = 5;
            }
            else
            {
LABEL_131:
              v43 = (_DWORD *)v1;
              if ( v1 >= v3 )
                v43 = (_DWORD *)qword_180999D30;
              if ( v43[3] != 8 || *(_BYTE *)(*(_QWORD *)v43 + 3LL) != 127 )
                goto LABEL_152;
              v44 = v1;
              if ( v1 >= v3 )
                v44 = qword_180999D30;
              v45 = *(_DWORD *)(v44 + 12);
              if ( v45 == 8 )
                v46 = *(_QWORD *)v44 + 16LL;
              else
                v46 = v45 == 2 ? *(_QWORD *)v44 : 0LL;
              if ( *(_BYTE *)(*(_QWORD *)v46 + 8LL) == 16 )
              {
                if ( v1 >= v3 )
                  v1 = qword_180999D30;
                v47 = *(_DWORD *)(v1 + 12);
                if ( v47 == 8 )
                {
                  v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
                }
                else if ( v47 == 2 )
                {
                  v6 = *(__int64 **)v1;
                }
                v56 = 0;
                v48 = v6[1];
                if ( v48 != 0 )
                  _InterlockedIncrement((volatile signed __int32 *)(v48 + 8));
                v56.m128i_i64[0] = *v6;
                v12 = v6[1];
                v57 = 6;
              }
              else
              {
LABEL_152:
                v49 = (_DWORD *)v1;
                if ( v1 >= v3 )
                  v49 = (_DWORD *)qword_180999D30;
                if ( v49[3] != 8 || *(_BYTE *)(*(_QWORD *)v49 + 3LL) != 127 )
                  goto LABEL_174;
                v50 = v1;
                if ( v1 >= v3 )
                  v50 = qword_180999D30;
                v51 = *(_DWORD *)(v50 + 12);
                if ( v51 == 8 )
                  v52 = *(_QWORD *)v50 + 16LL;
                else
                  v52 = v51 == 2 ? *(_QWORD *)v50 : 0LL;
                if ( *(_BYTE *)(*(_QWORD *)v52 + 8LL) != 17 )
LABEL_174:
                  luaL_argerrorL(L, 1, "unsupported filter type");
                if ( v1 >= v3 )
                  v1 = qword_180999D30;
                v53 = *(_DWORD *)(v1 + 12);
                if ( v53 == 8 )
                {
                  v6 = (__int64 *)(*(_QWORD *)v1 + 16LL);
                }
                else if ( v53 == 2 )
                {
                  v6 = *(__int64 **)v1;
                }
                v56 = 0;
                v54 = v6[1];
                if ( v54 != 0 )
                  _InterlockedIncrement((volatile signed __int32 *)(v54 + 8));
                v56.m128i_i64[0] = *v6;
                v12 = v6[1];
                v57 = 7;
              }
            }
          }
        }
      }
    }
  }
  v56.m128i_i64[1] = v12;
  sub_1803AC4A0(L, &v56);
  return 1;
}

int TypeFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned int v5;
  __int64 v6;
  __int64 v8;
  _BYTE v9[32];
  _QWORD v10[4];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v2 >= v3 || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 3 )
    tag_error(L, 1, 3);
  v4 = v2 + 16;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 5 )
    tag_error(L, 2, 5);
  v5 = lua_tointegerx(L, 1, 0);
  lua_tolstring(L, 2, &v8);
  memset(v10, 0, sizeof(v10));
  sub_18025BD60(v10);
  v6 = sub_18025BB90(v9, v10);
  sub_1803B0D50(L, v6, v5);
  sub_18025EA80(v10);
  return 1;
}

int UserdataTypeFilter_new(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned int v5;
  __int64 v6;
  __int64 v8;
  _BYTE v9[32];
  _QWORD v10[4];

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v2 >= v3 || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 3 )
    tag_error(L, 1, 3);
  v4 = v2 + 16;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 5 )
    tag_error(L, 2, 5);
  v5 = lua_tointegerx(L, 1, 0);
  lua_tolstring(L, 2, &v8);
  memset(v10, 0, sizeof(v10));
  sub_18025BD60(v10);
  v6 = sub_18025BB90(v9, v10);
  sub_1803B17B0(L, v6, v5);
  sub_18025EA80(v10);
  return 1;
}

int checkcaller(lua_State *L)
{
  __int64 v2;
  bool v3;
  _DWORD *v4;

  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v2 = L[2];
  v3 = v2 != 0 && (*(_BYTE *)(v2 + 56) & 0x40) != 0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v4 = (_DWORD *)L[12];
  *v4 = v3;
  v4[3] = 1;
  L[12] += 16LL;
  return 1;
}

int checkcallstack(lua_State *L)
{
  unsigned __int64 v2;
  unsigned int v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _QWORD *v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  void *v13;
  unsigned __int64 v14;
  __int64 *v15;
  __int64 v16;
  _DWORD *v17;
  unsigned __int8 v19;
  void *v20;
  _QWORD v21[6];
  __int128 v22;

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(int *)(v2 + 12) <= 0 )
  {
    v3 = 2;
  }
  else
  {
    v3 = luaL_checkinteger(L, 1);
    if ( (int)v3 < 1 )
      luaL_argerrorL(L, 1, "Level can't be negative or 0");
  }
  v4 = HIBYTE(L);
  v5 = L >> 16;
  memset(v21, 0, sizeof(v21));
  v22 = 0;
  v19 = L;
  v6 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v20 = operator new(0x4C0u);
    memset(v20, 0, 0x4C0u);
    memset(v20, 0, 0x4C0u);
    v6 = sub_180319940(v20);
    qword_18099F340 = v6;
    v19 = L;
    v5 = L >> 16;
  }
  sub_180323C90(v21, v6 + 1024);
  v7 = *(_QWORD *)(v21[3]
                 + 16
                 * (v22
                  & (0x100000001B3LL
                   * (v4
                    ^ (0x100000001B3LL
                     * (BYTE6(L)
                      ^ (0x100000001B3LL
                       * (BYTE5(L)
                        ^ (0x100000001B3LL
                         * (BYTE4(L)
                          ^ (0x100000001B3LL
                           * (BYTE3(L)
                            ^ (0x100000001B3LL
                             * ((unsigned __int8)v5
                              ^ (0x100000001B3LL * (BYTE1(L) ^ (0x100000001B3LL * (v19 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                 + 8);
  if ( v7 != v21[1] )
  {
    if ( L == *(_QWORD *)(v7 + 16) )
      goto LABEL_16;
    while ( v7 != *(_QWORD *)(v21[3]
                            + 16
                            * (v22
                             & (0x100000001B3LL
                              * (v4
                               ^ (0x100000001B3LL
                                * (BYTE6(L)
                                 ^ (0x100000001B3LL
                                  * (BYTE5(L)
                                   ^ (0x100000001B3LL
                                    * (BYTE4(L)
                                     ^ (0x100000001B3LL
                                      * (BYTE3(L)
                                       ^ (0x100000001B3LL
                                        * ((unsigned __int8)v5
                                         ^ (0x100000001B3LL
                                          * (BYTE1(L) ^ (0x100000001B3LL * (v19 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
    {
      v7 = *(_QWORD *)(v7 + 8);
      if ( L == *(_QWORD *)(v7 + 16) )
        goto LABEL_16;
    }
  }
  v7 = 0;
LABEL_16:
  v8 = v21[1];
  if ( v7 != 0 )
    v8 = v7;
  v9 = (_QWORD *)L;
  if ( v8 != v21[1] )
    v9 = *(_QWORD **)(v8 + 24);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v10 = v9[2];
  if ( v10 == 0 || (*(_BYTE *)(v10 + 56) & 0x40) == 0 )
  {
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
LABEL_39:
      v17 = *(_DWORD **)(L + 96);
      *v17 = 0;
      goto LABEL_40;
    }
LABEL_43:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v11 = (v9[7] - v9[14]) / 48LL;
  if ( v3 < (unsigned int)v11 )
  {
    v12 = 48LL * v3;
    v13 = (void *)qword_18099F350;
    while ( 1 )
    {
      v14 = v9[7] - v12;
      if ( v14 < v9[14] )
        break;
      v15 = *(__int64 **)(v14 + 8);
      if ( v15 == nullptr )
        break;
      if ( *((_DWORD *)v15 + 3) != 7 )
        break;
      v16 = *v15;
      if ( *v15 == 0 )
        break;
      if ( v13 == nullptr )
      {
        v13 = operator new(1u);
        qword_18099F350 = (__int64)v13;
      }
      if ( (unsigned __int8)sub_1803B6810(v15, v16, v13) == 0 )
        break;
      ++v3;
      v12 += 48;
      if ( v3 >= (unsigned int)v11 )
        goto LABEL_34;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      goto LABEL_39;
    }
    goto LABEL_43;
  }
LABEL_34:
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_43;
  }
  v17 = *(_DWORD **)(L + 96);
  *v17 = 1;
LABEL_40:
  v17[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  sub_18025B110(&v21[3]);
  sub_180323C30(&v21[1]);
  return 1;
}

int checkclosure(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v3;
  void *v4;
  _QWORD *v5;
  unsigned __int64 v6;
  int v7;
  __int64 v8;
  _DWORD *v9;

  v1 = L[11];
  v3 = qword_180999D30;
  if ( v1 >= L[12] )
    v1 = qword_180999D30;
  if ( v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( qword_18099F350 == 0 )
  {
    v4 = operator new(1u);
    v3 = qword_180999D30;
    qword_18099F350 = (__int64)v4;
  }
  v5 = (_QWORD *)L[11];
  v6 = L[12];
  if ( (unsigned __int64)v5 >= v6 )
    v5 = (_QWORD *)v3;
  if ( v5 == (_QWORD *)v3 )
    v5 = nullptr;
  v7 = (unsigned __int8)sub_1803B6810(v3, *v5, v6);
  if ( (unsigned __int64)(v8 + 16) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v9 = (_DWORD *)L[12];
  *v9 = v7;
  v9[3] = 1;
  L[12] += 16LL;
  return 1;
}

int checkthread(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  bool v7;
  _DWORD *v8;

  v1 = L[11];
  v3 = L[12];
  v4 = v1;
  if ( v1 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 9 )
    tag_error(L, 1, 9);
  if ( v1 >= v3 )
    v1 = qword_180999D30;
  if ( *(_DWORD *)(v1 + 12) == 9 )
    v5 = *(_QWORD *)v1;
  else
    v5 = 0;
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v6 = *(_QWORD *)(v5 + 16);
  v7 = v6 != 0 && (*(_BYTE *)(v6 + 56) & 0x40) != 0;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v8 = (_DWORD *)L[12];
  *v8 = v7;
  v8[3] = 1;
  L[12] += 16LL;
  return 1;
}

int clonefunction(lua_State *L)
{
  __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 (*v8)(__int64);
  unsigned __int64 v9;
  _QWORD *v10;
  _BYTE *v11;
  __int64 v12;
  int v13;
  __int64 v14;
  __int64 v15;
  int v16;
  _OWORD *v17;
  char *v18;
  int v19;
  __int64 v20;
  __int64 v21;
  unsigned __int64 v22;
  __int64 v23;
  __int64 v24;
  __int64 v25;
  int v26;
  _OWORD *v27;
  char *v28;
  int v29;
  __int64 v30;
  __int64 v31;
  unsigned __int64 v32;
  __int64 v33;
  int v34;
  __int64 v35;
  _QWORD *v36;
  __int64 v37;
  __int64 v38;
  __int64 v39;
  __int64 v40;
  unsigned __int64 v42;
  _QWORD *v43;
  _BYTE *v44;
  __int64 v45;
  int v46;
  __int64 v47;
  __int64 v48;
  int v49;
  _OWORD *v50;
  char *v51;
  int v52;
  __int64 v53;
  __int64 v54;
  unsigned __int64 v55;
  __int64 v56;
  __int64 v57;
  __int64 v58;
  int v59;
  _OWORD *v60;
  char *v61;
  int v62;
  __int64 v63;
  __int64 v64;
  unsigned __int64 v65;
  __int64 v66;
  int v67;
  __int64 v68;
  _QWORD *v69;
  _QWORD *v70;
  __int64 v71;
  __int64 v72;
  int v73;
  __int64 v74;
  unsigned __int64 v75;
  _QWORD *v76;
  _BYTE *v77;
  __int64 v78;
  int v79;
  __int64 v80;
  int v81;
  _OWORD *v82;
  char *v83;
  int v84;
  __int64 v85;
  __int64 v86;
  unsigned __int64 v87;
  __int64 v88;
  __int64 v89;
  __int64 v90;
  int v91;
  _OWORD *v92;
  char *v93;
  int v94;
  __int64 v95;
  __int64 v96;
  unsigned __int64 v97;
  __int64 v98;
  int v99;
  __int64 v100;
  _QWORD *v101;
  __int64 v102;
  __int64 v103;
  __int64 v104;
  int v105;
  __int64 v106;
  __int64 v107;
  unsigned __int64 v108;
  __int64 v109;
  int v110;
  __int64 v111;
  __int64 v112;
  _QWORD *v113;
  _BYTE *v114;
  __int64 v115;
  int v116;
  __int64 v117;
  __int64 v118;
  int v119;
  _OWORD *v120;
  char *v121;
  int v122;
  __int64 v123;
  __int64 v124;
  unsigned __int64 v125;
  __int64 v126;
  int v127;
  __int64 v128;
  __int64 v129;
  int v130;
  _OWORD *v131;
  char *v132;
  int v133;
  __int64 v134;
  __int64 v135;
  unsigned __int64 v136;
  __int64 v137;
  int v138;
  __int64 v139;
  unsigned __int64 v140;
  unsigned __int64 v141;
  _OWORD *v142;
  _OWORD *v143;
  _QWORD *v144;
  int v145;
  unsigned __int64 v146;
  _QWORD *v147;
  _BYTE *v148;
  __int64 v149;
  int v150;
  __int64 v151;
  _OWORD *v152;
  char *v153;
  int v154;
  __int64 v155;
  __int64 v156;
  unsigned __int64 v157;
  __int64 v158;
  __int64 v159;
  __int64 v160;
  _OWORD *v161;
  char *v162;
  int v163;
  __int64 v164;
  __int64 v165;
  unsigned __int64 v166;
  __int64 v167;
  int v168;
  __int64 v169;
  _QWORD v170[2];
  __int128 v171;
  _QWORD *v172;
  __int64 v173;
  __int64 v174;
  _BYTE v175[16];
  char v176;
  __int64 v177;
  __int64 v178;
  _BYTE v179[16];
  char v180;

  v2 = *(__int64 **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  v5 = qword_180999D30;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (__int64 *)qword_180999D30;
  v6 = 0;
  if ( v2 == (__int64 *)qword_180999D30 )
    v2 = nullptr;
  v7 = *v2;
  v172 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    *(_QWORD *)&v171 = operator new(0x4C0u);
    memset((void *)v171, 0, 0x4C0u);
    memset((void *)v171, 0, 0x4C0u);
    v172 = (_QWORD *)sub_180319940(v171);
    qword_18099F340 = (__int64)v172;
    v5 = qword_180999D30;
  }
  v8 = *(__int64 (**)(__int64))(v7 + 24);
  if ( v8 == sub_180337360 )
  {
    v9 = *(_QWORD *)(L + 88);
    if ( v9 >= *(_QWORD *)(L + 96) )
      v9 = v5;
    if ( v9 == v5 )
      v9 = 0;
    v10 = *(_QWORD **)v9;
    v11 = (_BYTE *)(*(_QWORD *)v9 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v9 + 3LL) != 0 )
    {
      v12 = v10[2];
      v13 = (unsigned __int8)*v11;
      v14 = sub_1802C5140(L, 16 * (v13 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v15 = v14;
      v170[0] = v14;
      *(_BYTE *)v14 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v14 + 1) = 7;
      *(_BYTE *)(v14 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v14 + 3) = 1;
      *(_QWORD *)(v14 + 16) = v12;
      *(_BYTE *)(v14 + 6) = v13;
      *(_BYTE *)(v14 + 5) = 20;
      *(_QWORD *)(v14 + 24) = 0;
      *(_QWORD *)(v14 + 32) = v14 + 32;
      *(_QWORD *)(v14 + 40) = 0;
      *(_QWORD *)(v14 + 24) = v10[3];
      *(_QWORD *)(v14 + 32) = v14 + v10[4] - (_QWORD)v10;
      *(_QWORD *)(v14 + 40) = v10[5];
      v16 = 0;
      if ( *v11 != 0 )
      {
        v17 = (_OWORD *)(v14 + 48);
        v18 = (char *)v10 - v14;
        do
        {
          *v17 = *(_OWORD *)((char *)v17 + (_QWORD)v18);
          ++v16;
          ++v17;
        }
        while ( v16 < (unsigned __int8)*v11 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v19 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v19 < 1 )
          v20 = (unsigned int)(v19 + 1);
        else
          v20 = (unsigned int)(2 * v19);
        luaD_growstack(L, v20, 0);
        v15 = v170[0];
      }
      v21 = *(_QWORD *)(L + 56);
      v22 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v21 + 16) < v22 )
        *(_QWORD *)(v21 + 16) = v22;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v23 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v23 + 48);
        *(_QWORD *)(v23 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v15;
    }
    else
    {
      v24 = sub_1802C2540(L, (unsigned __int8)*v11, v10[2], v10[3]);
      v25 = v24;
      v26 = 0;
      if ( *v11 != 0 )
      {
        v27 = (_OWORD *)(v24 + 32);
        v28 = (char *)v10 - v24;
        do
        {
          *v27 = *(_OWORD *)((char *)v27 + (_QWORD)v28);
          ++v26;
          ++v27;
        }
        while ( v26 < (unsigned __int8)*v11 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v29 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v29 < 1 )
          v30 = (unsigned int)(v29 + 1);
        else
          v30 = (unsigned int)(2 * v29);
        luaD_growstack(L, v30, 0);
      }
      v31 = *(_QWORD *)(L + 56);
      v32 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v31 + 16) < v32 )
        *(_QWORD *)(v31 + 16) = v32;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v33 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v33 + 48);
        *(_QWORD *)(v33 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v25;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v34 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v34 < 1 )
        v35 = (unsigned int)(v34 + 1);
      else
        v35 = (unsigned int)(2 * v34);
      luaD_growstack(L, v35, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v36 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v36 == (_QWORD *)qword_180999D30 )
      v36 = nullptr;
    *(_QWORD *)&v171 = *v36;
    v37 = v172[47];
    v38 = *(_QWORD *)(v37
                    + 16
                    * (v172[50]
                     & (0x100000001B3LL
                      * (HIBYTE(v7)
                       ^ (0x100000001B3LL
                        * (BYTE6(v7)
                         ^ (0x100000001B3LL
                          * (BYTE5(v7)
                           ^ (0x100000001B3LL
                            * (BYTE4(v7)
                             ^ (0x100000001B3LL
                              * (BYTE3(v7)
                               ^ (0x100000001B3LL
                                * (BYTE2(v7)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v7) ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    if ( v38 != v172[45] )
    {
      if ( v7 == *(_QWORD *)(v38 + 16) )
      {
LABEL_54:
        v6 = v38;
      }
      else
      {
        while ( v38 != *(_QWORD *)(v37
                                 + 16
                                 * (v172[50]
                                  & (0x100000001B3LL
                                   * (HIBYTE(v7)
                                    ^ (0x100000001B3LL
                                     * (BYTE6(v7)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(v7)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(v7)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(v7)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(v7)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(v7)
                                                ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v38 = *(_QWORD *)(v38 + 8);
          if ( v7 == *(_QWORD *)(v38 + 16) )
            goto LABEL_54;
        }
      }
    }
    if ( v6 == 0 || v6 == v172[45] )
      luaL_errorL(L, "Failed to get hookingcontext.");
    v177 = *(_QWORD *)(v6 + 24);
    v178 = *(_QWORD *)(v6 + 32);
    v180 = -1;
    v170[0] = v179;
    sub_18034A9E0(*(char *)(v6 + 56) + 1LL, v170);
    v173 = v177;
    v174 = v178;
    v176 = -1;
    v170[0] = v175;
    sub_18034A9E0(v180 + 1LL, v170);
    v40 = *(_QWORD *)sub_180345FB0(v39 + 352, v170, &v171);
    *(_QWORD *)(v40 + 24) = v173;
    *(_QWORD *)(v40 + 32) = v174;
    v170[0] = v40 + 40;
    sub_18034A1A0(v176 + 1LL, v170, v175);
    sub_180324860(v175);
    sub_180324860(v179);
    return 1;
  }
  if ( (char *)v8 != (char *)sub_180335FD0 )
  {
    if ( *(_BYTE *)(v7 + 3) == 0 || (char *)v8 != (char *)sub_180335590 )
    {
      v146 = *(_QWORD *)(L + 88);
      if ( v146 >= *(_QWORD *)(L + 96) )
        v146 = v5;
      if ( v146 == v5 )
        v146 = 0;
      v147 = *(_QWORD **)v146;
      v148 = (_BYTE *)(*(_QWORD *)v146 + 6LL);
      if ( *(_BYTE *)(*(_QWORD *)v146 + 3LL) != 0 )
      {
        v149 = v147[2];
        v150 = (unsigned __int8)*v148;
        v151 = sub_1802C5140(L, 16 * (v150 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
        *(_BYTE *)v151 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
        *(_BYTE *)(v151 + 1) = 7;
        *(_BYTE *)(v151 + 2) = *(_BYTE *)(L + 4);
        *(_WORD *)(v151 + 3) = 1;
        *(_QWORD *)(v151 + 16) = v149;
        *(_BYTE *)(v151 + 6) = v150;
        *(_BYTE *)(v151 + 5) = 20;
        *(_QWORD *)(v151 + 24) = 0;
        *(_QWORD *)(v151 + 32) = v151 + 32;
        *(_QWORD *)(v151 + 40) = 0;
        *(_QWORD *)(v151 + 24) = v147[3];
        *(_QWORD *)(v151 + 32) = v147[4] + v151 - (_QWORD)v147;
        *(_QWORD *)(v151 + 40) = v147[5];
        if ( *v148 != 0 )
        {
          v152 = (_OWORD *)(v151 + 48);
          v153 = (char *)v147 - v151;
          do
          {
            *v152 = *(_OWORD *)&v153[(_QWORD)v152];
            LODWORD(v6) = v6 + 1;
            ++v152;
          }
          while ( (int)v6 < (unsigned __int8)*v148 );
        }
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v154 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v154 < 1 )
            v155 = (unsigned int)(v154 + 1);
          else
            v155 = (unsigned int)(2 * v154);
          luaD_growstack(L, v155, 0);
        }
        v156 = *(_QWORD *)(L + 56);
        v157 = *(_QWORD *)(L + 96) + 16LL;
        if ( *(_QWORD *)(v156 + 16) < v157 )
          *(_QWORD *)(v156 + 16) = v157;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v158 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v158 + 48);
          *(_QWORD *)(v158 + 48) = L;
        }
        **(_QWORD **)(L + 96) = v151;
      }
      else
      {
        v159 = sub_1802C2540(L, (unsigned __int8)*v148, v147[2], v147[3]);
        v160 = v159;
        if ( *v148 != 0 )
        {
          v161 = (_OWORD *)(v159 + 32);
          v162 = (char *)v147 - v159;
          do
          {
            *v161 = *(_OWORD *)&v162[(_QWORD)v161];
            LODWORD(v6) = v6 + 1;
            ++v161;
          }
          while ( (int)v6 < (unsigned __int8)*v148 );
        }
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v163 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v163 < 1 )
            v164 = (unsigned int)(v163 + 1);
          else
            v164 = (unsigned int)(2 * v163);
          luaD_growstack(L, v164, 0);
        }
        v165 = *(_QWORD *)(L + 56);
        v166 = *(_QWORD *)(L + 96) + 16LL;
        if ( *(_QWORD *)(v165 + 16) < v166 )
          *(_QWORD *)(v165 + 16) = v166;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v167 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v167 + 48);
          *(_QWORD *)(v167 + 48) = L;
        }
        **(_QWORD **)(L + 96) = v160;
      }
      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v168 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v168 < 1 )
          v169 = (unsigned int)(v168 + 1);
        else
          v169 = (unsigned int)(2 * v168);
        luaD_growstack(L, v169, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      return 1;
    }
    v75 = *(_QWORD *)(L + 88);
    if ( v75 >= *(_QWORD *)(L + 96) )
      v75 = v5;
    if ( v75 == v5 )
      v75 = 0;
    v76 = *(_QWORD **)v75;
    v77 = (_BYTE *)(*(_QWORD *)v75 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v75 + 3LL) != 0 )
    {
      v78 = v76[2];
      v79 = (unsigned __int8)*v77;
      v80 = sub_1802C5140(L, 16 * (v79 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_QWORD *)&v171 = v80;
      *(_BYTE *)v80 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v80 + 1) = 7;
      *(_BYTE *)(v80 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v80 + 3) = 1;
      *(_QWORD *)(v80 + 16) = v78;
      *(_BYTE *)(v80 + 6) = v79;
      *(_BYTE *)(v80 + 5) = 20;
      *(_QWORD *)(v80 + 24) = 0;
      *(_QWORD *)(v80 + 32) = v80 + 32;
      *(_QWORD *)(v80 + 40) = 0;
      *(_QWORD *)(v80 + 24) = v76[3];
      *(_QWORD *)(v80 + 32) = v76[4] + v80 - (_QWORD)v76;
      *(_QWORD *)(v80 + 40) = v76[5];
      v81 = 0;
      if ( *v77 != 0 )
      {
        v82 = (_OWORD *)(v80 + 48);
        v83 = (char *)v76 - v80;
        do
        {
          *v82 = *(_OWORD *)((char *)v82 + (_QWORD)v83);
          ++v81;
          ++v82;
        }
        while ( v81 < (unsigned __int8)*v77 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v84 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v84 < 1 )
          v85 = (unsigned int)(v84 + 1);
        else
          v85 = (unsigned int)(2 * v84);
        luaD_growstack(L, v85, 0);
        v80 = v171;
      }
      v86 = *(_QWORD *)(L + 56);
      v87 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v86 + 16) < v87 )
        *(_QWORD *)(v86 + 16) = v87;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v88 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v88 + 48);
        *(_QWORD *)(v88 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v80;
    }
    else
    {
      v89 = sub_1802C2540(L, (unsigned __int8)*v77, v76[2], v76[3]);
      v90 = v89;
      v91 = 0;
      if ( *v77 != 0 )
      {
        v92 = (_OWORD *)(v89 + 32);
        v93 = (char *)v76 - v89;
        do
        {
          *v92 = *(_OWORD *)((char *)v92 + (_QWORD)v93);
          ++v91;
          ++v92;
        }
        while ( v91 < (unsigned __int8)*v77 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v94 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v94 < 1 )
          v95 = (unsigned int)(v94 + 1);
        else
          v95 = (unsigned int)(2 * v94);
        luaD_growstack(L, v95, 0);
      }
      v96 = *(_QWORD *)(L + 56);
      v97 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v96 + 16) < v97 )
        *(_QWORD *)(v96 + 16) = v97;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v98 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v98 + 48);
        *(_QWORD *)(v98 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v90;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v99 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v99 < 1 )
        v100 = (unsigned int)(v99 + 1);
      else
        v100 = (unsigned int)(2 * v99);
      luaD_growstack(L, v100, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v101 = v172;
    v102 = v172[39];
    v103 = *(_QWORD *)(v102
                     + 16
                     * (v172[42]
                      & (0x100000001B3LL
                       * (HIBYTE(v7)
                        ^ (0x100000001B3LL
                         * (BYTE6(v7)
                          ^ (0x100000001B3LL
                           * (BYTE5(v7)
                            ^ (0x100000001B3LL
                             * (BYTE4(v7)
                              ^ (0x100000001B3LL
                               * (BYTE3(v7)
                                ^ (0x100000001B3LL
                                 * (BYTE2(v7)
                                  ^ (0x100000001B3LL
                                   * (BYTE1(v7) ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                     + 8);
    if ( v103 != v172[37] )
    {
      if ( v7 == *(_QWORD *)(v103 + 16) )
      {
LABEL_150:
        if ( v103 == 0 || v103 == v172[37] )
          luaL_errorL(L, "Failed to get original wrapped.");
        v104 = sub_1803354D0(v103 + 24, L);
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v105 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v105 < 1 )
            v106 = (unsigned int)(v105 + 1);
          else
            v106 = (unsigned int)(2 * v105);
          luaD_growstack(L, v106, 0);
        }
        v107 = *(_QWORD *)(L + 56);
        v108 = *(_QWORD *)(L + 96) + 16LL;
        if ( *(_QWORD *)(v107 + 16) < v108 )
          *(_QWORD *)(v107 + 16) = v108;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v109 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v109 + 48);
          *(_QWORD *)(v109 + 48) = L;
        }
        **(_QWORD **)(L + 96) = v104;
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v110 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v110 < 1 )
            v111 = (unsigned int)(v110 + 1);
          else
            v111 = (unsigned int)(2 * v110);
          luaD_growstack(L, v111, 0);
        }
        v112 = *(_QWORD *)(L + 96);
        *(_QWORD *)(L + 96) = v112 + 16;
        if ( v112 == qword_180999D30 )
          v112 = 0;
        v113 = *(_QWORD **)v112;
        v114 = (_BYTE *)(*(_QWORD *)v112 + 6LL);
        if ( *(_BYTE *)(*(_QWORD *)v112 + 3LL) == 0 )
        {
          v128 = sub_1802C2540(L, (unsigned __int8)*v114, v113[2], v113[3]);
          v129 = v128;
          v130 = 0;
          if ( *v114 != 0 )
          {
            v131 = (_OWORD *)(v128 + 32);
            v132 = (char *)v113 - v128;
            do
            {
              *v131 = *(_OWORD *)&v132[(_QWORD)v131];
              ++v130;
              ++v131;
            }
            while ( v130 < (unsigned __int8)*v114 );
          }
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v133 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v133 < 1 )
              v134 = (unsigned int)(v133 + 1);
            else
              v134 = (unsigned int)(2 * v133);
            luaD_growstack(L, v134, 0);
          }
          v135 = *(_QWORD *)(L + 56);
          v136 = *(_QWORD *)(L + 96) + 16LL;
          if ( *(_QWORD *)(v135 + 16) < v136 )
            *(_QWORD *)(v135 + 16) = v136;
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v137 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v137 + 48);
            *(_QWORD *)(v137 + 48) = L;
          }
          **(_QWORD **)(L + 96) = v129;
          *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v138 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v138 < 1 )
              v139 = (unsigned int)(v138 + 1);
            else
              v139 = (unsigned int)(2 * v138);
            luaD_growstack(L, v139, 0);
          }
          goto LABEL_203;
        }
        v115 = v113[2];
        v116 = (unsigned __int8)*v114;
        v117 = sub_1802C5140(L, 16 * (v116 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
        v118 = v117;
        *(_BYTE *)v117 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
        *(_BYTE *)(v117 + 1) = 7;
        *(_BYTE *)(v117 + 2) = *(_BYTE *)(L + 4);
        *(_WORD *)(v117 + 3) = 1;
        *(_QWORD *)(v117 + 16) = v115;
        *(_BYTE *)(v117 + 6) = v116;
        *(_BYTE *)(v117 + 5) = 20;
        *(_QWORD *)(v117 + 24) = 0;
        *(_QWORD *)(v117 + 32) = v117 + 32;
        *(_QWORD *)(v117 + 40) = 0;
        *(_QWORD *)(v117 + 24) = v113[3];
        *(_QWORD *)(v117 + 32) = v113[4] + v117 - (_QWORD)v113;
        *(_QWORD *)(v117 + 40) = v113[5];
        v119 = 0;
        if ( *v114 != 0 )
        {
          v120 = (_OWORD *)(v117 + 48);
          v121 = (char *)v113 - v117;
          do
          {
            *v120 = *(_OWORD *)((char *)v120 + (_QWORD)v121);
            ++v119;
            ++v120;
          }
          while ( v119 < (unsigned __int8)*v114 );
        }
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v122 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v122 < 1 )
            v123 = (unsigned int)(v122 + 1);
          else
            v123 = (unsigned int)(2 * v122);
          luaD_growstack(L, v123, 0);
        }
        v124 = *(_QWORD *)(L + 56);
        v125 = *(_QWORD *)(L + 96) + 16LL;
        if ( *(_QWORD *)(v124 + 16) < v125 )
          *(_QWORD *)(v124 + 16) = v125;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v126 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v126 + 48);
          *(_QWORD *)(v126 + 48) = L;
        }
        **(_QWORD **)(L + 96) = v118;
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
        if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
        {
          v127 = *(_DWORD *)(L + 40) - (L + 40);
          if ( v127 >= 1 )
          {
            luaD_growstack(L, (unsigned int)(2 * v127), 0);
            v101 = v172;
LABEL_203:
            v140 = *(_QWORD *)(L + 96) + 16LL;
            v141 = v140;
            *(_QWORD *)(L + 96) = v140;
            v142 = (_OWORD *)(v140 - 16);
            if ( v140 >= 0x10 )
            {
              v143 = (_OWORD *)(v140 - 32);
              do
              {
                *v143++ = *v142++;
                v141 = *(_QWORD *)(L + 96);
              }
              while ( (unsigned __int64)v142 < v141 );
            }
            *(_QWORD *)(L + 96) = v141 - 16;
            v144 = (_QWORD *)(v141 - 48);
            if ( v141 - 48 == qword_180999D30 )
              v144 = nullptr;
            v170[0] = *v144;
            v145 = sub_1802B4910(L, 0xFFFFFFFFLL);
            *(_DWORD *)(*(_QWORD *)sub_180346260(v101 + 36, &v171, v170) + 24LL) = v145;
            *(_QWORD *)(L + 96) -= 16LL;
            return 1;
          }
          luaD_growstack(L, (unsigned int)(v127 + 1), 0);
        }
        v101 = v172;
        goto LABEL_203;
      }
      while ( v103 != *(_QWORD *)(v102
                                + 16
                                * (v172[42]
                                 & (0x100000001B3LL
                                  * (HIBYTE(v7)
                                   ^ (0x100000001B3LL
                                    * (BYTE6(v7)
                                     ^ (0x100000001B3LL
                                      * (BYTE5(v7)
                                       ^ (0x100000001B3LL
                                        * (BYTE4(v7)
                                         ^ (0x100000001B3LL
                                          * (BYTE3(v7)
                                           ^ (0x100000001B3LL
                                            * (BYTE2(v7)
                                             ^ (0x100000001B3LL
                                              * (BYTE1(v7)
                                               ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v103 = *(_QWORD *)(v103 + 8);
        if ( v7 == *(_QWORD *)(v103 + 16) )
          goto LABEL_150;
      }
    }
    v103 = 0;
    goto LABEL_150;
  }
  v42 = *(_QWORD *)(L + 88);
  if ( v42 >= *(_QWORD *)(L + 96) )
    v42 = v5;
  if ( v42 == v5 )
    v42 = 0;
  v43 = *(_QWORD **)v42;
  v44 = (_BYTE *)(*(_QWORD *)v42 + 6LL);
  if ( *(_BYTE *)(*(_QWORD *)v42 + 3LL) != 0 )
  {
    v45 = v43[2];
    v46 = (unsigned __int8)*v44;
    v47 = sub_1802C5140(L, 16 * (v46 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
    v48 = v47;
    *(_QWORD *)&v171 = v47;
    *(_BYTE *)v47 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
    *(_BYTE *)(v47 + 1) = 7;
    *(_BYTE *)(v47 + 2) = *(_BYTE *)(L + 4);
    *(_WORD *)(v47 + 3) = 1;
    *(_QWORD *)(v47 + 16) = v45;
    *(_BYTE *)(v47 + 6) = v46;
    *(_BYTE *)(v47 + 5) = 20;
    *(_QWORD *)(v47 + 24) = 0;
    *(_QWORD *)(v47 + 32) = v47 + 32;
    *(_QWORD *)(v47 + 40) = 0;
    *(_QWORD *)(v47 + 24) = v43[3];
    *(_QWORD *)(v47 + 32) = v43[4] + v47 - (_QWORD)v43;
    *(_QWORD *)(v47 + 40) = v43[5];
    v49 = 0;
    if ( *v44 != 0 )
    {
      v50 = (_OWORD *)(v47 + 48);
      v51 = (char *)v43 - v47;
      do
      {
        *v50 = *(_OWORD *)((char *)v50 + (_QWORD)v51);
        ++v49;
        ++v50;
      }
      while ( v49 < (unsigned __int8)*v44 );
    }
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v52 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v52 < 1 )
        v53 = (unsigned int)(v52 + 1);
      else
        v53 = (unsigned int)(2 * v52);
      luaD_growstack(L, v53, 0);
      v48 = v171;
    }
    v54 = *(_QWORD *)(L + 56);
    v55 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v54 + 16) < v55 )
      *(_QWORD *)(v54 + 16) = v55;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v56 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v56 + 48);
      *(_QWORD *)(v56 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v48;
  }
  else
  {
    v57 = sub_1802C2540(L, (unsigned __int8)*v44, v43[2], v43[3]);
    v58 = v57;
    v59 = 0;
    if ( *v44 != 0 )
    {
      v60 = (_OWORD *)(v57 + 32);
      v61 = (char *)v43 - v57;
      do
      {
        *v60 = *(_OWORD *)((char *)v60 + (_QWORD)v61);
        ++v59;
        ++v60;
      }
      while ( v59 < (unsigned __int8)*v44 );
    }
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v62 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v62 < 1 )
        v63 = (unsigned int)(v62 + 1);
      else
        v63 = (unsigned int)(2 * v62);
      luaD_growstack(L, v63, 0);
    }
    v64 = *(_QWORD *)(L + 56);
    v65 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v64 + 16) < v65 )
      *(_QWORD *)(v64 + 16) = v65;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v66 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v66 + 48);
      *(_QWORD *)(v66 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v58;
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v67 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v67 < 1 )
      v68 = (unsigned int)(v67 + 1);
    else
      v68 = (unsigned int)(2 * v67);
    luaD_growstack(L, v68, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  sub_1802B4910(L, 0xFFFFFFFFLL);
  v69 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
  if ( v69 == (_QWORD *)qword_180999D30 )
    v69 = nullptr;
  v170[0] = *v69;
  v70 = v172;
  v71 = v172[139];
  v72 = *(_QWORD *)(v71
                  + 16
                  * (v172[142]
                   & (0x100000001B3LL
                    * (HIBYTE(v7)
                     ^ (0x100000001B3LL
                      * (BYTE6(v7)
                       ^ (0x100000001B3LL
                        * (BYTE5(v7)
                         ^ (0x100000001B3LL
                          * (BYTE4(v7)
                           ^ (0x100000001B3LL
                            * (BYTE3(v7)
                             ^ (0x100000001B3LL
                              * (BYTE2(v7)
                               ^ (0x100000001B3LL
                                * (BYTE1(v7) ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                  + 8);
  if ( v72 != v172[137] )
  {
    if ( v7 == *(_QWORD *)(v72 + 16) )
    {
LABEL_102:
      v6 = v72;
    }
    else
    {
      while ( v72 != *(_QWORD *)(v71
                               + 16
                               * (v172[142]
                                & (0x100000001B3LL
                                 * (HIBYTE(v7)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v7)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v7)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v7)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v7)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v7)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v7)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v72 = *(_QWORD *)(v72 + 8);
        if ( v7 == *(_QWORD *)(v72 + 16) )
          goto LABEL_102;
      }
    }
  }
  if ( v6 == 0 || v6 == v172[137] )
    luaL_errorL(L, "Failed to get othhookingcontext.");
  v73 = sub_1802B4910(L, 1);
  *(_DWORD *)(*(_QWORD *)sub_180346260(v172 + 36, &v171, v170) + 24LL) = v73;
  v171 = *(_OWORD *)(v6 + 24);
  v74 = sub_1803458B0(v70 + 136, &v172, v170);
  *(_OWORD *)(*(_QWORD *)v74 + 24LL) = v171;
  return 1;
}

int comparefunctions(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  __int64 *v4;
  int v5;
  __int64 v6;
  unsigned __int64 v7;
  __int64 v8;
  __int64 v9;
  _DWORD *v10;
  _DWORD *v12;

  v1 = L[11];
  v3 = L[12];
  if ( v1 >= v3 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 7 )
    tag_error(L, 1, 7);
  v4 = (__int64 *)(v1 + 16);
  if ( v1 + 16 >= v3 || v4 == (__int64 *)qword_180999D30 || *(_DWORD *)(v1 + 28) != 7 )
    tag_error(L, 2, 7);
  v5 = 0;
  if ( v1 == qword_180999D30 )
    v1 = 0;
  if ( v4 == (__int64 *)qword_180999D30 )
    v4 = nullptr;
  v6 = *(_QWORD *)v1;
  v7 = v3 + 16;
  v8 = *v4;
  v9 = L[7];
  if ( *(_BYTE *)(v6 + 3) == 0 )
  {
    v6 = *(_QWORD *)(v6 + 24);
    v8 = *(_QWORD *)(v8 + 24);
    if ( v7 <= *(_QWORD *)(v9 + 16) || (unsigned int)luaD_checkstack(L, 1) != 0 )
      goto LABEL_19;
    goto LABEL_24;
  }
  if ( *(_BYTE *)(v8 + 3) != 0 )
  {
    if ( v7 <= *(_QWORD *)(v9 + 16) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
LABEL_19:
      v12 = (_DWORD *)L[12];
      LOBYTE(v5) = v6 == v8;
      *v12 = v5;
      v12[3] = 1;
      goto LABEL_16;
    }
LABEL_24:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( v7 > *(_QWORD *)(v9 + 16) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_24;
  v10 = (_DWORD *)L[12];
  *v10 = 0;
  v10[3] = 1;
LABEL_16:
  L[12] += 16LL;
  return 1;
}

int dumpbytecode(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  __int64 v8;
  unsigned __int8 v9;
  __int64 v10;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  _QWORD *v15;
  __int128 *v16;
  unsigned __int64 v17;
  __int64 v18;
  unsigned __int64 v19;
  unsigned int *v20;
  __int128 *v21;
  unsigned int v22;
  unsigned int v23;
  __int64 v24;
  unsigned __int64 v25;
  __int128 *v26;
  __int128 *v27;
  __int64 v28;
  __int64 *v29;
  __int64 v30;
  __int64 v31;
  __int128 *v32;
  __int128 *v33;
  __int128 *v34;
  unsigned __int64 v35;
  unsigned int v36;
  __int64 v37;
  __int64 v38;
  __int128 *v39;
  __int64 v40;
  __int64 v41;
  __int128 v42;
  __int64 v43;
  __int64 v44;
  _DWORD v45[2];
  __int128 v46;
  unsigned __int64 v47;
  unsigned __int64 v48;
  __m128i v49;
  __int64 v50;
  _BYTE v51[32];

  v2 = L[11];
  v3 = L[12];
  v4 = (_DWORD *)v2;
  if ( v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] == 8 && *(_BYTE *)(*(_QWORD *)v4 + 3LL) == 25 )
  {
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
    v7 = *v6;
    if ( qword_18099F380 == 0 )
      qword_18099F380 = (__int64)operator new(1u);
    v8 = *(unsigned __int16 *)(*(_QWORD *)(v7 + 24) + 448LL);
    switch ( (_DWORD)v8 )
    {
      case 0x1B3:
        v9 = 0;
        break;
      case 0x1B4:
        v9 = 1;
        break;
      case 0x1B1:
        v9 = 2;
        break;
      default:
        if ( (_WORD)v8 != 434 || *(_DWORD *)(v7 + 280) != 2 )
          luaL_argerrorL(L, 1, "Invalid Script Type");
        v9 = 3;
        break;
    }
    v10 = sub_180377E00(v8, v9, v7);
    if ( v10 == 0 )
    {
      if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        luaG_pusherror(L, "stack overflow");
        lua_error(L);
      }
      *(_DWORD *)(L[12] + 12LL) = 0;
      goto LABEL_27;
    }
    sub_18025BC50(v51);
    v15 = (_QWORD *)(v10 + 24);
    if ( v9 == 2 )
    {
      v16 = (__int128 *)sub_18028B8F0(v15, &v42, 8);
    }
    else
    {
      v46 = 0;
      v47 = 0;
      v48 = 0;
      v17 = v15[2];
      if ( v15[3] > 0xFu )
        v15 = (_QWORD *)*v15;
      v18 = 0x7FFFFFFFFFFFFFFFLL;
      if ( v17 > 0x7FFFFFFFFFFFFFFFLL )
        sub_18023DBD0(v13, v12, v14);
      if ( v17 > 0xF )
      {
        if ( (v17 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
        {
          v18 = v17 | 0xF;
          if ( (v17 | 0xF) < 0x16 )
            v18 = 22;
        }
        *(_QWORD *)&v46 = sub_180262340(v18 + 1);
        v47 = v17;
        v48 = v18;
        memcpy((void *)v46, v15, v17 + 1);
        v19 = v18;
      }
      else
      {
        v47 = v17;
        v19 = 15;
        v48 = 15;
        v46 = *(_OWORD *)v15;
      }
      v20 = (unsigned int *)&v46;
      v21 = (__int128 *)v46;
      if ( v19 > 0xF )
        v20 = (unsigned int *)v46;
      v22 = *v20;
      v45[0] = v22;
      v23 = 0;
      if ( _isa_available < 6 )
      {
        v24 = 0;
        do
        {
          *((_BYTE *)v45 + v24) = (*((_BYTE *)v45 + v24) ^ aRsb1[v24]) - 41 * v23++;
          ++v24;
        }
        while ( v23 < 4 );
      }
      else
      {
        v45[0] = _mm_cvtsi128_si32(
                   _mm_sub_epi8(
                     (__m128i)_mm_xor_ps(
                                (__m128)_mm_cvtsi32_si128(v22),
                                (__m128)_mm_cvtsi32_si128(*(unsigned int *)"RSB1")),
                     _mm256_cvtepi16_epi8(
                       _mm256_mullo_epi16(
                         _mm256_cvtepu8_epi16(_mm_cvtsi32_si128(0x3020100u)),
                         _mm256_cvtepu8_epi16((__m128i)xmmword_18091AAA0)))));
      }
      v25 = 0;
      if ( v17 != 0 )
      {
        do
        {
          v26 = &v46;
          if ( v19 > 0xF )
            v26 = v21;
          v27 = &v46;
          if ( v19 > 0xF )
            v27 = v21;
          *((_BYTE *)v27 + v25) = *((_BYTE *)v26 + v25) ^ (*((_BYTE *)v45 + (v25 & 3)) + 41 * v25);
          ++v25;
          v17 = v47;
          v19 = v48;
          v21 = (__int128 *)v46;
        }
        while ( v25 < v47 );
      }
      v32 = &v46;
      if ( v19 > 0xF )
        v32 = v21;
      sub_18042B4E0(v32, v17, 42);
      v33 = &v46;
      v34 = (__int128 *)v46;
      v35 = v48;
      if ( v48 > 0xF )
        v33 = (__int128 *)v46;
      v36 = *((_DWORD *)v33 + 1);
      v37 = v36;
      v49 = 0;
      v50 = 0;
      if ( v36 != 0 )
      {
        v49.m128i_i64[0] = sub_180262340(v36);
        v38 = v49.m128i_i64[0] + v37;
        v50 = v49.m128i_i64[0] + v37;
        memset((void *)v49.m128i_i64[0], 0, (unsigned int)v37);
        v49.m128i_i64[1] = v38;
        v35 = v48;
        v34 = (__int128 *)v46;
      }
      v39 = &v46;
      if ( v35 > 0xF )
        v39 = v34;
      sub_1803C0F80(v49.m128i_i64[0], v37, (char *)v39 + 8);
      v42 = 0;
      v43 = 0;
      v44 = 0;
      sub_18025BD60(&v42);
      sub_18028ED80(&v49);
      sub_18025EA80(&v46);
      v16 = &v42;
    }
    sub_18025BAB0(v51, v16);
    sub_18025BAA0(&v42);
    v40 = sub_18025B7E0(v51);
    v41 = sub_18025B7D0(v51);
    lua_pushlstring(L, v40, v41);
    sub_18025BAA0(v51);
LABEL_80:
    luaL_errorL(L, "function or script excepted");
  }
  v28 = v2;
  if ( v2 >= v3 )
    v28 = qword_180999D30;
  if ( v28 == qword_180999D30 || *(_DWORD *)(v28 + 12) != 7 )
    goto LABEL_80;
  if ( v2 >= v3 )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 )
    v2 = 0;
  v29 = *(__int64 **)v2;
  if ( *(_QWORD *)v2 == 0 || *((_BYTE *)v29 + 3) != 0 )
    luaL_argerrorL(L, 1, "expected a Luau closure");
  v30 = v29[3];
  if ( v30 != 0 )
  {
    v31 = *(_QWORD *)(v30 + 120);
    if ( v31 != 0 )
    {
      lua_pushlstring(L, v31, 4LL * *(int *)(v30 + 172));
      return 1;
    }
  }
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(L[12] + 12LL) = 0;
LABEL_27:
  L[12] += 16LL;
  return 1;
}

int dumpstring(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  __int64 v8;
  unsigned __int8 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  _QWORD *v15;
  unsigned __int64 v16;
  __int128 v17;
  __int128 v18;
  __int128 *v19;
  __int64 v20;
  unsigned __int64 v21;
  unsigned int *v22;
  __int128 *v23;
  unsigned int v24;
  unsigned int v25;
  __int64 v26;
  unsigned __int64 v27;
  __int128 *v28;
  __int128 *v29;
  __int128 *v30;
  __int128 *v31;
  __int128 *v32;
  unsigned __int64 v33;
  unsigned int v34;
  __int64 v35;
  __int64 v36;
  __int128 *v37;
  __int128 *v38;
  __int128 v39;
  __int128 v40;
  _DWORD v41[2];
  __int128 v42;
  __int128 v43;
  __m128i v44;
  __int64 v45;
  __int128 v46;
  __int128 v47;

  v2 = L[11];
  v3 = L[12];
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
  v7 = *v6;
  if ( qword_18099F380 == 0 )
    qword_18099F380 = (__int64)operator new(1u);
  v8 = *(unsigned __int16 *)(*(_QWORD *)(v7 + 24) + 448LL);
  switch ( (_DWORD)v8 )
  {
    case 0x1B3:
      v9 = 0;
      break;
    case 0x1B4:
      v9 = 1;
      break;
    case 0x1B1:
      v9 = 2;
      break;
    default:
      if ( (_WORD)v8 != 434 || *(_DWORD *)(v7 + 280) != 2 )
        luaL_argerrorL(L, 1, "Invalid Script Type");
      v9 = 3;
      break;
  }
  v10 = sub_180377E00(v8, v9, v7);
  if ( v10 != 0 )
  {
    v46 = 0;
    *(_QWORD *)&v47 = 0;
    *((_QWORD *)&v47 + 1) = 15;
    LOBYTE(v46) = 0;
    v15 = (_QWORD *)(v10 + 24);
    v16 = *(_QWORD *)(v10 + 40);
    v42 = 0;
    v43 = 0u;
    if ( v9 == 2 )
    {
      if ( v16 < 8 )
        sub_18028EB10();
      sub_18025BD60(&v42);
      v17 = v42;
      v18 = v43;
      *(_QWORD *)&v43 = 0;
      *((_QWORD *)&v43 + 1) = 15;
      LOBYTE(v42) = 0;
      v19 = &v42;
    }
    else
    {
      if ( *(_QWORD *)(v10 + 48) > 0xFu )
        v15 = (_QWORD *)*v15;
      v20 = 0x7FFFFFFFFFFFFFFFLL;
      if ( v16 > 0x7FFFFFFFFFFFFFFFLL )
        sub_18023DBD0(v12, v11, v13);
      if ( v16 > 0xF )
      {
        if ( (v16 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
        {
          v20 = v16 | 0xF;
          if ( (v16 | 0xF) < 0x16 )
            v20 = 22;
        }
        *(_QWORD *)&v42 = sub_180262340(v20 + 1);
        *(_QWORD *)&v43 = v16;
        *((_QWORD *)&v43 + 1) = v20;
        memcpy((void *)v42, v15, v16 + 1);
        v21 = v20;
      }
      else
      {
        *(_QWORD *)&v43 = v16;
        v21 = 15;
        *((_QWORD *)&v43 + 1) = 15;
        v42 = *(_OWORD *)v15;
      }
      v22 = (unsigned int *)&v42;
      v23 = (__int128 *)v42;
      if ( v21 > 0xF )
        v22 = (unsigned int *)v42;
      v24 = *v22;
      v41[0] = v24;
      v25 = 0;
      if ( _isa_available < 6 )
      {
        v26 = 0;
        do
        {
          *((_BYTE *)v41 + v26) = (*((_BYTE *)v41 + v26) ^ aRsb1[v26]) - 41 * v25++;
          ++v26;
        }
        while ( v25 < 4 );
      }
      else
      {
        v41[0] = _mm_cvtsi128_si32(
                   _mm_sub_epi8(
                     (__m128i)_mm_xor_ps(
                                (__m128)_mm_cvtsi32_si128(v24),
                                (__m128)_mm_cvtsi32_si128(*(unsigned int *)"RSB1")),
                     _mm256_cvtepi16_epi8(
                       _mm256_mullo_epi16(
                         _mm256_cvtepu8_epi16(_mm_cvtsi32_si128(0x3020100u)),
                         _mm256_cvtepu8_epi16((__m128i)xmmword_18091AAA0)))));
      }
      v27 = 0;
      if ( v16 != 0 )
      {
        do
        {
          v28 = &v42;
          if ( v21 > 0xF )
            v28 = v23;
          v29 = &v42;
          if ( v21 > 0xF )
            v29 = v23;
          *((_BYTE *)v29 + v27) = *((_BYTE *)v28 + v27) ^ (*((_BYTE *)v41 + (v27 & 3)) + 41 * v27);
          ++v27;
          v21 = *((_QWORD *)&v43 + 1);
          v16 = v43;
          v23 = (__int128 *)v42;
        }
        while ( v27 < (unsigned __int64)v43 );
      }
      v30 = &v42;
      if ( v21 > 0xF )
        v30 = v23;
      sub_18042B4E0(v30, v16, 42);
      v31 = &v42;
      v32 = (__int128 *)v42;
      v33 = *((_QWORD *)&v43 + 1);
      if ( *((_QWORD *)&v43 + 1) > 0xFu )
        v31 = (__int128 *)v42;
      v34 = *((_DWORD *)v31 + 1);
      v35 = v34;
      v44 = 0;
      v45 = 0;
      if ( v34 != 0 )
      {
        v44.m128i_i64[0] = sub_180262340(v34);
        v36 = v35 + v44.m128i_i64[0];
        v45 = v35 + v44.m128i_i64[0];
        memset((void *)v44.m128i_i64[0], 0, (unsigned int)v35);
        v44.m128i_i64[1] = v36;
        v33 = *((_QWORD *)&v43 + 1);
        v32 = (__int128 *)v42;
      }
      v37 = &v42;
      if ( v33 > 0xF )
        v37 = v32;
      sub_1803C0F80(v44.m128i_i64[0], v35, (char *)v37 + 8);
      v39 = 0;
      v40 = 0u;
      sub_18025BD60(&v39);
      sub_18028ED80(&v44);
      sub_18025EA80(&v42);
      v17 = v39;
      v18 = v40;
      *(_QWORD *)&v40 = 0;
      *((_QWORD *)&v40 + 1) = 15;
      LOBYTE(v39) = 0;
      v19 = &v39;
    }
    v47 = v18;
    v46 = v17;
    sub_18025EA80(v19);
    v38 = &v46;
    if ( *((_QWORD *)&v47 + 1) > 0xFu )
      v38 = (__int128 *)v46;
    lua_pushlstring(L, v38, v47);
    sub_18025EA80(&v46);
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
  }
  return 1;
}

int getcallingscript(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  __int64 v9;
  __int64 v10;
  __int64 v11;
  unsigned __int64 v12;
  __int64 v13;
  __m128i v14;
  volatile signed __int32 *v15;
  void (*v16)(unsigned __int64, __m128i *);
  signed __int32 v17;
  signed __int32 v18;
  unsigned __int8 v20;
  unsigned __int64 v21;
  __m128i v22;
  __m128i v23;
  _QWORD v24[6];
  __int128 v25;

  v2 = HIBYTE(L);
  v3 = HIWORD(L);
  v4 = L >> 40;
  v5 = HIDWORD(L);
  v6 = L >> 24;
  v7 = L >> 16;
  v8 = L >> 8;
  v21 = L >> 8;
  memset(v24, 0, sizeof(v24));
  v25 = 0;
  v20 = L;
  v9 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v23.m128i_i64[0] = (__int64)operator new(0x4C0u);
    memset((void *)v23.m128i_i64[0], 0, 0x4C0u);
    memset((void *)v23.m128i_i64[0], 0, 0x4C0u);
    v9 = sub_180319940(v23.m128i_i64[0]);
    qword_18099F340 = v9;
    v20 = L;
    LOBYTE(v8) = v21;
  }
  sub_180323C90(v24, v9 + 1024);
  v10 = *(_QWORD *)(v24[3]
                  + 16
                  * (v25
                   & (0x100000001B3LL
                    * (v2
                     ^ (0x100000001B3LL
                      * ((unsigned __int8)v3
                       ^ (0x100000001B3LL
                        * ((unsigned __int8)v4
                         ^ (0x100000001B3LL
                          * ((unsigned __int8)v5
                           ^ (0x100000001B3LL
                            * ((unsigned __int8)v6
                             ^ (0x100000001B3LL
                              * ((unsigned __int8)v7
                               ^ (0x100000001B3LL
                                * ((unsigned __int8)v8 ^ (0x100000001B3LL * (v20 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                  + 8);
  if ( v10 != v24[1] )
  {
    if ( L == *(_QWORD *)(v10 + 16) )
      goto LABEL_9;
    while ( v10 != *(_QWORD *)(v24[3]
                             + 16
                             * (v25
                              & (0x100000001B3LL
                               * (v2
                                ^ (0x100000001B3LL
                                 * ((unsigned __int8)v3
                                  ^ (0x100000001B3LL
                                   * ((unsigned __int8)v4
                                    ^ (0x100000001B3LL
                                     * ((unsigned __int8)v5
                                      ^ (0x100000001B3LL
                                       * ((unsigned __int8)v6
                                        ^ (0x100000001B3LL
                                         * ((unsigned __int8)v7
                                          ^ (0x100000001B3LL
                                           * ((unsigned __int8)v8 ^ (0x100000001B3LL * (v20 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
    {
      v10 = *(_QWORD *)(v10 + 8);
      if ( L == *(_QWORD *)(v10 + 16) )
        goto LABEL_9;
    }
  }
  v10 = 0;
LABEL_9:
  v11 = v24[1];
  if ( v10 != 0 )
    v11 = v10;
  v12 = L;
  if ( v11 != v24[1] )
    v12 = *(_QWORD *)(v11 + 24);
  v13 = *(_QWORD *)(v12 + 16);
  v14 = 0;
  v15 = *(volatile signed __int32 **)(v13 + 128);
  if ( v15 != nullptr )
  {
    v22 = *(__m128i *)(v13 + 120);
    _InterlockedIncrement(v15 + 3);
    v14 = v22;
  }
  else
  {
    v15 = (volatile signed __int32 *)_mm_srli_si128((__m128i)0LL, 8).m128i_u64[0];
  }
  if ( v15 != nullptr && *((_DWORD *)v15 + 2) != 0 )
  {
    v16 = (void (*)(unsigned __int64, __m128i *))qword_18099D210;
    v23 = 0;
    v17 = *((_DWORD *)v15 + 2);
    if ( v17 != 0 )
    {
      while ( 1 )
      {
        v18 = v17;
        v17 = _InterlockedCompareExchange(v15 + 2, v17 + 1, v17);
        if ( v18 == v17 )
          break;
        if ( v17 == 0 )
          goto LABEL_21;
      }
      v23 = v14;
    }
LABEL_21:
    v16(L, &v23);
  }
  else
  {
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    *(_QWORD *)(L + 96) += 16LL;
  }
  if ( v15 != nullptr && _InterlockedExchangeAdd(v15 + 3, 0xFFFFFFFF) == 1 )
    (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v15 + 8LL))(v15);
  sub_18025B110(&v24[3]);
  sub_180323C30(&v24[1]);
  return 1;
}

int getfilter(lua_State *L)
{
  __int64 v1;
  unsigned __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  _QWORD *v8;
  unsigned __int8 v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  unsigned __int8 v15;
  unsigned __int8 v16;
  unsigned __int64 v17;
  __int64 v18;
  _QWORD *v19;
  _QWORD *v20;
  __int64 v21;
  unsigned __int64 v22;
  __int64 v23;
  __int64 v24;
  __int64 v25;
  __int64 v26;
  __int64 v27;
  unsigned __int8 v29;
  unsigned __int8 v30;
  unsigned __int8 v31;
  unsigned __int8 v32;
  unsigned __int8 v33;
  unsigned __int8 v34;
  __int64 *v35;
  __int64 *v36;
  unsigned __int64 v37;
  void *v38;
  __int64 v39;
  _BYTE v40[16];
  char v41;
  __int64 v42;
  __int64 v43;
  _BYTE v44[16];
  char v45;

  v1 = L;
  v39 = L;
  v2 = *(unsigned __int64 **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (unsigned __int64 *)qword_180999D30;
  if ( v2 == (unsigned __int64 *)qword_180999D30 )
    v2 = nullptr;
  v5 = *v2;
  v6 = v5 >> 16;
  v35 = (__int64 *)(v5 >> 16);
  v7 = v5 >> 8;
  v37 = v5 >> 8;
  v8 = (_QWORD *)qword_18099F340;
  if ( *(_BYTE *)(v5 + 3) != 0 )
  {
    v9 = v5;
    if ( qword_18099F340 == 0 )
    {
      v36 = (__int64 *)operator new(0x4C0u);
      memset(v36, 0, 0x4C0u);
      memset(v36, 0, 0x4C0u);
      v8 = (_QWORD *)sub_180319940(v36);
      qword_18099F340 = (__int64)v8;
      v9 = v5;
      LOBYTE(v7) = v37;
      LOBYTE(v6) = (_BYTE)v35;
      v1 = v39;
    }
    v10 = v8[50]
        & (0x100000001B3LL
         * (HIBYTE(v5)
          ^ (0x100000001B3LL
           * (BYTE6(v5)
            ^ (0x100000001B3LL
             * (BYTE5(v5)
              ^ (0x100000001B3LL
               * (BYTE4(v5)
                ^ (0x100000001B3LL
                 * (BYTE3(v5)
                  ^ (0x100000001B3LL
                   * ((unsigned __int8)v6
                    ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ (0x100000001B3LL * (v9 ^ 0xCBF29CE484222325uLL))))))))))))))));
    v11 = v8[47];
    v12 = *(_QWORD *)(v11 + 16 * v10 + 8);
    v13 = v8[45];
    if ( v12 != v13 )
    {
      if ( v5 == *(_QWORD *)(v12 + 16) )
        goto LABEL_18;
      while ( v12 != *(_QWORD *)(v11 + 16 * v10) )
      {
        v12 = *(_QWORD *)(v12 + 8);
        if ( v5 == *(_QWORD *)(v12 + 16) )
          goto LABEL_18;
      }
    }
    v12 = 0;
LABEL_18:
    if ( v12 == 0 || v12 == v13 )
      luaL_errorL(v1, "Closure is not hooked.");
    v42 = *(_QWORD *)(v12 + 24);
    v43 = *(_QWORD *)(v12 + 32);
    v45 = -1;
    v35 = (__int64 *)v44;
    sub_18034A9E0(*(char *)(v12 + 56) + 1LL, &v35);
    v41 = -1;
    v35 = (__int64 *)v40;
    sub_18034A9E0(v45 + 1LL, &v35);
    if ( v41 != 0 )
    {
      v35 = &v39;
      sub_1803483C0(v41 + 1LL, &v35, v40);
    }
    else
    {
      v14 = v39;
      if ( (unsigned __int64)(*(_QWORD *)(v39 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v39 + 56) + 16LL)
        && (unsigned int)luaD_checkstack(v39, 1) == 0 )
      {
        luaG_pusherror(v14, "stack overflow");
        lua_error(v14);
      }
      *(_DWORD *)(*(_QWORD *)(v14 + 96) + 12LL) = 0;
      *(_QWORD *)(v14 + 96) += 16LL;
    }
    sub_180324860(v40);
    goto LABEL_52;
  }
  v15 = v5;
  v34 = v5;
  v16 = BYTE2(v5);
  v29 = BYTE3(v5);
  v30 = BYTE4(v5);
  v31 = BYTE5(v5);
  v32 = BYTE6(v5);
  v33 = HIBYTE(v5);
  if ( qword_18099F340 == 0 )
  {
    v36 = (__int64 *)operator new(0x4C0u);
    memset(v36, 0, 0x4C0u);
    memset(v36, 0, 0x4C0u);
    v8 = (_QWORD *)sub_180319940(v36);
    qword_18099F340 = (__int64)v8;
    v15 = v5;
    v34 = v5;
    LOBYTE(v7) = v37;
    v16 = (unsigned __int8)v35;
    v29 = BYTE3(v5);
    v30 = BYTE4(v5);
    v31 = BYTE5(v5);
    v32 = BYTE6(v5);
    v33 = HIBYTE(v5);
    v1 = v39;
  }
  v36 = v8 + 44;
  if ( v8 == nullptr )
  {
    v38 = operator new(0x4C0u);
    memset(v38, 0, 0x4C0u);
    memset(v38, 0, 0x4C0u);
    v8 = (_QWORD *)sub_180319940(v38);
    qword_18099F340 = (__int64)v8;
    v15 = v34;
    LOBYTE(v7) = v37;
    v16 = (unsigned __int8)v35;
    v29 = BYTE3(v5);
    v30 = BYTE4(v5);
    v31 = BYTE5(v5);
    v32 = BYTE6(v5);
    v33 = HIBYTE(v5);
    v1 = v39;
  }
  v17 = v8[66]
      & (0x100000001B3LL
       * (v33
        ^ (0x100000001B3LL
         * (v32
          ^ (0x100000001B3LL
           * (v31
            ^ (0x100000001B3LL
             * (v30
              ^ (0x100000001B3LL
               * (v29
                ^ (0x100000001B3LL
                 * (v16 ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ (0x100000001B3LL * (v15 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v18 = v8[63];
  v19 = *(_QWORD **)(v18 + 16 * v17 + 8);
  v20 = (_QWORD *)v8[61];
  if ( v19 == v20 )
    goto LABEL_35;
  if ( v5 != v19[2] )
  {
    while ( v19 != *(_QWORD **)(v18 + 16 * v17) )
    {
      v19 = (_QWORD *)v19[1];
      if ( v5 == v19[2] )
        goto LABEL_36;
    }
LABEL_35:
    v19 = nullptr;
  }
LABEL_36:
  if ( v19 == nullptr || v19 == v20 )
    luaL_errorL(v1, "Closure is not hooked.");
  v21 = v19[3];
  v22 = v36[6]
      & (0x100000001B3LL
       * (HIBYTE(v21)
        ^ (0x100000001B3LL
         * (BYTE6(v21)
          ^ (0x100000001B3LL
           * (BYTE5(v21)
            ^ (0x100000001B3LL
             * (BYTE4(v21)
              ^ (0x100000001B3LL
               * (BYTE3(v21)
                ^ (0x100000001B3LL
                 * (BYTE2(v21)
                  ^ (0x100000001B3LL * (BYTE1(v21) ^ (0x100000001B3LL * ((unsigned __int8)v21 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v23 = v36[3];
  v24 = *(_QWORD *)(v23 + 16 * v22 + 8);
  v25 = v36[1];
  if ( v24 != v25 )
  {
    v26 = *(_QWORD *)(v23 + 16 * v22);
    if ( v21 == *(_QWORD *)(v24 + 16) )
      goto LABEL_44;
    while ( v24 != v26 )
    {
      v24 = *(_QWORD *)(v24 + 8);
      if ( v21 == *(_QWORD *)(v24 + 16) )
        goto LABEL_44;
    }
  }
  v24 = 0;
LABEL_44:
  if ( v24 == 0 || v24 == v25 )
    luaL_errorL(v1, "Failed to get closure context.");
  v42 = *(_QWORD *)(v24 + 24);
  v43 = *(_QWORD *)(v24 + 32);
  v45 = -1;
  v36 = (__int64 *)v44;
  sub_18034A9E0(*(char *)(v24 + 56) + 1LL, &v36);
  v41 = -1;
  v36 = (__int64 *)v40;
  sub_18034A9E0(v45 + 1LL, &v36);
  if ( v41 != 0 )
  {
    v36 = &v39;
    sub_1803483C0(v41 + 1LL, &v36, v40);
  }
  else
  {
    v27 = v39;
    if ( (unsigned __int64)(*(_QWORD *)(v39 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v39 + 56) + 16LL)
      && (unsigned int)luaD_checkstack(v39, 1) == 0 )
    {
      luaG_pusherror(v27, "stack overflow");
      lua_error(v27);
    }
    *(_DWORD *)(*(_QWORD *)(v27 + 96) + 12LL) = 0;
    *(_QWORD *)(v27 + 96) += 16LL;
  }
  sub_180324860(v40);
LABEL_52:
  sub_180324860(v44);
  return 1;
}

int getfunctionbytecode(lua_State *L)
{
  __int64 *v1;
  __int64 v2;
  __int64 v3;

  v1 = *(__int64 **)(L + 88);
  if ( (unsigned __int64)v1 >= *(_QWORD *)(L + 96) || v1 == (__int64 *)qword_180999D30 || *((_DWORD *)v1 + 3) != 7 )
    tag_error(L, 1, 7);
  if ( v1 == (__int64 *)qword_180999D30 )
    v1 = nullptr;
  v2 = *v1;
  if ( v2 == 0 || *(_BYTE *)(v2 + 3) != 0 )
    luaL_argerrorL(L, 1, "expected a Luau closure");
  v3 = *(_QWORD *)(v2 + 24) + 8LL - *(_QWORD *)(*(_QWORD *)(v2 + 24) + 8LL);
  lua_pushlstring(L, v3 + 24, *(unsigned int *)(v3 + 20));
  return 1;
}

int getfunctionhash(lua_State *L)
{
  __int64 v2;
  _DWORD *v3;
  __int64 v4;
  __int64 v5;
  int i;
  _DWORD *v7;
  __int64 v8;
  int v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  int v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  __int64 v17;
  const void *v18;
  size_t v19;
  unsigned __int64 v20;
  __int64 v21;
  __int128 *v22;
  __int64 v23;
  __int128 *v24;
  __int128 *v25;
  unsigned __int64 v26;
  __int128 *v27;
  size_t v28;
  __int128 *v29;
  unsigned __int64 v30;
  unsigned __int64 j;
  __int128 *v32;
  unsigned __int8 v33;
  _BYTE *v34;
  _BYTE *v35;
  __int128 *v36;
  _BYTE v38[4];
  unsigned int v39;
  void *Src[2];
  __int64 v41;
  __int128 v42;
  unsigned __int64 v43;
  unsigned __int64 v44;
  _QWORD v45[2];
  __m128i v46;
  __int128 v47;
  size_t v48;
  unsigned __int64 v49;
  __int128 v50;
  __m128i v51;

  v2 = 0;
  v3 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v3 >= *(_QWORD *)(L + 96) || v3 == (_DWORD *)qword_180999D30 || v3[3] != 7 )
    tag_error(L, 1, 7);
  if ( v3 == (_DWORD *)qword_180999D30 )
    v3 = nullptr;
  v4 = *(_QWORD *)v3;
  if ( *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 0 )
    luaL_argerrorL(L, 1, "Expected Luau Closure");
  *(__m128i *)Src = 0;
  v41 = 0;
  v5 = *(_QWORD *)(v4 + 24);
  sub_18032AB60(Src, v5 + 4);
  sub_18032AB60(Src, v5 + 5);
  for ( i = 0; i < *(_DWORD *)(v5 + 168); v2 += 16 )
  {
    v7 = (_DWORD *)(v2 + *(_QWORD *)(v5 + 112));
    switch ( v7[3] )
    {
      case 0:
        v38[0] = 0;
        sub_18032AB60(Src, v38);
        break;
      case 1:
        v38[0] = *v7 != 0;
        sub_18032AB60(Src, v38);
        break;
      case 3:
        sub_18032AC80(Src, Src[1], v2 + *(_QWORD *)(v5 + 112), 8);
        break;
      case 4:
        sub_18032AC80(Src, Src[1], v2 + *(_QWORD *)(v5 + 112), 12);
        sub_18032AC80(Src, Src[1], v7 + 2, 4);
        break;
      case 5:
        sub_18032AC80(Src, Src[1], *(_QWORD *)v7 + 24LL, *(unsigned int *)(*(_QWORD *)v7 + 20LL));
        break;
      case 6:
        v8 = *(_QWORD *)v7;
        if ( *(_QWORD *)(*(_QWORD *)v7 + 24LL) != qword_18099D1C0 )
        {
          v9 = 1 << *(_BYTE *)(v8 + 7);
          v10 = v9;
          if ( v9 > 0 )
          {
            v11 = 0;
            do
            {
              v12 = *(_QWORD *)(v8 + 24);
              if ( (*(_BYTE *)(v12 + v11 + 28) & 0xF) == 5 )
                sub_18032AC80(
                  Src,
                  Src[1],
                  *(_QWORD *)(v12 + v11 + 16) + 24LL,
                  *(unsigned int *)(*(_QWORD *)(v12 + v11 + 16) + 20LL));
              v11 += 32;
              --v10;
            }
            while ( v10 != 0 );
          }
        }
        break;
      case 7:
        if ( *(_BYTE *)(*(_QWORD *)v7 + 3LL) != 0 )
        {
          v38[0] = 67;
          sub_18032AB60(Src, v38);
        }
        else
        {
          sub_180377BA0(*(_QWORD *)(*(_QWORD *)v7 + 24LL), Src);
        }
        break;
      default:
        break;
    }
    ++i;
  }
  v13 = 0;
  if ( *(int *)(v5 + 164) > 0 )
  {
    v14 = 0;
    do
    {
      sub_180377BA0(*(_QWORD *)(v14 + *(_QWORD *)(v5 + 72)), Src);
      ++v13;
      v14 += 8;
    }
    while ( v13 < *(_DWORD *)(v5 + 164) );
  }
  sub_18032AC80(Src, Src[1], *(_QWORD *)(v5 + 120), 4LL * *(int *)(v5 + 172));
  v47 = 0;
  v18 = Src[0];
  v48 = 0;
  v49 = 15;
  if ( Src[0] == Src[1] )
  {
    LOBYTE(v47) = 0;
  }
  else
  {
    v19 = (char *)Src[1] - (char *)Src[0];
    if ( (void *)((char *)Src[1] - (char *)Src[0]) > (void *)0x7FFFFFFFFFFFFFFFLL )
      sub_18023DBD0(v16, v15, v17);
    v20 = 15;
    if ( v19 <= 0xF )
    {
      v21 = v47;
    }
    else
    {
      v20 = v19 | 0xF;
      if ( (v19 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
      {
        if ( v20 < 0x16 )
          v20 = 22;
      }
      else
      {
        v20 = 0x7FFFFFFFFFFFFFFFLL;
      }
      v21 = sub_180262340(v20 + 1);
      *(_QWORD *)&v47 = v21;
      v49 = v20;
    }
    v22 = &v47;
    if ( v20 > 0xF )
      v22 = (__int128 *)v21;
    memmove(v22, v18, v19);
    v48 = v19;
    *((_BYTE *)v22 + v19) = 0;
  }
  v42 = 0;
  v43 = 0;
  v44 = 15;
  LOBYTE(v42) = 0;
  sub_18025DE80(&v42, 0);
  v39 = 0;
  v23 = sub_180456CB0();
  v24 = &v42;
  if ( v44 > 0xF )
    LODWORD(v24) = v42;
  v25 = &v47;
  if ( v49 > 0xF )
    LODWORD(v25) = v47;
  if ( (unsigned int)sub_180454730((_DWORD)v25, v48, (_DWORD)v24, (unsigned int)&v39, v23, 0) == 1 )
  {
    v26 = v43;
    if ( v39 > v43 )
    {
      v28 = v39 - v43;
      if ( v28 > v44 - v43 )
      {
        sub_18025DE80(&v42, 0);
      }
      else
      {
        v43 = v39;
        v29 = &v42;
        if ( v44 > 0xF )
          v29 = (__int128 *)v42;
        memset((char *)v29 + v26, 0, v28);
        *((_BYTE *)v29 + v28 + v26) = 0;
      }
    }
    else
    {
      v43 = v39;
      v27 = &v42;
      if ( v44 > 0xF )
        v27 = (__int128 *)v42;
      *((_BYTE *)v27 + v39) = 0;
    }
    *(_OWORD *)v45 = 0;
    v46.m128i_i64[0] = 0;
    v46.m128i_i64[1] = 15;
    LOBYTE(v45[0]) = 0;
    v30 = 2 * v39;
    if ( 2 * v39 != 0 )
    {
      if ( v30 > 0xF )
      {
        sub_18025DE80(v45, 0);
      }
      else
      {
        v46.m128i_i64[0] = 2 * v39;
        memset(v45, 0, v46.m128i_u64[0]);
        *((_BYTE *)v45 + v30) = 0;
      }
    }
    else
    {
      v46.m128i_i64[0] = 2 * v39;
      *((_BYTE *)v45 + v46.m128i_i64[0]) = 0;
    }
    for ( j = 0; j < v39; v35[2 * j++ + 1] = a0123456789abcd_12[v33 & 0xF] )
    {
      v32 = &v42;
      if ( v44 > 0xF )
        v32 = (__int128 *)v42;
      v33 = *((_BYTE *)v32 + j);
      v34 = v45;
      if ( v46.m128i_i64[1] > 0xFuLL )
        v34 = (_BYTE *)v45[0];
      v34[2 * j] = a0123456789abcd_12[(unsigned __int64)v33 >> 4];
      v35 = v45;
      if ( v46.m128i_i64[1] > 0xFuLL )
        v35 = (_BYTE *)v45[0];
    }
    v50 = *(_OWORD *)v45;
    v51 = v46;
    v46.m128i_i64[0] = 0;
    v46.m128i_i64[1] = 15;
    LOBYTE(v45[0]) = 0;
    sub_18025EA80(v45);
  }
  else
  {
    v50 = 0;
    v51 = (__m128i)xmmword_18091A890;
    LOBYTE(v50) = 0;
  }
  sub_18025EA80(&v42);
  v36 = &v50;
  if ( v51.m128i_i64[1] > 0xFuLL )
    v36 = (__int128 *)v50;
  lua_pushlstring(L, v36, v51.m128i_i64[0]);
  sub_18025EA80(&v50);
  sub_18025EA80(&v47);
  sub_18028ED80(Src);
  return 1;
}

int getmenv(lua_State *L)
{
  __int64 v1;
  unsigned __int64 v3;
  _DWORD *v4;
  unsigned __int64 v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  int v12;
  __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  __int64 v16;
  int v17;
  __int64 v18;
  __int64 v19;
  unsigned __int64 v20;
  __int64 v21;
  __int64 v22;

  v1 = qword_180999D30;
  v3 = *(_QWORD *)(L + 88);
  v4 = (_DWORD *)v3;
  v5 = *(_QWORD *)(L + 96);
  if ( v3 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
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
    qword_18099F380 = (__int64)operator new(1u);
  v9 = *(unsigned __int16 *)(*(_QWORD *)(v8 + 24) + 448LL);
  switch ( (_DWORD)v9 )
  {
    case 0x1B3:
      LOBYTE(v1) = 0;
      break;
    case 0x1B4:
      LOBYTE(v1) = 1;
      break;
    case 0x1B1:
      LOBYTE(v1) = 2;
      break;
    default:
      if ( (_WORD)v9 != 434 || *(_DWORD *)(v8 + 280) != 2 )
        luaL_argerrorL(L, 1, "Invalid Script Type");
      LOBYTE(v1) = 3;
      break;
  }
  v10 = sub_18036E6B0(v9, L, v1, v8);
  if ( v10 != 0 )
  {
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v12 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v12 < 1 )
        v13 = (unsigned int)(v12 + 1);
      else
        v13 = (unsigned int)(2 * v12);
      luaD_growstack(L, v13, 0);
    }
    v14 = *(_QWORD *)(L + 56);
    v15 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v14 + 16) < v15 )
      *(_QWORD *)(v14 + 16) = v15;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      v16 = *(_QWORD *)(L + 72);
      *(_BYTE *)L &= ~4u;
      *(_QWORD *)(L + 8) = *(_QWORD *)(v16 + 48);
      *(_QWORD *)(v16 + 48) = L;
    }
    if ( (__int64)(*(_QWORD *)(v10 + 64) - *(_QWORD *)(v10 + 96)) <= 16 )
    {
      v17 = *(_DWORD *)(v10 + 40) - (v10 + 40);
      if ( v17 < 1 )
        v18 = (unsigned int)(v17 + 1);
      else
        v18 = (unsigned int)(2 * v17);
      luaD_growstack(v10, v18, 0);
    }
    v19 = *(_QWORD *)(v10 + 56);
    v20 = *(_QWORD *)(v10 + 96) + 16LL;
    if ( *(_QWORD *)(v19 + 16) < v20 )
      *(_QWORD *)(v19 + 16) = v20;
    if ( (*(_BYTE *)v10 & 4) != 0 )
    {
      v21 = *(_QWORD *)(v10 + 72);
      *(_BYTE *)v10 &= ~4u;
      *(_QWORD *)(v10 + 8) = *(_QWORD *)(v21 + 48);
      *(_QWORD *)(v21 + 48) = v10;
    }
    if ( (*(_BYTE *)v10 & 4) != 0 )
    {
      v22 = *(_QWORD *)(v10 + 72);
      *(_BYTE *)v10 &= ~4u;
      *(_QWORD *)(v10 + 8) = *(_QWORD *)(v22 + 48);
      *(_QWORD *)(v22 + 48) = v10;
    }
    if ( (unsigned __int64)(*(_QWORD *)(v10 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v10 + 56) + 16LL)
      && (unsigned int)luaD_checkstack(v10, 1) == 0 )
    {
      luaG_pusherror(v10, "stack overflow");
      lua_error(v10);
    }
    *(_OWORD *)*(_QWORD *)(v10 + 96) = *(_OWORD *)index2addr(v10, 4294957294LL);
    *(_QWORD *)(v10 + 96) += 16LL;
    sub_1802B2350(v10, L, 1);
    return 1;
  }
  else
  {
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    *(_QWORD *)(L + 96) += 16LL;
    return 1;
  }
}

int getscriptclosure(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  unsigned __int8 v10;
  __int64 v11;
  _QWORD *v13;
  __int64 v14;
  __int64 v15;
  _BYTE *v16;
  _BYTE *v17;
  char v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  _OWORD *v22;
  _OWORD *v23;
  __int64 v24;
  __int64 *v25;
  __int64 v26;
  __int64 v27;
  unsigned __int64 v28;
  _OWORD *v29;
  _OWORD *v30;
  void *v31;
  __int64 v32;
  _QWORD *v33;
  __int64 v34;
  __int64 v35;
  __int64 v36;
  int v37;
  __int64 v38;
  __int64 v39;
  _QWORD v40[2];
  __int64 v41;
  unsigned __int64 v42;
  _QWORD v43[2];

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
  if ( qword_18099F380 == 0 )
    qword_18099F380 = (__int64)operator new(1u);
  v9 = *(unsigned __int16 *)(*(_QWORD *)(v8 + 24) + 448LL);
  if ( (_DWORD)v9 == 435 )
  {
    v10 = 0;
  }
  else if ( (_DWORD)v9 == 436 )
  {
    v10 = 1;
  }
  else
  {
    if ( (_DWORD)v9 == 433 || (_WORD)v9 != 434 || *(_DWORD *)(v8 + 280) != 2 )
      luaL_argerrorL(L, 1, "Invalid Script Type");
    v10 = 3;
  }
  v11 = sub_180377E00(v9, v10, v8);
  if ( v11 != 0 )
  {
    sub_18025BB90(v40, v11 + 24);
    if ( v41 != 0 )
    {
      v13 = v40;
      if ( v42 > 0xF )
        v13 = (_QWORD *)v40[0];
      v43[0] = v13;
      v43[1] = v41;
      v14 = lua_newthread(L);
      sub_1802C2940(v14);
      if ( qword_18099F348 == 0 )
        qword_18099F348 = (__int64)operator new(1u);
      v15 = *(_QWORD *)(v14 + 16);
      *(_DWORD *)(v15 + 64) = 2;
      *(_QWORD *)(v15 + 56) = 0x3FFFFFFFFFFF00LL;
      if ( qword_18099F380 == 0 )
        qword_18099F380 = (__int64)operator new(1u);
      v16 = (_BYTE *)sub_18036E6B0(v15, L, v10, v8);
      v17 = v16;
      if ( v16 == nullptr )
        goto LABEL_45;
      v18 = *v16;
      if ( (v18 & 4) != 0 )
      {
        *v17 = v18 & 0xFB;
        v19 = *((_QWORD *)v17 + 9);
        *((_QWORD *)v17 + 1) = *(_QWORD *)(v19 + 48);
        *(_QWORD *)(v19 + 48) = v17;
      }
      if ( (unsigned __int64)(*((_QWORD *)v17 + 12) + 16LL) > *(_QWORD *)(*((_QWORD *)v17 + 7) + 16LL)
        && (unsigned int)luaD_checkstack(v17, 1) == 0 )
      {
        luaG_pusherror(v17, "stack overflow");
        lua_error(v17);
      }
      *(_OWORD *)*((_QWORD *)v17 + 12) = *(_OWORD *)index2addr(v17, 4294957294LL);
      *((_QWORD *)v17 + 12) += 16LL;
      sub_1802B2350(v17, v14, 1);
      v20 = *(_QWORD *)(v14 + 96) - 16LL;
      if ( v20 == qword_180999D30 || *(_DWORD *)(v20 + 12) != 6 )
      {
LABEL_45:
        *(_QWORD *)(L + 96) -= 16LL;
        if ( (*(_BYTE *)L & 4) != 0 )
        {
          *(_BYTE *)L &= ~4u;
          v21 = *(_QWORD *)(L + 72);
          *(_QWORD *)(L + 8) = *(_QWORD *)(v21 + 48);
          *(_QWORD *)(v21 + 48) = L;
        }
        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
          && (unsigned int)luaD_checkstack(L, 1) == 0 )
        {
          goto LABEL_81;
        }
        v22 = *(_OWORD **)(L + 88);
        v23 = *(_OWORD **)(L + 96);
        if ( v22 >= v23 )
          v22 = (_OWORD *)qword_180999D30;
        *v23 = *v22;
        *(_QWORD *)(L + 96) += 16LL;
        sub_1802B2350(L, v14, 1);
        lua_setfield(v14, 4294957294LL, "script");
        lua_getfield(L, 4294957294LL, "require");
        sub_1802B2350(L, v14, 1);
        lua_setfield(v14, 4294957294LL, "require");
      }
      if ( (unsigned int)qword_18099D1A0(v14, v43, "=", 0) == 0 )
      {
        v24 = *(_QWORD *)(v14 + 96);
        v25 = (__int64 *)(v24 - 16);
        if ( v24 - 16 != qword_180999D30 && *((_DWORD *)v25 + 3) == 7 )
        {
          if ( v25 == (__int64 *)qword_180999D30 )
            v25 = nullptr;
          v26 = *v25;
          v27 = v24 - 32;
          if ( v24 - 32 != qword_180999D30 && *(_DWORD *)(v27 + 12) == 6 )
          {
            if ( v27 == qword_180999D30 )
              v27 = 0;
            *(_QWORD *)(v26 + 16) = *(_QWORD *)v27;
            v28 = *(_QWORD *)(v14 + 96);
            v29 = (_OWORD *)(v28 - 16);
            if ( v28 >= 0x10 )
            {
              v30 = (_OWORD *)(v28 - 32);
              do
              {
                *v30++ = *v29++;
                v28 = *(_QWORD *)(v14 + 96);
              }
              while ( (unsigned __int64)v29 < v28 );
            }
            *(_QWORD *)(v14 + 96) = v28 - 16;
          }
          v31 = (void *)qword_18099F358;
          if ( qword_18099F358 == 0 )
          {
            v31 = operator new(1u);
            qword_18099F358 = (__int64)v31;
          }
          v32 = *(_QWORD *)(v26 + 24);
          *(_QWORD *)(v32 + 24) = (unsigned __int64)&unk_180982778 ^ (v32 + 24);
          v33 = *(_QWORD **)(v32 + 72);
          if ( *(int *)(v32 + 164) > 0 )
          {
            do
            {
              sub_1803B68C0(v31, *v33);
              ++v6;
              v33 = (_QWORD *)(v34 + 8);
            }
            while ( v6 < *(_DWORD *)(v35 + 164) );
          }
          sub_1802B2350(v14, L, 1);
          goto LABEL_30;
        }
      }
      v36 = *(_QWORD *)(v14 + 96) - 16LL;
      if ( v36 != qword_180999D30 )
      {
        v37 = *(_DWORD *)(v36 + 12);
        if ( v37 == 5 || v37 == 3 )
        {
          v38 = -1;
          v39 = lua_tolstring(v14, 0xFFFFFFFFLL, 0);
          sub_1802B2680(v14, 0);
          if ( v39 != 0 )
          {
            do
              ++v38;
            while ( *(_BYTE *)(v39 + v38) != 0 );
            lua_pushlstring(L, v39, v38);
          }
          else
          {
            lua_pushnil(L);
          }
          goto LABEL_30;
        }
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        || (unsigned int)luaD_checkstack(L, 1) != 0 )
      {
LABEL_29:
        *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
        *(_QWORD *)(L + 96) += 16LL;
LABEL_30:
        sub_18025EA80(v40);
        return 1;
      }
    }
    else if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) <= *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
           || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      goto LABEL_29;
    }
LABEL_81:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int getscriptfromstate(lua_State *L)
{
  _QWORD *v1;
  unsigned __int64 v2;
  __int64 v3;
  __m128i v4;
  volatile signed __int32 *v5;
  void (*v6)(_QWORD *, __m128i *);
  signed __int32 v7;
  signed __int32 v8;
  __m128i v10;
  __m128i v11;

  v1 = L;
  v2 = L[11];
  if ( v2 < L[12] && v2 != qword_180999D30 && *(_DWORD *)(v2 + 12) == 9 )
    L = *(_QWORD **)v2;
  v3 = L[2];
  v4 = 0;
  v11 = 0;
  v5 = *(volatile signed __int32 **)(v3 + 128);
  if ( v5 != nullptr )
  {
    v11.m128i_i64[0] = *(_QWORD *)(v3 + 120);
    v11.m128i_i64[1] = (__int64)v5;
    _InterlockedIncrement(v5 + 3);
    v4 = v11;
  }
  else
  {
    v5 = (volatile signed __int32 *)_mm_srli_si128((__m128i)0LL, 8).m128i_u64[0];
  }
  if ( v5 != nullptr && *((_DWORD *)v5 + 2) != 0 )
  {
    v6 = (void (*)(_QWORD *, __m128i *))qword_18099D210;
    v10 = 0;
    v7 = *((_DWORD *)v5 + 2);
    if ( v7 != 0 )
    {
      while ( 1 )
      {
        v8 = v7;
        v7 = _InterlockedCompareExchange(v5 + 2, v7 + 1, v7);
        if ( v8 == v7 )
          break;
        if ( v7 == 0 )
          goto LABEL_13;
      }
      v10 = v4;
    }
LABEL_13:
    v6(v1, &v10);
  }
  else
  {
    if ( (unsigned __int64)(v1[12] + 16LL) > *(_QWORD *)(v1[7] + 16LL) && (unsigned int)luaD_checkstack(v1, 1) == 0 )
    {
      luaG_pusherror(v1, "stack overflow");
      lua_error(v1);
    }
    *(_DWORD *)(v1[12] + 12LL) = 0;
    v1[12] += 16LL;
  }
  if ( v5 != nullptr && _InterlockedExchangeAdd(v5 + 3, 0xFFFFFFFF) == 1 )
    (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v5 + 8LL))(v5);
  return 1;
}

int getscripthash(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  _DWORD *v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  unsigned __int8 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  _QWORD *v16;
  unsigned __int64 v17;
  void *v18;
  __m128i v19;
  __int128 v20;
  __m128i *v21;
  __int64 v22;
  unsigned __int64 v23;
  unsigned int *p_Src;
  __m128i *v25;
  unsigned int v26;
  unsigned int v27;
  __int64 v28;
  unsigned __int64 v29;
  __m128i *v30;
  __m128i *v31;
  __m128i *v32;
  __m128i *v33;
  __m128i *v34;
  unsigned __int64 v35;
  unsigned int v36;
  __int64 v37;
  __int64 v38;
  __m128i *v39;
  void *v40;
  __int64 v42;
  __m128i *v43;
  void **v44;
  __int64 v45;
  __m128i *v46;
  size_t v47;
  __m128i *v48;
  char *v49;
  unsigned __int64 v50;
  unsigned __int64 i;
  __m128i *v52;
  unsigned __int8 v53;
  __m128i *v54;
  __m128i *v55;
  __m128i v56;
  __m128i *v57;
  _DWORD v58[2];
  __m128i Src;
  __int128 v60;
  __m128i v61;
  __int128 v62;
  void *Block[2];
  __int128 v64;
  __m128i v65;
  __int128 v66;

  v2 = 0;
  v3 = L[11];
  v4 = L[12];
  v5 = (_DWORD *)v3;
  if ( v3 >= v4 )
    v5 = (_DWORD *)qword_180999D30;
  if ( v5[3] != 8 || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v3 >= v4 )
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
    qword_18099F380 = (__int64)operator new(1u);
  v9 = *(unsigned __int16 *)(*(_QWORD *)(v8 + 24) + 448LL);
  switch ( (_DWORD)v9 )
  {
    case 0x1B3:
      v10 = 0;
      break;
    case 0x1B4:
      v10 = 1;
      break;
    case 0x1B1:
      v10 = 2;
      break;
    default:
      if ( (_WORD)v9 != 434 || *(_DWORD *)(v8 + 280) != 2 )
        luaL_argerrorL(L, 1, "Invalid Script Type");
      v10 = 3;
      break;
  }
  v11 = sub_180377E00(v9, v10, v8);
  if ( v11 == 0 )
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
  *(_OWORD *)Block = 0;
  *(_QWORD *)&v64 = 0;
  v15 = 15;
  *((_QWORD *)&v64 + 1) = 15;
  LOBYTE(Block[0]) = 0;
  v16 = (_QWORD *)(v11 + 24);
  v17 = *(_QWORD *)(v11 + 40);
  Src = 0;
  v60 = 0u;
  if ( v10 != 2 )
  {
    if ( *(_QWORD *)(v11 + 48) > 0xFu )
      v16 = (_QWORD *)*v16;
    v22 = 0x7FFFFFFFFFFFFFFFLL;
    if ( v17 > 0x7FFFFFFFFFFFFFFFLL )
      sub_18023DBD0(v13, v12, v14);
    if ( v17 > 0xF )
    {
      if ( (v17 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
      {
        v22 = v17 | 0xF;
        if ( (v17 | 0xF) < 0x16 )
          v22 = 22;
      }
      Src.m128i_i64[0] = sub_180262340(v22 + 1);
      *(_QWORD *)&v60 = v17;
      *((_QWORD *)&v60 + 1) = v22;
      memcpy((void *)Src.m128i_i64[0], v16, v17 + 1);
      v23 = v22;
    }
    else
    {
      *(_QWORD *)&v60 = v17;
      v23 = 15;
      *((_QWORD *)&v60 + 1) = 15;
      Src = *(__m128i *)v16;
    }
    p_Src = (unsigned int *)&Src;
    v25 = (__m128i *)Src.m128i_i64[0];
    if ( v23 > 0xF )
      p_Src = (unsigned int *)Src.m128i_i64[0];
    v26 = *p_Src;
    v58[0] = v26;
    v27 = 0;
    if ( _isa_available < 6 )
    {
      v28 = 0;
      do
      {
        *((_BYTE *)v58 + v28) = (*((_BYTE *)v58 + v28) ^ aRsb1[v28]) - 41 * v27++;
        ++v28;
      }
      while ( v27 < 4 );
    }
    else
    {
      v58[0] = _mm_cvtsi128_si32(
                 _mm_sub_epi8(
                   (__m128i)_mm_xor_ps(
                              (__m128)_mm_cvtsi32_si128(v26),
                              (__m128)_mm_cvtsi32_si128(*(unsigned int *)"RSB1")),
                   _mm256_cvtepi16_epi8(
                     _mm256_mullo_epi16(
                       _mm256_cvtepu8_epi16(_mm_cvtsi32_si128(0x3020100u)),
                       _mm256_cvtepu8_epi16((__m128i)xmmword_18091AAA0)))));
    }
    v29 = 0;
    if ( v17 != 0 )
    {
      do
      {
        v30 = &Src;
        if ( v23 > 0xF )
          v30 = v25;
        v31 = &Src;
        if ( v23 > 0xF )
          v31 = v25;
        v31->m128i_i8[v29] = v30->m128i_i8[v29] ^ (*((_BYTE *)v58 + (v29 & 3)) + 41 * v29);
        ++v29;
        v23 = *((_QWORD *)&v60 + 1);
        v17 = v60;
        v25 = (__m128i *)Src.m128i_i64[0];
      }
      while ( v29 < (unsigned __int64)v60 );
    }
    v32 = &Src;
    if ( v23 > 0xF )
      v32 = v25;
    sub_18042B4E0(v32, v17, 42);
    v33 = &Src;
    v34 = (__m128i *)Src.m128i_i64[0];
    v35 = *((_QWORD *)&v60 + 1);
    if ( *((_QWORD *)&v60 + 1) > 0xFu )
      v33 = (__m128i *)Src.m128i_i64[0];
    v36 = v33->m128i_u32[1];
    v37 = v36;
    v61 = 0;
    *(_QWORD *)&v62 = 0;
    if ( v36 != 0 )
    {
      v61.m128i_i64[0] = sub_180262340(v36);
      v38 = v37 + v61.m128i_i64[0];
      *(_QWORD *)&v62 = v37 + v61.m128i_i64[0];
      memset((void *)v61.m128i_i64[0], 0, (unsigned int)v37);
      v61.m128i_i64[1] = v38;
      v35 = *((_QWORD *)&v60 + 1);
      v34 = (__m128i *)Src.m128i_i64[0];
    }
    v39 = &Src;
    if ( v35 > 0xF )
      v39 = v34;
    sub_1803C0F80(v61.m128i_i64[0], v37, &v39->m128i_u64[1]);
    v65 = 0;
    v66 = 0u;
    sub_18025BD60(&v65);
    sub_18028ED80(&v61);
    sub_18025EA80(&Src);
    if ( *((_QWORD *)&v64 + 1) > 0xFu )
    {
      v40 = Block[0];
      if ( (unsigned __int64)(*((_QWORD *)&v64 + 1) + 1LL) >= 0x1000 )
      {
        v40 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v40 - 8) > 0x1F )
          goto LABEL_66;
      }
      j_j_free_0(v40);
    }
    v19 = v65;
    v20 = v66;
    *(_QWORD *)&v66 = 0;
    *((_QWORD *)&v66 + 1) = 15;
    v65.m128i_i8[0] = 0;
    v21 = &v65;
    goto LABEL_69;
  }
  if ( v17 < 8 )
    sub_18028EB10();
  sub_18025BD60(&Src);
  if ( *((_QWORD *)&v64 + 1) > 0xFu )
  {
    v18 = Block[0];
    if ( (unsigned __int64)(*((_QWORD *)&v64 + 1) + 1LL) >= 0x1000 )
    {
      v18 = *((void **)Block[0] - 1);
      if ( (unsigned __int64)((char *)Block[0] - (char *)v18 - 8) > 0x1F )
LABEL_66:
        invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    j_j_free_0(v18);
  }
  v19 = Src;
  v20 = v60;
  *(_QWORD *)&v60 = 0;
  *((_QWORD *)&v60 + 1) = 15;
  Src.m128i_i8[0] = 0;
  v21 = &Src;
LABEL_69:
  *(__m128i *)Block = v19;
  v64 = v20;
  sub_18025EA80(v21);
  if ( (_QWORD)v64 != 0 )
  {
    Src = 0;
    *(_QWORD *)&v60 = 0;
    *((_QWORD *)&v60 + 1) = 15;
    Src.m128i_i8[0] = 0;
    sub_18025DE80(&Src, 0);
    v58[0] = 0;
    v42 = sub_180456CB0();
    v43 = &Src;
    if ( *((_QWORD *)&v60 + 1) > 0xFu )
      LODWORD(v43) = Src.m128i_i32[0];
    v44 = Block;
    if ( *((_QWORD *)&v64 + 1) > 0xFu )
      LODWORD(v44) = Block[0];
    if ( (unsigned int)sub_180454730((_DWORD)v44, v64, (_DWORD)v43, (unsigned int)v58, v42, 0) == 1 )
    {
      v45 = v60;
      if ( v58[0] > (unsigned __int64)v60 )
      {
        v47 = v58[0] - (_QWORD)v60;
        if ( v47 > *((_QWORD *)&v60 + 1) - (_QWORD)v60 )
        {
          sub_18025DE80(&Src, 0);
        }
        else
        {
          *(_QWORD *)&v60 = v58[0];
          v48 = &Src;
          if ( *((_QWORD *)&v60 + 1) > 0xFu )
            v48 = (__m128i *)Src.m128i_i64[0];
          v49 = &v48->m128i_i8[v45];
          memset(v49, 0, v47);
          v49[v47] = 0;
        }
      }
      else
      {
        *(_QWORD *)&v60 = v58[0];
        v46 = &Src;
        if ( *((_QWORD *)&v60 + 1) > 0xFu )
          v46 = (__m128i *)Src.m128i_i64[0];
        v46->m128i_i8[v58[0]] = 0;
      }
      v61 = 0;
      *(_QWORD *)&v62 = 0;
      *((_QWORD *)&v62 + 1) = 15;
      v61.m128i_i8[0] = 0;
      v50 = (unsigned int)(2 * v58[0]);
      if ( 2 * v58[0] != 0 )
      {
        if ( v50 > 0xF )
        {
          sub_18025DE80(&v61, 0);
        }
        else
        {
          *(_QWORD *)&v62 = (unsigned int)(2 * v58[0]);
          memset(&v61, 0, v62);
          v61.m128i_i8[v50] = 0;
        }
      }
      else
      {
        *(_QWORD *)&v62 = (unsigned int)(2 * v58[0]);
        v61.m128i_i8[v62] = 0;
      }
      for ( i = 0; i < v58[0]; v55->m128i_i8[2 * i++ + 1] = a0123456789abcd_12[v53 & 0xF] )
      {
        v52 = &Src;
        if ( *((_QWORD *)&v60 + 1) > 0xFu )
          v52 = (__m128i *)Src.m128i_i64[0];
        v53 = v52->m128i_u8[i];
        v54 = &v61;
        if ( *((_QWORD *)&v62 + 1) > 0xFu )
          v54 = (__m128i *)v61.m128i_i64[0];
        v54->m128i_i8[2 * i] = a0123456789abcd_12[(unsigned __int64)v53 >> 4];
        v55 = &v61;
        if ( *((_QWORD *)&v62 + 1) > 0xFu )
          v55 = (__m128i *)v61.m128i_i64[0];
      }
      v65 = v61;
      v56 = (__m128i)v62;
      v66 = v62;
      *(_QWORD *)&v62 = 0;
      *((_QWORD *)&v62 + 1) = 15;
      v61.m128i_i8[0] = 0;
      sub_18025EA80(&v61);
      sub_18025EA80(&Src);
      v15 = _mm_srli_si128(v56, 8).m128i_u64[0];
      v2 = v56.m128i_i64[0];
    }
    else
    {
      v65 = 0;
      *(_QWORD *)&v66 = 0;
      *((_QWORD *)&v66 + 1) = 15;
      v65.m128i_i8[0] = 0;
      sub_18025EA80(&Src);
    }
    v57 = &v65;
    if ( v15 > 0xF )
      v57 = (__m128i *)v65.m128i_i64[0];
    lua_pushlstring(L, v57, v2);
    sub_18025EA80(&v65);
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
  }
  sub_18025EA80(Block);
  return 1;
}

int getscriptthread(lua_State *L)
{
  __int64 v1;
  unsigned __int64 v3;
  _DWORD *v4;
  unsigned __int64 v5;
  int v6;
  __int64 *v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  int v12;
  __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  __int64 v16;
  int v17;
  __int64 v18;
  __int64 v19;
  unsigned __int64 v20;
  __int64 v21;

  v1 = qword_180999D30;
  v3 = *(_QWORD *)(L + 88);
  v4 = (_DWORD *)v3;
  v5 = *(_QWORD *)(L + 96);
  if ( v3 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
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
    qword_18099F380 = (__int64)operator new(1u);
  v9 = *(unsigned __int16 *)(*(_QWORD *)(v8 + 24) + 448LL);
  switch ( (_DWORD)v9 )
  {
    case 0x1B3:
      LOBYTE(v1) = 0;
      break;
    case 0x1B4:
      LOBYTE(v1) = 1;
      break;
    case 0x1B1:
      LOBYTE(v1) = 2;
      break;
    default:
      if ( (_WORD)v9 != 434 || *(_DWORD *)(v8 + 280) != 2 )
        luaL_argerrorL(L, 1, "Invalid Script Type");
      LOBYTE(v1) = 3;
      break;
  }
  v10 = sub_18036E6B0(v9, L, v1, v8);
  if ( v10 != 0 )
  {
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v12 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v12 < 1 )
        v13 = (unsigned int)(v12 + 1);
      else
        v13 = (unsigned int)(2 * v12);
      luaD_growstack(L, v13, 0);
    }
    v14 = *(_QWORD *)(L + 56);
    v15 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v14 + 16) < v15 )
      *(_QWORD *)(v14 + 16) = v15;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      v16 = *(_QWORD *)(L + 72);
      *(_BYTE *)L &= ~4u;
      *(_QWORD *)(L + 8) = *(_QWORD *)(v16 + 48);
      *(_QWORD *)(v16 + 48) = L;
    }
    if ( (__int64)(*(_QWORD *)(v10 + 64) - *(_QWORD *)(v10 + 96)) <= 16 )
    {
      v17 = *(_DWORD *)(v10 + 40) - (v10 + 40);
      if ( v17 < 1 )
        v18 = (unsigned int)(v17 + 1);
      else
        v18 = (unsigned int)(2 * v17);
      luaD_growstack(v10, v18, 0);
    }
    v19 = *(_QWORD *)(v10 + 56);
    v20 = *(_QWORD *)(v10 + 96) + 16LL;
    if ( *(_QWORD *)(v19 + 16) < v20 )
      *(_QWORD *)(v19 + 16) = v20;
    if ( (*(_BYTE *)v10 & 4) != 0 )
    {
      v21 = *(_QWORD *)(v10 + 72);
      *(_BYTE *)v10 &= ~4u;
      *(_QWORD *)(v10 + 8) = *(_QWORD *)(v21 + 48);
      *(_QWORD *)(v21 + 48) = v10;
    }
    lua_pushthread(v10);
    sub_1802B2350(v10, L, 1);
    return 1;
  }
  else
  {
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    *(_QWORD *)(L + 96) += 16LL;
    return 1;
  }
}

int hookfunc(lua_State *L)
{
  __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 *v5;
  __int64 v6;
  int v7;
  unsigned __int64 v8;
  unsigned __int64 v9;
  _DWORD *v10;
  __int64 v11;
  _DWORD *v12;
  __int64 v13;
  int v14;
  __int64 v15;
  int v16;
  __m128i *v17;
  __int64 v18;
  _DWORD *v19;
  __int64 v20;
  int v21;
  __int64 v22;
  int v23;
  __m128i *v24;
  __int64 v25;
  _DWORD *v26;
  __int64 v27;
  int v28;
  __int64 v29;
  int v30;
  __m128i *v31;
  __int64 v32;
  _DWORD *v33;
  __int64 v34;
  int v35;
  __int64 v36;
  int v37;
  __m128i *v38;
  __int64 v39;
  _DWORD *v40;
  __int64 v41;
  int v42;
  __int64 v43;
  int v44;
  __m128i *v45;
  __int64 v46;
  _DWORD *v47;
  __int64 v48;
  int v49;
  __int64 v50;
  int v51;
  __m128i *v52;
  __int64 v53;
  _DWORD *v54;
  __int64 v55;
  int v56;
  __int64 v57;
  __m128i *v58;
  __int64 v59;
  _DWORD *v60;
  int v61;
  __int64 v62;
  __int64 v63;
  __int64 v64;
  __int64 (*v65)(__int64);
  unsigned __int64 v66;
  _QWORD *v67;
  _BYTE *v68;
  __int64 v69;
  int v70;
  __int64 v71;
  __int64 v72;
  int v73;
  _OWORD *v74;
  char *v75;
  int v76;
  __int64 v77;
  __int64 v78;
  unsigned __int64 v79;
  __int64 v80;
  __int64 v81;
  __int64 v82;
  int v83;
  _OWORD *v84;
  char *v85;
  int v86;
  __int64 v87;
  __int64 v88;
  unsigned __int64 v89;
  __int64 v90;
  int v91;
  __int64 v92;
  _QWORD *v93;
  _QWORD *v94;
  __int64 v95;
  __int64 v96;
  __int64 v97;
  unsigned __int64 v98;
  _QWORD *v99;
  _BYTE *v100;
  __int64 v101;
  int v102;
  __int64 v103;
  int v104;
  _OWORD *v105;
  char *v106;
  int v107;
  __int64 v108;
  __int64 v109;
  unsigned __int64 v110;
  __int64 v111;
  __int64 v112;
  __int64 v113;
  int v114;
  _OWORD *v115;
  char *v116;
  int v117;
  __int64 v118;
  __int64 v119;
  unsigned __int64 v120;
  __int64 v121;
  int v122;
  __int64 v123;
  _QWORD *v124;
  __int64 v125;
  __int64 v126;
  int v127;
  __int128 v128;
  _QWORD *v129;
  _BYTE *v130;
  __int64 v131;
  int v132;
  __int64 v133;
  int v134;
  _OWORD *v135;
  char *v136;
  int v137;
  __int64 v138;
  __int64 v139;
  unsigned __int64 v140;
  __int64 v141;
  __int64 v142;
  __int64 v143;
  int v144;
  _OWORD *v145;
  char *v146;
  int v147;
  __int64 v148;
  __int64 v149;
  unsigned __int64 v150;
  __int64 v151;
  int v152;
  __int64 v153;
  _QWORD *v154;
  int v155;
  _QWORD *v156;
  _BYTE *v157;
  __int64 v158;
  int v159;
  __int64 v160;
  int v161;
  _OWORD *v162;
  char *v163;
  int v164;
  __int64 v165;
  __int64 v166;
  unsigned __int64 v167;
  __int64 v168;
  __int64 v169;
  __int64 v170;
  int v171;
  _OWORD *v172;
  char *v173;
  unsigned __int64 v174;
  _QWORD *v175;
  _BYTE *v176;
  __int64 v177;
  int v178;
  int v179;
  _OWORD *v180;
  char *v181;
  __int64 v182;
  int v183;
  _OWORD *v184;
  char *v185;
  int v186;
  __int64 v187;
  __int64 v188;
  unsigned __int64 v189;
  __int64 v190;
  int v191;
  __int64 v192;
  __int64 v193;
  __int64 *v194;
  __int64 v195;
  int v196;
  __int64 v197;
  __int64 v198;
  __int64 v199;
  __int64 v200;
  int v201;
  __int64 v202;
  __int64 v203;
  unsigned __int64 v204;
  __int64 v205;
  int v206;
  __int64 v207;
  __int64 *v208;
  __int64 v209;
  __int64 *v210;
  __int64 v211;
  __int64 v212;
  __int64 v213;
  int v214;
  __int64 v215;
  __int64 v216;
  unsigned __int64 v217;
  __int64 v218;
  int v219;
  __int64 v220;
  __int64 *v221;
  __int64 v222;
  __int64 v223;
  __int64 v224;
  _QWORD *v225;
  __int64 v226;
  __int64 v227;
  _BYTE *v228;
  __int64 v229;
  char v230;
  _QWORD *v231;
  __int64 v232;
  _BYTE *v233;
  __int64 v234;
  char v235;
  void *v236;
  _QWORD *v237;
  int v238;
  __int64 v239;
  __int64 v240;
  __int64 v241;
  __int64 v242;
  __int64 v243;
  _BYTE *v244;
  __int64 v245;
  char v246;
  _BYTE *v247;
  __int64 v248;
  char v249;
  _BYTE *v250;
  __int64 v251;
  __int64 v252;
  char v253;
  __int64 v254;
  __int64 v255;
  int v256;
  __int64 v257;
  __int64 v258;
  unsigned __int64 v259;
  __int64 v260;
  __int64 v262;
  __int64 v263;
  _QWORD v264[2];
  __int128 v265;
  __int64 v266;
  __int64 v267;
  _QWORD *v268;
  __int64 v269;
  __int64 v270;
  __int64 v271;
  _BYTE v272[16];
  char v273;
  __int64 v274;
  __int64 v275;
  _BYTE v276[16];
  char v277;
  __m128i v278;
  char v279;

  v2 = *(__int64 **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  v5 = v2 + 2;
  v6 = (__int64)(v2 + 2);
  if ( (unsigned __int64)(v2 + 2) >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 7 )
    tag_error(L, 2, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (__int64 *)qword_180999D30;
  v7 = 0;
  if ( v2 == (__int64 *)qword_180999D30 )
    v2 = nullptr;
  v262 = *v2;
  if ( (unsigned __int64)v5 >= v3 )
    v5 = (__int64 *)qword_180999D30;
  if ( v5 == (__int64 *)qword_180999D30 )
    v5 = nullptr;
  v269 = *v5;
  sub_1802B4910(L, 1);
  sub_1802B4910(L, 2);
  v268 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    *(_QWORD *)&v265 = operator new(0x4C0u);
    memset((void *)v265, 0, 0x4C0u);
    memset((void *)v265, 0, 0x4C0u);
    v268 = (_QWORD *)sub_180319940(v265);
    qword_18099F340 = (__int64)v268;
  }
  v279 = 0;
  v8 = *(_QWORD *)(L + 88) + 32LL;
  v9 = *(_QWORD *)(L + 96);
  v10 = (_DWORD *)v8;
  v11 = qword_180999D30;
  if ( v8 >= v9 )
    v10 = (_DWORD *)qword_180999D30;
  if ( v10[3] == 8 && *(_BYTE *)(*(_QWORD *)v10 + 3LL) == 127 )
  {
    v12 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
    if ( v8 >= v9 )
      v12 = (_DWORD *)qword_180999D30;
    if ( v12[3] != 8 || *(_BYTE *)(*(_QWORD *)v12 + 3LL) != 127 )
      goto LABEL_45;
    v13 = *(_QWORD *)(L + 88) + 32LL;
    if ( v8 >= v9 )
      v13 = qword_180999D30;
    v14 = *(_DWORD *)(v13 + 12);
    if ( v14 == 8 )
      v15 = *(_QWORD *)v13 + 16LL;
    else
      v15 = v14 == 2 ? *(_QWORD *)v13 : 0LL;
    if ( *(_BYTE *)(*(_QWORD *)v15 + 8LL) == 8 )
    {
      if ( v8 >= v9 )
        v8 = qword_180999D30;
      v16 = *(_DWORD *)(v8 + 12);
      if ( v16 == 8 )
      {
        v17 = (__m128i *)(*(_QWORD *)v8 + 16LL);
      }
      else if ( v16 == 2 )
      {
        v17 = *(__m128i **)v8;
      }
      else
      {
        v17 = nullptr;
      }
      sub_180324860(&v278);
      v279 = -1;
      v278 = 0;
      v18 = v17->m128i_i64[1];
      if ( v18 != 0 )
        _InterlockedIncrement((volatile signed __int32 *)(v18 + 8));
      v278 = *v17;
      v279 = 8;
    }
    else
    {
LABEL_45:
      v19 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
      if ( v8 >= v9 )
        v19 = (_DWORD *)qword_180999D30;
      if ( v19[3] != 8 || *(_BYTE *)(*(_QWORD *)v19 + 3LL) != 127 )
        goto LABEL_67;
      v20 = *(_QWORD *)(L + 88) + 32LL;
      if ( v8 >= v9 )
        v20 = qword_180999D30;
      v21 = *(_DWORD *)(v20 + 12);
      if ( v21 == 8 )
        v22 = *(_QWORD *)v20 + 16LL;
      else
        v22 = v21 == 2 ? *(_QWORD *)v20 : 0LL;
      if ( *(_BYTE *)(*(_QWORD *)v22 + 8LL) == 10 )
      {
        if ( v8 >= v9 )
          v8 = qword_180999D30;
        v23 = *(_DWORD *)(v8 + 12);
        if ( v23 == 8 )
        {
          v24 = (__m128i *)(*(_QWORD *)v8 + 16LL);
        }
        else if ( v23 == 2 )
        {
          v24 = *(__m128i **)v8;
        }
        else
        {
          v24 = nullptr;
        }
        sub_180324860(&v278);
        v279 = -1;
        v278 = 0;
        v25 = v24->m128i_i64[1];
        if ( v25 != 0 )
          _InterlockedIncrement((volatile signed __int32 *)(v25 + 8));
        v278 = *v24;
        v279 = 9;
      }
      else
      {
LABEL_67:
        v26 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
        if ( v8 >= v9 )
          v26 = (_DWORD *)qword_180999D30;
        if ( v26[3] != 8 || *(_BYTE *)(*(_QWORD *)v26 + 3LL) != 127 )
          goto LABEL_89;
        v27 = *(_QWORD *)(L + 88) + 32LL;
        if ( v8 >= v9 )
          v27 = qword_180999D30;
        v28 = *(_DWORD *)(v27 + 12);
        if ( v28 == 8 )
          v29 = *(_QWORD *)v27 + 16LL;
        else
          v29 = v28 == 2 ? *(_QWORD *)v27 : 0LL;
        if ( *(_BYTE *)(*(_QWORD *)v29 + 8LL) == 12 )
        {
          if ( v8 >= v9 )
            v8 = qword_180999D30;
          v30 = *(_DWORD *)(v8 + 12);
          if ( v30 == 8 )
          {
            v31 = (__m128i *)(*(_QWORD *)v8 + 16LL);
          }
          else if ( v30 == 2 )
          {
            v31 = *(__m128i **)v8;
          }
          else
          {
            v31 = nullptr;
          }
          sub_180324860(&v278);
          v279 = -1;
          v278 = 0;
          v32 = v31->m128i_i64[1];
          if ( v32 != 0 )
            _InterlockedIncrement((volatile signed __int32 *)(v32 + 8));
          v278 = *v31;
          v279 = 1;
        }
        else
        {
LABEL_89:
          v33 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
          if ( v8 >= v9 )
            v33 = (_DWORD *)qword_180999D30;
          if ( v33[3] != 8 || *(_BYTE *)(*(_QWORD *)v33 + 3LL) != 127 )
            goto LABEL_111;
          v34 = *(_QWORD *)(L + 88) + 32LL;
          if ( v8 >= v9 )
            v34 = qword_180999D30;
          v35 = *(_DWORD *)(v34 + 12);
          if ( v35 == 8 )
            v36 = *(_QWORD *)v34 + 16LL;
          else
            v36 = v35 == 2 ? *(_QWORD *)v34 : 0LL;
          if ( *(_BYTE *)(*(_QWORD *)v36 + 8LL) == 11 )
          {
            if ( v8 >= v9 )
              v8 = qword_180999D30;
            v37 = *(_DWORD *)(v8 + 12);
            if ( v37 == 8 )
            {
              v38 = (__m128i *)(*(_QWORD *)v8 + 16LL);
            }
            else if ( v37 == 2 )
            {
              v38 = *(__m128i **)v8;
            }
            else
            {
              v38 = nullptr;
            }
            sub_180324860(&v278);
            v279 = -1;
            v278 = 0;
            v39 = v38->m128i_i64[1];
            if ( v39 != 0 )
              _InterlockedIncrement((volatile signed __int32 *)(v39 + 8));
            v278 = *v38;
            v279 = 2;
          }
          else
          {
LABEL_111:
            v40 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
            if ( v8 >= v9 )
              v40 = (_DWORD *)qword_180999D30;
            if ( v40[3] != 8 || *(_BYTE *)(*(_QWORD *)v40 + 3LL) != 127 )
              goto LABEL_133;
            v41 = *(_QWORD *)(L + 88) + 32LL;
            if ( v8 >= v9 )
              v41 = qword_180999D30;
            v42 = *(_DWORD *)(v41 + 12);
            if ( v42 == 8 )
              v43 = *(_QWORD *)v41 + 16LL;
            else
              v43 = v42 == 2 ? *(_QWORD *)v41 : 0LL;
            if ( *(_BYTE *)(*(_QWORD *)v43 + 8LL) == 13 )
            {
              if ( v8 >= v9 )
                v8 = qword_180999D30;
              v44 = *(_DWORD *)(v8 + 12);
              if ( v44 == 8 )
              {
                v45 = (__m128i *)(*(_QWORD *)v8 + 16LL);
              }
              else if ( v44 == 2 )
              {
                v45 = *(__m128i **)v8;
              }
              else
              {
                v45 = nullptr;
              }
              sub_180324860(&v278);
              v279 = -1;
              v278 = 0;
              v46 = v45->m128i_i64[1];
              if ( v46 != 0 )
                _InterlockedIncrement((volatile signed __int32 *)(v46 + 8));
              v278 = *v45;
              v279 = 3;
            }
            else
            {
LABEL_133:
              v47 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
              if ( v8 >= v9 )
                v47 = (_DWORD *)qword_180999D30;
              if ( v47[3] != 8 || *(_BYTE *)(*(_QWORD *)v47 + 3LL) != 127 )
                goto LABEL_155;
              v48 = *(_QWORD *)(L + 88) + 32LL;
              if ( v8 >= v9 )
                v48 = qword_180999D30;
              v49 = *(_DWORD *)(v48 + 12);
              if ( v49 == 8 )
                v50 = *(_QWORD *)v48 + 16LL;
              else
                v50 = v49 == 2 ? *(_QWORD *)v48 : 0LL;
              if ( *(_BYTE *)(*(_QWORD *)v50 + 8LL) == 14 )
              {
                if ( v8 >= v9 )
                  v8 = qword_180999D30;
                v51 = *(_DWORD *)(v8 + 12);
                if ( v51 == 8 )
                {
                  v52 = (__m128i *)(*(_QWORD *)v8 + 16LL);
                }
                else if ( v51 == 2 )
                {
                  v52 = *(__m128i **)v8;
                }
                else
                {
                  v52 = nullptr;
                }
                sub_180324860(&v278);
                v279 = -1;
                v278 = 0;
                v53 = v52->m128i_i64[1];
                if ( v53 != 0 )
                  _InterlockedIncrement((volatile signed __int32 *)(v53 + 8));
                v278 = *v52;
                v279 = 4;
              }
              else
              {
LABEL_155:
                v54 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
                if ( v8 >= v9 )
                  v54 = (_DWORD *)qword_180999D30;
                if ( v54[3] != 8 || *(_BYTE *)(*(_QWORD *)v54 + 3LL) != 127 )
                  goto LABEL_170;
                v55 = *(_QWORD *)(L + 88) + 32LL;
                if ( v8 >= v9 )
                  v55 = qword_180999D30;
                v56 = *(_DWORD *)(v55 + 12);
                if ( v56 == 8 )
                  v57 = *(_QWORD *)v55 + 16LL;
                else
                  v57 = v56 == 2 ? *(_QWORD *)v55 : 0LL;
                if ( *(_BYTE *)(*(_QWORD *)v57 + 8LL) == 15 )
                {
                  v58 = (__m128i *)sub_1802B2EE0(L, 3);
                  sub_180324860(&v278);
                  v279 = -1;
                  v278 = 0;
                  v59 = v58->m128i_i64[1];
                  if ( v59 != 0 )
                    _InterlockedIncrement((volatile signed __int32 *)(v59 + 8));
                  v278 = *v58;
                  v279 = 5;
                }
                else
                {
LABEL_170:
                  v60 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
                  if ( v8 >= v9 )
                    v60 = (_DWORD *)qword_180999D30;
                  if ( v60[3] != 8 || *(_BYTE *)(*(_QWORD *)v60 + 3LL) != 127 )
                    goto LABEL_183;
                  if ( v8 >= v9 )
                    v8 = qword_180999D30;
                  v61 = *(_DWORD *)(v8 + 12);
                  if ( v61 == 8 )
                    v62 = *(_QWORD *)v8 + 16LL;
                  else
                    v62 = v61 == 2 ? *(_QWORD *)v8 : 0LL;
                  if ( *(_BYTE *)(*(_QWORD *)v62 + 8LL) == 16 )
                  {
                    v63 = sub_1802B2EE0(L, 3);
                    sub_180343CA0(&v278, v63);
                  }
                  else
                  {
LABEL_183:
                    LOBYTE(v9) = 17;
                    if ( (unsigned __int8)sub_18039DF70(L, 3, v9) != 0 )
                    {
                      v64 = sub_1802B2EE0(L, 3);
                      sub_180343D10(&v278, v64);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    v11 = qword_180999D30;
  }
  if ( *(_BYTE *)(v262 + 3) == 0 )
  {
    v174 = *(_QWORD *)(L + 88);
    if ( v174 >= *(_QWORD *)(L + 96) )
      v174 = v11;
    if ( v174 == v11 )
      v174 = 0;
    v175 = *(_QWORD **)v174;
    v176 = (_BYTE *)(*(_QWORD *)v174 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v174 + 3LL) != 0 )
    {
      v177 = v175[2];
      v178 = (unsigned __int8)*v176;
      v160 = sub_1802C5140(L, 16 * (v178 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_BYTE *)v160 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v160 + 1) = 7;
      *(_BYTE *)(v160 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v160 + 3) = 1;
      *(_QWORD *)(v160 + 16) = v177;
      *(_BYTE *)(v160 + 6) = v178;
      *(_BYTE *)(v160 + 5) = 20;
      *(_QWORD *)(v160 + 24) = 0;
      *(_QWORD *)(v160 + 32) = v160 + 32;
      *(_QWORD *)(v160 + 40) = 0;
      *(_QWORD *)(v160 + 24) = v175[3];
      *(_QWORD *)(v160 + 32) = v160 + v175[4] - (_QWORD)v175;
      *(_QWORD *)(v160 + 40) = v175[5];
      v179 = 0;
      if ( *v176 != 0 )
      {
        v180 = (_OWORD *)(v160 + 48);
        v181 = (char *)v175 - v160;
        do
        {
          *v180 = *(_OWORD *)((char *)v180 + (_QWORD)v181);
          ++v179;
          ++v180;
        }
        while ( v179 < (unsigned __int8)*v176 );
      }
      goto LABEL_331;
    }
    v182 = sub_1802C2540(L, (unsigned __int8)*v176, v175[2], v175[3]);
    v170 = v182;
    v183 = 0;
    if ( *v176 != 0 )
    {
      v184 = (_OWORD *)(v182 + 32);
      v185 = (char *)v175 - v182;
      do
      {
        *v184 = *(_OWORD *)((char *)v184 + (_QWORD)v185);
        ++v183;
        ++v184;
      }
      while ( v183 < (unsigned __int8)*v176 );
    }
LABEL_357:
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v186 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v186 < 1 )
        v187 = (unsigned int)(v186 + 1);
      else
        v187 = (unsigned int)(2 * v186);
      luaD_growstack(L, v187, 0);
    }
    v188 = *(_QWORD *)(L + 56);
    v189 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v188 + 16) < v189 )
      *(_QWORD *)(v188 + 16) = v189;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v190 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v190 + 48);
      *(_QWORD *)(v190 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v170;
    goto LABEL_367;
  }
  v65 = *(__int64 (**)(__int64))(v262 + 24);
  v66 = *(_QWORD *)(L + 88);
  if ( v65 == sub_180337360 )
  {
    if ( v66 >= *(_QWORD *)(L + 96) )
      v66 = v11;
    if ( v66 == v11 )
      v66 = 0;
    v67 = *(_QWORD **)v66;
    v68 = (_BYTE *)(*(_QWORD *)v66 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v66 + 3LL) != 0 )
    {
      v69 = v67[2];
      v70 = (unsigned __int8)*v68;
      v71 = sub_1802C5140(L, 16 * (v70 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v72 = v71;
      *(_BYTE *)v71 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v71 + 1) = 7;
      *(_BYTE *)(v71 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v71 + 3) = 1;
      *(_QWORD *)(v71 + 16) = v69;
      *(_BYTE *)(v71 + 6) = v70;
      *(_BYTE *)(v71 + 5) = 20;
      *(_QWORD *)(v71 + 24) = 0;
      *(_QWORD *)(v71 + 32) = v71 + 32;
      *(_QWORD *)(v71 + 40) = 0;
      *(_QWORD *)(v71 + 24) = v67[3];
      *(_QWORD *)(v71 + 32) = v67[4] + v71 - (_QWORD)v67;
      *(_QWORD *)(v71 + 40) = v67[5];
      v73 = 0;
      if ( *v68 != 0 )
      {
        v74 = (_OWORD *)(v71 + 48);
        v75 = (char *)v67 - v71;
        do
        {
          *v74 = *(_OWORD *)((char *)v74 + (_QWORD)v75);
          ++v73;
          ++v74;
        }
        while ( v73 < (unsigned __int8)*v68 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v76 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v76 < 1 )
          v77 = (unsigned int)(v76 + 1);
        else
          v77 = (unsigned int)(2 * v76);
        luaD_growstack(L, v77, 0);
      }
      v78 = *(_QWORD *)(L + 56);
      v79 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v78 + 16) < v79 )
        *(_QWORD *)(v78 + 16) = v79;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v80 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v80 + 48);
        *(_QWORD *)(v80 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v72;
    }
    else
    {
      v81 = sub_1802C2540(L, (unsigned __int8)*v68, v67[2], v67[3]);
      v82 = v81;
      v83 = 0;
      if ( *v68 != 0 )
      {
        v84 = (_OWORD *)(v81 + 32);
        v85 = (char *)v67 - v81;
        do
        {
          *v84 = *(_OWORD *)&v85[(_QWORD)v84];
          ++v83;
          ++v84;
        }
        while ( v83 < (unsigned __int8)*v68 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v86 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v86 < 1 )
          v87 = (unsigned int)(v86 + 1);
        else
          v87 = (unsigned int)(2 * v86);
        luaD_growstack(L, v87, 0);
      }
      v88 = *(_QWORD *)(L + 56);
      v89 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v88 + 16) < v89 )
        *(_QWORD *)(v88 + 16) = v89;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v90 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v90 + 48);
        *(_QWORD *)(v90 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v82;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v91 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v91 < 1 )
        v92 = (unsigned int)(v91 + 1);
      else
        v92 = (unsigned int)(2 * v91);
      luaD_growstack(L, v92, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v93 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v93 == (_QWORD *)qword_180999D30 )
      v93 = nullptr;
    *(_QWORD *)&v265 = *v93;
    v94 = v268;
    v95 = v268[47];
    v96 = *(_QWORD *)(v95
                    + 16
                    * (v268[50]
                     & (0x100000001B3LL
                      * (HIBYTE(v262)
                       ^ (0x100000001B3LL
                        * (BYTE6(v262)
                         ^ (0x100000001B3LL
                          * (BYTE5(v262)
                           ^ (0x100000001B3LL
                            * (BYTE4(v262)
                             ^ (0x100000001B3LL
                              * (BYTE3(v262)
                               ^ (0x100000001B3LL
                                * (BYTE2(v262)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v262) ^ (0x100000001B3LL * ((unsigned __int8)v262 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    if ( v96 != v268[45] )
    {
      if ( v262 == *(_QWORD *)(v96 + 16) )
        goto LABEL_232;
      while ( v96 != *(_QWORD *)(v95
                               + 16
                               * (v268[50]
                                & (0x100000001B3LL
                                 * (HIBYTE(v262)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v262)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v262)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v262)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v262)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v262)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v262)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v262 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v96 = *(_QWORD *)(v96 + 8);
        if ( v262 == *(_QWORD *)(v96 + 16) )
          goto LABEL_232;
      }
    }
    v96 = 0;
LABEL_232:
    if ( v96 == 0 || v96 == v268[45] )
      luaL_errorL(L, "Failed to get hookingcontext.");
    v274 = *(_QWORD *)(v96 + 24);
    v275 = *(_QWORD *)(v96 + 32);
    v277 = -1;
    v264[0] = v276;
    sub_18034A9E0(*(char *)(v96 + 56) + 1LL, v264);
    v270 = v274;
    v271 = v275;
    v273 = -1;
    v264[0] = v272;
    sub_18034A9E0(v277 + 1LL, v264);
    v97 = *(_QWORD *)sub_180345FB0(v94 + 44, v264, &v265);
    *(_QWORD *)(v97 + 24) = v270;
    *(_QWORD *)(v97 + 32) = v271;
    v264[0] = v97 + 40;
    sub_18034A1A0(v273 + 1LL, v264, v272);
    sub_180324860(v272);
    sub_180324860(v276);
    goto LABEL_373;
  }
  v98 = *(_QWORD *)(L + 96);
  if ( (char *)v65 == (char *)sub_180335FD0 )
  {
    if ( v66 >= v98 )
      v66 = v11;
    if ( v66 == v11 )
      v66 = 0;
    v99 = *(_QWORD **)v66;
    v100 = (_BYTE *)(*(_QWORD *)v66 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v66 + 3LL) != 0 )
    {
      v101 = v99[2];
      v102 = (unsigned __int8)*v100;
      v103 = sub_1802C5140(L, 16 * (v102 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_BYTE *)v103 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v103 + 1) = 7;
      *(_BYTE *)(v103 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v103 + 3) = 1;
      *(_QWORD *)(v103 + 16) = v101;
      *(_BYTE *)(v103 + 6) = v102;
      *(_BYTE *)(v103 + 5) = 20;
      *(_QWORD *)(v103 + 24) = 0;
      *(_QWORD *)(v103 + 32) = v103 + 32;
      *(_QWORD *)(v103 + 40) = 0;
      *(_QWORD *)(v103 + 24) = v99[3];
      *(_QWORD *)(v103 + 32) = v99[4] + v103 - (_QWORD)v99;
      *(_QWORD *)(v103 + 40) = v99[5];
      v104 = 0;
      if ( *v100 != 0 )
      {
        v105 = (_OWORD *)(v103 + 48);
        v106 = (char *)v99 - v103;
        do
        {
          *v105 = *(_OWORD *)((char *)v105 + (_QWORD)v106);
          ++v104;
          ++v105;
        }
        while ( v104 < (unsigned __int8)*v100 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v107 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v107 < 1 )
          v108 = (unsigned int)(v107 + 1);
        else
          v108 = (unsigned int)(2 * v107);
        luaD_growstack(L, v108, 0);
      }
      v109 = *(_QWORD *)(L + 56);
      v110 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v109 + 16) < v110 )
        *(_QWORD *)(v109 + 16) = v110;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v111 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v111 + 48);
        *(_QWORD *)(v111 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v103;
    }
    else
    {
      v112 = sub_1802C2540(L, (unsigned __int8)*v100, v99[2], v99[3]);
      v113 = v112;
      v114 = 0;
      if ( *v100 != 0 )
      {
        v115 = (_OWORD *)(v112 + 32);
        v116 = (char *)v99 - v112;
        do
        {
          *v115 = *(_OWORD *)((char *)v115 + (_QWORD)v116);
          ++v114;
          ++v115;
        }
        while ( v114 < (unsigned __int8)*v100 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v117 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v117 < 1 )
          v118 = (unsigned int)(v117 + 1);
        else
          v118 = (unsigned int)(2 * v117);
        luaD_growstack(L, v118, 0);
      }
      v119 = *(_QWORD *)(L + 56);
      v120 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v119 + 16) < v120 )
        *(_QWORD *)(v119 + 16) = v120;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v121 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v121 + 48);
        *(_QWORD *)(v121 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v113;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v122 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v122 < 1 )
        v123 = (unsigned int)(v122 + 1);
      else
        v123 = (unsigned int)(2 * v122);
      luaD_growstack(L, v123, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v124 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v124 == (_QWORD *)qword_180999D30 )
      v124 = nullptr;
    v264[0] = *v124;
    v94 = v268;
    v125 = v268[139];
    v126 = *(_QWORD *)(v125
                     + 16
                     * (v268[142]
                      & (0x100000001B3LL
                       * (HIBYTE(v262)
                        ^ (0x100000001B3LL
                         * (BYTE6(v262)
                          ^ (0x100000001B3LL
                           * (BYTE5(v262)
                            ^ (0x100000001B3LL
                             * (BYTE4(v262)
                              ^ (0x100000001B3LL
                               * (BYTE3(v262)
                                ^ (0x100000001B3LL
                                 * (BYTE2(v262)
                                  ^ (0x100000001B3LL
                                   * (BYTE1(v262) ^ (0x100000001B3LL * ((unsigned __int8)v262 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                     + 8);
    if ( v126 != v268[137] )
    {
      if ( v262 == *(_QWORD *)(v126 + 16) )
        goto LABEL_280;
      while ( v126 != *(_QWORD *)(v125
                                + 16
                                * (v268[142]
                                 & (0x100000001B3LL
                                  * (HIBYTE(v262)
                                   ^ (0x100000001B3LL
                                    * (BYTE6(v262)
                                     ^ (0x100000001B3LL
                                      * (BYTE5(v262)
                                       ^ (0x100000001B3LL
                                        * (BYTE4(v262)
                                         ^ (0x100000001B3LL
                                          * (BYTE3(v262)
                                           ^ (0x100000001B3LL
                                            * (BYTE2(v262)
                                             ^ (0x100000001B3LL
                                              * (BYTE1(v262)
                                               ^ (0x100000001B3LL * ((unsigned __int8)v262 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v126 = *(_QWORD *)(v126 + 8);
        if ( v262 == *(_QWORD *)(v126 + 16) )
          goto LABEL_280;
      }
    }
    v126 = 0;
LABEL_280:
    if ( v126 == 0 || v126 == v268[137] )
      luaL_errorL(L, "Failed to get othhookingcontext.");
    v127 = sub_1802B4910(L, 1);
    *(_DWORD *)(*(_QWORD *)sub_180346260(v268 + 36, &v265, v264) + 24LL) = v127;
    v128 = *(_OWORD *)(v126 + 24);
    *(_OWORD *)(*(_QWORD *)sub_1803458B0(v94 + 136, &v265, v264) + 24LL) = v128;
    goto LABEL_373;
  }
  if ( (char *)v65 == (char *)sub_180335590 )
  {
    if ( v66 >= v98 )
      v66 = v11;
    if ( v66 == v11 )
      v66 = 0;
    v129 = *(_QWORD **)v66;
    v130 = (_BYTE *)(*(_QWORD *)v66 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v66 + 3LL) != 0 )
    {
      v131 = v129[2];
      v132 = (unsigned __int8)*v130;
      v133 = sub_1802C5140(L, 16 * (v132 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_BYTE *)v133 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v133 + 1) = 7;
      *(_BYTE *)(v133 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v133 + 3) = 1;
      *(_QWORD *)(v133 + 16) = v131;
      *(_BYTE *)(v133 + 6) = v132;
      *(_BYTE *)(v133 + 5) = 20;
      *(_QWORD *)(v133 + 24) = 0;
      *(_QWORD *)(v133 + 32) = v133 + 32;
      *(_QWORD *)(v133 + 40) = 0;
      *(_QWORD *)(v133 + 24) = v129[3];
      *(_QWORD *)(v133 + 32) = v129[4] + v133 - (_QWORD)v129;
      *(_QWORD *)(v133 + 40) = v129[5];
      v134 = 0;
      if ( *v130 != 0 )
      {
        v135 = (_OWORD *)(v133 + 48);
        v136 = (char *)v129 - v133;
        do
        {
          *v135 = *(_OWORD *)((char *)v135 + (_QWORD)v136);
          ++v134;
          ++v135;
        }
        while ( v134 < (unsigned __int8)*v130 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v137 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v137 < 1 )
          v138 = (unsigned int)(v137 + 1);
        else
          v138 = (unsigned int)(2 * v137);
        luaD_growstack(L, v138, 0);
      }
      v139 = *(_QWORD *)(L + 56);
      v140 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v139 + 16) < v140 )
        *(_QWORD *)(v139 + 16) = v140;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v141 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v141 + 48);
        *(_QWORD *)(v141 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v133;
    }
    else
    {
      v142 = sub_1802C2540(L, (unsigned __int8)*v130, v129[2], v129[3]);
      v143 = v142;
      v144 = 0;
      if ( *v130 != 0 )
      {
        v145 = (_OWORD *)(v142 + 32);
        v146 = (char *)v129 - v142;
        do
        {
          *v145 = *(_OWORD *)((char *)v145 + (_QWORD)v146);
          ++v144;
          ++v145;
        }
        while ( v144 < (unsigned __int8)*v130 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v147 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v147 < 1 )
          v148 = (unsigned int)(v147 + 1);
        else
          v148 = (unsigned int)(2 * v147);
        luaD_growstack(L, v148, 0);
      }
      v149 = *(_QWORD *)(L + 56);
      v150 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v149 + 16) < v150 )
        *(_QWORD *)(v149 + 16) = v150;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v151 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v151 + 48);
        *(_QWORD *)(v151 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v143;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v152 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v152 < 1 )
        v153 = (unsigned int)(v152 + 1);
      else
        v153 = (unsigned int)(2 * v152);
      luaD_growstack(L, v153, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v154 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v154 == (_QWORD *)qword_180999D30 )
      v154 = nullptr;
    *(_QWORD *)&v265 = *v154;
    v155 = sub_1802B4910(L, 1);
    v94 = v268;
    *(_DWORD *)(*(_QWORD *)sub_180346260(v268 + 36, v264, &v265) + 24LL) = v155;
    goto LABEL_373;
  }
  if ( v66 >= v98 )
    v66 = v11;
  if ( v66 == v11 )
    v66 = 0;
  v156 = *(_QWORD **)v66;
  v157 = (_BYTE *)(*(_QWORD *)v66 + 6LL);
  if ( *(_BYTE *)(*(_QWORD *)v66 + 3LL) == 0 )
  {
    v169 = sub_1802C2540(L, (unsigned __int8)*v157, v156[2], v156[3]);
    v170 = v169;
    v171 = 0;
    if ( *v157 != 0 )
    {
      v172 = (_OWORD *)(v169 + 32);
      v173 = (char *)v156 - v169;
      do
      {
        *v172 = *(_OWORD *)((char *)v172 + (_QWORD)v173);
        ++v171;
        ++v172;
      }
      while ( v171 < (unsigned __int8)*v157 );
    }
    goto LABEL_357;
  }
  v158 = v156[2];
  v159 = (unsigned __int8)*v157;
  v160 = sub_1802C5140(L, 16 * (v159 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
  *(_BYTE *)v160 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
  *(_BYTE *)(v160 + 1) = 7;
  *(_BYTE *)(v160 + 2) = *(_BYTE *)(L + 4);
  *(_WORD *)(v160 + 3) = 1;
  *(_QWORD *)(v160 + 16) = v158;
  *(_BYTE *)(v160 + 6) = v159;
  *(_BYTE *)(v160 + 5) = 20;
  *(_QWORD *)(v160 + 24) = 0;
  *(_QWORD *)(v160 + 32) = v160 + 32;
  *(_QWORD *)(v160 + 40) = 0;
  *(_QWORD *)(v160 + 24) = v156[3];
  *(_QWORD *)(v160 + 32) = v156[4] + v160 - (_QWORD)v156;
  *(_QWORD *)(v160 + 40) = v156[5];
  v161 = 0;
  if ( *v157 != 0 )
  {
    v162 = (_OWORD *)(v160 + 48);
    v163 = (char *)v156 - v160;
    do
    {
      *v162 = *(_OWORD *)((char *)v162 + (_QWORD)v163);
      ++v161;
      ++v162;
    }
    while ( v161 < (unsigned __int8)*v157 );
  }
LABEL_331:
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v164 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v164 < 1 )
      v165 = (unsigned int)(v164 + 1);
    else
      v165 = (unsigned int)(2 * v164);
    luaD_growstack(L, v165, 0);
  }
  v166 = *(_QWORD *)(L + 56);
  v167 = *(_QWORD *)(L + 96) + 16LL;
  if ( *(_QWORD *)(v166 + 16) < v167 )
    *(_QWORD *)(v166 + 16) = v167;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v168 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v168 + 48);
    *(_QWORD *)(v168 + 48) = L;
  }
  **(_QWORD **)(L + 96) = v160;
LABEL_367:
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v191 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v191 < 1 )
      v192 = (unsigned int)(v191 + 1);
    else
      v192 = (unsigned int)(2 * v191);
    luaD_growstack(L, v192, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  sub_1802B4910(L, 0xFFFFFFFFLL);
  v94 = v268;
LABEL_373:
  v193 = *(_QWORD *)(L + 96) - 16LL;
  v194 = (__int64 *)v193;
  if ( v193 == qword_180999D30 )
    v194 = nullptr;
  v263 = *v194;
  *(_QWORD *)(L + 96) = v193;
  sub_1803453B0(v94 + 52, &v265, &v262, &v263);
  v195 = v262;
  if ( *(_BYTE *)(v262 + 3) != 0 )
  {
    if ( *(__int64 (__fastcall **)())(v262 + 24) == sub_180335590 )
    {
      v196 = *(_DWORD *)(*(_QWORD *)sub_180346260(v94 + 36, &v265, &v262) + 24LL);
      *(_DWORD *)(*(_QWORD *)sub_180346260(v94 + 36, &v265, &v263) + 24LL) = v196;
      v195 = v262;
    }
    if ( *(__int64 (**)(__int64))(v195 + 24) == sub_180337360 )
    {
      v197 = *(_QWORD *)sub_180345FB0(v94 + 44, v264, &v262);
      v198 = *(_QWORD *)sub_180345FB0(v94 + 44, &v265, &v263);
      *(_QWORD *)(v198 + 24) = *(_QWORD *)(v197 + 24);
      *(_QWORD *)(v198 + 32) = *(_QWORD *)(v197 + 32);
      *(_QWORD *)&v265 = v198 + 40;
      sub_18034A580(*(char *)(v197 + 56) + 1LL, &v265);
    }
    v274 = v263;
    v275 = v269;
    v277 = -1;
    *(_QWORD *)&v265 = v276;
    sub_18034A9E0(v279 + 1LL, &v265);
    v199 = *(_QWORD *)sub_180345FB0(v94 + 44, &v265, &v262);
    *(_QWORD *)(v199 + 24) = v274;
    *(_QWORD *)(v199 + 32) = v275;
    *(_QWORD *)&v265 = v199 + 40;
    sub_18034A1A0(v277 + 1LL, &v265, v276);
    sub_180324860(v276);
    *(_QWORD *)(v262 + 24) = sub_180337360;
    *(_QWORD *)(v262 + 32) = (char *)sub_1803358A0 + v262 + 32;
    v200 = v263;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v201 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v201 < 1 )
        v202 = (unsigned int)(v201 + 1);
      else
        v202 = (unsigned int)(2 * v201);
      luaD_growstack(L, v202, 0);
    }
    v203 = *(_QWORD *)(L + 56);
    v204 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v203 + 16) < v204 )
      *(_QWORD *)(v203 + 16) = v204;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v205 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v205 + 48);
      *(_QWORD *)(v205 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v200;
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v206 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v206 >= 1 )
      {
        v207 = (unsigned int)(2 * v206);
LABEL_476:
        luaD_growstack(L, v207, 0);
        goto LABEL_477;
      }
      goto LABEL_475;
    }
  }
  else
  {
    lua_pushcclosurek(L, (unsigned int)sub_180337360, 0, 0, (__int64)sub_1803358A0);
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v208 = (__int64 *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v208 == (__int64 *)qword_180999D30 )
      v208 = nullptr;
    v209 = *v208;
    v264[0] = *v208;
    v210 = &qword_18099FE78;
    if ( dword_18099FEC4 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex)
                                     + 176LL) )
    {
      Init_thread_header(&dword_18099FEC4);
      if ( dword_18099FEC4 == -1 )
      {
        if ( qword_18099F360 == 0 )
          qword_18099F360 = (__int64)operator new(1u);
        v265 = 0;
        v266 = 0;
        v267 = 0;
        sub_18025BD60(&v265);
        sub_180302E70(v211, &qword_18099FE78, &v265);
        sub_18025EA80(&v265);
        atexit(sub_180716A90);
        Init_thread_footer(&dword_18099FEC4);
      }
    }
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 0);
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v212 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v212 + 48);
      *(_QWORD *)(v212 + 48) = L;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)index2addr(L, 4294957294LL);
    *(_QWORD *)(L + 96) += 16LL;
    lua_setfield(L, 4294967294LL, "__index");
    LOBYTE(v213) = 1;
    lua_setreadonly(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 16LL), v213);
    lua_setmetatable(L, 4294967294LL);
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v214 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v214 < 1 )
        v215 = (unsigned int)(v214 + 1);
      else
        v215 = (unsigned int)(2 * v214);
      luaD_growstack(L, v215, 0);
    }
    v216 = *(_QWORD *)(L + 56);
    v217 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v216 + 16) < v217 )
      *(_QWORD *)(v216 + 16) = v217;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v218 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v218 + 48);
      *(_QWORD *)(v218 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v209;
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v219 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v219 < 1 )
        v220 = (unsigned int)(v219 + 1);
      else
        v220 = (unsigned int)(2 * v219);
      luaD_growstack(L, v220, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    lua_setfield(L, 4294967294LL, "NewLuaClosure");
    if ( (unsigned __int64)qword_18099FE90 > 0xF )
      LODWORD(v210) = qword_18099FE78;
    sub_1802D75A0(L, (unsigned int)"=UndetectedBoii", (_DWORD)v210, qword_18099FE88, -1);
    v221 = (__int64 *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v221 == (__int64 *)qword_180999D30 )
      v221 = nullptr;
    v222 = *v221;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    *(_QWORD *)(L + 96) -= 16LL;
    v223 = *(_QWORD *)(v222 + 24);
    if ( *(_BYTE *)(v209 + 3) == 0 )
    {
      v224 = *(_QWORD *)(v209 + 24);
      *(_DWORD *)(v223 + 180) = *(_DWORD *)(v224 + 180);
      v225 = (_QWORD *)(v223 + 8);
      v226 = *(_QWORD *)(v224 + 8);
      v227 = *(_QWORD *)(v223 + 8);
      if ( v223 + 8 - v227 != v224 + 8 - v226 )
      {
        *v225 = v226;
        v227 = v226;
      }
      if ( (*(_BYTE *)v223 & 4) != 0 )
      {
        v228 = (char *)v225 - v227;
        if ( (*v228 & 3) != 0 )
        {
          v229 = *(_QWORD *)(L + 72);
          v230 = *(_BYTE *)(v229 + 70);
          if ( v230 == 1 || (unsigned __int8)(v230 - 2) <= 1u )
            sub_1802C2780(*(_QWORD *)(L + 72), v228);
          else
            *(_BYTE *)v223 = *(_BYTE *)v223 & 0xF8 | *(_BYTE *)(v229 + 68) & 3;
        }
      }
      v231 = (_QWORD *)(v223 + 64);
      v232 = *(_QWORD *)(v224 + 64);
      if ( (_QWORD *)((char *)v231 - *v231) != (_QWORD *)(v224 + 64 - v232) )
      {
        *v231 = v232;
        if ( (*(_BYTE *)v223 & 4) != 0 )
        {
          v233 = (char *)v231 - v232;
          if ( (*v233 & 3) != 0 )
          {
            v234 = *(_QWORD *)(L + 72);
            v235 = *(_BYTE *)(v234 + 70);
            if ( v235 == 1 || (unsigned __int8)(v235 - 2) <= 1u )
              sub_1802C2780(*(_QWORD *)(L + 72), v233);
            else
              *(_BYTE *)v223 = *(_BYTE *)v223 & 0xF8 | *(_BYTE *)(v234 + 68) & 3;
          }
        }
      }
    }
    v236 = (void *)qword_18099F358;
    if ( qword_18099F358 == 0 )
    {
      v236 = operator new(1u);
      qword_18099F358 = (__int64)v236;
    }
    *(_QWORD *)(v223 + 24) = (unsigned __int64)&unk_180982778 ^ (v223 + 24);
    v237 = *(_QWORD **)(v223 + 72);
    if ( *(int *)(v223 + 164) > 0 )
    {
      do
      {
        sub_1803B68C0(v236, *v237);
        v237 = (_QWORD *)(v239 + 8);
      }
      while ( v238 + 1 < *(_DWORD *)(v223 + 164) );
    }
    v274 = v263;
    v275 = v269;
    v277 = -1;
    *(_QWORD *)&v265 = v276;
    sub_18034A9E0(v279 + 1LL, &v265);
    v240 = *(_QWORD *)sub_180345FB0(v94 + 44, &v265, v264);
    *(_QWORD *)(v240 + 24) = v274;
    *(_QWORD *)(v240 + 32) = v275;
    *(_QWORD *)&v265 = v240 + 40;
    sub_18034A1A0(v277 + 1LL, &v265, v276);
    sub_180324860(v276);
    v241 = v264[0];
    *(_QWORD *)(*(_QWORD *)sub_180345D80(v94 + 60, &v265, &v262) + 24LL) = v241;
    v242 = *(_QWORD *)(v222 + 24);
    v243 = *(_QWORD *)(v262 + 24);
    v244 = (_BYTE *)(v243 + 8 - *(_QWORD *)(v243 + 8));
    *(_QWORD *)(v242 + 8) = v242 - (v243 - *(_QWORD *)(v243 + 8));
    if ( (*(_BYTE *)v242 & 4) != 0 && (*v244 & 3) != 0 )
    {
      v245 = *(_QWORD *)(L + 72);
      v246 = *(_BYTE *)(v245 + 70);
      if ( v246 == 1 || (unsigned __int8)(v246 - 2) <= 1u )
        sub_1802C2780(v245, v244);
      else
        *(_BYTE *)v242 = *(_BYTE *)v242 & 0xF8 | *(_BYTE *)(v245 + 68) & 3;
    }
    v247 = (_BYTE *)(v243 + 64 - *(_QWORD *)(v243 + 64));
    *(_QWORD *)(v242 + 64) = v242 - (v243 - *(_QWORD *)(v243 + 64));
    if ( (*(_BYTE *)v242 & 4) != 0 && (*v247 & 3) != 0 )
    {
      v248 = *(_QWORD *)(L + 72);
      v249 = *(_BYTE *)(v248 + 70);
      if ( v249 == 1 || (unsigned __int8)(v249 - 2) <= 1u )
        sub_1802C2780(*(_QWORD *)(L + 72), v247);
      else
        *(_BYTE *)v242 = *(_BYTE *)v242 & 0xF8 | *(_BYTE *)(v248 + 68) & 3;
    }
    *(_DWORD *)(v242 + 180) = *(_DWORD *)(v243 + 180);
    v250 = *(_BYTE **)(v222 + 16);
    *(_QWORD *)(v262 + 16) = v250;
    v251 = v262;
    if ( (*(_BYTE *)v262 & 4) != 0 && (*v250 & 3) != 0 )
    {
      v252 = *(_QWORD *)(L + 72);
      v253 = *(_BYTE *)(v252 + 70);
      if ( v253 == 1 || (unsigned __int8)(v253 - 2) <= 1u )
        sub_1802C2780(*(_QWORD *)(L + 72), v250);
      else
        *(_BYTE *)v262 = *(_BYTE *)v262 & 0xF8 | *(_BYTE *)(v252 + 68) & 3;
      v251 = v262;
    }
    *(_BYTE *)(v251 + 5) = *(_BYTE *)(v222 + 5);
    *(_BYTE *)(v262 + 4) = *(_BYTE *)(v222 + 4);
    *(_BYTE *)(v262 + 6) = *(_BYTE *)(v222 + 6);
    if ( *(_BYTE *)(v222 + 6) != 0 )
    {
      v254 = 32;
      do
      {
        *(_OWORD *)(v254 + v262) = *(_OWORD *)(v222 + v254);
        ++v7;
        v254 += 16;
      }
      while ( v7 < *(unsigned __int8 *)(v222 + 6) );
    }
    *(_QWORD *)(v262 + 24) = v242;
    v255 = v263;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v256 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v256 < 1 )
        v257 = (unsigned int)(v256 + 1);
      else
        v257 = (unsigned int)(2 * v256);
      luaD_growstack(L, v257, 0);
    }
    v258 = *(_QWORD *)(L + 56);
    v259 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v258 + 16) < v259 )
      *(_QWORD *)(v258 + 16) = v259;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v260 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v260 + 48);
      *(_QWORD *)(v260 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v255;
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v206 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v206 >= 1 )
      {
        v207 = (unsigned int)(2 * v206);
        goto LABEL_476;
      }
LABEL_475:
      v207 = (unsigned int)(v206 + 1);
      goto LABEL_476;
    }
  }
LABEL_477:
  *(_QWORD *)(L + 96) += 16LL;
  sub_180324860(&v278);
  return 1;
}

int hookmetamethod(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  unsigned __int64 v8;
  __int128 *v9;
  unsigned __int64 v10;
  __int128 v11;
  __int64 v12;
  _OWORD *v13;
  __int64 v14;
  _OWORD *v15;
  unsigned __int64 v16;
  _DWORD *v17;
  __int64 v18;
  _OWORD *v19;
  _OWORD *v20;
  __int64 v21;
  __int64 v22;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v1 >= v3 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) == -1 )
    luaL_errorL(L, "missing argument #%d", 1);
  if ( v1 + 16 >= v3 || v1 + 16 == qword_180999D30 || *(_DWORD *)(v1 + 28) != 5 )
    tag_error(L, 2, 5);
  v4 = v1 + 32;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 3, 7);
  v5 = lua_tolstring(L, 2, 0);
  if ( (unsigned int)sub_1802B5290(L, 1, v5) == 0 )
    luaL_argerrorL(L, 2, "metamethod does not exist");
  v6 = *(_QWORD *)(L + 96) - 16LL;
  if ( v6 == qword_180999D30 )
    v6 = 0;
  if ( *(_DWORD *)(v6 + 12) != 7 )
    luaL_argerrorL(L, 2, "metamethod is not a function");
  lua_pushcclosurek(L, (unsigned int)hookfunc, 0, 0, 0);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v7 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v7 + 48);
    *(_QWORD *)(v7 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_44;
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  v8 = *(_QWORD *)(L + 96) + 16LL;
  *(_QWORD *)(L + 96) = v8;
  v9 = (__int128 *)(v8 - 32);
  if ( v8 >= 0x20 )
  {
    v10 = v8 - 48;
    do
    {
      v11 = *v9++;
      v10 += 16LL;
      *(_OWORD *)(v10 - 16) = v11;
      v8 = *(_QWORD *)(L + 96);
    }
    while ( (unsigned __int64)v9 < v8 );
  }
  *(_QWORD *)(L + 96) = v8 - 16;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v12 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v12 + 48);
    *(_QWORD *)(v12 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_44;
  }
  v13 = *(_OWORD **)(L + 96);
  v14 = qword_180999D30;
  v15 = (_OWORD *)(*(_QWORD *)(L + 88) + 32LL);
  if ( v15 >= v13 )
    v15 = (_OWORD *)qword_180999D30;
  *v13 = *v15;
  v16 = *(_QWORD *)(L + 96) + 16LL;
  v17 = (_DWORD *)(*(_QWORD *)(L + 88) + 48LL);
  *(_QWORD *)(L + 96) = v16;
  if ( (unsigned __int64)v17 >= v16 )
    v17 = (_DWORD *)v14;
  if ( v17[3] != 8 || *(_BYTE *)(*(_QWORD *)v17 + 3LL) != 127 )
  {
    v22 = v16 - 48;
    goto LABEL_40;
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v18 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v18 + 48);
    *(_QWORD *)(v18 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v14 = qword_180999D30;
      goto LABEL_36;
    }
LABEL_44:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_36:
  v19 = *(_OWORD **)(L + 96);
  v20 = (_OWORD *)(*(_QWORD *)(L + 88) + 48LL);
  if ( v20 >= v19 )
    v20 = (_OWORD *)v14;
  *v19 = *v20;
  v21 = *(_QWORD *)(L + 96) + 16LL;
  *(_QWORD *)(L + 96) = v21;
  v22 = v21 - 64;
LABEL_40:
  sub_1802C1410(L, v22, 1, 0);
  return 1;
}

int hookproto(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  void *v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  _DWORD *v8;
  int v9;
  __int64 *v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  _BYTE v17[40];
  __int64 v18;
  __int64 v19;
  void *v20;

  v2 = *(_QWORD *)(L + 88) + 16LL;
  v3 = qword_180999D30;
  if ( v2 >= *(_QWORD *)(L + 96) )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 7 )
    tag_error(L, 2, 7);
  v4 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v5 = operator new(0x4C0u);
    v20 = v5;
    memset(v5, 0, 0x4C0u);
    memset(v5, 0, 0x4C0u);
    v4 = sub_180319940(v5);
    qword_18099F340 = v4;
    v3 = qword_180999D30;
  }
  v6 = *(_QWORD *)(L + 88);
  v7 = *(_QWORD *)(L + 96);
  v8 = (_DWORD *)v6;
  if ( v6 >= v7 )
    v8 = (_DWORD *)v3;
  v9 = v8[3];
  if ( v9 == 8 )
  {
    v10 = (__int64 *)(*(_QWORD *)v8 + 16LL);
  }
  else if ( v9 == 2 )
  {
    v10 = *(__int64 **)v8;
  }
  else
  {
    v10 = nullptr;
  }
  v11 = *v10;
  v12 = v6 + 16;
  if ( v6 + 16 >= v7 )
    v12 = v3;
  if ( v12 == v3 )
    v12 = 0;
  v13 = *(_QWORD *)v12;
  if ( *(_BYTE *)(*(_QWORD *)v12 + 3LL) != 0 )
    luaL_errorL(L, "Invalid closure type provided for hooking.", v11);
  v18 = *(_QWORD *)(v11 + 16);
  v14 = v4 + 544;
  if ( (unsigned __int8)sub_180343FE0(v4 + 544, &v18) != 0 )
    luaL_errorL(L, "protos cant be hooked twice.");
  v15 = *(_QWORD *)(v13 + 24);
  v19 = sub_1802C2420(L);
  sub_18033C790(L, v19, v18);
  sub_18033C790(L, v18, v15);
  sub_1803455F0(v14, v17, &v18, &v19);
  return 0;
}

int iscclosure(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  BOOL v4;
  BOOL *v5;

  v1 = (_DWORD *)L[11];
  v3 = L[12];
  if ( (unsigned __int64)v1 >= v3 || v1 == (_DWORD *)qword_180999D30 || v1[3] != 7 )
    tag_error(L, 1, 7);
  v4 = *(_BYTE *)(*(_QWORD *)v1 + 3LL) != 0;
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = (BOOL *)L[12];
  *v5 = v4;
  v5[3] = true;
  L[12] += 16LL;
  return 1;
}

int isfunctionhooked(lua_State *L)
{
  unsigned __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int8 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  _DWORD *v14;
  _DWORD *v15;
  void *v17;

  v2 = (unsigned __int64 *)L[11];
  v3 = L[12];
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (unsigned __int64 *)qword_180999D30;
  if ( v2 == (unsigned __int64 *)qword_180999D30 )
    v2 = nullptr;
  v5 = *v2;
  v6 = v5 >> 16;
  v7 = v5 >> 8;
  v8 = v5;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v17 = operator new(0x4C0u);
    memset(v17, 0, 0x4C0u);
    memset(v17, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v17);
    qword_18099F340 = (__int64)v9;
    v8 = v5;
    LOBYTE(v7) = BYTE1(v5);
    LOBYTE(v6) = BYTE2(v5);
  }
  v10 = v9[58]
      & (0x100000001B3LL
       * (HIBYTE(v5)
        ^ (0x100000001B3LL
         * (BYTE6(v5)
          ^ (0x100000001B3LL
           * (BYTE5(v5)
            ^ (0x100000001B3LL
             * (BYTE4(v5)
              ^ (0x100000001B3LL
               * (BYTE3(v5)
                ^ (0x100000001B3LL
                 * ((unsigned __int8)v6
                  ^ (0x100000001B3LL * ((unsigned __int8)v7 ^ (0x100000001B3LL * (v8 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v11 = v9[55];
  v12 = *(_QWORD *)(v11 + 16 * v10 + 8);
  if ( v12 == v9[53] )
  {
LABEL_16:
    v12 = 0;
    goto LABEL_17;
  }
  v13 = *(_QWORD *)(v11 + 16 * v10);
  if ( v5 != *(_QWORD *)(v12 + 16) )
  {
    while ( v12 != v13 )
    {
      v12 = *(_QWORD *)(v12 + 8);
      if ( v5 == *(_QWORD *)(v12 + 16) )
        goto LABEL_17;
    }
    goto LABEL_16;
  }
LABEL_17:
  if ( v12 != 0 || *(__int64 (__fastcall **)())(v5 + 24) == sub_180335FD0 )
  {
    if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL) || (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v15 = (_DWORD *)L[12];
      *v15 = 1;
      v15[3] = 1;
      goto LABEL_25;
    }
LABEL_26:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_26;
  v14 = (_DWORD *)L[12];
  *v14 = 0;
  v14[3] = 1;
LABEL_25:
  L[12] += 16LL;
  return 1;
}

int islclosure(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v3;
  BOOL v4;
  BOOL *v5;

  v1 = (_DWORD *)L[11];
  v3 = L[12];
  if ( (unsigned __int64)v1 >= v3 || v1 == (_DWORD *)qword_180999D30 || v1[3] != 7 )
    tag_error(L, 1, 7);
  v4 = *(_BYTE *)(*(_QWORD *)v1 + 3LL) == 0;
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = (BOOL *)L[12];
  *v5 = v4;
  v5[3] = true;
  L[12] += 16LL;
  return 1;
}

int isnewcclosure(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  _QWORD *v4;
  __int64 *v5;
  unsigned __int64 v6;
  int v7;
  __int64 v8;
  unsigned __int64 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  _DWORD *v13;
  void *v15;

  v2 = L[11];
  v3 = qword_180999D30;
  if ( v2 >= L[12] )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 7 )
    tag_error(L, 1, 7);
  v4 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v15 = operator new(0x4C0u);
    memset(v15, 0, 0x4C0u);
    memset(v15, 0, 0x4C0u);
    v4 = (_QWORD *)sub_180319940(v15);
    qword_18099F340 = (__int64)v4;
    v3 = qword_180999D30;
  }
  v5 = (__int64 *)L[11];
  v6 = L[12];
  if ( (unsigned __int64)v5 >= v6 )
    v5 = (__int64 *)v3;
  v7 = 0;
  if ( v5 == (__int64 *)v3 )
    v5 = nullptr;
  v8 = *v5;
  v9 = v4[42]
     & (0x100000001B3LL
      * (HIBYTE(*v5)
       ^ (0x100000001B3LL
        * ((unsigned __int8)BYTE6(*v5)
         ^ (0x100000001B3LL
          * ((unsigned __int8)((unsigned __int16)WORD2(*v5) >> 8)
           ^ (0x100000001B3LL
            * ((unsigned __int8)BYTE4(*v5)
             ^ (0x100000001B3LL
              * (BYTE3(*v5)
               ^ (0x100000001B3LL
                * ((unsigned __int8)BYTE2(*v5)
                 ^ (0x100000001B3LL
                  * ((unsigned __int8)BYTE1(*v5) ^ (0x100000001B3LL * ((unsigned __int8)*v5 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v10 = v4[39];
  v11 = *(_QWORD *)(v10 + 16 * v9 + 8);
  if ( v11 == v4[37] )
  {
LABEL_16:
    v11 = 0;
    goto LABEL_17;
  }
  v12 = *(_QWORD *)(v10 + 16 * v9);
  if ( v8 != *(_QWORD *)(v11 + 16) )
  {
    while ( v11 != v12 )
    {
      v11 = *(_QWORD *)(v11 + 8);
      if ( v8 == *(_QWORD *)(v11 + 16) )
        goto LABEL_17;
    }
    goto LABEL_16;
  }
LABEL_17:
  if ( v6 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v13 = (_DWORD *)L[12];
  LOBYTE(v7) = v11 != 0;
  *v13 = v7;
  v13[3] = 1;
  L[12] += 16LL;
  return 1;
}

int isprotohooked(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  __int64 v4;
  __int64 v5;
  void *v6;
  int v7;
  _DWORD *v8;
  __int64 v10;
  void *v11;

  v2 = L[11];
  if ( v2 >= L[12] )
    v2 = qword_180999D30;
  v3 = *(_DWORD *)(v2 + 12);
  if ( v3 == 8 )
  {
    v4 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v3 == 2 )
  {
    v4 = *(_QWORD *)v2;
  }
  else
  {
    v4 = 0;
  }
  v10 = *(_QWORD *)(*(_QWORD *)v4 + 16LL);
  v5 = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v6 = operator new(0x4C0u);
    v11 = v6;
    memset(v6, 0, 0x4C0u);
    memset(v6, 0, 0x4C0u);
    v5 = sub_180319940(v6);
    qword_18099F340 = v5;
  }
  v7 = (unsigned __int8)sub_180343FE0(v5 + 544, &v10);
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v8 = (_DWORD *)L[12];
  *v8 = v7;
  v8[3] = 1;
  L[12] += 16LL;
  return 1;
}

int loadcode(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  unsigned int v6;
  const char *v7;
  __int64 v8;
  int v9;
  __int64 v10;
  __int64 v11;
  _DWORD *v12;
  __int64 v13;
  __int64 v14;
  void *v15;
  __int64 v16;
  _QWORD *v17;
  __int64 v18;
  __int64 v19;
  __int128 v21;
  __int64 v22;
  __int64 v23;
  _DWORD v24[4];
  __int64 v25;
  unsigned __int64 v26;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  if ( v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 5 )
    tag_error(L, 1, 5);
  v5 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v5 = qword_180999D30;
  v6 = 2;
  if ( v5 == qword_180999D30 || *(int *)(v5 + 12) <= 0 )
  {
    v7 = "=UndetectedBoii";
  }
  else
  {
    v7 = (const char *)lua_tolstring(L, 2, 0);
    if ( v7 == nullptr )
      tag_error(L, 2, 5);
  }
  if ( qword_18099F360 == 0 )
    qword_18099F360 = (__int64)operator new(1u);
  v8 = lua_tolstring(L, 1, 0);
  if ( v8 == 0 )
    tag_error(L, 1, 5);
  v21 = 0;
  v9 = 0;
  v22 = 0;
  v23 = 0;
  v10 = -1;
  do
    ++v10;
  while ( *(_BYTE *)(v8 + v10) != 0 );
  sub_18025BD60(&v21);
  sub_180302E70(v11, v24, &v21);
  sub_18025EA80(&v21);
  v12 = v24;
  if ( v26 > 0xF )
    LODWORD(v12) = v24[0];
  if ( (unsigned int)sub_1802D75A0(L, (_DWORD)v7, (_DWORD)v12, v25, 0) != 0 )
  {
    lua_pushnil(L);
    sub_1802B2760(L, 4294967294LL);
  }
  else
  {
    v13 = *(_QWORD *)(L + 96) - 16LL;
    if ( v13 == qword_180999D30 )
      v13 = 0;
    v14 = *(_QWORD *)v13;
    if ( *(_QWORD *)(*(_QWORD *)v13 + 24LL) != 0 )
    {
      v15 = (void *)qword_18099F358;
      if ( qword_18099F358 == 0 )
      {
        v15 = operator new(1u);
        qword_18099F358 = (__int64)v15;
      }
      v16 = *(_QWORD *)(v14 + 24);
      *(_QWORD *)(v16 + 24) = (unsigned __int64)&unk_180982778 ^ (v16 + 24);
      v17 = *(_QWORD **)(v16 + 72);
      if ( *(int *)(v16 + 164) > 0 )
      {
        do
        {
          sub_1803B68C0(v15, *v17);
          ++v9;
          v17 = (_QWORD *)(v18 + 8);
        }
        while ( v9 < *(_DWORD *)(v19 + 164) );
      }
    }
    v6 = 1;
  }
  sub_18025EA80(v24);
  return v6;
}

int newcclosure(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  int v8;
  int v9;
  __int64 *v10;
  __int64 v11;
  __int64 v12;
  void *v13;
  __int64 (*v14)(__int64);
  unsigned __int64 v15;
  _QWORD *v16;
  _BYTE *v17;
  __int64 v18;
  int v19;
  __int64 v20;
  __int64 v21;
  int v22;
  _OWORD *v23;
  char *v24;
  int v25;
  __int64 v26;
  __int64 v27;
  unsigned __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  int v32;
  _OWORD *v33;
  char *v34;
  int v35;
  __int64 v36;
  __int64 v37;
  unsigned __int64 v38;
  __int64 v39;
  int v40;
  __int64 v41;
  _QWORD *v42;
  __int64 v43;
  __int64 v44;
  __int64 v45;
  __int64 v46;
  unsigned __int64 v47;
  _QWORD *v48;
  _BYTE *v49;
  __int64 v50;
  int v51;
  __int64 v52;
  __int64 v53;
  int v54;
  _OWORD *v55;
  char *v56;
  int v57;
  __int64 v58;
  __int64 v59;
  unsigned __int64 v60;
  __int64 v61;
  __int64 v62;
  __int64 v63;
  int v64;
  _OWORD *v65;
  char *v66;
  int v67;
  __int64 v68;
  __int64 v69;
  unsigned __int64 v70;
  __int64 v71;
  int v72;
  __int64 v73;
  _QWORD *v74;
  int v75;
  _QWORD *v76;
  __int64 *v77;
  __int128 *v78;
  _QWORD *v80;
  _BYTE *v81;
  __int64 v82;
  int v83;
  __int64 v84;
  int v85;
  _OWORD *v86;
  char *v87;
  int v88;
  __int64 v89;
  __int64 v90;
  unsigned __int64 v91;
  __int64 v92;
  __int64 v93;
  __int64 v94;
  int v95;
  _OWORD *v96;
  char *v97;
  int v98;
  __int64 v99;
  __int64 v100;
  unsigned __int64 v101;
  __int64 v102;
  int v103;
  __int64 v104;
  _QWORD *v105;
  _QWORD *v106;
  __int64 v107;
  __int64 v108;
  int v109;
  __int64 v110;
  _QWORD *v111;
  _BYTE *v112;
  __int64 v113;
  int v114;
  __int64 v115;
  _OWORD *v116;
  char *v117;
  int v118;
  __int64 v119;
  __int64 v120;
  unsigned __int64 v121;
  __int64 v122;
  __int64 v123;
  __int64 v124;
  _OWORD *v125;
  char *v126;
  int v127;
  __int64 v128;
  __int64 v129;
  unsigned __int64 v130;
  __int64 v131;
  int v132;
  __int64 v133;
  __int64 *v134;
  __int64 v135;
  _QWORD v136[2];
  __int128 v137;
  _QWORD *v138;
  __int64 v139;
  __int64 v140;
  __int64 v141;
  _BYTE v142[16];
  char v143;
  __int64 v144;
  __int64 v145;
  _BYTE v146[16];
  char v147;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  v5 = qword_180999D30;
  if ( v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  v6 = 0;
  v136[0] = 0;
  v7 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v7 = qword_180999D30;
  if ( v7 != qword_180999D30 && ((v8 = *(_DWORD *)(v7 + 12)) == 5 || v8 == 3) )
  {
    v9 = lua_tolstring(L, 2, v136);
    v5 = qword_180999D30;
  }
  else
  {
    v9 = 0;
  }
  v10 = *(__int64 **)(L + 88);
  if ( (unsigned __int64)v10 >= *(_QWORD *)(L + 96) )
    v10 = (__int64 *)v5;
  if ( v10 == (__int64 *)v5 )
    v10 = nullptr;
  v11 = *v10;
  v135 = *v10;
  v12 = qword_18099F340;
  v138 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v13 = operator new(0x4C0u);
    *(_QWORD *)&v137 = v13;
    memset(v13, 0, 0x4C0u);
    memset(v13, 0, 0x4C0u);
    v12 = sub_180319940(v13);
    v138 = (_QWORD *)v12;
    qword_18099F340 = v12;
    v5 = qword_180999D30;
  }
  if ( *(_BYTE *)(v11 + 3) == 0 )
  {
    lua_pushcclosurek(L, (unsigned int)sub_180335590, v9, 0, (__int64)sub_1803358A0);
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v134 = (__int64 *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v134 == (__int64 *)qword_180999D30 )
      v134 = nullptr;
    v139 = *v134;
    v75 = sub_1802B4910(L, 1);
    v76 = (_QWORD *)(v12 + 288);
    v77 = &v139;
    v78 = &v137;
    goto LABEL_106;
  }
  v14 = *(__int64 (**)(__int64))(v11 + 24);
  v15 = *(_QWORD *)(L + 88);
  if ( v14 == sub_180337360 )
  {
    if ( v15 >= *(_QWORD *)(L + 96) )
      v15 = v5;
    if ( v15 == v5 )
      v15 = 0;
    v16 = *(_QWORD **)v15;
    v17 = (_BYTE *)(*(_QWORD *)v15 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v15 + 3LL) != 0 )
    {
      v18 = v16[2];
      v19 = (unsigned __int8)*v17;
      v20 = sub_1802C5140(L, 16 * (v19 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v21 = v20;
      v136[0] = v20;
      *(_BYTE *)v20 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v20 + 1) = 7;
      *(_BYTE *)(v20 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v20 + 3) = 1;
      *(_QWORD *)(v20 + 16) = v18;
      *(_BYTE *)(v20 + 6) = v19;
      *(_BYTE *)(v20 + 5) = 20;
      *(_QWORD *)(v20 + 24) = 0;
      *(_QWORD *)(v20 + 32) = v20 + 32;
      *(_QWORD *)(v20 + 40) = 0;
      *(_QWORD *)(v20 + 24) = v16[3];
      *(_QWORD *)(v20 + 32) = v20 + v16[4] - (_QWORD)v16;
      *(_QWORD *)(v20 + 40) = v16[5];
      v22 = 0;
      if ( *v17 != 0 )
      {
        v23 = (_OWORD *)(v20 + 48);
        v24 = (char *)v16 - v20;
        do
        {
          *v23 = *(_OWORD *)&v24[(_QWORD)v23];
          ++v22;
          ++v23;
        }
        while ( v22 < (unsigned __int8)*v17 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v25 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v25 < 1 )
          v26 = (unsigned int)(v25 + 1);
        else
          v26 = (unsigned int)(2 * v25);
        luaD_growstack(L, v26, 0);
        v21 = v136[0];
      }
      v27 = *(_QWORD *)(L + 56);
      v28 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v27 + 16) < v28 )
        *(_QWORD *)(v27 + 16) = v28;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v29 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v29 + 48);
        *(_QWORD *)(v29 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v21;
    }
    else
    {
      v30 = sub_1802C2540(L, (unsigned __int8)*v17, v16[2], v16[3]);
      v31 = v30;
      v32 = 0;
      if ( *v17 != 0 )
      {
        v33 = (_OWORD *)(v30 + 32);
        v34 = (char *)v16 - v30;
        do
        {
          *v33 = *(_OWORD *)&v34[(_QWORD)v33];
          ++v32;
          ++v33;
        }
        while ( v32 < (unsigned __int8)*v17 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v35 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v35 < 1 )
          v36 = (unsigned int)(v35 + 1);
        else
          v36 = (unsigned int)(2 * v35);
        luaD_growstack(L, v36, 0);
      }
      v37 = *(_QWORD *)(L + 56);
      v38 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v37 + 16) < v38 )
        *(_QWORD *)(v37 + 16) = v38;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v39 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v39 + 48);
        *(_QWORD *)(v39 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v31;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v40 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v40 < 1 )
        v41 = (unsigned int)(v40 + 1);
      else
        v41 = (unsigned int)(2 * v40);
      luaD_growstack(L, v41, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v42 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v42 == (_QWORD *)qword_180999D30 )
      v42 = nullptr;
    *(_QWORD *)&v137 = *v42;
    v43 = v138[47];
    v44 = *(_QWORD *)(v43
                    + 16
                    * (v138[50]
                     & (0x100000001B3LL
                      * (HIBYTE(v135)
                       ^ (0x100000001B3LL
                        * (BYTE6(v135)
                         ^ (0x100000001B3LL
                          * (BYTE5(v135)
                           ^ (0x100000001B3LL
                            * (BYTE4(v135)
                             ^ (0x100000001B3LL
                              * (BYTE3(v135)
                               ^ (0x100000001B3LL
                                * (BYTE2(v135)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v135) ^ (0x100000001B3LL * ((unsigned __int8)v11 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    if ( v44 != v138[45] )
    {
      if ( v11 == *(_QWORD *)(v44 + 16) )
      {
LABEL_62:
        v6 = v44;
      }
      else
      {
        while ( v44 != *(_QWORD *)(v43
                                 + 16
                                 * (v138[50]
                                  & (0x100000001B3LL
                                   * (HIBYTE(v135)
                                    ^ (0x100000001B3LL
                                     * (BYTE6(v135)
                                      ^ (0x100000001B3LL
                                       * (BYTE5(v135)
                                        ^ (0x100000001B3LL
                                         * (BYTE4(v135)
                                          ^ (0x100000001B3LL
                                           * (BYTE3(v135)
                                            ^ (0x100000001B3LL
                                             * (BYTE2(v135)
                                              ^ (0x100000001B3LL
                                               * (BYTE1(v135)
                                                ^ (0x100000001B3LL * ((unsigned __int8)v11 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v44 = *(_QWORD *)(v44 + 8);
          if ( v11 == *(_QWORD *)(v44 + 16) )
            goto LABEL_62;
        }
      }
    }
    if ( v6 == 0 || v6 == v138[45] )
      luaL_errorL(L, "Failed to get hookingcontext.");
    v144 = *(_QWORD *)(v6 + 24);
    v145 = *(_QWORD *)(v6 + 32);
    v147 = -1;
    v136[0] = v146;
    sub_18034A9E0(*(char *)(v6 + 56) + 1LL, v136);
    v140 = v144;
    v141 = v145;
    v143 = -1;
    v136[0] = v142;
    sub_18034A9E0(v147 + 1LL, v136);
    v46 = *(_QWORD *)sub_180345FB0(v45 + 352, v136, &v137);
    *(_QWORD *)(v46 + 24) = v140;
    *(_QWORD *)(v46 + 32) = v141;
    v136[0] = v46 + 40;
    sub_18034A1A0(v143 + 1LL, v136, v142);
    sub_180324860(v142);
    sub_180324860(v146);
    return 1;
  }
  v47 = *(_QWORD *)(L + 96);
  if ( (char *)v14 == (char *)sub_180335590 )
  {
    if ( v15 >= v47 )
      v15 = v5;
    if ( v15 == v5 )
      v15 = 0;
    v48 = *(_QWORD **)v15;
    v49 = (_BYTE *)(*(_QWORD *)v15 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v15 + 3LL) != 0 )
    {
      v50 = v48[2];
      v51 = (unsigned __int8)*v49;
      v52 = sub_1802C5140(L, 16 * (v51 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v53 = v52;
      *(_BYTE *)v52 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v52 + 1) = 7;
      *(_BYTE *)(v52 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v52 + 3) = 1;
      *(_QWORD *)(v52 + 16) = v50;
      *(_BYTE *)(v52 + 6) = v51;
      *(_BYTE *)(v52 + 5) = 20;
      *(_QWORD *)(v52 + 24) = 0;
      *(_QWORD *)(v52 + 32) = v52 + 32;
      *(_QWORD *)(v52 + 40) = 0;
      *(_QWORD *)(v52 + 24) = v48[3];
      *(_QWORD *)(v52 + 32) = v48[4] + v52 - (_QWORD)v48;
      *(_QWORD *)(v52 + 40) = v48[5];
      v54 = 0;
      if ( *v49 != 0 )
      {
        v55 = (_OWORD *)(v52 + 48);
        v56 = (char *)v48 - v52;
        do
        {
          *v55 = *(_OWORD *)&v56[(_QWORD)v55];
          ++v54;
          ++v55;
        }
        while ( v54 < (unsigned __int8)*v49 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v57 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v57 < 1 )
          v58 = (unsigned int)(v57 + 1);
        else
          v58 = (unsigned int)(2 * v57);
        luaD_growstack(L, v58, 0);
      }
      v59 = *(_QWORD *)(L + 56);
      v60 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v59 + 16) < v60 )
        *(_QWORD *)(v59 + 16) = v60;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v61 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v61 + 48);
        *(_QWORD *)(v61 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v53;
    }
    else
    {
      v62 = sub_1802C2540(L, (unsigned __int8)*v49, v48[2], v48[3]);
      v63 = v62;
      v64 = 0;
      if ( *v49 != 0 )
      {
        v65 = (_OWORD *)(v62 + 32);
        v66 = (char *)v48 - v62;
        do
        {
          *v65 = *(_OWORD *)&v66[(_QWORD)v65];
          ++v64;
          ++v65;
        }
        while ( v64 < (unsigned __int8)*v49 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v67 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v67 < 1 )
          v68 = (unsigned int)(v67 + 1);
        else
          v68 = (unsigned int)(2 * v67);
        luaD_growstack(L, v68, 0);
      }
      v69 = *(_QWORD *)(L + 56);
      v70 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v69 + 16) < v70 )
        *(_QWORD *)(v69 + 16) = v70;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v71 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v71 + 48);
        *(_QWORD *)(v71 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v63;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v72 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v72 < 1 )
        v73 = (unsigned int)(v72 + 1);
      else
        v73 = (unsigned int)(2 * v72);
      luaD_growstack(L, v73, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v74 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v74 == (_QWORD *)qword_180999D30 )
      v74 = nullptr;
    *(_QWORD *)&v137 = *v74;
    v75 = sub_1802B4910(L, 1);
    v76 = v138 + 36;
    v77 = (__int64 *)&v137;
    v78 = (__int128 *)v136;
LABEL_106:
    *(_DWORD *)(*(_QWORD *)sub_180346260(v76, v78, v77) + 24LL) = v75;
    return 1;
  }
  if ( (char *)v14 == (char *)sub_180335FD0 )
  {
    if ( v15 >= v47 )
      v15 = v5;
    if ( v15 == v5 )
      v15 = 0;
    v80 = *(_QWORD **)v15;
    v81 = (_BYTE *)(*(_QWORD *)v15 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v15 + 3LL) != 0 )
    {
      v82 = v80[2];
      v83 = (unsigned __int8)*v81;
      v84 = sub_1802C5140(L, 16 * (v83 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_QWORD *)&v137 = v84;
      *(_BYTE *)v84 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v84 + 1) = 7;
      *(_BYTE *)(v84 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v84 + 3) = 1;
      *(_QWORD *)(v84 + 16) = v82;
      *(_BYTE *)(v84 + 6) = v83;
      *(_BYTE *)(v84 + 5) = 20;
      *(_QWORD *)(v84 + 24) = 0;
      *(_QWORD *)(v84 + 32) = v84 + 32;
      *(_QWORD *)(v84 + 40) = 0;
      *(_QWORD *)(v84 + 24) = v80[3];
      *(_QWORD *)(v84 + 32) = v84 + v80[4] - (_QWORD)v80;
      *(_QWORD *)(v84 + 40) = v80[5];
      v85 = 0;
      if ( *v81 != 0 )
      {
        v86 = (_OWORD *)(v84 + 48);
        v87 = (char *)v80 - v84;
        do
        {
          *v86 = *(_OWORD *)&v87[(_QWORD)v86];
          ++v85;
          ++v86;
        }
        while ( v85 < (unsigned __int8)*v81 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v88 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v88 < 1 )
          v89 = (unsigned int)(v88 + 1);
        else
          v89 = (unsigned int)(2 * v88);
        luaD_growstack(L, v89, 0);
        v84 = v137;
      }
      v90 = *(_QWORD *)(L + 56);
      v91 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v90 + 16) < v91 )
        *(_QWORD *)(v90 + 16) = v91;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v92 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v92 + 48);
        *(_QWORD *)(v92 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v84;
    }
    else
    {
      v93 = sub_1802C2540(L, (unsigned __int8)*v81, v80[2], v80[3]);
      v94 = v93;
      v95 = 0;
      if ( *v81 != 0 )
      {
        v96 = (_OWORD *)(v93 + 32);
        v97 = (char *)v80 - v93;
        do
        {
          *v96 = *(_OWORD *)((char *)v96 + (_QWORD)v97);
          ++v95;
          ++v96;
        }
        while ( v95 < (unsigned __int8)*v81 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v98 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v98 < 1 )
          v99 = (unsigned int)(v98 + 1);
        else
          v99 = (unsigned int)(2 * v98);
        luaD_growstack(L, v99, 0);
      }
      v100 = *(_QWORD *)(L + 56);
      v101 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v100 + 16) < v101 )
        *(_QWORD *)(v100 + 16) = v101;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v102 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v102 + 48);
        *(_QWORD *)(v102 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v94;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v103 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v103 < 1 )
        v104 = (unsigned int)(v103 + 1);
      else
        v104 = (unsigned int)(2 * v103);
      luaD_growstack(L, v104, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v105 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v105 == (_QWORD *)qword_180999D30 )
      v105 = nullptr;
    v136[0] = *v105;
    v106 = v138;
    v107 = v138[139];
    v108 = *(_QWORD *)(v107
                     + 16
                     * (v138[142]
                      & (0x100000001B3LL
                       * (HIBYTE(v135)
                        ^ (0x100000001B3LL
                         * (BYTE6(v135)
                          ^ (0x100000001B3LL
                           * (BYTE5(v135)
                            ^ (0x100000001B3LL
                             * (BYTE4(v135)
                              ^ (0x100000001B3LL
                               * (BYTE3(v135)
                                ^ (0x100000001B3LL
                                 * (BYTE2(v135)
                                  ^ (0x100000001B3LL
                                   * (BYTE1(v135) ^ (0x100000001B3LL * ((unsigned __int8)v11 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                     + 8);
    if ( v108 != v138[137] )
    {
      if ( v11 == *(_QWORD *)(v108 + 16) )
      {
LABEL_151:
        v6 = v108;
      }
      else
      {
        while ( v108 != *(_QWORD *)(v107
                                  + 16
                                  * (v138[142]
                                   & (0x100000001B3LL
                                    * (HIBYTE(v135)
                                     ^ (0x100000001B3LL
                                      * (BYTE6(v135)
                                       ^ (0x100000001B3LL
                                        * (BYTE5(v135)
                                         ^ (0x100000001B3LL
                                          * (BYTE4(v135)
                                           ^ (0x100000001B3LL
                                            * (BYTE3(v135)
                                             ^ (0x100000001B3LL
                                              * (BYTE2(v135)
                                               ^ (0x100000001B3LL
                                                * (BYTE1(v135)
                                                 ^ (0x100000001B3LL * ((unsigned __int8)v11 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
        {
          v108 = *(_QWORD *)(v108 + 8);
          if ( v11 == *(_QWORD *)(v108 + 16) )
            goto LABEL_151;
        }
      }
    }
    if ( v6 == 0 || v6 == v138[137] )
      luaL_errorL(L, "Failed to get othhookingcontext.");
    v109 = sub_1802B4910(L, 1);
    *(_DWORD *)(*(_QWORD *)sub_180346260(v106 + 36, &v137, v136) + 24LL) = v109;
    v137 = *(_OWORD *)(v6 + 24);
    v110 = sub_1803458B0(v106 + 136, &v138, v136);
    *(_OWORD *)(*(_QWORD *)v110 + 24LL) = v137;
  }
  else
  {
    if ( v15 >= v47 )
      v15 = v5;
    if ( v15 == v5 )
      v15 = 0;
    v111 = *(_QWORD **)v15;
    v112 = (_BYTE *)(*(_QWORD *)v15 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v15 + 3LL) != 0 )
    {
      v113 = v111[2];
      v114 = (unsigned __int8)*v112;
      v115 = sub_1802C5140(L, 16 * (v114 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_BYTE *)v115 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v115 + 1) = 7;
      *(_BYTE *)(v115 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v115 + 3) = 1;
      *(_QWORD *)(v115 + 16) = v113;
      *(_BYTE *)(v115 + 6) = v114;
      *(_BYTE *)(v115 + 5) = 20;
      *(_QWORD *)(v115 + 24) = 0;
      *(_QWORD *)(v115 + 32) = v115 + 32;
      *(_QWORD *)(v115 + 40) = 0;
      *(_QWORD *)(v115 + 24) = v111[3];
      *(_QWORD *)(v115 + 32) = v111[4] + v115 - (_QWORD)v111;
      *(_QWORD *)(v115 + 40) = v111[5];
      if ( *v112 != 0 )
      {
        v116 = (_OWORD *)(v115 + 48);
        v117 = (char *)v111 - v115;
        do
        {
          *v116 = *(_OWORD *)((char *)v116 + (_QWORD)v117);
          LODWORD(v6) = v6 + 1;
          ++v116;
        }
        while ( (int)v6 < (unsigned __int8)*v112 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v118 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v118 < 1 )
          v119 = (unsigned int)(v118 + 1);
        else
          v119 = (unsigned int)(2 * v118);
        luaD_growstack(L, v119, 0);
      }
      v120 = *(_QWORD *)(L + 56);
      v121 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v120 + 16) < v121 )
        *(_QWORD *)(v120 + 16) = v121;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v122 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v122 + 48);
        *(_QWORD *)(v122 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v115;
    }
    else
    {
      v123 = sub_1802C2540(L, (unsigned __int8)*v112, v111[2], v111[3]);
      v124 = v123;
      if ( *v112 != 0 )
      {
        v125 = (_OWORD *)(v123 + 32);
        v126 = (char *)v111 - v123;
        do
        {
          *v125 = *(_OWORD *)((char *)v125 + (_QWORD)v126);
          LODWORD(v6) = v6 + 1;
          ++v125;
        }
        while ( (int)v6 < (unsigned __int8)*v112 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v127 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v127 < 1 )
          v128 = (unsigned int)(v127 + 1);
        else
          v128 = (unsigned int)(2 * v127);
        luaD_growstack(L, v128, 0);
      }
      v129 = *(_QWORD *)(L + 56);
      v130 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v129 + 16) < v130 )
        *(_QWORD *)(v129 + 16) = v130;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v131 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v131 + 48);
        *(_QWORD *)(v131 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v124;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v132 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v132 < 1 )
        v133 = (unsigned int)(v132 + 1);
      else
        v133 = (unsigned int)(2 * v132);
      luaD_growstack(L, v133, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
  }
  return 1;
}

int newlclosure(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  int v8;
  __int64 v9;
  __int64 *v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  __int64 v16;
  _QWORD *v17;
  _QWORD *v18;
  _DWORD *v19;
  int v20;
  __int64 v21;
  unsigned __int64 v22;
  __int64 v23;
  int v24;
  __int64 v25;
  __int64 *v26;
  __int64 v27;
  __int64 *v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  _QWORD *v32;
  __int64 v33;
  __int64 v34;
  _BYTE *v35;
  __int64 v36;
  char v37;
  char *v38;
  char *v39;
  _BYTE *v40;
  __int64 v41;
  char v42;
  void *v43;
  _QWORD *v44;
  __int64 v45;
  _DWORD *v46;
  int v47;
  __int64 v48;
  unsigned __int64 v49;
  __int64 v50;
  __int64 v51;
  int v52;
  __int64 v53;
  __int128 v55;
  __int64 v56;
  __int64 v57;

  v2 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  v5 = qword_180999D30;
  if ( v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  v6 = v2 + 16;
  if ( v2 + 16 >= v3 )
    v6 = qword_180999D30;
  v7 = 0;
  if ( v6 != qword_180999D30 && ((v8 = *(_DWORD *)(v6 + 12)) == 5 || v8 == 3) )
  {
    v9 = lua_tolstring(L, 2, 0);
    v5 = qword_180999D30;
  }
  else
  {
    v9 = 0;
  }
  v10 = *(__int64 **)(L + 88);
  if ( (unsigned __int64)v10 >= *(_QWORD *)(L + 96) )
    v10 = (__int64 *)v5;
  if ( v10 == (__int64 *)v5 )
    v10 = nullptr;
  v11 = *v10;
  if ( dword_18099FEC4 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex)
                                   + 176LL) )
  {
    Init_thread_header(&dword_18099FEC4);
    if ( dword_18099FEC4 == -1 )
    {
      if ( qword_18099F360 == 0 )
        qword_18099F360 = (__int64)operator new(1u);
      v55 = 0;
      v56 = 0;
      v57 = 0;
      sub_18025BD60(&v55);
      sub_180302E70(v12, &qword_18099FE78, &v55);
      sub_18025EA80(&v55);
      atexit(sub_180716A90);
      Init_thread_footer(&dword_18099FEC4);
    }
  }
  lua_createtable(L, 0, 0);
  lua_createtable(L, 0, 0);
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v13 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v13 + 48);
    *(_QWORD *)(v13 + 48) = L;
  }
  v14 = L + 56;
  v15 = L + 56;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    v15 = L + 56;
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)index2addr(L, 4294957294LL);
  *(_QWORD *)(L + 96) += 16LL;
  lua_setfield(L, 4294967294LL, "__index");
  LOBYTE(v16) = 1;
  lua_setreadonly(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 16LL), v16);
  lua_setmetatable(L, 4294967294LL);
  v17 = (_QWORD *)(L + 64);
  v18 = (_QWORD *)(L + 64);
  v19 = (_DWORD *)(L + 40);
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v20 = *v19 - (_DWORD)v19;
    if ( v20 < 1 )
      v21 = (unsigned int)(v20 + 1);
    else
      v21 = (unsigned int)(2 * v20);
    luaD_growstack(L, v21, 0);
    v14 = v15;
    v18 = (_QWORD *)(L + 64);
  }
  v22 = *(_QWORD *)(L + 96) + 16LL;
  if ( *(_QWORD *)(*(_QWORD *)v14 + 16LL) < v22 )
  {
    *(_QWORD *)(*(_QWORD *)v14 + 16LL) = v22;
    v17 = v18;
  }
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v23 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v23 + 48);
    *(_QWORD *)(v23 + 48) = L;
    v19 = (_DWORD *)(L + 40);
  }
  **(_QWORD **)(L + 96) = v11;
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*v17 - *(_QWORD *)(L + 96)) <= 16 )
  {
    v24 = *v19 - (_DWORD)v19;
    if ( v24 < 1 )
      v25 = (unsigned int)(v24 + 1);
    else
      v25 = (unsigned int)(2 * v24);
    luaD_growstack(L, v25, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  lua_setfield(L, 4294967294LL, "NewLuaClosure");
  v26 = &qword_18099FE78;
  if ( (unsigned __int64)qword_18099FE90 > 0xF )
    LODWORD(v26) = qword_18099FE78;
  v27 = -1;
  sub_1802D75A0(L, (unsigned int)"=UndetectedBoii", (_DWORD)v26, qword_18099FE88, -1);
  v28 = (__int64 *)(*(_QWORD *)(L + 96) - 16LL);
  if ( v28 == (__int64 *)qword_180999D30 )
    v28 = nullptr;
  v29 = *v28;
  sub_1802B4910(L, 0xFFFFFFFFLL);
  *(_QWORD *)(L + 96) -= 16LL;
  v30 = *(_QWORD *)(v29 + 24);
  if ( *(_BYTE *)(v11 + 3) == 0 )
  {
    v31 = *(_QWORD *)(v11 + 24);
    *(_DWORD *)(v30 + 180) = *(_DWORD *)(v31 + 180);
    v32 = (_QWORD *)(v30 + 8);
    v33 = *(_QWORD *)(v31 + 8);
    v34 = *(_QWORD *)(v30 + 8);
    if ( v30 + 8 - v34 != v31 + 8 - v33 )
    {
      *v32 = v33;
      v34 = v33;
    }
    if ( (*(_BYTE *)v30 & 4) != 0 )
    {
      v35 = (char *)v32 - v34;
      if ( (*v35 & 3) != 0 )
      {
        v36 = *(_QWORD *)(L + 72);
        v37 = *(_BYTE *)(v36 + 70);
        if ( v37 == 1 || (unsigned __int8)(v37 - 2) <= 1u )
          sub_1802C2780(*(_QWORD *)(L + 72), v35);
        else
          *(_BYTE *)v30 = *(_BYTE *)v30 & 0xF8 | *(_BYTE *)(v36 + 68) & 3;
      }
    }
    v38 = (char *)(v30 + 64);
    v39 = *(char **)(v31 + 64);
    if ( &v38[-*(_QWORD *)v38] != (char *)(v31 + 64 - (_QWORD)v39) )
    {
      if ( v9 != 0 )
      {
        do
          ++v27;
        while ( *(_BYTE *)(v27 + v9) != 0 );
        v39 = &v38[-luaS_new(L, v9, v27)];
      }
      *(_QWORD *)v38 = v39;
      if ( (*(_BYTE *)v30 & 4) != 0 )
      {
        v40 = (_BYTE *)(v38 - v39);
        if ( (*v40 & 3) != 0 )
        {
          v41 = *(_QWORD *)(L + 72);
          v42 = *(_BYTE *)(v41 + 70);
          if ( v42 == 1 || (unsigned __int8)(v42 - 2) <= 1u )
            sub_1802C2780(*(_QWORD *)(L + 72), v40);
          else
            *(_BYTE *)v30 = *(_BYTE *)v30 & 0xF8 | *(_BYTE *)(v41 + 68) & 3;
        }
      }
    }
  }
  v43 = (void *)qword_18099F358;
  if ( qword_18099F358 == 0 )
  {
    v43 = operator new(1u);
    qword_18099F358 = (__int64)v43;
  }
  *(_QWORD *)(v30 + 24) = (unsigned __int64)&unk_180982778 ^ (v30 + 24);
  v44 = *(_QWORD **)(v30 + 72);
  if ( *(int *)(v30 + 164) > 0 )
  {
    do
    {
      sub_1803B68C0(v43, *v44);
      ++v7;
      v44 = (_QWORD *)(v45 + 8);
    }
    while ( v7 < *(_DWORD *)(v30 + 164) );
  }
  v46 = (_DWORD *)(L + 40);
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v47 = *v46 - (_DWORD)v46;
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
    v46 = (_DWORD *)(L + 40);
  }
  **(_QWORD **)(L + 96) = v29;
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v52 = *v46 - (_DWORD)v46;
    if ( v52 < 1 )
      v53 = (unsigned int)(v52 + 1);
    else
      v53 = (unsigned int)(2 * v52);
    luaD_growstack(L, v53, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int oth_getoriginalthread(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  __int64 v16;
  unsigned __int64 v17;
  __int64 v18;
  __int64 v19;
  int v20;
  __int64 v21;
  unsigned __int64 v22;
  __int64 v23;
  __int64 v24;
  unsigned __int64 v26;
  void *v27;

  v1 = L;
  v2 = HIBYTE(L);
  v3 = HIWORD(L);
  v4 = L >> 40;
  v5 = HIDWORD(L);
  v6 = L >> 24;
  v7 = L >> 16;
  v8 = L >> 8;
  v26 = L >> 8;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v27 = operator new(0x4C0u);
    memset(v27, 0, 0x4C0u);
    memset(v27, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v27);
    qword_18099F340 = (__int64)v9;
    LOBYTE(L) = v1;
    LOBYTE(v8) = v26;
  }
  v10 = v9[134]
      & (0x100000001B3LL
       * (v2
        ^ (0x100000001B3LL
         * ((unsigned __int8)v3
          ^ (0x100000001B3LL
           * ((unsigned __int8)v4
            ^ (0x100000001B3LL
             * ((unsigned __int8)v5
              ^ (0x100000001B3LL
               * ((unsigned __int8)v6
                ^ (0x100000001B3LL
                 * ((unsigned __int8)v7
                  ^ (0x100000001B3LL
                   * ((unsigned __int8)v8 ^ (0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL))))))))))))))));
  v11 = v9[131];
  v12 = *(_QWORD *)(v11 + 16 * v10 + 8);
  v13 = v9[129];
  if ( v12 != v13 )
  {
    if ( v1 == *(_QWORD *)(v12 + 16) )
      goto LABEL_9;
    while ( v12 != *(_QWORD *)(v11 + 16 * v10) )
    {
      v12 = *(_QWORD *)(v12 + 8);
      if ( v1 == *(_QWORD *)(v12 + 16) )
        goto LABEL_9;
    }
  }
  v12 = 0;
LABEL_9:
  if ( v12 != 0 )
    v13 = v12;
  if ( v13 == v9[129] )
  {
    if ( (unsigned __int64)(*(_QWORD *)(v1 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v1 + 56) + 16LL)
      && (unsigned int)luaD_checkstack(v1, 1) == 0 )
    {
      luaG_pusherror(v1, "stack overflow");
      lua_error(v1);
    }
    *(_DWORD *)(*(_QWORD *)(v1 + 96) + 12LL) = 0;
    *(_QWORD *)(v1 + 96) += 16LL;
  }
  else
  {
    v14 = *(_QWORD *)(v13 + 24);
    if ( (__int64)(*(_QWORD *)(v14 + 64) - *(_QWORD *)(v14 + 96)) <= 16 )
    {
      v15 = *(_DWORD *)(v14 + 40) - (v14 + 40);
      if ( v15 < 1 )
        v16 = (unsigned int)(v15 + 1);
      else
        v16 = (unsigned int)(2 * v15);
      luaD_growstack(v14, v16, 0);
    }
    v17 = *(_QWORD *)(v14 + 96) + 16LL;
    v18 = *(_QWORD *)(v14 + 56);
    if ( *(_QWORD *)(v18 + 16) < v17 )
      *(_QWORD *)(v18 + 16) = v17;
    if ( (*(_BYTE *)v14 & 4) != 0 )
    {
      *(_BYTE *)v14 &= ~4u;
      v19 = *(_QWORD *)(v14 + 72);
      *(_QWORD *)(v14 + 8) = *(_QWORD *)(v19 + 48);
      *(_QWORD *)(v19 + 48) = v14;
    }
    if ( (__int64)(*(_QWORD *)(v1 + 64) - *(_QWORD *)(v1 + 96)) <= 16 )
    {
      v20 = *(_DWORD *)(v1 + 40) - (v1 + 40);
      if ( v20 < 1 )
        v21 = (unsigned int)(v20 + 1);
      else
        v21 = (unsigned int)(2 * v20);
      luaD_growstack(v1, v21, 0);
    }
    v22 = *(_QWORD *)(v1 + 96) + 16LL;
    v23 = *(_QWORD *)(v1 + 56);
    if ( *(_QWORD *)(v23 + 16) < v22 )
      *(_QWORD *)(v23 + 16) = v22;
    if ( (*(_BYTE *)v1 & 4) != 0 )
    {
      v24 = *(_QWORD *)(v1 + 72);
      *(_BYTE *)v1 &= ~4u;
      *(_QWORD *)(v1 + 8) = *(_QWORD *)(v24 + 48);
      *(_QWORD *)(v24 + 48) = v1;
    }
    lua_pushthread(v14);
    sub_1802B2350(v14, v1, 1);
  }
  return 1;
}

int oth_getrootcallback(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  __int64 v16;
  unsigned __int64 v17;
  __int64 v18;
  __int64 v19;
  int v20;
  __int64 v21;
  unsigned __int64 v23;
  void *v24;

  v1 = L;
  v2 = HIBYTE(L);
  v3 = HIWORD(L);
  v4 = L >> 40;
  v5 = HIDWORD(L);
  v6 = L >> 24;
  v7 = L >> 16;
  v8 = L >> 8;
  v23 = L >> 8;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v24 = operator new(0x4C0u);
    memset(v24, 0, 0x4C0u);
    memset(v24, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v24);
    qword_18099F340 = (__int64)v9;
    LOBYTE(L) = v1;
    LOBYTE(v8) = v23;
  }
  v10 = v9[134]
      & (0x100000001B3LL
       * (v2
        ^ (0x100000001B3LL
         * ((unsigned __int8)v3
          ^ (0x100000001B3LL
           * ((unsigned __int8)v4
            ^ (0x100000001B3LL
             * ((unsigned __int8)v5
              ^ (0x100000001B3LL
               * ((unsigned __int8)v6
                ^ (0x100000001B3LL
                 * ((unsigned __int8)v7
                  ^ (0x100000001B3LL
                   * ((unsigned __int8)v8 ^ (0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL))))))))))))))));
  v11 = v9[131];
  v12 = *(_QWORD *)(v11 + 16 * v10 + 8);
  v13 = v9[129];
  if ( v12 != v13 )
  {
    if ( v1 == *(_QWORD *)(v12 + 16) )
      goto LABEL_9;
    while ( v12 != *(_QWORD *)(v11 + 16 * v10) )
    {
      v12 = *(_QWORD *)(v12 + 8);
      if ( v1 == *(_QWORD *)(v12 + 16) )
        goto LABEL_9;
    }
  }
  v12 = 0;
LABEL_9:
  if ( v12 != 0 )
    v13 = v12;
  if ( v13 == v9[129] )
  {
    if ( (unsigned __int64)(*(_QWORD *)(v1 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v1 + 56) + 16LL)
      && (unsigned int)luaD_checkstack(v1, 1) == 0 )
    {
      luaG_pusherror(v1, "stack overflow");
      lua_error(v1);
    }
    *(_DWORD *)(*(_QWORD *)(v1 + 96) + 12LL) = 0;
  }
  else
  {
    v14 = *(_QWORD *)(v13 + 32);
    if ( (__int64)(*(_QWORD *)(v1 + 64) - *(_QWORD *)(v1 + 96)) <= 16 )
    {
      v15 = *(_DWORD *)(v1 + 40) - (v1 + 40);
      if ( v15 < 1 )
        v16 = (unsigned int)(v15 + 1);
      else
        v16 = (unsigned int)(2 * v15);
      luaD_growstack(v1, v16, 0);
    }
    v17 = *(_QWORD *)(v1 + 96) + 16LL;
    v18 = *(_QWORD *)(v1 + 56);
    if ( *(_QWORD *)(v18 + 16) < v17 )
      *(_QWORD *)(v18 + 16) = v17;
    if ( (*(_BYTE *)v1 & 4) != 0 )
    {
      *(_BYTE *)v1 &= ~4u;
      v19 = *(_QWORD *)(v1 + 72);
      *(_QWORD *)(v1 + 8) = *(_QWORD *)(v19 + 48);
      *(_QWORD *)(v19 + 48) = v1;
    }
    **(_QWORD **)(v1 + 96) = v14;
    *(_DWORD *)(*(_QWORD *)(v1 + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(v1 + 64) - *(_QWORD *)(v1 + 96)) <= 16 )
    {
      v20 = *(_DWORD *)(v1 + 40) - (v1 + 40);
      if ( v20 < 1 )
        v21 = (unsigned int)(v20 + 1);
      else
        v21 = (unsigned int)(2 * v20);
      luaD_growstack(v1, v21, 0);
    }
  }
  *(_QWORD *)(v1 + 96) += 16LL;
  return 1;
}

int oth_hook(lua_State *L)
{
  __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 (*v8)(__int64);
  unsigned __int64 v9;
  _QWORD *v10;
  _BYTE *v11;
  __int64 v12;
  int v13;
  __int64 v14;
  __int64 v15;
  int v16;
  _OWORD *v17;
  char *v18;
  int v19;
  __int64 v20;
  __int64 v21;
  unsigned __int64 v22;
  __int64 v23;
  __int64 v24;
  __int64 v25;
  int v26;
  _OWORD *v27;
  char *v28;
  int v29;
  __int64 v30;
  __int64 v31;
  unsigned __int64 v32;
  __int64 v33;
  int v34;
  __int64 v35;
  _QWORD *v36;
  _QWORD *v37;
  __int64 v38;
  __int64 v39;
  __int64 v40;
  unsigned __int64 v41;
  _QWORD *v42;
  _BYTE *v43;
  __int64 v44;
  int v45;
  __int64 v46;
  __int64 v47;
  int v48;
  _OWORD *v49;
  char *v50;
  int v51;
  __int64 v52;
  __int64 v53;
  unsigned __int64 v54;
  __int64 v55;
  __int64 v56;
  __int64 v57;
  int v58;
  _OWORD *v59;
  char *v60;
  int v61;
  __int64 v62;
  __int64 v63;
  unsigned __int64 v64;
  __int64 v65;
  int v66;
  __int64 v67;
  _QWORD *v68;
  int v69;
  _QWORD *v70;
  _BYTE *v71;
  __int64 v72;
  int v73;
  __int64 v74;
  int v75;
  _OWORD *v76;
  char *v77;
  int v78;
  __int64 v79;
  __int64 v80;
  unsigned __int64 v81;
  __int64 v82;
  __int64 v83;
  __int64 v84;
  int v85;
  _OWORD *v86;
  char *v87;
  int v88;
  __int64 v89;
  __int64 v90;
  unsigned __int64 v91;
  __int64 v92;
  int v93;
  __int64 v94;
  _QWORD *v95;
  __int64 v96;
  __int64 v97;
  int v98;
  __int64 v99;
  _QWORD *v100;
  _BYTE *v101;
  __int64 v102;
  int v103;
  __int64 v104;
  int v105;
  _OWORD *v106;
  char *v107;
  int v108;
  __int64 v109;
  __int64 v110;
  unsigned __int64 v111;
  __int64 v112;
  __int64 v113;
  __int64 v114;
  int v115;
  _OWORD *v116;
  char *v117;
  int v118;
  __int64 v119;
  __int64 v120;
  unsigned __int64 v121;
  __int64 v122;
  int v123;
  __int64 v124;
  __int64 v125;
  __int64 *v126;
  __int64 *v127;
  int v128;
  __int64 v129;
  __int64 v130;
  int v131;
  __int64 v132;
  __int64 v133;
  __int64 v134;
  __int64 v135;
  __int64 v136;
  int v137;
  __int64 v138;
  __int64 v139;
  int v140;
  __int64 v141;
  __int64 v142;
  unsigned __int64 v143;
  __int64 v144;
  int v145;
  __int64 v146;
  __int64 v148;
  __int64 v149;
  __int128 v150;
  __int128 v151;
  __int64 v152;
  _QWORD v153[2];
  __int64 v154;
  __int64 v155;
  _BYTE v156[16];
  char v157;
  __int64 v158;
  __int64 v159;
  _BYTE v160[16];
  char v161;

  v2 = *(__int64 **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  v5 = (unsigned __int64)(v2 + 2);
  v6 = (__int64)(v2 + 2);
  if ( (unsigned __int64)(v2 + 2) >= v3 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 7 )
    tag_error(L, 2, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (__int64 *)qword_180999D30;
  v7 = 0;
  if ( v2 == (__int64 *)qword_180999D30 )
    v2 = nullptr;
  v148 = *v2;
  if ( *(_BYTE *)(v148 + 3) == 0 )
    luaL_errorL(L, "Expected C closure");
  if ( v5 >= v3 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 )
    v5 = 0;
  if ( *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 0 )
    luaL_errorL(L, "Expected Luau closure");
  sub_1802B4910(L, 1);
  sub_1802B4910(L, 2);
  v153[0] = qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    *(_QWORD *)&v150 = operator new(0x4C0u);
    memset((void *)v150, 0, 0x4C0u);
    memset((void *)v150, 0, 0x4C0u);
    v153[0] = sub_180319940(v150);
    qword_18099F340 = v153[0];
  }
  v8 = *(__int64 (**)(__int64))(v148 + 24);
  v9 = *(_QWORD *)(L + 88);
  if ( v8 == sub_180337360 )
  {
    if ( v9 >= *(_QWORD *)(L + 96) )
      v9 = qword_180999D30;
    if ( v9 == qword_180999D30 )
      v9 = 0;
    v10 = *(_QWORD **)v9;
    v11 = (_BYTE *)(*(_QWORD *)v9 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v9 + 3LL) != 0 )
    {
      v12 = v10[2];
      v13 = (unsigned __int8)*v11;
      v14 = sub_1802C5140(L, 16 * (v13 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v15 = v14;
      *(_BYTE *)v14 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v14 + 1) = 7;
      *(_BYTE *)(v14 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v14 + 3) = 1;
      *(_QWORD *)(v14 + 16) = v12;
      *(_BYTE *)(v14 + 6) = v13;
      *(_BYTE *)(v14 + 5) = 20;
      *(_QWORD *)(v14 + 24) = 0;
      *(_QWORD *)(v14 + 32) = v14 + 32;
      *(_QWORD *)(v14 + 40) = 0;
      *(_QWORD *)(v14 + 24) = v10[3];
      *(_QWORD *)(v14 + 32) = v14 + v10[4] - (_QWORD)v10;
      *(_QWORD *)(v14 + 40) = v10[5];
      v16 = 0;
      if ( *v11 != 0 )
      {
        v17 = (_OWORD *)(v14 + 48);
        v18 = (char *)v10 - v14;
        do
        {
          *v17 = *(_OWORD *)&v18[(_QWORD)v17];
          ++v16;
          ++v17;
        }
        while ( v16 < (unsigned __int8)*v11 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v19 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v19 < 1 )
          v20 = (unsigned int)(v19 + 1);
        else
          v20 = (unsigned int)(2 * v19);
        luaD_growstack(L, v20, 0);
      }
      v21 = *(_QWORD *)(L + 56);
      v22 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v21 + 16) < v22 )
        *(_QWORD *)(v21 + 16) = v22;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v23 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v23 + 48);
        *(_QWORD *)(v23 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v15;
    }
    else
    {
      v24 = sub_1802C2540(L, (unsigned __int8)*v11, v10[2], v10[3]);
      v25 = v24;
      v26 = 0;
      if ( *v11 != 0 )
      {
        v27 = (_OWORD *)(v24 + 32);
        v28 = (char *)v10 - v24;
        do
        {
          *v27 = *(_OWORD *)((char *)v27 + (_QWORD)v28);
          ++v26;
          ++v27;
        }
        while ( v26 < (unsigned __int8)*v11 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v29 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v29 < 1 )
          v30 = (unsigned int)(v29 + 1);
        else
          v30 = (unsigned int)(2 * v29);
        luaD_growstack(L, v30, 0);
      }
      v31 = *(_QWORD *)(L + 56);
      v32 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v31 + 16) < v32 )
        *(_QWORD *)(v31 + 16) = v32;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v33 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v33 + 48);
        *(_QWORD *)(v33 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v25;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v34 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v34 < 1 )
        v35 = (unsigned int)(v34 + 1);
      else
        v35 = (unsigned int)(2 * v34);
      luaD_growstack(L, v35, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v36 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v36 == (_QWORD *)qword_180999D30 )
      v36 = nullptr;
    *(_QWORD *)&v150 = *v36;
    v37 = (_QWORD *)v153[0];
    v38 = *(_QWORD *)(v153[0] + 376LL);
    v39 = *(_QWORD *)(v38
                    + 16
                    * (*(_QWORD *)(v153[0] + 400LL)
                     & (0x100000001B3LL
                      * (HIBYTE(v148)
                       ^ (0x100000001B3LL
                        * (BYTE6(v148)
                         ^ (0x100000001B3LL
                          * (BYTE5(v148)
                           ^ (0x100000001B3LL
                            * (BYTE4(v148)
                             ^ (0x100000001B3LL
                              * (BYTE3(v148)
                               ^ (0x100000001B3LL
                                * (BYTE2(v148)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v148) ^ (0x100000001B3LL * ((unsigned __int8)v148 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    if ( v39 != *(_QWORD *)(v153[0] + 360LL) )
    {
      if ( v148 == *(_QWORD *)(v39 + 16) )
        goto LABEL_66;
      while ( v39 != *(_QWORD *)(v38
                               + 16
                               * (*(_QWORD *)(v153[0] + 400LL)
                                & (0x100000001B3LL
                                 * (HIBYTE(v148)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v148)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v148)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v148)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v148)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v148)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v148)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v148 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v39 = *(_QWORD *)(v39 + 8);
        if ( v148 == *(_QWORD *)(v39 + 16) )
          goto LABEL_66;
      }
    }
    v39 = 0;
LABEL_66:
    if ( v39 == 0 || v39 == *(_QWORD *)(v153[0] + 360LL) )
      luaL_errorL(L, "Failed to get hookingcontext.");
    v158 = *(_QWORD *)(v39 + 24);
    v159 = *(_QWORD *)(v39 + 32);
    v161 = -1;
    *(_QWORD *)&v151 = v160;
    sub_18034A9E0(*(char *)(v39 + 56) + 1LL, &v151);
    v154 = v158;
    v155 = v159;
    v157 = -1;
    *(_QWORD *)&v151 = v156;
    sub_18034A9E0(v161 + 1LL, &v151);
    v40 = *(_QWORD *)sub_180345FB0(v37 + 44, &v151, &v150);
    *(_QWORD *)(v40 + 24) = v154;
    *(_QWORD *)(v40 + 32) = v155;
    *(_QWORD *)&v151 = v40 + 40;
    sub_18034A1A0(v157 + 1LL, &v151, v156);
    sub_180324860(v156);
    sub_180324860(v160);
    goto LABEL_194;
  }
  v41 = *(_QWORD *)(L + 96);
  if ( (char *)v8 == (char *)sub_180335590 )
  {
    if ( v9 >= v41 )
      v9 = qword_180999D30;
    if ( v9 == qword_180999D30 )
      v9 = 0;
    v42 = *(_QWORD **)v9;
    v43 = (_BYTE *)(*(_QWORD *)v9 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v9 + 3LL) != 0 )
    {
      v44 = v42[2];
      v45 = (unsigned __int8)*v43;
      v46 = sub_1802C5140(L, 16 * (v45 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      v47 = v46;
      *(_BYTE *)v46 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v46 + 1) = 7;
      *(_BYTE *)(v46 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v46 + 3) = 1;
      *(_QWORD *)(v46 + 16) = v44;
      *(_BYTE *)(v46 + 6) = v45;
      *(_BYTE *)(v46 + 5) = 20;
      *(_QWORD *)(v46 + 24) = 0;
      *(_QWORD *)(v46 + 32) = v46 + 32;
      *(_QWORD *)(v46 + 40) = 0;
      *(_QWORD *)(v46 + 24) = v42[3];
      *(_QWORD *)(v46 + 32) = v46 + v42[4] - (_QWORD)v42;
      *(_QWORD *)(v46 + 40) = v42[5];
      v48 = 0;
      if ( *v43 != 0 )
      {
        v49 = (_OWORD *)(v46 + 48);
        v50 = (char *)v42 - v46;
        do
        {
          *v49 = *(_OWORD *)&v50[(_QWORD)v49];
          ++v48;
          ++v49;
        }
        while ( v48 < (unsigned __int8)*v43 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v51 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v51 < 1 )
          v52 = (unsigned int)(v51 + 1);
        else
          v52 = (unsigned int)(2 * v51);
        luaD_growstack(L, v52, 0);
      }
      v53 = *(_QWORD *)(L + 56);
      v54 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v53 + 16) < v54 )
        *(_QWORD *)(v53 + 16) = v54;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v55 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v55 + 48);
        *(_QWORD *)(v55 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v47;
    }
    else
    {
      v56 = sub_1802C2540(L, (unsigned __int8)*v43, v42[2], v42[3]);
      v57 = v56;
      v58 = 0;
      if ( *v43 != 0 )
      {
        v59 = (_OWORD *)(v56 + 32);
        v60 = (char *)v42 - v56;
        do
        {
          *v59 = *(_OWORD *)((char *)v59 + (_QWORD)v60);
          ++v58;
          ++v59;
        }
        while ( v58 < (unsigned __int8)*v43 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v61 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v61 < 1 )
          v62 = (unsigned int)(v61 + 1);
        else
          v62 = (unsigned int)(2 * v61);
        luaD_growstack(L, v62, 0);
      }
      v63 = *(_QWORD *)(L + 56);
      v64 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v63 + 16) < v64 )
        *(_QWORD *)(v63 + 16) = v64;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v65 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v65 + 48);
        *(_QWORD *)(v65 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v57;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v66 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v66 < 1 )
        v67 = (unsigned int)(v66 + 1);
      else
        v67 = (unsigned int)(2 * v66);
      luaD_growstack(L, v67, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v68 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v68 == (_QWORD *)qword_180999D30 )
      v68 = nullptr;
    *(_QWORD *)&v150 = *v68;
    v69 = sub_1802B4910(L, 1);
    v37 = (_QWORD *)v153[0];
    *(_DWORD *)(*(_QWORD *)sub_180346260(v153[0] + 288LL, &v151, &v150) + 24LL) = v69;
    goto LABEL_194;
  }
  if ( (char *)v8 == (char *)sub_180335FD0 )
  {
    if ( v9 >= v41 )
      v9 = qword_180999D30;
    if ( v9 == qword_180999D30 )
      v9 = 0;
    v70 = *(_QWORD **)v9;
    v71 = (_BYTE *)(*(_QWORD *)v9 + 6LL);
    if ( *(_BYTE *)(*(_QWORD *)v9 + 3LL) != 0 )
    {
      v72 = v70[2];
      v73 = (unsigned __int8)*v71;
      v74 = sub_1802C5140(L, 16 * (v73 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
      *(_BYTE *)v74 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
      *(_BYTE *)(v74 + 1) = 7;
      *(_BYTE *)(v74 + 2) = *(_BYTE *)(L + 4);
      *(_WORD *)(v74 + 3) = 1;
      *(_QWORD *)(v74 + 16) = v72;
      *(_BYTE *)(v74 + 6) = v73;
      *(_BYTE *)(v74 + 5) = 20;
      *(_QWORD *)(v74 + 24) = 0;
      *(_QWORD *)(v74 + 32) = v74 + 32;
      *(_QWORD *)(v74 + 40) = 0;
      *(_QWORD *)(v74 + 24) = v70[3];
      *(_QWORD *)(v74 + 32) = v70[4] + v74 - (_QWORD)v70;
      *(_QWORD *)(v74 + 40) = v70[5];
      v75 = 0;
      if ( *v71 != 0 )
      {
        v76 = (_OWORD *)(v74 + 48);
        v77 = (char *)v70 - v74;
        do
        {
          *v76 = *(_OWORD *)((char *)v76 + (_QWORD)v77);
          ++v75;
          ++v76;
        }
        while ( v75 < (unsigned __int8)*v71 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v78 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v78 < 1 )
          v79 = (unsigned int)(v78 + 1);
        else
          v79 = (unsigned int)(2 * v78);
        luaD_growstack(L, v79, 0);
      }
      v80 = *(_QWORD *)(L + 56);
      v81 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v80 + 16) < v81 )
        *(_QWORD *)(v80 + 16) = v81;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v82 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v82 + 48);
        *(_QWORD *)(v82 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v74;
    }
    else
    {
      v83 = sub_1802C2540(L, (unsigned __int8)*v71, v70[2], v70[3]);
      v84 = v83;
      v85 = 0;
      if ( *v71 != 0 )
      {
        v86 = (_OWORD *)(v83 + 32);
        v87 = (char *)v70 - v83;
        do
        {
          *v86 = *(_OWORD *)((char *)v86 + (_QWORD)v87);
          ++v85;
          ++v86;
        }
        while ( v85 < (unsigned __int8)*v71 );
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v88 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v88 < 1 )
          v89 = (unsigned int)(v88 + 1);
        else
          v89 = (unsigned int)(2 * v88);
        luaD_growstack(L, v89, 0);
      }
      v90 = *(_QWORD *)(L + 56);
      v91 = *(_QWORD *)(L + 96) + 16LL;
      if ( *(_QWORD *)(v90 + 16) < v91 )
        *(_QWORD *)(v90 + 16) = v91;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v92 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v92 + 48);
        *(_QWORD *)(v92 + 48) = L;
      }
      **(_QWORD **)(L + 96) = v84;
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v93 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v93 < 1 )
        v94 = (unsigned int)(v93 + 1);
      else
        v94 = (unsigned int)(2 * v93);
      luaD_growstack(L, v94, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B4910(L, 0xFFFFFFFFLL);
    v95 = (_QWORD *)(*(_QWORD *)(L + 96) - 16LL);
    if ( v95 == (_QWORD *)qword_180999D30 )
      v95 = nullptr;
    *(_QWORD *)&v151 = *v95;
    v37 = (_QWORD *)v153[0];
    v96 = *(_QWORD *)(v153[0] + 1112LL);
    v97 = *(_QWORD *)(v96
                    + 16
                    * (*(_QWORD *)(v153[0] + 1136LL)
                     & (0x100000001B3LL
                      * (HIBYTE(v148)
                       ^ (0x100000001B3LL
                        * (BYTE6(v148)
                         ^ (0x100000001B3LL
                          * (BYTE5(v148)
                           ^ (0x100000001B3LL
                            * (BYTE4(v148)
                             ^ (0x100000001B3LL
                              * (BYTE3(v148)
                               ^ (0x100000001B3LL
                                * (BYTE2(v148)
                                 ^ (0x100000001B3LL
                                  * (BYTE1(v148) ^ (0x100000001B3LL * ((unsigned __int8)v148 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                    + 8);
    if ( v97 != *(_QWORD *)(v153[0] + 1096LL) )
    {
      if ( v148 == *(_QWORD *)(v97 + 16) )
        goto LABEL_154;
      while ( v97 != *(_QWORD *)(v96
                               + 16
                               * (*(_QWORD *)(v153[0] + 1136LL)
                                & (0x100000001B3LL
                                 * (HIBYTE(v148)
                                  ^ (0x100000001B3LL
                                   * (BYTE6(v148)
                                    ^ (0x100000001B3LL
                                     * (BYTE5(v148)
                                      ^ (0x100000001B3LL
                                       * (BYTE4(v148)
                                        ^ (0x100000001B3LL
                                         * (BYTE3(v148)
                                          ^ (0x100000001B3LL
                                           * (BYTE2(v148)
                                            ^ (0x100000001B3LL
                                             * (BYTE1(v148)
                                              ^ (0x100000001B3LL * ((unsigned __int8)v148 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v97 = *(_QWORD *)(v97 + 8);
        if ( v148 == *(_QWORD *)(v97 + 16) )
          goto LABEL_154;
      }
    }
    v97 = 0;
LABEL_154:
    if ( v97 == 0 || v97 == *(_QWORD *)(v153[0] + 1096LL) )
      luaL_errorL(L, "Failed to get othhookingcontext.");
    v98 = sub_1802B4910(L, 1);
    *(_DWORD *)(*(_QWORD *)sub_180346260(v153[0] + 288LL, &v150, &v151) + 24LL) = v98;
    v150 = *(_OWORD *)(v97 + 24);
    v99 = sub_1803458B0(v37 + 136, v153, &v151);
    *(_OWORD *)(*(_QWORD *)v99 + 24LL) = v150;
    goto LABEL_194;
  }
  if ( v9 >= v41 )
    v9 = qword_180999D30;
  if ( v9 == qword_180999D30 )
    v9 = 0;
  v100 = *(_QWORD **)v9;
  v101 = (_BYTE *)(*(_QWORD *)v9 + 6LL);
  if ( *(_BYTE *)(*(_QWORD *)v9 + 3LL) != 0 )
  {
    v102 = v100[2];
    v103 = (unsigned __int8)*v101;
    v104 = sub_1802C5140(L, 16 * (v103 + 3), *(unsigned __int8 *)(L + 4), 7, 0);
    *(_BYTE *)v104 = *(_BYTE *)(*(_QWORD *)(L + 72) + 68LL) & 3;
    *(_BYTE *)(v104 + 1) = 7;
    *(_BYTE *)(v104 + 2) = *(_BYTE *)(L + 4);
    *(_WORD *)(v104 + 3) = 1;
    *(_QWORD *)(v104 + 16) = v102;
    *(_BYTE *)(v104 + 6) = v103;
    *(_BYTE *)(v104 + 5) = 20;
    *(_QWORD *)(v104 + 24) = 0;
    *(_QWORD *)(v104 + 32) = v104 + 32;
    *(_QWORD *)(v104 + 40) = 0;
    *(_QWORD *)(v104 + 24) = v100[3];
    *(_QWORD *)(v104 + 32) = v100[4] + v104 - (_QWORD)v100;
    *(_QWORD *)(v104 + 40) = v100[5];
    v105 = 0;
    if ( *v101 != 0 )
    {
      v106 = (_OWORD *)(v104 + 48);
      v107 = (char *)v100 - v104;
      do
      {
        *v106 = *(_OWORD *)((char *)v106 + (_QWORD)v107);
        ++v105;
        ++v106;
      }
      while ( v105 < (unsigned __int8)*v101 );
    }
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v108 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v108 < 1 )
        v109 = (unsigned int)(v108 + 1);
      else
        v109 = (unsigned int)(2 * v108);
      luaD_growstack(L, v109, 0);
    }
    v110 = *(_QWORD *)(L + 56);
    v111 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v110 + 16) < v111 )
      *(_QWORD *)(v110 + 16) = v111;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v112 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v112 + 48);
      *(_QWORD *)(v112 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v104;
  }
  else
  {
    v113 = sub_1802C2540(L, (unsigned __int8)*v101, v100[2], v100[3]);
    v114 = v113;
    v115 = 0;
    if ( *v101 != 0 )
    {
      v116 = (_OWORD *)(v113 + 32);
      v117 = (char *)v100 - v113;
      do
      {
        *v116 = *(_OWORD *)((char *)v116 + (_QWORD)v117);
        ++v115;
        ++v116;
      }
      while ( v115 < (unsigned __int8)*v101 );
    }
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v118 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v118 < 1 )
        v119 = (unsigned int)(v118 + 1);
      else
        v119 = (unsigned int)(2 * v118);
      luaD_growstack(L, v119, 0);
    }
    v120 = *(_QWORD *)(L + 56);
    v121 = *(_QWORD *)(L + 96) + 16LL;
    if ( *(_QWORD *)(v120 + 16) < v121 )
      *(_QWORD *)(v120 + 16) = v121;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v122 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v122 + 48);
      *(_QWORD *)(v122 + 48) = L;
    }
    **(_QWORD **)(L + 96) = v114;
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v123 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v123 < 1 )
      v124 = (unsigned int)(v123 + 1);
    else
      v124 = (unsigned int)(2 * v123);
    luaD_growstack(L, v124, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  sub_1802B4910(L, 0xFFFFFFFFLL);
  v37 = (_QWORD *)v153[0];
LABEL_194:
  v125 = *(_QWORD *)(L + 96) - 16LL;
  v126 = (__int64 *)v125;
  if ( v125 == qword_180999D30 )
    v126 = nullptr;
  v152 = *v126;
  *(_QWORD *)(L + 96) = v125;
  lua_pushcclosurek(L, (unsigned int)sub_180335590, 0, 0, (__int64)sub_1803358A0);
  sub_1802B4910(L, 0xFFFFFFFFLL);
  v127 = (__int64 *)(*(_QWORD *)(L + 96) - 16LL);
  if ( v127 == (__int64 *)qword_180999D30 )
    v127 = nullptr;
  v149 = *v127;
  v128 = sub_1802B4910(L, 2);
  *(_DWORD *)(*(_QWORD *)sub_180346260(v37 + 36, &v150, &v149) + 24LL) = v128;
  *(_QWORD *)(v149 + 32) = (char *)sub_180336950 + v149 + 32;
  *(_QWORD *)(L + 96) -= 16LL;
  *(_QWORD *)&v151 = v152;
  v129 = v149;
  *((_QWORD *)&v151 + 1) = v149;
  v130 = v148;
  if ( *(__int64 (__fastcall **)())(v148 + 24) == sub_180335590 )
  {
    v131 = *(_DWORD *)(*(_QWORD *)sub_180346260(v37 + 36, &v150, &v148) + 24LL);
    *(_DWORD *)(*(_QWORD *)sub_180346260(v37 + 36, &v150, &v152) + 24LL) = v131;
    v130 = v148;
    v129 = v149;
  }
  if ( *(__int64 (**)(__int64))(v130 + 24) == sub_180337360 )
  {
    v132 = *(_QWORD *)sub_180345FB0(v37 + 44, v153, &v148);
    v133 = *(_QWORD *)sub_180345FB0(v37 + 44, &v150, &v152);
    *(_QWORD *)(v133 + 24) = *(_QWORD *)(v132 + 24);
    *(_QWORD *)(v133 + 32) = *(_QWORD *)(v132 + 32);
    *(_QWORD *)&v150 = v133 + 40;
    sub_18034A580(*(char *)(v132 + 56) + 1LL, &v150);
    v130 = v148;
    v129 = v149;
  }
  if ( *(__int64 (__fastcall **)())(v130 + 24) == sub_180335FD0 )
  {
    v150 = *(_OWORD *)(*(_QWORD *)sub_1803458B0(v37 + 136, &v150, &v148) + 24LL);
    v134 = sub_1803458B0(v37 + 136, v153, &v152);
    *(_OWORD *)(*(_QWORD *)v134 + 24LL) = v150;
    v130 = v148;
    v129 = v149;
  }
  v135 = v37[39];
  v136 = *(_QWORD *)(v135
                   + 16
                   * (v37[42]
                    & (0x100000001B3LL
                     * (HIBYTE(v149)
                      ^ (0x100000001B3LL
                       * (BYTE6(v149)
                        ^ (0x100000001B3LL
                         * (BYTE5(v149)
                          ^ (0x100000001B3LL
                           * (BYTE4(v149)
                            ^ (0x100000001B3LL
                             * (BYTE3(v149)
                              ^ (0x100000001B3LL
                               * (BYTE2(v149)
                                ^ (0x100000001B3LL
                                 * (BYTE1(v149) ^ (0x100000001B3LL * ((unsigned __int8)v129 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                   + 8);
  if ( v136 != v37[37] )
  {
    if ( v129 == *(_QWORD *)(v136 + 16) )
    {
LABEL_208:
      v7 = v136;
    }
    else
    {
      while ( v136 != *(_QWORD *)(v135
                                + 16
                                * (v37[42]
                                 & (0x100000001B3LL
                                  * (HIBYTE(v149)
                                   ^ (0x100000001B3LL
                                    * (BYTE6(v149)
                                     ^ (0x100000001B3LL
                                      * (BYTE5(v149)
                                       ^ (0x100000001B3LL
                                        * (BYTE4(v149)
                                         ^ (0x100000001B3LL
                                          * (BYTE3(v149)
                                           ^ (0x100000001B3LL
                                            * (BYTE2(v149)
                                             ^ (0x100000001B3LL
                                              * (BYTE1(v149)
                                               ^ (0x100000001B3LL * ((unsigned __int8)v129 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
      {
        v136 = *(_QWORD *)(v136 + 8);
        if ( v129 == *(_QWORD *)(v136 + 16) )
          goto LABEL_208;
      }
    }
  }
  if ( v7 == 0 )
    v7 = v37[37];
  if ( v7 != v37[37] )
  {
    *(_QWORD *)(v130 + 24) = sub_180335FD0;
    v137 = *(_DWORD *)(v7 + 24);
    *(_DWORD *)(*(_QWORD *)sub_180346260(v37 + 36, &v150, &v148) + 24LL) = v137;
  }
  v138 = sub_1803458B0(v37 + 136, &v150, &v148);
  *(_OWORD *)(*(_QWORD *)v138 + 24LL) = v151;
  v139 = v152;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v140 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v140 < 1 )
      v141 = (unsigned int)(v140 + 1);
    else
      v141 = (unsigned int)(2 * v140);
    luaD_growstack(L, v141, 0);
  }
  v142 = *(_QWORD *)(L + 56);
  v143 = *(_QWORD *)(L + 96) + 16LL;
  if ( *(_QWORD *)(v142 + 16) < v143 )
    *(_QWORD *)(v142 + 16) = v143;
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v144 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v144 + 48);
    *(_QWORD *)(v144 + 48) = L;
  }
  **(_QWORD **)(L + 96) = v139;
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 7;
  if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
  {
    v145 = *(_DWORD *)(L + 40) - (L + 40);
    if ( v145 < 1 )
      v146 = (unsigned int)(v145 + 1);
    else
      v146 = (unsigned int)(2 * v145);
    luaD_growstack(L, v146, 0);
  }
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int oth_ishookthread(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  int v13;
  __int64 v14;
  _DWORD *v15;
  unsigned __int64 v17;
  void *v18;

  v1 = L;
  v2 = HIBYTE(L);
  v3 = HIWORD(L);
  v4 = L >> 40;
  v5 = HIDWORD(L);
  v6 = L >> 24;
  v7 = L >> 16;
  v8 = L >> 8;
  v17 = L >> 8;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v18 = operator new(0x4C0u);
    memset(v18, 0, 0x4C0u);
    memset(v18, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v18);
    qword_18099F340 = (__int64)v9;
    LOBYTE(L) = v1;
    LOBYTE(v8) = v17;
  }
  v10 = v9[134]
      & (0x100000001B3LL
       * (v2
        ^ (0x100000001B3LL
         * ((unsigned __int8)v3
          ^ (0x100000001B3LL
           * ((unsigned __int8)v4
            ^ (0x100000001B3LL
             * ((unsigned __int8)v5
              ^ (0x100000001B3LL
               * ((unsigned __int8)v6
                ^ (0x100000001B3LL
                 * ((unsigned __int8)v7
                  ^ (0x100000001B3LL
                   * ((unsigned __int8)v8 ^ (0x100000001B3LL * ((unsigned __int8)L ^ 0xCBF29CE484222325uLL))))))))))))))));
  v11 = v9[131];
  v12 = *(_QWORD *)(v11 + 16 * v10 + 8);
  v13 = 0;
  if ( v12 == v9[129] )
  {
LABEL_8:
    v12 = 0;
    goto LABEL_9;
  }
  v14 = *(_QWORD *)(v11 + 16 * v10);
  if ( v1 != *(_QWORD *)(v12 + 16) )
  {
    while ( v12 != v14 )
    {
      v12 = *(_QWORD *)(v12 + 8);
      if ( v1 == *(_QWORD *)(v12 + 16) )
        goto LABEL_9;
    }
    goto LABEL_8;
  }
LABEL_9:
  if ( (unsigned __int64)(*(_QWORD *)(v1 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v1 + 56) + 16LL)
    && (unsigned int)luaD_checkstack(v1, 1) == 0 )
  {
    luaG_pusherror(v1, "stack overflow");
    lua_error(v1);
  }
  v15 = *(_DWORD **)(v1 + 96);
  LOBYTE(v13) = v12 != 0;
  *v15 = v13;
  v15[3] = 1;
  *(_QWORD *)(v1 + 96) += 16LL;
  return 1;
}

int oth_unhook(lua_State *L)
{
  __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  __int64 v5;
  _DWORD *v6;
  _QWORD *v8;
  __int64 v9;
  _QWORD *v10;
  _QWORD *v11;
  __int64 v12;
  __int64 v13;
  __int64 v14;
  int v15;
  __int64 v16;
  __int64 v17;
  _DWORD *v18;
  int v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;
  int v23;
  _DWORD *v24;
  __int64 v25;
  __int64 v26;
  __int128 v27;
  _BYTE v28[16];

  v2 = (__int64 *)L[11];
  v3 = L[12];
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (__int64 *)qword_180999D30;
  if ( v2 == (__int64 *)qword_180999D30 )
    v2 = nullptr;
  v5 = *v2;
  v26 = v5;
  if ( *(_BYTE *)(v5 + 3) != 0 )
  {
    v8 = (_QWORD *)qword_18099F340;
    if ( qword_18099F340 == 0 )
    {
      *(_QWORD *)&v27 = operator new(0x4C0u);
      memset((void *)v27, 0, 0x4C0u);
      memset((void *)v27, 0, 0x4C0u);
      v8 = (_QWORD *)sub_180319940(v27);
      qword_18099F340 = (__int64)v8;
      v5 = v26;
    }
    v9 = v8[139];
    v10 = *(_QWORD **)(v9
                     + 16
                     * (v8[142]
                      & (0x100000001B3LL
                       * (HIBYTE(v26)
                        ^ (0x100000001B3LL
                         * (BYTE6(v26)
                          ^ (0x100000001B3LL
                           * (BYTE5(v26)
                            ^ (0x100000001B3LL
                             * (BYTE4(v26)
                              ^ (0x100000001B3LL
                               * (BYTE3(v26)
                                ^ (0x100000001B3LL
                                 * (BYTE2(v26)
                                  ^ (0x100000001B3LL
                                   * (BYTE1(v26) ^ (0x100000001B3LL * ((unsigned __int8)v5 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                     + 8);
    if ( v10 != (_QWORD *)v8[137] )
    {
      v11 = *(_QWORD **)(v9
                       + 16
                       * (v8[142]
                        & (0x100000001B3LL
                         * (HIBYTE(v26)
                          ^ (0x100000001B3LL
                           * (BYTE6(v26)
                            ^ (0x100000001B3LL
                             * (BYTE5(v26)
                              ^ (0x100000001B3LL
                               * (BYTE4(v26)
                                ^ (0x100000001B3LL
                                 * (BYTE3(v26)
                                  ^ (0x100000001B3LL
                                   * (BYTE2(v26)
                                    ^ (0x100000001B3LL
                                     * (BYTE1(v26) ^ (0x100000001B3LL * ((unsigned __int8)v5 ^ 0xCBF29CE484222325uLL))))))))))))))))));
      if ( v5 == v10[2] )
      {
LABEL_22:
        if ( v10 == nullptr || v10 == (_QWORD *)v8[137] )
        {
          if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
            goto LABEL_64;
LABEL_42:
          v18 = (_DWORD *)L[12];
          *v18 = 0;
          v18[3] = 1;
          goto LABEL_13;
        }
        v25 = v10[3];
        *(_QWORD *)(v5 + 24) = *(_QWORD *)(v25 + 24);
        *(_QWORD *)(v26 + 32) = *(_QWORD *)(v25 + 32) + v26 - v25;
        v12 = v26;
        if ( *(__int64 (__fastcall **)())(v26 + 24) != sub_180335590 )
          goto LABEL_34;
        v13 = v8[39];
        v14 = *(_QWORD *)(v13
                        + 16
                        * (v8[42]
                         & (0x100000001B3LL
                          * (HIBYTE(v25)
                           ^ (0x100000001B3LL
                            * (BYTE6(v25)
                             ^ (0x100000001B3LL
                              * (BYTE5(v25)
                               ^ (0x100000001B3LL
                                * (BYTE4(v25)
                                 ^ (0x100000001B3LL
                                  * (BYTE3(v25)
                                   ^ (0x100000001B3LL
                                    * (BYTE2(v25)
                                     ^ (0x100000001B3LL
                                      * (BYTE1(v25) ^ (0x100000001B3LL * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                        + 8);
        if ( v14 != v8[37] )
        {
          if ( v25 == *(_QWORD *)(v14 + 16) )
            goto LABEL_31;
          while ( v14 != *(_QWORD *)(v13
                                   + 16
                                   * (v8[42]
                                    & (0x100000001B3LL
                                     * (HIBYTE(v25)
                                      ^ (0x100000001B3LL
                                       * (BYTE6(v25)
                                        ^ (0x100000001B3LL
                                         * (BYTE5(v25)
                                          ^ (0x100000001B3LL
                                           * (BYTE4(v25)
                                            ^ (0x100000001B3LL
                                             * (BYTE3(v25)
                                              ^ (0x100000001B3LL
                                               * (BYTE2(v25)
                                                ^ (0x100000001B3LL
                                                 * (BYTE1(v25)
                                                  ^ (0x100000001B3LL * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
          {
            v14 = *(_QWORD *)(v14 + 8);
            if ( v25 == *(_QWORD *)(v14 + 16) )
              goto LABEL_31;
          }
        }
        v14 = 0;
LABEL_31:
        if ( v14 == 0 || v14 == v8[37] )
          goto LABEL_40;
        v15 = *(_DWORD *)(v14 + 24);
        *(_DWORD *)(*(_QWORD *)sub_180346260(v8 + 36, &v27, &v26) + 24LL) = v15;
        v12 = v26;
LABEL_34:
        if ( *(__int64 (**)(__int64))(v12 + 24) != sub_180337360 )
          goto LABEL_47;
        v16 = v8[39];
        v17 = *(_QWORD *)(v16
                        + 16
                        * (v8[42]
                         & (0x100000001B3LL
                          * (HIBYTE(v25)
                           ^ (0x100000001B3LL
                            * (BYTE6(v25)
                             ^ (0x100000001B3LL
                              * (BYTE5(v25)
                               ^ (0x100000001B3LL
                                * (BYTE4(v25)
                                 ^ (0x100000001B3LL
                                  * (BYTE3(v25)
                                   ^ (0x100000001B3LL
                                    * (BYTE2(v25)
                                     ^ (0x100000001B3LL
                                      * (BYTE1(v25) ^ (0x100000001B3LL * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                        + 8);
        if ( v17 != v8[37] )
        {
          if ( v25 == *(_QWORD *)(v17 + 16) )
          {
LABEL_44:
            if ( v17 != 0 && v17 != v8[37] )
            {
              v19 = *(_DWORD *)(v17 + 24);
              *(_DWORD *)(*(_QWORD *)sub_180346260(v8 + 36, &v27, &v26) + 24LL) = v19;
              v12 = v26;
LABEL_47:
              if ( *(__int64 (__fastcall **)())(v12 + 24) != sub_180335FD0 )
              {
LABEL_57:
                if ( (unsigned __int64)(L[12] + 16LL) <= *(_QWORD *)(L[7] + 16LL)
                  || (unsigned int)luaD_checkstack(L, 1) != 0 )
                {
                  v24 = (_DWORD *)L[12];
                  *v24 = 1;
                  v24[3] = 1;
                  goto LABEL_13;
                }
LABEL_64:
                luaG_pusherror(L, "stack overflow");
                lua_error(L);
              }
              v20 = v8[39];
              v21 = *(_QWORD *)(v20
                              + 16
                              * (v8[42]
                               & (0x100000001B3LL
                                * (HIBYTE(v25)
                                 ^ (0x100000001B3LL
                                  * (BYTE6(v25)
                                   ^ (0x100000001B3LL
                                    * (BYTE5(v25)
                                     ^ (0x100000001B3LL
                                      * (BYTE4(v25)
                                       ^ (0x100000001B3LL
                                        * (BYTE3(v25)
                                         ^ (0x100000001B3LL
                                          * (BYTE2(v25)
                                           ^ (0x100000001B3LL
                                            * (BYTE1(v25)
                                             ^ (0x100000001B3LL * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                              + 8);
              if ( v21 != v8[37] )
              {
                if ( v25 == *(_QWORD *)(v21 + 16) )
                {
LABEL_54:
                  if ( v21 != 0 && v21 != v8[37] )
                  {
                    v27 = *(_OWORD *)(*(_QWORD *)sub_1803458B0(v8 + 136, &v27, &v25) + 24LL);
                    v22 = sub_1803458B0(v8 + 136, v28, &v26);
                    *(_OWORD *)(*(_QWORD *)v22 + 24LL) = v27;
                    v23 = *(_DWORD *)(v21 + 24);
                    *(_DWORD *)(*(_QWORD *)sub_180346260(v8 + 36, v28, &v26) + 24LL) = v23;
                    goto LABEL_57;
                  }
                  goto LABEL_40;
                }
                while ( v21 != *(_QWORD *)(v20
                                         + 16
                                         * (v8[42]
                                          & (0x100000001B3LL
                                           * (HIBYTE(v25)
                                            ^ (0x100000001B3LL
                                             * (BYTE6(v25)
                                              ^ (0x100000001B3LL
                                               * (BYTE5(v25)
                                                ^ (0x100000001B3LL
                                                 * (BYTE4(v25)
                                                  ^ (0x100000001B3LL
                                                   * (BYTE3(v25)
                                                    ^ (0x100000001B3LL
                                                     * (BYTE2(v25)
                                                      ^ (0x100000001B3LL
                                                       * (BYTE1(v25)
                                                        ^ (0x100000001B3LL
                                                         * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
                {
                  v21 = *(_QWORD *)(v21 + 8);
                  if ( v25 == *(_QWORD *)(v21 + 16) )
                    goto LABEL_54;
                }
              }
              v21 = 0;
              goto LABEL_54;
            }
LABEL_40:
            if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL)
              && (unsigned int)luaD_checkstack(L, 1) == 0 )
            {
              goto LABEL_64;
            }
            goto LABEL_42;
          }
          while ( v17 != *(_QWORD *)(v16
                                   + 16
                                   * (v8[42]
                                    & (0x100000001B3LL
                                     * (HIBYTE(v25)
                                      ^ (0x100000001B3LL
                                       * (BYTE6(v25)
                                        ^ (0x100000001B3LL
                                         * (BYTE5(v25)
                                          ^ (0x100000001B3LL
                                           * (BYTE4(v25)
                                            ^ (0x100000001B3LL
                                             * (BYTE3(v25)
                                              ^ (0x100000001B3LL
                                               * (BYTE2(v25)
                                                ^ (0x100000001B3LL
                                                 * (BYTE1(v25)
                                                  ^ (0x100000001B3LL * ((unsigned __int8)v25 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
          {
            v17 = *(_QWORD *)(v17 + 8);
            if ( v25 == *(_QWORD *)(v17 + 16) )
              goto LABEL_44;
          }
        }
        v17 = 0;
        goto LABEL_44;
      }
      while ( v10 != v11 )
      {
        v10 = (_QWORD *)v10[1];
        if ( v5 == v10[2] )
          goto LABEL_22;
      }
    }
    v10 = nullptr;
    goto LABEL_22;
  }
  if ( v3 + 16 > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    goto LABEL_64;
  v6 = (_DWORD *)L[12];
  *v6 = 0;
  v6[3] = 1;
LABEL_13:
  L[12] += 16LL;
  return 1;
}

int restorefunc(lua_State *L)
{
  unsigned __int64 *v2;
  unsigned __int64 v3;
  __int64 v4;
  int v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  _QWORD *v9;
  __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  __int64 v13;
  _QWORD *v14;
  _QWORD *v15;
  _QWORD *v16;
  __int64 v17;
  _QWORD *v18;
  __int64 v19;
  _QWORD *v20;
  _QWORD *v21;
  __int64 v22;
  _BYTE *v24;
  __int64 v25;
  char v26;
  _OWORD *v27;
  void *v28;

  v2 = (unsigned __int64 *)L[11];
  v3 = L[12];
  v4 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 7 )
    tag_error(L, 1, 7);
  if ( (unsigned __int64)v2 >= v3 )
    v2 = (unsigned __int64 *)qword_180999D30;
  v5 = 0;
  if ( v2 == (unsigned __int64 *)qword_180999D30 )
    v2 = nullptr;
  v6 = *v2;
  v7 = v6 >> 16;
  v8 = v6 >> 8;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v28 = operator new(0x4C0u);
    memset(v28, 0, 0x4C0u);
    memset(v28, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v28);
    qword_18099F340 = (__int64)v9;
    LOBYTE(v7) = BYTE2(v6);
    LOBYTE(v8) = BYTE1(v6);
  }
  v10 = 0x100000001B3LL;
  v11 = v9[58]
      & (0x100000001B3LL
       * (HIBYTE(v6)
        ^ (0x100000001B3LL
         * (BYTE6(v6)
          ^ (0x100000001B3LL
           * (BYTE5(v6)
            ^ (0x100000001B3LL
             * (BYTE4(v6)
              ^ (0x100000001B3LL
               * (BYTE3(v6)
                ^ (0x100000001B3LL
                 * ((unsigned __int8)v7
                  ^ (0x100000001B3LL
                   * ((unsigned __int8)v8 ^ (0x100000001B3LL * ((unsigned __int8)v6 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v12 = v9[55];
  v13 = 2 * v11;
  v14 = *(_QWORD **)(v12 + 16 * v11 + 8);
  v15 = v14;
  v16 = (_QWORD *)v9[53];
  if ( v14 != v16 )
  {
    v10 = *(_QWORD *)(v12 + 16 * v11);
    if ( v6 == v14[2] )
      goto LABEL_17;
    while ( v15 != (_QWORD *)v10 )
    {
      v15 = (_QWORD *)v15[1];
      if ( v6 == v15[2] )
        goto LABEL_17;
    }
  }
  v15 = nullptr;
LABEL_17:
  if ( v15 == nullptr )
    v15 = (_QWORD *)v9[53];
  if ( v15 == v16 )
    luaL_errorL(L, "Function is not hooked.", v9, v10);
  v17 = v15[3];
  v18 = *(_QWORD **)(v12 + 16 * v11 + 8);
  if ( v14 != v16 )
  {
    if ( v6 == v14[2] )
      goto LABEL_26;
    while ( v18 != *(_QWORD **)(v12 + 16 * v11) )
    {
      v18 = (_QWORD *)v18[1];
      if ( v6 == v18[2] )
        goto LABEL_26;
    }
  }
  v18 = nullptr;
LABEL_26:
  v19 = 16 * v11;
  if ( v18 != nullptr )
  {
    v20 = (_QWORD *)(v19 + v12);
    v21 = *(_QWORD **)(v19 + v12);
    if ( v14 == v18 )
    {
      if ( v21 == v18 )
        *v20 = v16;
      else
        v16 = (_QWORD *)v18[1];
      *(_QWORD *)(v12 + 8 * v13 + 8) = v16;
    }
    else if ( v21 == v18 )
    {
      *v20 = *v18;
    }
    v22 = *v18;
    --v9[54];
    *(_QWORD *)v18[1] = v22;
    *(_QWORD *)(v22 + 8) = v18[1];
    j_j_free_0(v18);
  }
  if ( *(_BYTE *)(v6 + 3) != 0 )
  {
    *(_QWORD *)(v6 + 24) = *(_QWORD *)(v17 + 24);
    *(_QWORD *)(v6 + 32) = v6 + *(_QWORD *)(v17 + 32) - v17;
  }
  else
  {
    v24 = *(_BYTE **)(v17 + 16);
    *(_QWORD *)(v6 + 16) = v24;
    if ( (*(_BYTE *)v6 & 4) != 0 && (*v24 & 3) != 0 )
    {
      v25 = L[9];
      v26 = *(_BYTE *)(v25 + 70);
      if ( v26 == 1 || (unsigned __int8)(v26 - 2) <= 1u )
        sub_1802C2780(L[9], v24);
      else
        *(_BYTE *)v6 = *(_BYTE *)v6 & 0xF8 | *(_BYTE *)(v25 + 68) & 3;
    }
    *(_BYTE *)(v6 + 5) = *(_BYTE *)(v17 + 5);
    *(_BYTE *)(v6 + 4) = *(_BYTE *)(v17 + 4);
    *(_BYTE *)(v6 + 6) = *(_BYTE *)(v17 + 6);
    if ( *(_BYTE *)(v17 + 6) != 0 )
    {
      v27 = (_OWORD *)(v6 + 32);
      do
      {
        *v27 = *(_OWORD *)((char *)v27 + v17 - v6);
        ++v5;
        ++v27;
      }
      while ( v5 < *(unsigned __int8 *)(v17 + 6) );
    }
    *(_QWORD *)(v6 + 24) = *(_QWORD *)(v17 + 24);
  }
  return 0;
}

int restoreproto(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  _QWORD *v4;
  __int64 v5;
  unsigned __int64 v6;
  unsigned __int64 v7;
  unsigned __int64 v8;
  _QWORD *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  __int64 v12;
  _QWORD *v13;
  _QWORD *v14;
  _QWORD *v15;
  unsigned __int64 v16;
  __int64 v17;
  __int64 v18;
  _QWORD *v19;
  _QWORD *v20;
  _QWORD *v21;
  __int64 v22;
  _QWORD *v23;
  __int64 v24;
  void *v26;

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) )
    v2 = qword_180999D30;
  v3 = *(_DWORD *)(v2 + 12);
  v4 = nullptr;
  if ( v3 == 8 )
  {
    v5 = *(_QWORD *)v2 + 16LL;
  }
  else if ( v3 == 2 )
  {
    v5 = *(_QWORD *)v2;
  }
  else
  {
    v5 = 0;
  }
  v6 = *(_QWORD *)(*(_QWORD *)v5 + 16LL);
  v7 = v6 >> 16;
  v8 = v6 >> 8;
  v9 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v26 = operator new(0x4C0u);
    memset(v26, 0, 0x4C0u);
    memset(v26, 0, 0x4C0u);
    v9 = (_QWORD *)sub_180319940(v26);
    qword_18099F340 = (__int64)v9;
    LOBYTE(v7) = BYTE2(v6);
    LOBYTE(v8) = BYTE1(v6);
  }
  v10 = 0x100000001B3LL
      * (HIBYTE(v6)
       ^ (0x100000001B3LL
        * (BYTE6(v6)
         ^ (0x100000001B3LL
          * (BYTE5(v6)
           ^ (0x100000001B3LL
            * (BYTE4(v6)
             ^ (0x100000001B3LL
              * (BYTE3(v6)
               ^ (0x100000001B3LL
                * ((unsigned __int8)v7
                 ^ (0x100000001B3LL
                  * ((unsigned __int8)v8 ^ (0x100000001B3LL * ((unsigned __int8)v6 ^ 0xCBF29CE484222325uLL)))))))))))))));
  v11 = v9[74] & v10;
  v12 = v9[71];
  v13 = *(_QWORD **)(v12 + 16 * v11 + 8);
  v14 = (_QWORD *)v9[69];
  if ( v13 != v14 )
  {
    v15 = *(_QWORD **)(v12 + 16 * v11);
    if ( v6 == v13[2] )
      goto LABEL_16;
    while ( v13 != v15 )
    {
      v13 = (_QWORD *)v13[1];
      if ( v6 == v13[2] )
        goto LABEL_16;
    }
  }
  v13 = nullptr;
LABEL_16:
  if ( v13 == nullptr )
    v13 = (_QWORD *)v9[69];
  if ( v13 == v14 )
    luaL_errorL(L, "Proto is not hooked.");
  sub_18033C790(L, v6, v13[3]);
  v16 = v9[74] & v10;
  v17 = v9[71];
  v18 = 2 * v16;
  v19 = *(_QWORD **)(v17 + 16 * v16 + 8);
  v20 = v19;
  v21 = (_QWORD *)v9[69];
  if ( v19 != v21 )
  {
    if ( v6 == v19[2] )
    {
LABEL_23:
      v4 = v20;
    }
    else
    {
      while ( v20 != *(_QWORD **)(v17 + 16 * v16) )
      {
        v20 = (_QWORD *)v20[1];
        if ( v6 == v20[2] )
          goto LABEL_23;
      }
    }
  }
  v22 = 16 * v16;
  if ( v4 != nullptr )
  {
    v23 = *(_QWORD **)(v22 + v17);
    if ( v19 == v4 )
    {
      if ( v23 == v4 )
        *(_QWORD *)(v22 + v17) = v21;
      else
        v21 = (_QWORD *)v4[1];
      *(_QWORD *)(v17 + 8 * v18 + 8) = v21;
    }
    else if ( v23 == v4 )
    {
      *(_QWORD *)(v22 + v17) = *v4;
    }
    v24 = *v4;
    --v9[70];
    *(_QWORD *)v4[1] = v24;
    *(_QWORD *)(v24 + 8) = v4[1];
    j_j_free_0(v4);
  }
  return 0;
}

int unluau(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  _DWORD *v4;
  int v5;
  __int64 *v6;
  __int64 v7;
  __int64 v8;
  unsigned __int8 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  __int64 v13;
  _QWORD *v15;
  unsigned __int64 v16;
  __int64 v17;
  void *v18;
  __int128 v19;
  __int128 v20;
  __int128 *v21;
  __int64 v22;
  unsigned __int64 v23;
  unsigned int *v24;
  __int128 *v25;
  unsigned int v26;
  unsigned int v27;
  __int64 v28;
  unsigned __int64 v29;
  __int128 *v30;
  __int128 *v31;
  __int128 *v32;
  __int128 *v33;
  __int128 *v34;
  unsigned __int64 v35;
  unsigned int v36;
  __int64 v37;
  __int64 v38;
  __int128 *v39;
  void *v40;
  void **v41;
  __int64 v42;
  __int64 v43;
  __int128 *v44;
  _DWORD v45[2];
  __int128 v46;
  __int128 v47;
  __int128 v48;
  __int128 v49;
  void *Block[2];
  __int128 v51;
  __m128i v52;
  __int64 v53;

  v2 = L[11];
  v3 = L[12];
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
  v7 = *v6;
  if ( qword_18099F380 == 0 )
    qword_18099F380 = (__int64)operator new(1u);
  v8 = *(unsigned __int16 *)(*(_QWORD *)(v7 + 24) + 448LL);
  switch ( (_DWORD)v8 )
  {
    case 0x1B3:
      v9 = 0;
      break;
    case 0x1B4:
      v9 = 1;
      break;
    case 0x1B1:
      v9 = 2;
      break;
    default:
      if ( (_WORD)v8 != 434 || *(_DWORD *)(v7 + 280) != 2 )
        luaL_argerrorL(L, 1, "Invalid Script Type");
      v9 = 3;
      break;
  }
  v10 = sub_180377E00(v8, v9, v7);
  if ( v10 == 0 )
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
  *(_OWORD *)Block = 0;
  *(_QWORD *)&v51 = 0;
  *((_QWORD *)&v51 + 1) = 15;
  LOBYTE(Block[0]) = 0;
  v15 = (_QWORD *)(v10 + 24);
  v16 = *(_QWORD *)(v10 + 40);
  v17 = -1;
  v46 = 0;
  v47 = 0u;
  if ( v9 != 2 )
  {
    if ( *(_QWORD *)(v10 + 48) > 0xFu )
      v15 = (_QWORD *)*v15;
    v22 = 0x7FFFFFFFFFFFFFFFLL;
    if ( v16 > 0x7FFFFFFFFFFFFFFFLL )
      sub_18023DBD0(v12, v11, v13);
    if ( v16 > 0xF )
    {
      if ( (v16 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
      {
        v22 = v16 | 0xF;
        if ( (v16 | 0xF) < 0x16 )
          v22 = 22;
      }
      *(_QWORD *)&v46 = sub_180262340(v22 + 1);
      *(_QWORD *)&v47 = v16;
      *((_QWORD *)&v47 + 1) = v22;
      memcpy((void *)v46, v15, v16 + 1);
      v23 = v22;
    }
    else
    {
      *(_QWORD *)&v47 = v16;
      v23 = 15;
      *((_QWORD *)&v47 + 1) = 15;
      v46 = *(_OWORD *)v15;
    }
    v24 = (unsigned int *)&v46;
    v25 = (__int128 *)v46;
    if ( v23 > 0xF )
      v24 = (unsigned int *)v46;
    v26 = *v24;
    v45[0] = v26;
    v27 = 0;
    if ( _isa_available < 6 )
    {
      v28 = 0;
      do
      {
        *((_BYTE *)v45 + v28) = (*((_BYTE *)v45 + v28) ^ aRsb1[v28]) - 41 * v27++;
        ++v28;
      }
      while ( v27 < 4 );
    }
    else
    {
      v45[0] = _mm_cvtsi128_si32(
                 _mm_sub_epi8(
                   (__m128i)_mm_xor_ps(
                              (__m128)_mm_cvtsi32_si128(v26),
                              (__m128)_mm_cvtsi32_si128(*(unsigned int *)"RSB1")),
                   _mm256_cvtepi16_epi8(
                     _mm256_mullo_epi16(
                       _mm256_cvtepu8_epi16(_mm_cvtsi32_si128(0x3020100u)),
                       _mm256_cvtepu8_epi16((__m128i)xmmword_18091AAA0)))));
    }
    v29 = 0;
    if ( v16 != 0 )
    {
      do
      {
        v30 = &v46;
        if ( v23 > 0xF )
          v30 = v25;
        v31 = &v46;
        if ( v23 > 0xF )
          v31 = v25;
        *((_BYTE *)v31 + v29) = *((_BYTE *)v30 + v29) ^ (*((_BYTE *)v45 + (v29 & 3)) + 41 * v29);
        ++v29;
        v23 = *((_QWORD *)&v47 + 1);
        v16 = v47;
        v25 = (__int128 *)v46;
      }
      while ( v29 < (unsigned __int64)v47 );
    }
    v32 = &v46;
    if ( v23 > 0xF )
      v32 = v25;
    sub_18042B4E0(v32, v16, 42);
    v33 = &v46;
    v34 = (__int128 *)v46;
    v35 = *((_QWORD *)&v47 + 1);
    if ( *((_QWORD *)&v47 + 1) > 0xFu )
      v33 = (__int128 *)v46;
    v36 = *((_DWORD *)v33 + 1);
    v37 = v36;
    v52 = 0;
    v53 = 0;
    if ( v36 != 0 )
    {
      v52.m128i_i64[0] = sub_180262340(v36);
      v38 = v37 + v52.m128i_i64[0];
      v53 = v37 + v52.m128i_i64[0];
      memset((void *)v52.m128i_i64[0], 0, (unsigned int)v37);
      v52.m128i_i64[1] = v38;
      v35 = *((_QWORD *)&v47 + 1);
      v34 = (__int128 *)v46;
    }
    v39 = &v46;
    if ( v35 > 0xF )
      v39 = v34;
    sub_1803C0F80(v52.m128i_i64[0], v37, (char *)v39 + 8);
    v48 = 0;
    v49 = 0u;
    sub_18025BD60(&v48);
    sub_18028ED80(&v52);
    sub_18025EA80(&v46);
    if ( *((_QWORD *)&v51 + 1) > 0xFu )
    {
      v40 = Block[0];
      if ( (unsigned __int64)(*((_QWORD *)&v51 + 1) + 1LL) >= 0x1000 )
      {
        v40 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v40 - 8) > 0x1F )
          goto LABEL_67;
      }
      j_j_free_0(v40);
    }
    v19 = v48;
    v20 = v49;
    *(_QWORD *)&v49 = 0;
    *((_QWORD *)&v49 + 1) = 15;
    LOBYTE(v48) = 0;
    v21 = &v48;
    goto LABEL_70;
  }
  if ( v16 < 8 )
    sub_18028EB10();
  sub_18025BD60(&v46);
  if ( *((_QWORD *)&v51 + 1) > 0xFu )
  {
    v18 = Block[0];
    if ( (unsigned __int64)(*((_QWORD *)&v51 + 1) + 1LL) >= 0x1000 )
    {
      v18 = *((void **)Block[0] - 1);
      if ( (unsigned __int64)((char *)Block[0] - (char *)v18 - 8) > 0x1F )
LABEL_67:
        invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    j_j_free_0(v18);
  }
  v19 = v46;
  v20 = v47;
  *(_QWORD *)&v47 = 0;
  *((_QWORD *)&v47 + 1) = 15;
  LOBYTE(v46) = 0;
  v21 = &v46;
LABEL_70:
  *(_OWORD *)Block = v19;
  v51 = v20;
  sub_18025EA80(v21);
  v41 = Block;
  if ( *((_QWORD *)&v51 + 1) > 0xFu )
    v41 = (void **)Block[0];
  v42 = sub_18008C090(v41, v51);
  v43 = v42;
  v48 = 0;
  v49 = 0u;
  do
    ++v17;
  while ( *(_BYTE *)(v42 + v17) != 0 );
  sub_18025BD60(&v48);
  sub_18008C160(v43);
  v44 = &v48;
  if ( *((_QWORD *)&v49 + 1) > 0xFu )
    v44 = (__int128 *)v48;
  lua_pushlstring(L, v44, v49);
  sub_18025EA80(&v48);
  sub_18025EA80(Block);
  return 1;
}

int sub_180337360(lua_State *L)
{
  unsigned __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  unsigned __int64 v5;
  unsigned __int8 v6;
  _QWORD *v7;
  unsigned __int64 v8;
  __int64 v9;
  __int64 v10;
  __int64 v11;
  __int64 v12;
  unsigned __int64 v13;
  unsigned __int64 v14;
  void *v15;
  unsigned __int64 v16;
  __int64 v17;
  unsigned __int8 v18;
  _QWORD *v19;
  void *v20;
  unsigned __int8 v21;
  unsigned __int8 v22;
  unsigned __int8 v23;
  unsigned __int8 v24;
  unsigned __int8 v25;
  unsigned __int8 v26;
  unsigned __int64 v27;
  unsigned __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  __int64 v32;
  int v33;
  __int64 v34;
  unsigned __int64 v35;
  __int64 v36;
  __int64 v37;
  __int64 v38;
  int v39;
  __int64 v40;
  __int64 v41;
  _OWORD *v42;
  _OWORD *v43;
  _OWORD *v44;
  unsigned __int16 v45;
  unsigned int v46;
  unsigned int v47;
  int v49;
  __int64 v50;
  unsigned __int64 v51;
  __int64 v52;
  __int64 v53;
  __int64 v54;
  int v55;
  __int64 v56;
  __int64 v57;
  _OWORD *v58;
  _OWORD *v59;
  int v60;
  __int64 v61;
  unsigned __int64 v62;
  __int64 v63;
  __int64 v64;
  __int64 v65;
  int v66;
  __int64 v67;
  __int64 v68;
  _OWORD *v69;
  _OWORD *v70;
  unsigned __int8 v71;
  _QWORD *v72;
  unsigned __int8 v73;
  unsigned __int8 v74;
  unsigned __int8 v75;
  unsigned __int8 v76;
  unsigned __int64 v77;
  unsigned __int64 v78;
  __int64 v79;
  __int64 v80;
  __int64 v81;
  int v82;
  __int64 v83;
  unsigned __int64 v84;
  __int64 v85;
  __int64 v86;
  __int64 v87;
  int v88;
  __int64 v89;
  __int64 v90;
  _OWORD *v91;
  _OWORD *v92;
  int v93;
  __int64 v94;
  unsigned __int64 v95;
  __int64 v96;
  __int64 v97;
  __int64 v98;
  int v99;
  __int64 v100;
  __int64 v101;
  _OWORD *v102;
  _OWORD *v103;
  int v104;
  __int64 v105;
  unsigned __int64 v106;
  __int64 v107;
  __int64 v108;
  __int64 v109;
  int v110;
  __int64 v111;
  __int64 v112;
  _OWORD *v113;
  _OWORD *v114;
  _BYTE *v115;
  void *v116;
  unsigned __int64 v117;
  unsigned __int64 v118;
  unsigned __int64 v119;
  unsigned __int64 v120;
  unsigned __int64 v121;
  unsigned __int64 v122;
  unsigned __int64 v123;
  unsigned __int64 v124;
  unsigned __int64 v125;
  unsigned __int64 v126;
  unsigned __int64 v127;
  unsigned __int64 v128;
  unsigned __int64 v129;
  unsigned __int64 v130;
  unsigned __int64 v131;
  unsigned __int64 v132;
  unsigned __int64 v133;
  unsigned __int64 v134;
  unsigned __int64 v135;
  unsigned __int64 v136;
  unsigned __int64 v137;
  unsigned __int64 v138;
  unsigned __int64 v139;
  unsigned __int64 v140;
  unsigned __int64 v141;
  _BYTE v142[24];
  unsigned __int64 v143;
  unsigned __int64 v144;
  _BYTE v145[16];
  char v146;

  v2 = **(_QWORD **)(*(_QWORD *)(L + 56) + 8LL);
  v3 = v2 >> 24;
  v115 = (_BYTE *)(v2 >> 24);
  v4 = v2 >> 16;
  v118 = v2 >> 16;
  v5 = v2 >> 8;
  v117 = v2 >> 8;
  v6 = v2;
  v7 = (_QWORD *)qword_18099F340;
  if ( qword_18099F340 == 0 )
  {
    v116 = operator new(0x4C0u);
    memset(v116, 0, 0x4C0u);
    memset(v116, 0, 0x4C0u);
    v7 = (_QWORD *)sub_180319940(v116);
    qword_18099F340 = (__int64)v7;
    v6 = v2;
    LOBYTE(v5) = v117;
    LOBYTE(v4) = v118;
    LOBYTE(v3) = (_BYTE)v115;
  }
  v8 = v7[50]
     & (0x100000001B3LL
      * (HIBYTE(v2)
       ^ (0x100000001B3LL
        * (BYTE6(v2)
         ^ (0x100000001B3LL
          * (BYTE5(v2)
           ^ (0x100000001B3LL
            * (BYTE4(v2)
             ^ (0x100000001B3LL
              * ((unsigned __int8)v3
               ^ (0x100000001B3LL
                * ((unsigned __int8)v4
                 ^ (0x100000001B3LL * ((unsigned __int8)v5 ^ (0x100000001B3LL * (v6 ^ 0xCBF29CE484222325uLL))))))))))))))));
  v9 = v7[47];
  v10 = *(_QWORD *)(v9 + 16 * v8 + 8);
  v11 = v7[45];
  v12 = 0;
  if ( v10 == v11 )
  {
LABEL_8:
    v10 = 0;
    goto LABEL_9;
  }
  if ( v2 != *(_QWORD *)(v10 + 16) )
  {
    while ( v10 != *(_QWORD *)(v9 + 16 * v8) )
    {
      v10 = *(_QWORD *)(v10 + 8);
      if ( v2 == *(_QWORD *)(v10 + 16) )
        goto LABEL_9;
    }
    goto LABEL_8;
  }
LABEL_9:
  if ( v10 == 0 || v10 == v11 )
    luaL_errorL(L, "Failed to get hookingcontext.");
  v143 = *(_QWORD *)(v10 + 24);
  v144 = *(_QWORD *)(v10 + 32);
  v146 = -1;
  v115 = v145;
  sub_18034A9E0(*(char *)(v10 + 56) + 1LL, &v115);
  v13 = v143;
  v137 = HIBYTE(v143);
  v116 = (void *)HIBYTE(v143);
  v136 = HIWORD(v143);
  v141 = HIWORD(v143);
  v135 = v143 >> 40;
  v140 = v143 >> 40;
  v134 = HIDWORD(v143);
  v139 = HIDWORD(v143);
  v133 = v143 >> 24;
  v138 = v143 >> 24;
  v132 = v143 >> 16;
  v14 = v143 >> 16;
  v131 = v143 >> 8;
  v15 = (void *)(v143 >> 8);
  v16 = v144;
  v123 = HIBYTE(v144);
  v130 = HIBYTE(v144);
  v122 = HIWORD(v144);
  v129 = HIWORD(v144);
  v121 = v144 >> 40;
  v128 = v144 >> 40;
  v120 = HIDWORD(v144);
  v127 = HIDWORD(v144);
  v119 = v144 >> 24;
  v126 = v144 >> 24;
  v117 = v144 >> 16;
  v125 = v144 >> 16;
  v118 = v144 >> 8;
  v124 = v144 >> 8;
  v17 = (__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4;
  v142[16] = -1;
  v115 = v142;
  sub_18034A9E0(v146 + 1LL, &v115);
  if ( (unsigned __int8)sub_180336D80(v142, L, (unsigned int)v17) != 0 )
  {
    if ( *(_BYTE *)(v16 + 3) != 0 )
    {
      if ( *(__int64 (__fastcall **)())(v16 + 24) == sub_180335590 )
      {
        v18 = v16;
        v19 = (_QWORD *)qword_18099F340;
        if ( qword_18099F340 != 0 )
        {
          v21 = v124;
          v22 = v125;
          v23 = v126;
          v24 = v127;
          v25 = v128;
          v26 = v129;
          v27 = v130;
        }
        else
        {
          v20 = operator new(0x4C0u);
          v116 = v20;
          memset(v20, 0, 0x4C0u);
          memset(v20, 0, 0x4C0u);
          v19 = (_QWORD *)sub_180319940(v20);
          qword_18099F340 = (__int64)v19;
          v18 = v16;
          v21 = v118;
          v22 = v117;
          v23 = v119;
          v24 = v120;
          v25 = v121;
          v26 = v122;
          v27 = v123;
        }
        v28 = v19[42]
            & (0x100000001B3LL
             * (v27
              ^ (0x100000001B3LL
               * (v26
                ^ (0x100000001B3LL
                 * (v25
                  ^ (0x100000001B3LL
                   * (v24
                    ^ (0x100000001B3LL
                     * (v23
                      ^ (0x100000001B3LL
                       * (v22 ^ (0x100000001B3LL * (v21 ^ (0x100000001B3LL * (v18 ^ 0xCBF29CE484222325uLL))))))))))))))));
        v29 = v19[39];
        v30 = *(_QWORD *)(v29 + 16 * v28 + 8);
        v31 = v19[37];
        if ( v30 != v31 )
        {
          if ( v16 == *(_QWORD *)(v30 + 16) )
          {
LABEL_21:
            v12 = v30;
          }
          else
          {
            while ( v30 != *(_QWORD *)(v29 + 16 * v28) )
            {
              v30 = *(_QWORD *)(v30 + 8);
              if ( v16 == *(_QWORD *)(v30 + 16) )
                goto LABEL_21;
            }
          }
        }
        if ( v12 != 0 && v12 != v31 )
        {
          v32 = sub_1803354D0(v12 + 24, L);
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v33 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v33 < 1 )
              v34 = (unsigned int)(v33 + 1);
            else
              v34 = (unsigned int)(2 * v33);
            luaD_growstack(L, v34, 0);
          }
          v35 = *(_QWORD *)(L + 96) + 16LL;
          v36 = *(_QWORD *)(L + 56);
          if ( *(_QWORD *)(v36 + 16) < v35 )
            *(_QWORD *)(v36 + 16) = v35;
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v37 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v37 + 48);
            *(_QWORD *)(v37 + 48) = L;
          }
          v38 = *(_QWORD *)(L + 96);
          *(_QWORD *)v38 = v32;
          *(_DWORD *)(v38 + 12) = 7;
          if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
          {
            v39 = *(_DWORD *)(L + 40) - (L + 40);
            if ( v39 < 1 )
              v40 = (unsigned int)(v39 + 1);
            else
              v40 = (unsigned int)(2 * v39);
            luaD_growstack(L, v40, 0);
          }
          *(_QWORD *)(L + 96) += 16LL;
          if ( (*(_BYTE *)L & 4) != 0 )
          {
            *(_BYTE *)L &= ~4u;
            v41 = *(_QWORD *)(L + 72);
            *(_QWORD *)(L + 8) = *(_QWORD *)(v41 + 48);
            *(_QWORD *)(v41 + 48) = L;
          }
          v42 = *(_OWORD **)(L + 88);
          v43 = *(_OWORD **)(L + 96);
          if ( v42 >= v43 )
            v42 = (_OWORD *)qword_180999D30;
          if ( v43 > v42 )
          {
            v44 = v43 - 1;
            do
              *v43-- = *v44--;
            while ( v43 > v42 );
          }
          goto LABEL_45;
        }
LABEL_171:
        luaL_errorL(L, "Failed to get wrapped orig.");
      }
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v49 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v49 < 1 )
          v50 = (unsigned int)(v49 + 1);
        else
          v50 = (unsigned int)(2 * v49);
        luaD_growstack(L, v50, 0);
      }
      v51 = *(_QWORD *)(L + 96) + 16LL;
      v52 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v52 + 16) < v51 )
        *(_QWORD *)(v52 + 16) = v51;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v53 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v53 + 48);
        *(_QWORD *)(v53 + 48) = L;
      }
      v54 = *(_QWORD *)(L + 96);
      *(_QWORD *)v54 = v16;
      *(_DWORD *)(v54 + 12) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v55 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v55 < 1 )
          v56 = (unsigned int)(v55 + 1);
        else
          v56 = (unsigned int)(2 * v55);
        luaD_growstack(L, v56, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v57 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v57 + 48);
        *(_QWORD *)(v57 + 48) = L;
      }
      v42 = *(_OWORD **)(L + 88);
      v58 = *(_OWORD **)(L + 96);
      if ( v42 >= v58 )
        v42 = (_OWORD *)qword_180999D30;
      if ( v58 > v42 )
      {
        v59 = v58 - 1;
        do
          *v58-- = *v59--;
        while ( v58 > v42 );
      }
    }
    else
    {
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v60 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v60 < 1 )
          v61 = (unsigned int)(v60 + 1);
        else
          v61 = (unsigned int)(2 * v60);
        luaD_growstack(L, v61, 0);
      }
      v62 = *(_QWORD *)(L + 96) + 16LL;
      v63 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v63 + 16) < v62 )
        *(_QWORD *)(v63 + 16) = v62;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v64 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v64 + 48);
        *(_QWORD *)(v64 + 48) = L;
      }
      v65 = *(_QWORD *)(L + 96);
      *(_QWORD *)v65 = v16;
      *(_DWORD *)(v65 + 12) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v66 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v66 < 1 )
          v67 = (unsigned int)(v66 + 1);
        else
          v67 = (unsigned int)(2 * v66);
        luaD_growstack(L, v67, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v68 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v68 + 48);
        *(_QWORD *)(v68 + 48) = L;
      }
      v42 = *(_OWORD **)(L + 88);
      v69 = *(_OWORD **)(L + 96);
      if ( v42 >= v69 )
        v42 = (_OWORD *)qword_180999D30;
      if ( v69 > v42 )
      {
        v70 = v69 - 1;
        do
          *v69-- = *v70--;
        while ( v69 > v42 );
      }
    }
  }
  else if ( *(_BYTE *)(v13 + 3) != 0 )
  {
    if ( *(__int64 (__fastcall **)())(v13 + 24) == sub_180335590 )
    {
      v71 = v13;
      v72 = (_QWORD *)qword_18099F340;
      if ( qword_18099F340 != 0 )
      {
        v73 = v138;
        v74 = v139;
        v75 = v140;
        v76 = v141;
        v77 = (unsigned __int64)v116;
      }
      else
      {
        v15 = operator new(0x4C0u);
        v116 = v15;
        memset(v15, 0, 0x4C0u);
        memset(v15, 0, 0x4C0u);
        v72 = (_QWORD *)sub_180319940(v15);
        qword_18099F340 = (__int64)v72;
        v71 = v13;
        LOBYTE(v15) = v131;
        LOBYTE(v14) = v132;
        v73 = v133;
        v74 = v134;
        v75 = v135;
        v76 = v136;
        v77 = v137;
      }
      v78 = v72[42]
          & (0x100000001B3LL
           * (v77
            ^ (0x100000001B3LL
             * (v76
              ^ (0x100000001B3LL
               * (v75
                ^ (0x100000001B3LL
                 * (v74
                  ^ (0x100000001B3LL
                   * (v73
                    ^ (0x100000001B3LL
                     * ((unsigned __int8)v14
                      ^ (0x100000001B3LL * ((unsigned __int8)v15 ^ (0x100000001B3LL * (v71 ^ 0xCBF29CE484222325uLL))))))))))))))));
      v79 = v72[39];
      v80 = *(_QWORD *)(v79 + 16 * v78 + 8);
      if ( v80 != v72[37] )
      {
        if ( v13 == *(_QWORD *)(v80 + 16) )
        {
LABEL_102:
          v12 = v80;
        }
        else
        {
          while ( v80 != *(_QWORD *)(v79 + 16 * v78) )
          {
            v80 = *(_QWORD *)(v80 + 8);
            if ( v13 == *(_QWORD *)(v80 + 16) )
              goto LABEL_102;
          }
        }
      }
      if ( v12 == 0 || v12 == v72[37] )
        goto LABEL_171;
      v81 = sub_1803354D0(v12 + 24, L);
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v82 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v82 < 1 )
          v83 = (unsigned int)(v82 + 1);
        else
          v83 = (unsigned int)(2 * v82);
        luaD_growstack(L, v83, 0);
      }
      v84 = *(_QWORD *)(L + 96) + 16LL;
      v85 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v85 + 16) < v84 )
        *(_QWORD *)(v85 + 16) = v84;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v86 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v86 + 48);
        *(_QWORD *)(v86 + 48) = L;
      }
      v87 = *(_QWORD *)(L + 96);
      *(_QWORD *)v87 = v81;
      *(_DWORD *)(v87 + 12) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v88 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v88 < 1 )
          v89 = (unsigned int)(v88 + 1);
        else
          v89 = (unsigned int)(2 * v88);
        luaD_growstack(L, v89, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v90 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v90 + 48);
        *(_QWORD *)(v90 + 48) = L;
      }
      v42 = *(_OWORD **)(L + 88);
      v91 = *(_OWORD **)(L + 96);
      if ( v42 >= v91 )
        v42 = (_OWORD *)qword_180999D30;
      if ( v91 > v42 )
      {
        v92 = v91 - 1;
        do
          *v91-- = *v92--;
        while ( v91 > v42 );
      }
    }
    else
    {
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v93 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v93 < 1 )
          v94 = (unsigned int)(v93 + 1);
        else
          v94 = (unsigned int)(2 * v93);
        luaD_growstack(L, v94, 0);
      }
      v95 = *(_QWORD *)(L + 96) + 16LL;
      v96 = *(_QWORD *)(L + 56);
      if ( *(_QWORD *)(v96 + 16) < v95 )
        *(_QWORD *)(v96 + 16) = v95;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v97 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v97 + 48);
        *(_QWORD *)(v97 + 48) = L;
      }
      v98 = *(_QWORD *)(L + 96);
      *(_QWORD *)v98 = v13;
      *(_DWORD *)(v98 + 12) = 7;
      if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
      {
        v99 = *(_DWORD *)(L + 40) - (L + 40);
        if ( v99 < 1 )
          v100 = (unsigned int)(v99 + 1);
        else
          v100 = (unsigned int)(2 * v99);
        luaD_growstack(L, v100, 0);
      }
      *(_QWORD *)(L + 96) += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        *(_BYTE *)L &= ~4u;
        v101 = *(_QWORD *)(L + 72);
        *(_QWORD *)(L + 8) = *(_QWORD *)(v101 + 48);
        *(_QWORD *)(v101 + 48) = L;
      }
      v42 = *(_OWORD **)(L + 88);
      v102 = *(_OWORD **)(L + 96);
      if ( v42 >= v102 )
        v42 = (_OWORD *)qword_180999D30;
      if ( v102 > v42 )
      {
        v103 = v102 - 1;
        do
          *v102-- = *v103--;
        while ( v102 > v42 );
      }
    }
  }
  else
  {
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v104 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v104 < 1 )
        v105 = (unsigned int)(v104 + 1);
      else
        v105 = (unsigned int)(2 * v104);
      luaD_growstack(L, v105, 0);
    }
    v106 = *(_QWORD *)(L + 96) + 16LL;
    v107 = *(_QWORD *)(L + 56);
    if ( *(_QWORD *)(v107 + 16) < v106 )
      *(_QWORD *)(v107 + 16) = v106;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v108 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v108 + 48);
      *(_QWORD *)(v108 + 48) = L;
    }
    v109 = *(_QWORD *)(L + 96);
    *(_QWORD *)v109 = v13;
    *(_DWORD *)(v109 + 12) = 7;
    if ( (__int64)(*(_QWORD *)(L + 64) - *(_QWORD *)(L + 96)) <= 16 )
    {
      v110 = *(_DWORD *)(L + 40) - (L + 40);
      if ( v110 < 1 )
        v111 = (unsigned int)(v110 + 1);
      else
        v111 = (unsigned int)(2 * v110);
      luaD_growstack(L, v111, 0);
    }
    *(_QWORD *)(L + 96) += 16LL;
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v112 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v112 + 48);
      *(_QWORD *)(v112 + 48) = L;
    }
    v42 = *(_OWORD **)(L + 88);
    v113 = *(_OWORD **)(L + 96);
    if ( v42 >= v113 )
      v42 = (_OWORD *)qword_180999D30;
    if ( v113 > v42 )
    {
      v114 = v113 - 1;
      do
        *v113-- = *v114--;
      while ( v113 > v42 );
    }
  }
LABEL_45:
  *v42 = *(_OWORD *)*(_QWORD *)(L + 96);
  v45 = *(_WORD *)(L + 24);
  if ( v45 < 0xC7u )
  {
    v46 = sub_1802B3F70(L, (unsigned int)v17, 0xFFFFFFFFLL, 0);
  }
  else
  {
    *(_WORD *)(L + 24) = v45 - 2;
    *(_WORD *)(L + 26) -= 2;
    v46 = sub_1802B3F70(L, (unsigned int)v17, 0xFFFFFFFFLL, 0);
    *(_WORD *)(L + 24) += 2;
    *(_WORD *)(L + 26) += 2;
  }
  v47 = v46;
  sub_180324860(v145);
  return v47;
}

