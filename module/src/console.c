#include <lua.h>

int consoleclear(lua_State *L)
{
  system("cls");
  return 0;
}

int consoleerr(lua_State *L)
{
  unsigned int v2;
  _DWORD *v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  void *v9;
  __int64 v10;
  __int64 v11;
  void *v12;
  void *v13;
  void *v15;
  __int128 v16;
  __int128 v17;
  __int64 (__fastcall **v18)();
  __int128 v19;
  __int128 v20;
  __int64 (__fastcall ***v21)();
  __int128 v22;
  __int64 v23;
  __int64 v24;

  v2 = 0;
  v15 = nullptr;
  if ( lua_tolstring(L, 1, &v15) == 0 )
    tag_error(L, 1, 5);
  v22 = 0;
  v23 = 0;
  v24 = 0;
  sub_18025BD60(&v22);
  v3 = (_DWORD *)(*(_QWORD *)(L + 88) + 16LL);
  v4 = *(_QWORD *)(L + 96);
  v5 = (__int64)v3;
  if ( (unsigned __int64)v3 >= v4 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 || *(int *)(v5 + 12) <= 0 )
    goto LABEL_21;
  v6 = *(_QWORD *)(L + 88) + 16LL;
  if ( (unsigned __int64)v3 >= v4 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 1 )
    tag_error(L, 2, 1);
  if ( (unsigned __int64)v3 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  v7 = v3[3];
  if ( v7 != 0 && (v7 != 1 || *v3 != 0) )
  {
LABEL_21:
    v11 = qword_18099F2F8;
    if ( qword_18099F2F8 == 0 )
    {
      v12 = operator new(0x440u, 0x40u);
      v13 = v12;
      v15 = v12;
      if ( v12 != nullptr )
      {
        memset(v12, 0, 0x440u);
        memset(v13, 0, 0x440u);
        v11 = sub_180303020(v13);
      }
      else
      {
        v11 = 0;
      }
      qword_18099F2F8 = v11;
    }
    sub_18025BB90(&v16, &v22);
    v18 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?4??rconsoleerr_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
    v19 = v16;
    v20 = v17;
    *(_QWORD *)&v17 = 0;
    *((_QWORD *)&v17 + 1) = 15;
    LOBYTE(v16) = 0;
    v21 = &v18;
    sub_1803B8AA0(v11, L, &v18);
    sub_18025EA80(&v16);
    if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
      sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
    *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96);
    *(_BYTE *)(L + 3) = 1;
    v2 = 0xFFFFFFFF;
  }
  else
  {
    v9 = (void *)qword_18099F330;
    if ( qword_18099F330 == 0 )
    {
      v9 = operator new(1u);
      qword_18099F330 = (__int64)v9;
    }
    v10 = sub_18025BB90(&v16, &v22);
    sub_180317610(v9, v10);
  }
  sub_18025EA80(&v22);
  return v2;
}

int consolehidden(lua_State *L)
{
  HWND ConsoleWindow;
  BOOL v3;
  BOOL *v4;

  ConsoleWindow = GetConsoleWindow();
  v3 = ConsoleWindow != nullptr && !IsWindowVisible(ConsoleWindow);
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v4 = *(BOOL **)(L + 96);
  *v4 = v3;
  v4[3] = true;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int consoleinfo(lua_State *L)
{
  unsigned int v2;
  _DWORD *v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  void *v9;
  __int64 v10;
  __int64 v11;
  void *v12;
  void *v13;
  void *v15;
  __int128 v16;
  __int128 v17;
  __int64 (__fastcall **v18)();
  __int128 v19;
  __int128 v20;
  __int64 (__fastcall ***v21)();
  __int128 v22;
  __int64 v23;
  __int64 v24;

  v2 = 0;
  v15 = nullptr;
  if ( lua_tolstring(L, 1, &v15) == 0 )
    tag_error(L, 1, 5);
  v22 = 0;
  v23 = 0;
  v24 = 0;
  sub_18025BD60(&v22);
  v3 = (_DWORD *)(*(_QWORD *)(L + 88) + 16LL);
  v4 = *(_QWORD *)(L + 96);
  v5 = (__int64)v3;
  if ( (unsigned __int64)v3 >= v4 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 || *(int *)(v5 + 12) <= 0 )
    goto LABEL_21;
  v6 = *(_QWORD *)(L + 88) + 16LL;
  if ( (unsigned __int64)v3 >= v4 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 1 )
    tag_error(L, 2, 1);
  if ( (unsigned __int64)v3 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  v7 = v3[3];
  if ( v7 != 0 && (v7 != 1 || *v3 != 0) )
  {
LABEL_21:
    v11 = qword_18099F2F8;
    if ( qword_18099F2F8 == 0 )
    {
      v12 = operator new(0x440u, 0x40u);
      v13 = v12;
      v15 = v12;
      if ( v12 != nullptr )
      {
        memset(v12, 0, 0x440u);
        memset(v13, 0, 0x440u);
        v11 = sub_180303020(v13);
      }
      else
      {
        v11 = 0;
      }
      qword_18099F2F8 = v11;
    }
    sub_18025BB90(&v16, &v22);
    v18 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?4??rconsoleinfo_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
    v19 = v16;
    v20 = v17;
    *(_QWORD *)&v17 = 0;
    *((_QWORD *)&v17 + 1) = 15;
    LOBYTE(v16) = 0;
    v21 = &v18;
    sub_1803B8AA0(v11, L, &v18);
    sub_18025EA80(&v16);
    if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
      sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
    *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96);
    *(_BYTE *)(L + 3) = 1;
    v2 = 0xFFFFFFFF;
  }
  else
  {
    v9 = (void *)qword_18099F330;
    if ( qword_18099F330 == 0 )
    {
      v9 = operator new(1u);
      qword_18099F330 = (__int64)v9;
    }
    v10 = sub_18025BB90(&v16, &v22);
    sub_180317290(v9, v10);
  }
  sub_18025EA80(&v22);
  return v2;
}

int consoleinput(lua_State *L)
{
  void *v2;
  void *v3;
  _QWORD v5[9];

  v2 = (void *)qword_18099F2F8;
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
  v5[0] = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??rconsoleinput_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  v5[7] = v5;
  sub_1803B8AA0(v2, L, v5);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
  *(_BYTE *)(L + 3) = 1;
  return 0xFFFFFFFFLL;
}

int consoleprint(lua_State *L)
{
  _BYTE *v2;
  __int64 v3;
  _DWORD *v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  int v8;
  char v9;
  _DWORD *v10;
  __int64 v11;
  __int64 v12;
  int v13;
  char v14;
  __int64 v15;
  void *v16;
  void *v17;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  _BYTE v22[8];
  _QWORD v23[2];
  __int128 v24;
  __int64 v25;
  __int64 (__fastcall **v26)();
  __int128 v27;
  __int64 v28;
  __int64 (__fastcall ***v29)();
  __int128 Src;
  __int64 v31;
  __int64 v32;

  v23[0] = 0;
  v2 = (_BYTE *)lua_tolstring(L, 1, v23);
  if ( v2 == nullptr )
    tag_error(L, 1, 5);
  v3 = *(_QWORD *)(L + 88);
  v4 = (_DWORD *)(v3 + 16);
  v5 = *(_QWORD *)(L + 96);
  v6 = v3 + 16;
  if ( v3 + 16 >= v5 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(int *)(v6 + 12) <= 0 )
    goto LABEL_16;
  v7 = v3 + 16;
  if ( (unsigned __int64)v4 >= v5 )
    v7 = qword_180999D30;
  if ( v7 == qword_180999D30 || *(_DWORD *)(v7 + 12) != 1 )
    tag_error(L, 2, 1);
  if ( (unsigned __int64)v4 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  v8 = v4[3];
  if ( v8 != 0 && (v8 != 1 || *v4 != 0) )
LABEL_16:
    v9 = 1;
  else
    v9 = 0;
  v10 = (_DWORD *)(v3 + 32);
  v11 = v3 + 32;
  if ( v3 + 32 >= v5 )
    v11 = qword_180999D30;
  if ( v11 == qword_180999D30 || *(int *)(v11 + 12) <= 0 )
    goto LABEL_31;
  v12 = v3 + 32;
  if ( (unsigned __int64)v10 >= v5 )
    v12 = qword_180999D30;
  if ( v12 == qword_180999D30 || *(_DWORD *)(v12 + 12) != 1 )
    tag_error(L, 3, 1);
  if ( (unsigned __int64)v10 >= v5 )
    v10 = (_DWORD *)qword_180999D30;
  v13 = v10[3];
  if ( v13 != 0 && (v13 != 1 || *v10 != 0) )
LABEL_31:
    v14 = 1;
  else
    v14 = 0;
  if ( v9 != 0 )
  {
    v15 = qword_18099F2F8;
    if ( qword_18099F2F8 == 0 )
    {
      v16 = operator new(0x440u, 0x40u);
      v17 = v16;
      v23[1] = v16;
      if ( v16 != nullptr )
      {
        memset(v16, 0, 0x440u);
        memset(v17, 0, 0x440u);
        v15 = sub_180303020(v17);
      }
      else
      {
        v15 = 0;
      }
      qword_18099F2F8 = v15;
    }
    *(_QWORD *)&v24 = v2;
    *((_QWORD *)&v24 + 1) = v23[0];
    LOBYTE(v25) = v14;
    v26 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?4??rconsoleprint_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
    v27 = v24;
    v28 = v25;
    v29 = &v26;
    sub_1803B8AA0(v15, L, &v26);
    if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
      sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
    *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96);
    *(_BYTE *)(L + 3) = 1;
    return 0xFFFFFFFFLL;
  }
  else
  {
    Src = 0;
    v31 = 0;
    v32 = 15;
    LOBYTE(Src) = 0;
    v19 = v23[0];
    sub_18028B950(&Src);
    for ( ; v19 != 0; --v19 )
    {
      if ( v14 == 0 || *v2 != 0 )
        sub_18025B7F0(&Src);
      else
        sub_18025B9D0(&Src);
      ++v2;
    }
    if ( qword_18099F330 == 0 )
      qword_18099F330 = (__int64)operator new(1u);
    v20 = sub_18025BB90(&v24, &Src);
    sub_180316DE0(v21, v22, v20);
    sub_18025EA80(&Src);
    return 0;
  }
}

int consoletoggle(lua_State *L)
{
  HWND ConsoleWindow;
  HWND v1;
  BOOL v2;
  int v3;

  ConsoleWindow = GetConsoleWindow();
  v1 = ConsoleWindow;
  if ( ConsoleWindow != nullptr )
  {
    v2 = IsWindowVisible(ConsoleWindow);
    v3 = 5;
    if ( v2 )
      v3 = 0;
    ShowWindow(v1, v3);
  }
  return 0;
}

int consoletop(lua_State *L)
{
  _DWORD *v1;
  _BOOL8 v2;
  HWND ConsoleWindow;

  v1 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v1 >= *(_QWORD *)(L + 96) || v1 == (_DWORD *)qword_180999D30 || v1[3] != 1 )
    tag_error(L, 1, 1);
  v2 = *v1 != 0;
  ConsoleWindow = GetConsoleWindow();
  if ( ConsoleWindow != nullptr )
    SetWindowPos(ConsoleWindow, (HWND)(v2 - 2), 0, 0, 0, 0, 0x43u);
  return 0;
}

int consolewarn(lua_State *L)
{
  unsigned int v2;
  _DWORD *v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  int v7;
  void *v9;
  __int64 v10;
  __int64 v11;
  void *v12;
  void *v13;
  void *v15;
  __int128 v16;
  __int128 v17;
  __int64 (__fastcall **v18)();
  __int128 v19;
  __int128 v20;
  __int64 (__fastcall ***v21)();
  __int128 v22;
  __int64 v23;
  __int64 v24;

  v2 = 0;
  v15 = nullptr;
  if ( lua_tolstring(L, 1, &v15) == 0 )
    tag_error(L, 1, 5);
  v22 = 0;
  v23 = 0;
  v24 = 0;
  sub_18025BD60(&v22);
  v3 = (_DWORD *)(*(_QWORD *)(L + 88) + 16LL);
  v4 = *(_QWORD *)(L + 96);
  v5 = (__int64)v3;
  if ( (unsigned __int64)v3 >= v4 )
    v5 = qword_180999D30;
  if ( v5 == qword_180999D30 || *(int *)(v5 + 12) <= 0 )
    goto LABEL_21;
  v6 = *(_QWORD *)(L + 88) + 16LL;
  if ( (unsigned __int64)v3 >= v4 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(_DWORD *)(v6 + 12) != 1 )
    tag_error(L, 2, 1);
  if ( (unsigned __int64)v3 >= v4 )
    v3 = (_DWORD *)qword_180999D30;
  v7 = v3[3];
  if ( v7 != 0 && (v7 != 1 || *v3 != 0) )
  {
LABEL_21:
    v11 = qword_18099F2F8;
    if ( qword_18099F2F8 == 0 )
    {
      v12 = operator new(0x440u, 0x40u);
      v13 = v12;
      v15 = v12;
      if ( v12 != nullptr )
      {
        memset(v12, 0, 0x440u);
        memset(v13, 0, 0x440u);
        v11 = sub_180303020(v13);
      }
      else
      {
        v11 = 0;
      }
      qword_18099F2F8 = v11;
    }
    sub_18025BB90(&v16, &v22);
    v18 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?4??rconsolewarn_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
    v19 = v16;
    v20 = v17;
    *(_QWORD *)&v17 = 0;
    *((_QWORD *)&v17 + 1) = 15;
    LOBYTE(v16) = 0;
    v21 = &v18;
    sub_1803B8AA0(v11, L, &v18);
    sub_18025EA80(&v16);
    if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
      sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
    *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96);
    *(_BYTE *)(L + 3) = 1;
    v2 = 0xFFFFFFFF;
  }
  else
  {
    v9 = (void *)qword_18099F330;
    if ( qword_18099F330 == 0 )
    {
      v9 = operator new(1u);
      qword_18099F330 = (__int64)v9;
    }
    v10 = sub_18025BB90(&v16, &v22);
    sub_180317450(v9, v10);
  }
  sub_18025EA80(&v22);
  return v2;
}

int rconsolehide(lua_State *L)
{
  HWND ConsoleWindow;

  ConsoleWindow = GetConsoleWindow();
  if ( ConsoleWindow != nullptr )
    ShowWindow(ConsoleWindow, 0);
  return 0;
}

int rconsolename(lua_State *L)
{
  const CHAR *v2;

  v2 = (const CHAR *)lua_tolstring(L, 1, 0);
  if ( v2 == nullptr )
    tag_error(L, 1, 5);
  SetConsoleTitleA(v2);
  return 1;
}

int rconsoleshow(lua_State *L)
{
  HWND ConsoleWindow;

  ConsoleWindow = GetConsoleWindow();
  if ( ConsoleWindow != nullptr )
    ShowWindow(ConsoleWindow, 5);
  return 0;
}

