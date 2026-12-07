#include <lua.h>

int appendfile(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  bool v8;
  __int64 v9;
  const void *v10;
  const WCHAR *v11;
  HANDLE FileW;
  void *v13;
  __int64 v14;
  __int64 v16;
  __int64 (__fastcall ***v17)();
  DWORD nNumberOfBytesToWrite[4];
  _BYTE v19[32];
  DWORD NumberOfBytesWritten;
  LPCWSTR lpFileName[4];

  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) != 5 )
    tag_error(L, 2, 5);
  v3 = sub_180305CC0();
  sub_180388C30(v3, lpFileName, L);
  if ( (unsigned __int8)sub_180388F40(v4, lpFileName) == 0 )
    luaL_errorL(L, "blacklisted extension");
  v5 = sub_18032B270(lpFileName, v19);
  v6 = sub_18032DB00(&v16, v5, 3);
  *(_QWORD *)nNumberOfBytesToWrite = *(_QWORD *)v6;
  v7 = *(_DWORD *)(v6 + 8);
  LODWORD(v16) = v7;
  v17 = &off_18098CFD0;
  if ( nNumberOfBytesToWrite[0] != 0 )
  {
    v8 = nNumberOfBytesToWrite[0] == 1;
  }
  else
  {
    v8 = true;
    if ( v7 != 0 )
      sub_18032D150("exists", &v16, v5);
  }
  sub_180308750(v19);
  if ( v8 )
  {
    v9 = sub_18032B270(lpFileName, v19);
    v16 = 0;
    v17 = &off_18098CFD0;
    sub_18032DBF0(v9, &v16);
    if ( (_DWORD)v16 != 0 )
      sub_18032D150("create_directories", &v16, v9);
    sub_180308750(v19);
  }
  *(_QWORD *)nNumberOfBytesToWrite = 0;
  v10 = (const void *)lua_tolstring(L, 2, nNumberOfBytesToWrite);
  if ( v10 == nullptr )
    tag_error(L, 2, 5);
  v11 = (const WCHAR *)lpFileName;
  if ( lpFileName[3] > (LPCWSTR)7 )
    v11 = lpFileName[0];
  FileW = CreateFileW(v11, 0x40000000u, 0, nullptr, 4u, 0x8000080u, nullptr);
  v13 = FileW;
  if ( FileW == (HANDLE)-1LL )
  {
    v14 = -1;
  }
  else
  {
    SetFilePointer(FileW, 0, nullptr, 2u);
    WriteFile(v13, v10, nNumberOfBytesToWrite[0], &NumberOfBytesWritten, nullptr);
    v14 = (__int64)v13;
  }
  CloseHandle((HANDLE)v14);
  sub_180308750(lpFileName);
  return 0;
}

int appendfileasync(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  void *v6;
  void *v7;
  __int128 v8;
  __m128i v9;
  __int128 v10;
  __m128i v11;
  char *v12;
  _QWORD v14[4];
  __int128 v15;
  __m128i v16;
  __int128 v17;
  __m128i v18;
  _BYTE v19[56];
  char *v20;
  __int128 v21;
  __m128i v22;
  __int128 v23;
  __m128i v24;

  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) != 5 )
    tag_error(L, 2, 5);
  v3 = sub_180305CC0();
  sub_180388C30(v3, &v23, L);
  if ( (unsigned __int8)sub_180388F40(v4, &v23) == 0 )
    luaL_errorL(L, "blacklisted extension");
  v14[0] = 0;
  if ( lua_tolstring(L, 2, v14) == 0 )
    tag_error(L, 2, 5);
  v21 = 0;
  v22 = 0;
  sub_18025BD60(&v21);
  v5 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v6 = operator new(0x440u, 0x40u);
    v7 = v6;
    v14[0] = v6;
    if ( v6 != nullptr )
    {
      memset(v6, 0, 0x440u);
      memset(v7, 0, 0x440u);
      v5 = sub_180303020(v7);
    }
    else
    {
      v5 = 0;
    }
    qword_18099F2F8 = v5;
  }
  v14[0] = v19;
  v14[2] = L;
  v14[3] = v3;
  v8 = v23;
  v15 = v23;
  v9 = v24;
  v16 = v24;
  v24 = (__m128i)xmmword_18091A870;
  LOWORD(v23) = 0;
  v10 = v21;
  v17 = v21;
  v11 = v22;
  v18 = v22;
  v22 = (__m128i)xmmword_18091A890;
  LOBYTE(v21) = 0;
  v20 = nullptr;
  v12 = (char *)operator new(0x58u);
  *(_QWORD *)v12 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??appendfileasync_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  *((_QWORD *)v12 + 1) = L;
  *((_QWORD *)v12 + 2) = v3;
  *(_OWORD *)(v12 + 24) = v8;
  *(__m128i *)(v12 + 40) = v9;
  v16 = (__m128i)xmmword_18091A870;
  LOWORD(v15) = 0;
  *(_OWORD *)(v12 + 56) = v10;
  *(__m128i *)(v12 + 72) = v11;
  v18 = (__m128i)xmmword_18091A890;
  LOBYTE(v17) = 0;
  v20 = v12;
  sub_1803B8AA0(v5, L, v19);
  sub_18025EA80(&v17);
  sub_180308750(&v15);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
  *(_BYTE *)(L + 3) = 1;
  sub_18025EA80(&v21);
  sub_180308750(&v23);
  return 0xFFFFFFFFLL;
}

int delfile(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  int v5;
  _QWORD *v6;
  unsigned __int64 v7;
  _BYTE v9[16];
  _QWORD v10[4];

  v2 = sub_180305CC0();
  sub_180388C30(v2, v10, L);
  v3 = sub_18032DB00(v9, v10, 3);
  v4 = *(unsigned int *)(v3 + 8);
  v5 = *(_QWORD *)v3;
  if ( (_DWORD)v4 != 0 && ((v5 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v4, v10);
  if ( v5 == 3 )
    luaL_errorL(L, "cant delete a directiory");
  v6 = v10;
  if ( v10[3] > 7u )
    v6 = (_QWORD *)v10[0];
  v7 = sub_18067B9B8(v6);
  if ( HIDWORD(v7) != 0 )
    sub_18032D080("remove", HIDWORD(v7), v10);
  sub_180308750(v10);
  return 0;
}

int delfolder(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  _QWORD *v5;
  __int64 v6;
  __int64 v8;
  __int64 (__fastcall ***v9)();
  __int64 v10;
  _QWORD v11[4];

  v2 = sub_180305CC0();
  sub_180388C30(v2, v11, L);
  v3 = sub_18032DB00(&v8, v11, 3);
  v10 = *(_QWORD *)v3;
  v4 = *(unsigned int *)(v3 + 8);
  if ( (_DWORD)v4 != 0 && (((_DWORD)v10 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v4, v11);
  if ( (_DWORD)v10 != 3 )
    luaL_errorL(L, "cant delete a file");
  v8 = 0;
  v9 = &off_18098CFD0;
  v5 = v11;
  if ( v11[3] > 7u )
    v5 = (_QWORD *)v11[0];
  v6 = sub_18067B9B8(v5);
  v10 = (unsigned __int8)v6;
  LODWORD(v8) = HIDWORD(v6);
  v9 = &off_18098CFD0;
  if ( HIDWORD(v6) == 145 )
    sub_18032DE30(v11, &v8, &v10);
  if ( (_DWORD)v8 != 0 )
    sub_18032D150("remove_all", &v8, v11);
  sub_180308750(v11);
  return 0;
}

int dofile(lua_State *L)
{
  int v2;
  __int64 v3;
  __int64 v4;
  int v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _OWORD *v9;
  unsigned __int64 v10;
  _OWORD *i;
  char *v12;
  char *v13;
  char *v14;
  char *v15;
  char *v16;
  __int16 v17;
  __int128 *v18;
  __int64 v19;
  __int128 *v20;
  unsigned __int64 v21;
  __int64 v22;
  __int64 v23;
  _OWORD *v24;
  unsigned __int64 v25;
  _OWORD *v26;
  int v27;
  _OWORD *v28;
  _DWORD *v29;
  __int64 v30;
  __int64 v31;
  void *v32;
  __int64 v33;
  _QWORD *v34;
  __int64 v35;
  __int64 v36;
  __int64 v37;
  unsigned __int64 v38;
  __int64 v39;
  char v41[16];
  _QWORD v42[2];
  __int64 v43;
  __int128 v44;
  __int64 v45;
  unsigned __int64 v46;
  _BYTE v47[32];
  _QWORD v48[4];
  __int128 v49;
  __int128 v50;
  _DWORD v51[4];
  __int64 v52;
  unsigned __int64 v53;
  _BYTE v54[32];

  v2 = 0;
  v3 = sub_180305CC0();
  sub_180388C30(v3, v48, L);
  v4 = sub_18032DB00(v42, v48, 3);
  v43 = *(_QWORD *)v4;
  v5 = *(_DWORD *)(v4 + 8);
  LODWORD(v42[0]) = v5;
  v42[1] = &off_18098CFD0;
  if ( (_DWORD)v43 == 0 )
  {
    if ( v5 != 0 )
      sub_18032D150("exists", v42, v48);
LABEL_57:
    luaL_errorL(L, "file does not exist");
  }
  if ( (_DWORD)v43 == 1 )
    goto LABEL_57;
  v6 = sub_18032DB00(v42, v48, 3);
  v43 = *(_QWORD *)v6;
  v8 = *(unsigned int *)(v6 + 8);
  if ( (_DWORD)v8 != 0 && (((_DWORD)v43 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v8, v48);
  if ( (_DWORD)v43 != 2 )
    goto LABEL_57;
  sub_180389250(2, v54, v7, v48);
  v9 = (_OWORD *)L[11];
  v10 = L[12];
  if ( (unsigned __int64)v9 >= v10 )
    v9 = (_OWORD *)qword_180999D30;
  for ( i = v9 + 1; (unsigned __int64)i < v10; v10 = L[12] )
    *v9++ = *i++;
  L[12] = v10 - 16;
  if ( qword_18099F360 == 0 )
    qword_18099F360 = (__int64)operator new(1u);
  sub_180302E70(v9, v51, v54);
  v12 = (char *)v48;
  if ( v48[3] > 7u )
    v12 = (char *)v48[0];
  v13 = &v12[2 * v48[2]];
  v14 = v13;
  v15 = (char *)sub_1803042A0(v12, v13);
  if ( v15 != v13 )
  {
    do
    {
      if ( *(_WORD *)v15 != 92 && *(_WORD *)v15 != 47 )
        break;
      v15 += 2;
    }
    while ( v15 != v13 );
    if ( v15 != v13 )
    {
      do
      {
        v16 = v14 - 2;
        v17 = *((_WORD *)v14 - 1);
        if ( v17 == 92 )
          break;
        if ( v17 == 47 )
          break;
        v14 -= 2;
      }
      while ( v15 != v16 );
    }
  }
  v44 = 0;
  v45 = 0;
  v46 = 0;
  sub_1803325C0(&v44, v14, (v13 - v14) >> 1);
  v18 = &v44;
  if ( v46 > 7 )
    v18 = (__int128 *)v44;
  v42[0] = v18;
  v42[1] = v45;
  sub_1803324D0(v47, v42, v41);
  v19 = sub_180314E10(v47, 0, "@", 1);
  v49 = 0;
  v50 = 0u;
  v49 = *(_OWORD *)v19;
  v50 = *(_OWORD *)(v19 + 16);
  *(_QWORD *)(v19 + 16) = 0;
  *(_QWORD *)(v19 + 24) = 15;
  *(_BYTE *)v19 = 0;
  sub_18025EA80(v47);
  sub_180308750(&v44);
  v20 = &v49;
  if ( *((_QWORD *)&v50 + 1) > 0xFu )
    LODWORD(v20) = v49;
  v21 = L[11] + 16LL;
  v22 = qword_180999D30;
  if ( v21 >= L[12] )
    v21 = qword_180999D30;
  if ( v21 != qword_180999D30 && *(int *)(v21 + 12) > 0 )
  {
    v23 = lua_tolstring(L, 2, 0);
    LODWORD(v20) = v23;
    if ( v23 == 0 )
      tag_error(L, 2, 5);
    v22 = qword_180999D30;
  }
  v24 = (_OWORD *)(L[11] + 16LL);
  v25 = L[12];
  v26 = v24;
  if ( (unsigned __int64)v24 >= v25 )
    v26 = (_OWORD *)v22;
  if ( v26 != (_OWORD *)v22 )
  {
    v27 = *((_DWORD *)v26 + 3);
    if ( v27 == 5 || v27 == 3 )
    {
      if ( (unsigned __int64)v24 >= v25 )
        v24 = (_OWORD *)v22;
      v28 = v24 + 1;
      if ( (unsigned __int64)(v24 + 1) < v25 )
      {
        do
          *v24++ = *v28++;
        while ( (unsigned __int64)v28 < L[12] );
      }
      L[12] -= 16LL;
    }
  }
  v29 = v51;
  if ( v53 > 0xF )
    LODWORD(v29) = v51[0];
  if ( (unsigned int)sub_1802D75A0((_DWORD)L, (_DWORD)v20, (_DWORD)v29, v52, 0) != 0 )
    lua_error(L);
  v30 = L[12] - 16LL;
  if ( v30 == qword_180999D30 )
    v30 = 0;
  v31 = *(_QWORD *)v30;
  if ( *(_QWORD *)(*(_QWORD *)v30 + 24LL) != 0 )
  {
    v32 = (void *)qword_18099F358;
    if ( qword_18099F358 == 0 )
    {
      v32 = operator new(1u);
      qword_18099F358 = (__int64)v32;
    }
    v33 = *(_QWORD *)(v31 + 24);
    *(_QWORD *)(v33 + 24) = (unsigned __int64)&unk_180982778 ^ (v33 + 24);
    v34 = *(_QWORD **)(v33 + 72);
    if ( *(int *)(v33 + 164) > 0 )
    {
      do
      {
        sub_1803B68C0(v32, *v34);
        ++v2;
        v34 = (_QWORD *)(v35 + 8);
      }
      while ( v2 < *(_DWORD *)(v36 + 164) );
    }
  }
  sub_1802C1410(L, L[12] - 16LL, 0xFFFFFFFFLL, 0);
  v37 = L[7];
  v38 = L[12];
  if ( v38 >= *(_QWORD *)(v37 + 16) )
    *(_QWORD *)(v37 + 16) = v38;
  v39 = (__int64)(L[12] - L[11]) >> 4;
  sub_18025EA80(&v49);
  sub_18025EA80(v51);
  sub_18025EA80(v54);
  sub_180308750(v48);
  return (unsigned int)v39;
}

int dofileasync(lua_State *L)
{
  __int64 v2;
  _OWORD *v3;
  unsigned __int64 v4;
  _OWORD *i;
  __int128 *v6;
  _WORD *v7;
  _WORD *v8;
  _WORD *v9;
  _WORD *v10;
  __int16 v11;
  __int128 *v12;
  __int64 v13;
  __int128 *v14;
  unsigned __int64 v15;
  __int64 v16;
  _OWORD *v17;
  unsigned __int64 v18;
  int v19;
  _OWORD *j;
  __int64 v21;
  void *v22;
  void *v23;
  __int128 v24;
  __m128i v25;
  char *v26;
  char v28[16];
  _QWORD v29[2];
  __int128 v30;
  __int64 v31;
  unsigned __int64 v32;
  __int64 v33;
  _QWORD v34[3];
  __m128i v35;
  __int128 *v36;
  _BYTE v37[32];
  _BYTE v38[56];
  char *v39;
  __int128 v40;
  __m128i v41;
  __int128 v42;
  __m128i v43;

  v2 = sub_180305CC0();
  v3 = *(_OWORD **)(L + 88);
  v4 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v3 >= v4 )
    v3 = (_OWORD *)qword_180999D30;
  for ( i = v3 + 1; (unsigned __int64)i < v4; v4 = *(_QWORD *)(L + 96) )
    *v3++ = *i++;
  *(_QWORD *)(L + 96) = v4 - 16;
  sub_180388C30(v2, &v40, L);
  v6 = &v40;
  if ( v41.m128i_i64[1] > 7uLL )
    v6 = (__int128 *)v40;
  v7 = (_WORD *)v6 + v41.m128i_i64[0];
  v8 = v7;
  v9 = (_WORD *)sub_1803042A0(v6, v7);
  if ( v9 != v7 )
  {
    do
    {
      if ( *v9 != 92 && *v9 != 47 )
        break;
      ++v9;
    }
    while ( v9 != v7 );
    if ( v9 != v7 )
    {
      do
      {
        v10 = v8 - 1;
        v11 = *(v8 - 1);
        if ( v11 == 92 )
          break;
        if ( v11 == 47 )
          break;
        --v8;
      }
      while ( v9 != v10 );
    }
  }
  v30 = 0;
  v31 = 0;
  v32 = 0;
  sub_1803325C0(&v30, v8, v7 - v8);
  v12 = &v30;
  if ( v32 > 7 )
    v12 = (__int128 *)v30;
  v29[0] = v12;
  v29[1] = v31;
  sub_1803324D0(v37, v29, v28);
  v13 = sub_180314E10(v37, 0, "@", 1);
  v42 = 0;
  v43 = 0;
  v42 = *(_OWORD *)v13;
  v43 = *(__m128i *)(v13 + 16);
  *(_BYTE *)v13 = 0;
  *(_QWORD *)(v13 + 16) = 0;
  *(_QWORD *)(v13 + 24) = 15;
  sub_18025EA80(v37);
  sub_180308750(&v30);
  v14 = &v42;
  if ( v43.m128i_i64[1] > 0xFuLL )
    v14 = (__int128 *)v42;
  v15 = *(_QWORD *)(L + 88) + 16LL;
  v16 = qword_180999D30;
  if ( v15 < *(_QWORD *)(L + 96) && v15 != qword_180999D30 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
  {
    v14 = (__int128 *)lua_tolstring(L, 2, 0);
    if ( v14 == nullptr )
      tag_error(L, 2, 5);
    v16 = qword_180999D30;
  }
  v17 = (_OWORD *)(*(_QWORD *)(L + 88) + 16LL);
  v18 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v17 < v18 && v17 != (_OWORD *)v16 )
  {
    v19 = *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL);
    if ( v19 == 5 || v19 == 3 )
    {
      for ( j = (_OWORD *)(*(_QWORD *)(L + 88) + 32LL); (unsigned __int64)j < v18; v18 = *(_QWORD *)(L + 96) )
        *v17++ = *j++;
      *(_QWORD *)(L + 96) = v18 - 16;
    }
  }
  v21 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v22 = operator new(0x440u, 0x40u);
    v23 = v22;
    v29[0] = v22;
    if ( v22 != nullptr )
    {
      memset(v22, 0, 0x440u);
      memset(v23, 0, 0x440u);
      v21 = sub_180303020(v23);
    }
    else
    {
      v21 = 0;
    }
    qword_18099F2F8 = v21;
  }
  v29[0] = v38;
  v33 = L;
  v34[0] = v2;
  v24 = v40;
  *(_OWORD *)&v34[1] = v40;
  v25 = v41;
  v35 = v41;
  v41 = (__m128i)xmmword_18091A870;
  LOWORD(v40) = 0;
  v36 = v14;
  v39 = nullptr;
  v26 = (char *)operator new(0x40u);
  *(_QWORD *)v26 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??dofileasync_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  *((_QWORD *)v26 + 1) = L;
  *((_QWORD *)v26 + 2) = v2;
  *(_OWORD *)(v26 + 24) = v24;
  *(__m128i *)(v26 + 40) = v25;
  v35 = (__m128i)xmmword_18091A870;
  LOWORD(v34[1]) = 0;
  *((_QWORD *)v26 + 7) = v14;
  v39 = v26;
  sub_1803B8AA0(v21, L, v38);
  sub_180308750(&v34[1]);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) + 16LL;
  *(_BYTE *)(L + 3) = 1;
  sub_18025EA80(&v42);
  sub_180308750(&v40);
  return 0xFFFFFFFFLL;
}

int getsynasset(lua_State *L)
{
  __int64 v2;
  char *v3;
  char *v4;
  char *v5;
  char *v6;
  char *v7;
  __int16 v8;
  const char *v9;
  unsigned int v10;
  __int128 *p_Src;
  __int64 v12;
  unsigned int v13;
  unsigned __int64 i;
  __int64 v15;
  __int128 *v16;
  unsigned __int64 v17;
  __int128 *v18;
  _WORD *v19;
  void *v20;
  __int64 v21;
  __int64 v22;
  const char *v23;
  __int64 v24;
  __int64 v25;
  __int64 v26;
  const WCHAR *v27;
  int v28;
  unsigned int v29;
  __int64 v30;
  bool v31;
  int v32;
  LPCWSTR *v33;
  __int64 v34;
  const char *v35;
  char v37[4];
  int v38;
  __int64 v39;
  __int128 Src;
  unsigned __int64 v41;
  unsigned __int64 v42;
  __int128 v43;
  __int64 v44;
  unsigned __int64 v45;
  _BYTE v46[32];
  _BYTE v47[32];
  _BYTE v48[40];
  const char *v49;
  __int64 v50;
  __int128 v51;
  __int128 v52;
  LPCWSTR lpFileName[3];
  unsigned __int64 v54;
  _QWORD v55[3];
  unsigned __int64 v56;
  _QWORD v57[4];
  _BYTE v58[32];

  v38 = 0;
  v2 = sub_180305CC0();
  sub_180388C30(v2, v57, L);
  v3 = (char *)v57;
  if ( v57[3] > 7u )
    v3 = (char *)v57[0];
  v4 = &v3[2 * v57[2]];
  v5 = v4;
  v6 = (char *)sub_1803042A0(v3, v4);
  if ( v6 != v4 )
  {
    do
    {
      if ( *(_WORD *)v6 != 92 && *(_WORD *)v6 != 47 )
        break;
      v6 += 2;
    }
    while ( v6 != v4 );
    if ( v6 != v4 )
    {
      do
      {
        v7 = v5 - 2;
        v8 = *((_WORD *)v5 - 1);
        if ( v8 == 92 )
          break;
        if ( v8 == 47 )
          break;
        v5 -= 2;
      }
      while ( v6 != v7 );
    }
  }
  v43 = 0;
  v44 = 0;
  v45 = 0;
  sub_1803325C0(&v43, v5, (v4 - v5) >> 1);
  v9 = (const char *)&v43;
  if ( v45 > 7 )
    v9 = (const char *)v43;
  v49 = v9;
  v50 = v44;
  sub_1803324D0(v55, &v49, v37);
  sub_180308750(&v43);
  if ( dword_18099FE50 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex)
                                   + 176LL) )
  {
    Init_thread_header(&dword_18099FE50);
    if ( dword_18099FE50 == -1 )
    {
      sub_18067AD2C();
      v49 = "textures";
      v50 = 8;
      sub_180304140(v46);
      sub_18067AD2C();
      v49 = "content";
      v50 = 7;
      sub_180304140(v47);
      Src = 0;
      v41 = 0;
      v42 = 7;
      LOWORD(Src) = 0;
      v38 = 6047;
      sub_18030B370(&Src, 0);
      do
      {
        v10 = v41;
        p_Src = &Src;
        if ( v42 > 7 )
          p_Src = (__int128 *)Src;
        v12 = sub_18067B4D8((unsigned int)v41, p_Src);
        v13 = v12;
        v39 = v12;
        i = v41;
        v15 = (unsigned int)v12;
        if ( (unsigned int)v12 > v41 )
        {
          v17 = (unsigned int)v12 - v41;
          if ( v17 > v42 - v41 )
          {
            sub_18030B370(&Src, 0);
          }
          else
          {
            v41 = (unsigned int)v12;
            v18 = &Src;
            if ( v42 > 7 )
              v18 = (__int128 *)Src;
            v19 = (_WORD *)v18 + i;
            if ( v17 != 0 )
            {
              for ( i = (unsigned int)v12 - i; i != 0; --i )
                *v19++ = 0;
            }
            *((_WORD *)v18 + (unsigned int)v12) = 0;
          }
        }
        else
        {
          v41 = (unsigned int)v12;
          v16 = &Src;
          if ( v42 > 7 )
            v16 = (__int128 *)Src;
          *((_WORD *)v16 + v15) = 0;
        }
      }
      while ( v13 >= v10 );
      LODWORD(v49) = HIDWORD(v39);
      v50 = (__int64)&off_18098CFD0;
      v38 = 3999;
      if ( HIDWORD(v39) != 0 )
        sub_18032D0F0(i, &v49);
      v20 = (void *)sub_1803045E0(&v51, &Src, v47);
      v21 = sub_1803045E0(v48, v20, v46);
      sub_18032B420(v21, &unk_18099FE58);
      sub_180308750(v48);
      sub_180308750(&v51);
      sub_180308750(&Src);
      sub_180308750(v47);
      sub_180308750(v46);
      atexit(sub_180716A20);
      Init_thread_footer(&dword_18099FE50);
    }
  }
  v22 = v55[2];
  v23 = (const char *)v55;
  if ( v56 > 0xF )
    v23 = (const char *)v55[0];
  sub_18067AD2C();
  v49 = v23;
  v50 = v22;
  sub_180304140(v46);
  sub_1803045E0(v58, &unk_18099FE58, v46);
  sub_180308750(v46);
  v24 = sub_18032B270(v58, &v51);
  v49 = nullptr;
  v50 = (__int64)&off_18098CFD0;
  sub_18032DBF0(v24, &v49);
  if ( (_DWORD)v49 != 0 )
    sub_18032D150("create_directories", &v49, v24);
  sub_180308750(&v51);
  v25 = sub_18032DB00(&v49, v58, 3);
  v39 = *(_QWORD *)v25;
  v26 = *(unsigned int *)(v25 + 8);
  if ( (_DWORD)v26 != 0 && (((_DWORD)v39 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v26, v58);
  if ( (_DWORD)v39 != 2 )
  {
    v49 = nullptr;
    v50 = (__int64)&off_18098CFD0;
    v51 = 0;
    v52 = 0;
    sub_180304780(lpFileName, v57);
    LODWORD(v49) = 0;
    v50 = (__int64)&off_18098CFD0;
    v27 = (const WCHAR *)lpFileName;
    if ( v54 > 7 )
      v27 = lpFileName[0];
    v28 = 62;
    v29 = sub_18067B56C(v27);
    if ( v29 == 0 )
    {
      if ( (v52 & 0x400) != 0 )
        v28 = 6;
      HIDWORD(v52) = v28;
      goto LABEL_55;
    }
    HIDWORD(v52) = 0;
    if ( v29 > 0x40 )
    {
      if ( v29 != 123 )
      {
        v31 = v29 == 267;
LABEL_53:
        if ( !v31 )
        {
          LODWORD(v49) = v29;
          v50 = (__int64)&off_18098CFD0;
        }
      }
    }
    else if ( v29 != 64 && v29 != 2 && v29 != 3 )
    {
      v31 = v29 == 53;
      goto LABEL_53;
    }
LABEL_55:
    v32 = (int)v49;
    if ( (_DWORD)v49 != 0 )
    {
      lpFileName[2] = nullptr;
      v33 = lpFileName;
      if ( v54 > 7 )
        v33 = (LPCWSTR *)lpFileName[0];
      *(_WORD *)v33 = 0;
      v32 = (int)v49;
    }
    if ( v32 == 0 )
      sub_18032E030(&v51, v58, v30, &v49);
    sub_180308750(lpFileName);
    if ( (_DWORD)v49 != 0 )
      sub_18032D1B0(v34, &v49, v57, v58);
  }
  v35 = (const char *)v55;
  if ( v56 > 0xF )
    v35 = (const char *)v55[0];
  lua_pushfstringL(L, "rbxasset:
  sub_180308750(v58);
  sub_18025EA80(v55);
  sub_180308750(v57);
  return 1;
}

int isfile(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  int v6;
  _DWORD *v7;
  _BYTE v9[16];
  _BYTE v10[40];

  v2 = sub_180305CC0();
  v3 = sub_180388C30(v2, v10, L);
  v4 = sub_18032DB00(v9, v3, 3);
  v5 = *(unsigned int *)(v4 + 8);
  v6 = *(_QWORD *)v4;
  if ( (_DWORD)v5 != 0 && ((v6 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v5, v3);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v7 = *(_DWORD **)(L + 96);
  *v7 = v6 == 2;
  v7[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  sub_180308750(v10);
  return 1;
}

int isfolder(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  int v6;
  _DWORD *v7;
  _BYTE v9[16];
  _BYTE v10[40];

  v2 = sub_180305CC0();
  v3 = sub_180388C30(v2, v10, L);
  v4 = sub_18032DB00(v9, v3, 3);
  v5 = *(unsigned int *)(v4 + 8);
  v6 = *(_QWORD *)v4;
  if ( (_DWORD)v5 != 0 && ((v6 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v5, v3);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v7 = *(_DWORD **)(L + 96);
  *v7 = v6 == 3;
  v7[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  sub_180308750(v10);
  return 1;
}

int listfiles(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  __int64 v4;
  unsigned int v5;
  volatile signed __int32 *v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  _QWORD *v10;
  char *v11;
  __int64 v12;
  unsigned __int64 v13;
  _WORD *v14;
  unsigned __int64 i;
  char *v16;
  _QWORD *v17;
  unsigned __int64 v18;
  char *v19;
  __int16 *v20;
  __int16 *v21;
  signed __int64 v22;
  __int16 v23;
  _QWORD *v24;
  _QWORD *v25;
  __int64 v26;
  __int64 v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  _BYTE *v31;
  __int64 v32;
  unsigned int v33;
  __int64 v34;
  volatile signed __int32 *v35;
  _BYTE v37[4];
  int v38;
  _QWORD v39[2];
  __m128i v40;
  __m128i v41[2];
  _QWORD v42[4];
  _QWORD v43[2];
  _QWORD Src[2];
  unsigned __int64 v45;
  unsigned __int64 v46;
  _QWORD v47[2];
  unsigned __int64 v48;
  unsigned __int64 v49;
  _QWORD v50[4];
  _BYTE v51[32];

  v2 = sub_180305CC0();
  sub_180388C30(v2, v51, L);
  lua_createtable(L, 0, 0);
  v3 = sub_18032DB00(&v40, v51, 3);
  v39[0] = *(_QWORD *)v3;
  v4 = *(unsigned int *)(v3 + 8);
  if ( (_DWORD)v4 != 0 && ((LODWORD(v39[0]) - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v4, v51);
  if ( LODWORD(v39[0]) == 3 )
  {
    v5 = 1;
    v38 = 1;
    v41[0] = 0;
    sub_1803320A0(v41, v51);
    v40 = 0;
    v6 = (volatile signed __int32 *)v41[0].m128i_i64[1];
    if ( v41[0].m128i_i64[1] != 0 )
      _InterlockedIncrement((volatile signed __int32 *)(v41[0].m128i_i64[1] + 8));
    v7 = v41[0].m128i_i64[0];
    v40 = v41[0];
    if ( v6 != nullptr )
      _InterlockedIncrement(v6 + 2);
    v41[1] = 0;
    if ( v6 != nullptr && _InterlockedExchangeAdd(v6 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v6)(v6);
      if ( _InterlockedExchangeAdd(v6 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v6 + 8LL))(v6);
    }
    if ( v7 != 0 )
    {
      v8 = v2 + 32;
      v9 = v40.m128i_i64[0];
      while ( 1 )
      {
        sub_18032BAC0(v9 + 32, v47, v8);
        v10 = v47;
        if ( v49 > 7 )
          v10 = (_QWORD *)v47[0];
        v39[0] = v10;
        v39[1] = v48;
        sub_1803324D0(v42, v39, v37);
        v11 = (char *)v42;
        if ( v42[3] > 0xFu )
          v11 = (char *)v42[0];
        if ( v42[2] < 2u )
          break;
        v12 = sub_18067A7D0(v11, v11 + 2, "..", 2);
        if ( (char *)v12 == v11 + 2 )
        {
          sub_18025EA80(v42);
LABEL_24:
          v5 = v38;
LABEL_25:
          *(_OWORD *)Src = 0;
          v45 = 0;
          v46 = 7;
          LOWORD(Src[0]) = 0;
          v13 = v48;
          if ( v48 != 0 )
          {
            if ( v48 > 7 )
            {
              sub_18030B370(Src, 0);
            }
            else
            {
              v45 = v48;
              v14 = Src;
              for ( i = v48; i != 0; --i )
                *v14++ = 0;
              *((_WORD *)Src + v13) = 0;
            }
          }
          else
          {
            v45 = 0;
            LOWORD(Src[0]) = 0;
          }
          v16 = (char *)Src;
          v17 = (_QWORD *)Src[0];
          v18 = v46;
          if ( v46 > 7 )
            v16 = (char *)Src[0];
          v19 = (char *)v47;
          if ( v49 > 7 )
            v19 = (char *)v47[0];
          v20 = (__int16 *)v47;
          if ( v49 > 7 )
            v20 = (__int16 *)v47[0];
          v21 = (__int16 *)&v19[2 * v48];
          if ( v20 != v21 )
          {
            v22 = v16 - (char *)v20;
            do
            {
              v23 = *v20;
              if ( *v20 == 92 )
                v23 = 47;
              *(__int16 *)((char *)v20++ + v22) = v23;
            }
            while ( v20 != v21 );
            v18 = v46;
            v17 = (_QWORD *)Src[0];
          }
          v24 = Src;
          if ( v18 > 7 )
            v24 = v17;
          v43[0] = v24;
          v43[1] = v45;
          sub_1803324D0(v50, v43, v37);
          sub_180308750(Src);
          v25 = v50;
          if ( v50[3] > 0xFu )
            v25 = (_QWORD *)v50[0];
          lua_pushlstring(L, v25, v50[2]);
          v26 = v5++;
          v38 = v5;
          v27 = *(_QWORD *)(L + 96);
          v28 = *(_QWORD *)(v27 - 32);
          if ( *(_BYTE *)(v28 + 4) != 0 )
            sub_1802C0D00(L);
          *(_OWORD *)sub_1802CED20(L, v28, v26) = *(_OWORD *)(v27 - 16);
          v29 = *(_QWORD *)(L + 96);
          if ( *(int *)(v29 - 4) >= 5 )
          {
            v30 = *(_QWORD *)(v27 - 32);
            if ( (*(_BYTE *)v30 & 4) != 0 )
            {
              v31 = *(_BYTE **)(v29 - 16);
              if ( (*v31 & 3) != 0 )
              {
                v32 = *(_QWORD *)(L + 72);
                if ( *(_BYTE *)(v32 + 70) == 2 )
                {
                  sub_1802C2780(v32, v31);
                }
                else
                {
                  *(_BYTE *)v30 &= ~4u;
                  *(_QWORD *)(v30 + 40) = *(_QWORD *)(v32 + 48);
                  *(_QWORD *)(v32 + 48) = v30;
                }
              }
            }
          }
          *(_QWORD *)(L + 96) -= 16LL;
          sub_18025EA80(v50);
          goto LABEL_57;
        }
        sub_18025EA80(v42);
        if ( (char *)v12 != v11 )
          goto LABEL_24;
        v5 = v38;
LABEL_57:
        sub_180308750(v47);
        v33 = sub_18032D380(&v40);
        if ( v33 != 0 )
          sub_18032CF90(v34, v33);
        v9 = v40.m128i_i64[0];
        if ( v40.m128i_i64[0] == 0 )
          goto LABEL_59;
      }
      sub_18025EA80(v42);
      goto LABEL_25;
    }
LABEL_59:
    v35 = (volatile signed __int32 *)v40.m128i_i64[1];
    if ( v40.m128i_i64[1] != 0
      && _InterlockedExchangeAdd((volatile signed __int32 *)(v40.m128i_i64[1] + 8), 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v35)(v35);
      if ( _InterlockedExchangeAdd(v35 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v35 + 8LL))(v35);
    }
    if ( v6 != nullptr && _InterlockedExchangeAdd(v6 + 2, 0xFFFFFFFF) == 1 )
    {
      (**(void (***)(volatile signed __int32 *))v6)(v6);
      if ( _InterlockedExchangeAdd(v6 + 3, 0xFFFFFFFF) == 1 )
        (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v6 + 8LL))(v6);
    }
  }
  sub_180308750(v51);
  return 1;
}

int loadfile(lua_State *L)
{
  int v2;
  __int64 v3;
  __int64 v4;
  int v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  __int64 v9;
  char *v10;
  char *v11;
  char *v12;
  char *v13;
  char *v14;
  __int16 v15;
  __int128 *v16;
  __int64 v17;
  __int128 *v18;
  unsigned __int64 v19;
  __int64 v20;
  _DWORD *v21;
  __int64 v22;
  __int64 v23;
  __int64 v25;
  __int64 v26;
  void *v27;
  __int64 v28;
  _QWORD *v29;
  __int64 v30;
  __int64 v31;
  char v32[8];
  __int64 v33[3];
  _QWORD v34[2];
  __int128 v35;
  __int64 v36;
  unsigned __int64 v37;
  _BYTE v38[32];
  _QWORD v39[4];
  __int128 v40;
  __int128 v41;
  _DWORD v42[4];
  __int64 v43;
  unsigned __int64 v44;
  _BYTE v45[32];

  v2 = 0;
  v3 = sub_180305CC0();
  sub_180388C30(v3, v39, L);
  v4 = sub_18032DB00(v34, v39, 3);
  v33[0] = *(_QWORD *)v4;
  v5 = *(_DWORD *)(v4 + 8);
  LODWORD(v34[0]) = v5;
  v34[1] = &off_18098CFD0;
  if ( LODWORD(v33[0]) == 0 )
  {
    if ( v5 != 0 )
      sub_18032D150("exists", v34, v39);
LABEL_43:
    luaL_errorL(L, "file does not exist");
  }
  if ( LODWORD(v33[0]) == 1 )
    goto LABEL_43;
  v6 = sub_18032DB00(v34, v39, 3);
  v33[0] = *(_QWORD *)v6;
  v8 = *(unsigned int *)(v6 + 8);
  if ( (_DWORD)v8 != 0 && ((LODWORD(v33[0]) - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v8, v39);
  if ( LODWORD(v33[0]) != 2 )
    goto LABEL_43;
  sub_180389250(2, v45, v7, v39);
  if ( qword_18099F360 == 0 )
    qword_18099F360 = (__int64)operator new(1u);
  sub_180302E70(v9, v42, v45);
  v10 = (char *)v39;
  if ( v39[3] > 7u )
    v10 = (char *)v39[0];
  v11 = &v10[2 * v39[2]];
  v12 = v11;
  v13 = (char *)sub_1803042A0(v10, v11);
  if ( v13 != v11 )
  {
    do
    {
      if ( *(_WORD *)v13 != 92 && *(_WORD *)v13 != 47 )
        break;
      v13 += 2;
    }
    while ( v13 != v11 );
    if ( v13 != v11 )
    {
      do
      {
        v14 = v12 - 2;
        v15 = *((_WORD *)v12 - 1);
        if ( v15 == 92 )
          break;
        if ( v15 == 47 )
          break;
        v12 -= 2;
      }
      while ( v13 != v14 );
    }
  }
  v35 = 0;
  v36 = 0;
  v37 = 0;
  sub_1803325C0(&v35, v12, (v11 - v12) >> 1);
  v16 = &v35;
  if ( v37 > 7 )
    v16 = (__int128 *)v35;
  v34[0] = v16;
  v34[1] = v36;
  sub_1803324D0(v38, v34, v32);
  v17 = sub_180314E10(v38, 0, "@", 1);
  v40 = 0;
  v41 = 0u;
  v40 = *(_OWORD *)v17;
  v41 = *(_OWORD *)(v17 + 16);
  *(_QWORD *)(v17 + 16) = 0;
  *(_QWORD *)(v17 + 24) = 15;
  *(_BYTE *)v17 = 0;
  sub_18025EA80(v38);
  sub_180308750(&v35);
  v18 = &v40;
  if ( *((_QWORD *)&v41 + 1) > 0xFu )
    LODWORD(v18) = v40;
  v19 = L[11] + 16LL;
  if ( v19 >= L[12] )
    v19 = qword_180999D30;
  if ( v19 != qword_180999D30 && *(int *)(v19 + 12) > 0 )
  {
    v20 = lua_tolstring(L, 2, 0);
    LODWORD(v18) = v20;
    if ( v20 == 0 )
      tag_error(L, 2, 5);
  }
  v21 = v42;
  if ( v44 > 0xF )
    LODWORD(v21) = v42[0];
  if ( (unsigned int)sub_1802D75A0((_DWORD)L, (_DWORD)v18, (_DWORD)v21, v43, 0) != 0 )
  {
    v33[0] = 0;
    v22 = lua_tolstring(L, 0xFFFFFFFFLL, v33);
    v23 = L[12] - 16LL;
    L[12] = v23;
    if ( (unsigned __int64)(v23 + 16) > *(_QWORD *)(L[7] + 16LL) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(L[12] + 12LL) = 0;
    L[12] += 16LL;
    lua_pushlstring(L, v22, v33[0]);
    sub_18025EA80(&v40);
    sub_18025EA80(v42);
    sub_18025EA80(v45);
    sub_180308750(v39);
    return 2;
  }
  else
  {
    v25 = L[12] - 16LL;
    if ( v25 == qword_180999D30 )
      v25 = 0;
    v26 = *(_QWORD *)v25;
    if ( *(_QWORD *)(*(_QWORD *)v25 + 24LL) != 0 )
    {
      v27 = (void *)qword_18099F358;
      if ( qword_18099F358 == 0 )
      {
        v27 = operator new(1u);
        qword_18099F358 = (__int64)v27;
      }
      v28 = *(_QWORD *)(v26 + 24);
      *(_QWORD *)(v28 + 24) = (unsigned __int64)&unk_180982778 ^ (v28 + 24);
      v29 = *(_QWORD **)(v28 + 72);
      if ( *(int *)(v28 + 164) > 0 )
      {
        do
        {
          sub_1803B68C0(v27, *v29);
          ++v2;
          v29 = (_QWORD *)(v30 + 8);
        }
        while ( v2 < *(_DWORD *)(v31 + 164) );
      }
    }
    sub_18025EA80(&v40);
    sub_18025EA80(v42);
    sub_18025EA80(v45);
    sub_180308750(v39);
    return 1;
  }
}

int loadfileasync(lua_State *L)
{
  __int64 v2;
  __int128 *v3;
  _WORD *v4;
  _WORD *v5;
  _WORD *v6;
  _WORD *v7;
  __int16 v8;
  __int128 *v9;
  __int64 v10;
  __int128 *v11;
  unsigned __int64 v12;
  __int64 v13;
  void *v14;
  void *v15;
  __int128 v16;
  __m128i v17;
  char *v18;
  char v20[16];
  _QWORD v21[2];
  __int128 v22;
  __int64 v23;
  unsigned __int64 v24;
  __int64 v25;
  _QWORD v26[3];
  __m128i v27;
  __int128 *v28;
  _BYTE v29[32];
  _BYTE v30[56];
  char *v31;
  __int128 v32;
  __m128i v33;
  __int128 v34;
  __m128i v35;

  v2 = sub_180305CC0();
  sub_180388C30(v2, &v32, L);
  v3 = &v32;
  if ( v33.m128i_i64[1] > 7uLL )
    v3 = (__int128 *)v32;
  v4 = (_WORD *)v3 + v33.m128i_i64[0];
  v5 = v4;
  v6 = (_WORD *)sub_1803042A0(v3, v4);
  if ( v6 != v4 )
  {
    do
    {
      if ( *v6 != 92 && *v6 != 47 )
        break;
      ++v6;
    }
    while ( v6 != v4 );
    if ( v6 != v4 )
    {
      do
      {
        v7 = v5 - 1;
        v8 = *(v5 - 1);
        if ( v8 == 92 )
          break;
        if ( v8 == 47 )
          break;
        --v5;
      }
      while ( v6 != v7 );
    }
  }
  v22 = 0;
  v23 = 0;
  v24 = 0;
  sub_1803325C0(&v22, v5, v4 - v5);
  v9 = &v22;
  if ( v24 > 7 )
    v9 = (__int128 *)v22;
  v21[0] = v9;
  v21[1] = v23;
  sub_1803324D0(v29, v21, v20);
  v10 = sub_180314E10(v29, 0, "@", 1);
  v34 = 0;
  v35 = 0;
  v34 = *(_OWORD *)v10;
  v35 = *(__m128i *)(v10 + 16);
  *(_BYTE *)v10 = 0;
  *(_QWORD *)(v10 + 16) = 0;
  *(_QWORD *)(v10 + 24) = 15;
  sub_18025EA80(v29);
  sub_180308750(&v22);
  v11 = &v34;
  if ( v35.m128i_i64[1] > 0xFuLL )
    v11 = (__int128 *)v34;
  v12 = *(_QWORD *)(L + 88) + 16LL;
  if ( v12 < *(_QWORD *)(L + 96) && v12 != qword_180999D30 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
  {
    v11 = (__int128 *)lua_tolstring(L, 2, 0);
    if ( v11 == nullptr )
      tag_error(L, 2, 5);
  }
  v13 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v14 = operator new(0x440u, 0x40u);
    v15 = v14;
    v21[0] = v14;
    if ( v14 != nullptr )
    {
      memset(v14, 0, 0x440u);
      memset(v15, 0, 0x440u);
      v13 = sub_180303020(v15);
    }
    else
    {
      v13 = 0;
    }
    qword_18099F2F8 = v13;
  }
  v21[0] = v30;
  v25 = L;
  v26[0] = v2;
  v16 = v32;
  *(_OWORD *)&v26[1] = v32;
  v17 = v33;
  v27 = v33;
  v33 = (__m128i)xmmword_18091A870;
  LOWORD(v32) = 0;
  v28 = v11;
  v31 = nullptr;
  v18 = (char *)operator new(0x40u);
  *(_QWORD *)v18 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??loadfileasync_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  *((_QWORD *)v18 + 1) = L;
  *((_QWORD *)v18 + 2) = v2;
  *(_OWORD *)(v18 + 24) = v16;
  *(__m128i *)(v18 + 40) = v17;
  v27 = (__m128i)xmmword_18091A870;
  LOWORD(v26[1]) = 0;
  *((_QWORD *)v18 + 7) = v11;
  v31 = v18;
  sub_1803B8AA0(v13, L, v30);
  sub_180308750(&v26[1]);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) + 16LL;
  *(_BYTE *)(L + 3) = 1;
  sub_18025EA80(&v34);
  sub_180308750(&v32);
  return 0xFFFFFFFFLL;
}

int makefolder(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  int v4;
  _DWORD *v5;
  _QWORD v7[2];
  _BYTE v8[40];

  v2 = sub_180305CC0();
  v3 = sub_180388C30(v2, v8, L);
  v7[0] = 0;
  v7[1] = &off_18098CFD0;
  v4 = (unsigned __int8)sub_18032DBF0(v3, v7);
  if ( LODWORD(v7[0]) != 0 )
    sub_18032D150("create_directories", v7, v3);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v5 = *(_DWORD **)(L + 96);
  *v5 = v4;
  v5[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  sub_180308750(v8);
  return 1;
}

int readfile(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  int v4;
  __int64 v5;
  __int64 v6;
  __int64 v7;
  __int64 v8;
  _QWORD *v9;
  __int64 v11;
  _QWORD v12[4];
  _BYTE v13[32];

  v2 = sub_180305CC0();
  sub_180388C30(v2, v13, L);
  v3 = sub_18032DB00(v12, v13, 3);
  v11 = *(_QWORD *)v3;
  v4 = *(_DWORD *)(v3 + 8);
  LODWORD(v12[0]) = v4;
  v12[1] = &off_18098CFD0;
  if ( (_DWORD)v11 == 0 )
  {
    if ( v4 != 0 )
      sub_18032D150("exists", v12, v13);
LABEL_11:
    luaL_errorL(L, "file does not exist");
  }
  if ( (_DWORD)v11 == 1 )
    goto LABEL_11;
  v5 = sub_18032DB00(v12, v13, 3);
  v7 = *(unsigned int *)(v5 + 8);
  v8 = (unsigned int)*(_QWORD *)v5;
  if ( (_DWORD)v7 != 0 && (((_DWORD)v8 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v7, v13);
  if ( (_DWORD)v8 != 2 )
    goto LABEL_11;
  sub_180389250(v8, v12, v6, v13, *(_QWORD *)v5);
  v9 = v12;
  if ( v12[3] > 0xFu )
    v9 = (_QWORD *)v12[0];
  lua_pushlstring(L, v9, v12[2]);
  sub_18025EA80(v12);
  sub_180308750(v13);
  return 1;
}

int readfileasync(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  int v4;
  __int64 v5;
  __int64 v6;
  int v7;
  __int64 v8;
  void *v9;
  void *v10;
  __m128i v11;
  __int64 v13;
  _QWORD v14[2];
  _QWORD v15[3];
  __int128 v16;
  __m128i v17;
  _QWORD *v18;
  __int64 v19;
  __int64 v20;
  _OWORD v21[2];
  __int128 v22;
  __m128i v23;

  v2 = sub_180305CC0();
  sub_180388C30(v2, &v22, L);
  v3 = sub_18032DB00(v14, &v22, 3);
  v13 = *(_QWORD *)v3;
  v4 = *(_DWORD *)(v3 + 8);
  LODWORD(v14[0]) = v4;
  v14[1] = &off_18098CFD0;
  if ( (_DWORD)v13 == 0 )
  {
    if ( v4 != 0 )
      sub_18032D150("exists", v14, &v22);
LABEL_15:
    luaL_errorL(L, "file does not exist");
  }
  if ( (_DWORD)v13 == 1 )
    goto LABEL_15;
  v5 = sub_18032DB00(v14, &v22, 3);
  v6 = *(unsigned int *)(v5 + 8);
  v7 = *(_QWORD *)v5;
  if ( (_DWORD)v6 != 0 && ((v7 - 1) & 0xFFFFFFF7) != 0 )
    sub_18032D080("status", v6, &v22);
  if ( v7 != 2 )
    goto LABEL_15;
  v8 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v9 = operator new(0x440u, 0x40u);
    v10 = v9;
    if ( v9 != nullptr )
    {
      memset(v9, 0, 0x440u);
      memset(v10, 0, 0x440u);
      v8 = sub_180303020(v10);
    }
    else
    {
      v8 = 0;
    }
    qword_18099F2F8 = v8;
  }
  v19 = L;
  v20 = v2;
  v21[0] = v22;
  v11 = v23;
  v23 = (__m128i)xmmword_18091A870;
  LOWORD(v22) = 0;
  v15[0] = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??readfileasync_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  v15[1] = L;
  v15[2] = v2;
  v16 = v21[0];
  v17 = v11;
  v21[1] = xmmword_18091A870;
  LOWORD(v21[0]) = 0;
  v18 = v15;
  sub_1803B8AA0(v8, L, v15);
  sub_180308750(v21);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
  *(_BYTE *)(L + 3) = 1;
  sub_180308750(&v22);
  return 0xFFFFFFFFLL;
}

int writefile(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  bool v8;
  __int64 v9;
  const void *v10;
  const WCHAR *v11;
  HANDLE FileW;
  void *v13;
  BOOL v14;
  __int64 v15;
  __int64 v17;
  __int64 (__fastcall ***v18)();
  DWORD nNumberOfBytesToWrite[4];
  _BYTE v20[32];
  DWORD NumberOfBytesWritten;
  LPCWSTR lpFileName[4];

  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) != 5 )
    tag_error(L, 2, 5);
  v3 = sub_180305CC0();
  sub_180388C30(v3, lpFileName, L);
  if ( (unsigned __int8)sub_180388F40(v4, lpFileName) == 0 )
    luaL_errorL(L, "blacklisted extension");
  v5 = sub_18032B270(lpFileName, v20);
  v6 = sub_18032DB00(&v17, v5, 3);
  *(_QWORD *)nNumberOfBytesToWrite = *(_QWORD *)v6;
  v7 = *(_DWORD *)(v6 + 8);
  LODWORD(v17) = v7;
  v18 = &off_18098CFD0;
  if ( nNumberOfBytesToWrite[0] != 0 )
  {
    v8 = nNumberOfBytesToWrite[0] == 1;
  }
  else
  {
    v8 = true;
    if ( v7 != 0 )
      sub_18032D150("exists", &v17, v5);
  }
  sub_180308750(v20);
  if ( v8 )
  {
    v9 = sub_18032B270(lpFileName, v20);
    v17 = 0;
    v18 = &off_18098CFD0;
    sub_18032DBF0(v9, &v17);
    if ( (_DWORD)v17 != 0 )
      sub_18032D150("create_directories", &v17, v9);
    sub_180308750(v20);
  }
  *(_QWORD *)nNumberOfBytesToWrite = 0;
  v10 = (const void *)lua_tolstring(L, 2, nNumberOfBytesToWrite);
  if ( v10 == nullptr )
    tag_error(L, 2, 5);
  v11 = (const WCHAR *)lpFileName;
  if ( lpFileName[3] > (LPCWSTR)7 )
    v11 = lpFileName[0];
  FileW = CreateFileW(v11, 0x40000000u, 0, nullptr, 2u, 0x8000080u, nullptr);
  v13 = FileW;
  if ( FileW == (HANDLE)-1LL )
  {
    v15 = -1;
    goto LABEL_21;
  }
  v14 = WriteFile(FileW, v10, nNumberOfBytesToWrite[0], &NumberOfBytesWritten, nullptr);
  v15 = (__int64)v13;
  if ( !v14 )
  {
LABEL_21:
    CloseHandle((HANDLE)v15);
    luaL_errorL(L, "failed to create file");
  }
  CloseHandle(v13);
  sub_180308750(lpFileName);
  return 0;
}

int writefileasync(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  __int64 v5;
  void *v6;
  void *v7;
  __int128 v8;
  __m128i v9;
  __int128 v10;
  __m128i v11;
  char *v12;
  _QWORD v14[4];
  __int128 v15;
  __m128i v16;
  __int128 v17;
  __m128i v18;
  _BYTE v19[56];
  char *v20;
  __int128 v21;
  __m128i v22;
  __int128 v23;
  __m128i v24;

  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) != 5 )
    tag_error(L, 2, 5);
  v3 = sub_180305CC0();
  sub_180388C30(v3, &v23, L);
  if ( (unsigned __int8)sub_180388F40(v4, &v23) == 0 )
    luaL_errorL(L, "blacklisted extension");
  v14[0] = 0;
  if ( lua_tolstring(L, 2, v14) == 0 )
    tag_error(L, 2, 5);
  v21 = 0;
  v22 = 0;
  sub_18025BD60(&v21);
  v5 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v6 = operator new(0x440u, 0x40u);
    v7 = v6;
    v14[0] = v6;
    if ( v6 != nullptr )
    {
      memset(v6, 0, 0x440u);
      memset(v7, 0, 0x440u);
      v5 = sub_180303020(v7);
    }
    else
    {
      v5 = 0;
    }
    qword_18099F2F8 = v5;
  }
  v14[0] = v19;
  v14[2] = L;
  v14[3] = v3;
  v8 = v23;
  v15 = v23;
  v9 = v24;
  v16 = v24;
  v24 = (__m128i)xmmword_18091A870;
  LOWORD(v23) = 0;
  v10 = v21;
  v17 = v21;
  v11 = v22;
  v18 = v22;
  v22 = (__m128i)xmmword_18091A890;
  LOBYTE(v21) = 0;
  v20 = nullptr;
  v12 = (char *)operator new(0x58u);
  *(_QWORD *)v12 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??writefileasync_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  *((_QWORD *)v12 + 1) = L;
  *((_QWORD *)v12 + 2) = v3;
  *(_OWORD *)(v12 + 24) = v8;
  *(__m128i *)(v12 + 40) = v9;
  v16 = (__m128i)xmmword_18091A870;
  LOWORD(v15) = 0;
  *(_OWORD *)(v12 + 56) = v10;
  *(__m128i *)(v12 + 72) = v11;
  v18 = (__m128i)xmmword_18091A890;
  LOBYTE(v17) = 0;
  v20 = v12;
  sub_1803B8AA0(v5, L, v19);
  sub_18025EA80(&v17);
  sub_180308750(&v15);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
  *(_BYTE *)(L + 3) = 1;
  sub_18025EA80(&v21);
  sub_180308750(&v23);
  return 0xFFFFFFFFLL;
}

