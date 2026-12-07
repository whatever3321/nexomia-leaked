#include <lua.h>

int __call(lua_State *L)
{
  return 0;
}

int iskeydown(lua_State *L)
{
  unsigned __int64 v1;
  int v3;
  HWND WindowA;
  _QWORD *v5;
  _DWORD *v6;
  SHORT AsyncKeyState;
  int v9;
  _DWORD *v10;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = (int)lua_tonumberx(L, 1, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    AsyncKeyState = GetAsyncKeyState(v3);
    v5 = L + 12;
    v9 = AsyncKeyState & 0x8000;
    if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
    {
      if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_15;
      v5 = L + 12;
    }
    v10 = (_DWORD *)L[12];
    *v10 = v9 != 0;
    v10[3] = 1;
    goto LABEL_9;
  }
  v5 = L + 12;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v5 = L + 12;
      goto LABEL_8;
    }
LABEL_15:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_8:
  v6 = (_DWORD *)L[12];
  *v6 = 0;
  v6[3] = 1;
LABEL_9:
  *v5 += 16LL;
  return 1;
}

int iskeytoggled(lua_State *L)
{
  unsigned __int64 v1;
  int v3;
  HWND WindowA;
  _QWORD *v5;
  _DWORD *v6;
  char KeyState;
  _QWORD *v9;
  int v10;
  int *v11;

  v1 = L[11];
  if ( v1 >= L[12] || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v3 = (int)lua_tonumberx(L, 1, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    KeyState = GetKeyState(v3);
    v9 = L + 12;
    v10 = KeyState & 1;
    if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
    {
      if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_15;
      v9 = L + 12;
    }
    v11 = (int *)L[12];
    *v11 = v10;
    v11[3] = 1;
    *v9 += 16LL;
    return 1;
  }
  v5 = L + 12;
  if ( (unsigned __int64)(L[12] + 16LL) > *(_QWORD *)(L[7] + 16LL) )
  {
    if ( (unsigned int)luaD_checkstack(L, 1) != 0 )
    {
      v5 = L + 12;
      goto LABEL_8;
    }
LABEL_15:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
LABEL_8:
  v6 = (_DWORD *)L[12];
  *v6 = 0;
  v6[3] = 1;
  *v5 += 16LL;
  return 1;
}

int isrbxactive(lua_State *L)
{
  HWND ForegroundWindow;
  HWND WindowA;
  _DWORD *v4;

  ForegroundWindow = GetForegroundWindow();
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v4 = *(_DWORD **)(L + 96);
  *v4 = ForegroundWindow == WindowA;
  v4[3] = 1;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int keypress(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v2;
  HWND WindowA;
  BYTE v4;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v2 = (__int64)lua_tonumberx(L, 1, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v4 = MapVirtualKeyA(v2, 0);
    keybd_event(0, v4, 8u, 0);
  }
  return 0;
}

int keyrelease(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v2;
  HWND WindowA;
  BYTE v4;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v2 = (__int64)lua_tonumberx(L, 1, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v4 = MapVirtualKeyA(v2, 0);
    keybd_event(0, v4, 0xAu, 0);
  }
  return 0;
}

int keytap(lua_State *L)
{
  unsigned __int64 v1;
  __int64 v2;
  HWND WindowA;
  BYTE v4;
  BYTE v5;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v2 = (__int64)lua_tonumberx(L, 1, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v4 = MapVirtualKeyA(v2, 0);
    keybd_event(0, v4, 8u, 0);
    v5 = MapVirtualKeyA(v2, 0);
    keybd_event(0, v5, 0xAu, 0);
  }
  return 0;
}

int messagebox(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  unsigned __int64 v4;
  int v5;
  __int64 v6;
  void *v7;
  void *v8;
  int v10;
  _QWORD v11[3];
  int v12;
  int v13;
  _QWORD *v14;

  v2 = lua_tolstring(L, 1, 0);
  if ( v2 == 0 )
    tag_error(L, 1, 5);
  v3 = lua_tolstring(L, 2, 0);
  if ( v3 == 0 )
    tag_error(L, 2, 5);
  v4 = *(_QWORD *)(L + 88) + 32LL;
  if ( v4 >= *(_QWORD *)(L + 96) || v4 == qword_180999D30 || *(int *)(*(_QWORD *)(L + 88) + 44LL) <= 0 )
    v5 = 0;
  else
    v5 = luaL_checkinteger(L, 3);
  v6 = qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v7 = operator new(0x440u, 0x40u);
    v8 = v7;
    if ( v7 != nullptr )
    {
      memset(v7, 0, 0x440u);
      memset(v8, 0, 0x440u);
      v6 = sub_180303020(v8);
    }
    else
    {
      v6 = 0;
    }
    qword_18099F2F8 = v6;
  }
  v11[0] = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??messagebox_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
  v11[1] = v2;
  v11[2] = v3;
  v12 = v5;
  v13 = v10;
  v14 = v11;
  sub_1803B8AA0(v6, L, v11);
  if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
    sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
  *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
  *(_BYTE *)(L + 3) = 1;
  return 0xFFFFFFFFLL;
}

int mouse1click(lua_State *L)
{
  HWND WindowA;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    mouse_event(2u, 0, 0, 0, 0);
    mouse_event(4u, 0, 0, 0, 0);
  }
  return 0;
}

int mouse1press(lua_State *L)
{
  HWND WindowA;
  unsigned __int64 v3;
  __int64 v4;
  double v5;
  double v6;
  double v7;
  unsigned __int64 v8;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v3 = *(_QWORD *)(L + 88);
    v4 = qword_180999D30;
    v5 = 0.0;
    if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(v3 + 12) <= 0 )
    {
      v7 = 0.0;
    }
    else
    {
      v6 = luaL_checknumber(L, 1);
      v4 = qword_180999D30;
      v7 = v6;
    }
    v8 = *(_QWORD *)(L + 88) + 16LL;
    if ( v8 < *(_QWORD *)(L + 96) && v8 != v4 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
      v5 = luaL_checknumber(L, 2);
    mouse_event(2u, (int)v7, (int)v5, 0, 0);
  }
  return 0;
}

int mouse1release(lua_State *L)
{
  HWND WindowA;
  unsigned __int64 v3;
  __int64 v4;
  double v5;
  double v6;
  double v7;
  unsigned __int64 v8;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v3 = *(_QWORD *)(L + 88);
    v4 = qword_180999D30;
    v5 = 0.0;
    if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(v3 + 12) <= 0 )
    {
      v7 = 0.0;
    }
    else
    {
      v6 = luaL_checknumber(L, 1);
      v4 = qword_180999D30;
      v7 = v6;
    }
    v8 = *(_QWORD *)(L + 88) + 16LL;
    if ( v8 < *(_QWORD *)(L + 96) && v8 != v4 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
      v5 = luaL_checknumber(L, 2);
    mouse_event(4u, (int)v7, (int)v5, 0, 0);
  }
  return 0;
}

int mouse2click(lua_State *L)
{
  HWND WindowA;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    mouse_event(8u, 0, 0, 0, 0);
    mouse_event(0x10u, 0, 0, 0, 0);
  }
  return 0;
}

int mouse2press(lua_State *L)
{
  HWND WindowA;
  unsigned __int64 v3;
  __int64 v4;
  double v5;
  double v6;
  double v7;
  unsigned __int64 v8;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v3 = *(_QWORD *)(L + 88);
    v4 = qword_180999D30;
    v5 = 0.0;
    if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(v3 + 12) <= 0 )
    {
      v7 = 0.0;
    }
    else
    {
      v6 = luaL_checknumber(L, 1);
      v4 = qword_180999D30;
      v7 = v6;
    }
    v8 = *(_QWORD *)(L + 88) + 16LL;
    if ( v8 < *(_QWORD *)(L + 96) && v8 != v4 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
      v5 = luaL_checknumber(L, 2);
    mouse_event(8u, (int)v7, (int)v5, 0, 0);
  }
  return 0;
}

int mouse2release(lua_State *L)
{
  HWND WindowA;
  unsigned __int64 v3;
  __int64 v4;
  double v5;
  double v6;
  double v7;
  unsigned __int64 v8;

  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v3 = *(_QWORD *)(L + 88);
    v4 = qword_180999D30;
    v5 = 0.0;
    if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(v3 + 12) <= 0 )
    {
      v7 = 0.0;
    }
    else
    {
      v6 = luaL_checknumber(L, 1);
      v4 = qword_180999D30;
      v7 = v6;
    }
    v8 = *(_QWORD *)(L + 88) + 16LL;
    if ( v8 < *(_QWORD *)(L + 96) && v8 != v4 && *(int *)(*(_QWORD *)(L + 88) + 28LL) > 0 )
      v5 = luaL_checknumber(L, 2);
    mouse_event(0x10u, (int)v7, (int)v5, 0, 0);
  }
  return 0;
}

int mousemoveabs(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  unsigned __int64 v4;
  float v5;
  float v6;
  HWND WindowA;
  int SystemMetrics;
  int v9;
  struct tagINPUT pInputs;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v1 >= v3 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v4 = v1 + 16;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 3 )
    tag_error(L, 2, 3);
  v5 = lua_tonumberx(L, 1, 0);
  v6 = lua_tonumberx(L, 2, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    SystemMetrics = GetSystemMetrics(0);
    v9 = GetSystemMetrics(1);
    if ( SystemMetrics > 1 && v9 > 1 )
    {
      *(_QWORD *)&pInputs.type = 0;
      *((_QWORD *)&pInputs.hi + 1) = 0x800100000000LL;
      *((__m128i *)&pInputs.hi + 1) = 0;
      pInputs.mi.dx = (int)(float)((float)(v5 * 65535.0) / (float)(SystemMetrics - 1));
      pInputs.mi.dy = (int)(float)((float)(v6 * 65535.0) / (float)(v9 - 1));
      SendInput(1u, &pInputs, 40);
    }
  }
  return 0;
}

int mousemoverel(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v3;
  unsigned __int64 v4;
  DWORD v5;
  DWORD v6;
  HWND WindowA;

  v1 = *(_QWORD *)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  if ( v1 >= v3 || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 3 )
    tag_error(L, 1, 3);
  v4 = v1 + 16;
  if ( v4 >= v3 || v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 3 )
    tag_error(L, 2, 3);
  v5 = (int)lua_tonumberx(L, 1, 0);
  v6 = (int)lua_tonumberx(L, 2, 0);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
    mouse_event(1u, v5, v6, 0, 0);
  return 0;
}

int mousescroll(lua_State *L)
{
  _DWORD *v1;
  BOOL v3;
  double v4;
  unsigned __int64 v5;
  double v6;
  HWND WindowA;
  DWORD v8;

  v1 = *(_DWORD **)(L + 88);
  if ( (unsigned __int64)v1 >= *(_QWORD *)(L + 96) || v1 == (_DWORD *)qword_180999D30 || v1[3] != 1 )
    tag_error(L, 1, 1);
  v3 = *v1 != 0;
  v4 = luaL_checknumber(L, 1);
  v5 = *(_QWORD *)(L + 88) + 16LL;
  if ( v5 >= *(_QWORD *)(L + 96) || v5 == qword_180999D30 || *(int *)(*(_QWORD *)(L + 88) + 28LL) <= 0 )
    v6 = 0.0;
  else
    v6 = luaL_checknumber(L, 2);
  WindowA = FindWindowA(nullptr, "Roblox");
  if ( GetForegroundWindow() == WindowA )
  {
    v8 = 0xFFFFFF88;
    if ( v3 )
      v8 = 120;
    mouse_event(0x800u, (int)v4, (int)v6, v8, 0);
  }
  return 0;
}

int toclipboard(lua_State *L)
{
  __int64 v2;
  int i;
  __int64 v4;
  __int64 v5;
  __int64 v6;
  FILE *v7;
  HGLOBAL v8;
  void *v9;
  void *v10;
  void **v11;
  void *Src[2];
  __int64 v14;
  unsigned __int64 v15;

  *(_OWORD *)Src = 0;
  v14 = 0;
  v15 = 15;
  LOBYTE(Src[0]) = 0;
  v2 = (__int64)(*(_QWORD *)(L + 96) - *(_QWORD *)(L + 88)) >> 4;
  lua_getfield(L, 4294957294LL, "tostring");
  for ( i = 1; i <= (int)v2; ++i )
  {
    if ( i > 1 )
      sub_18025B7F0(Src);
    if ( (*(_BYTE *)L & 4) != 0 )
    {
      *(_BYTE *)L &= ~4u;
      v4 = *(_QWORD *)(L + 72);
      *(_QWORD *)(L + 8) = *(_QWORD *)(v4 + 48);
      *(_QWORD *)(v4 + 48) = L;
    }
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
      && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 16LL);
    *(_QWORD *)(L + 96) += 16LL;
    sub_1802B29B0(L, (unsigned int)i);
    sub_1802C1410(L, *(_QWORD *)(L + 96) - 32LL, 1, 0);
    v5 = lua_tolstring(L, 0xFFFFFFFFLL, 0);
    if ( v5 != 0 )
    {
      v6 = -1;
      do
        ++v6;
      while ( *(_BYTE *)(v5 + v6) != 0 );
    }
    sub_18025B9D0(Src);
    if ( i > 1 )
    {
      v7 = _acrt_iob_func(1u);
      fputs("\t", v7);
    }
    *(_QWORD *)(L + 96) -= 16LL;
  }
  *(_QWORD *)(L + 96) -= 16LL;
  if ( !OpenClipboard(nullptr) )
    luaL_errorL(L, "Failed to open clipboard");
  EmptyClipboard();
  v8 = GlobalAlloc(2u, v14 + 1);
  v9 = v8;
  if ( v8 == nullptr )
  {
    CloseClipboard();
    luaL_errorL(L, "Failed to allocate clipboard memory");
  }
  v10 = GlobalLock(v8);
  if ( v10 == nullptr )
  {
    CloseClipboard();
    GlobalFree(v9);
    luaL_errorL(L, "Failed to lock clipboard memory");
  }
  v11 = Src;
  if ( v15 > 0xF )
    v11 = (void **)Src[0];
  memcpy(v10, v11, v14 + 1);
  GlobalUnlock(v9);
  SetClipboardData(1u, v9);
  CloseClipboard();
  GlobalFree(v9);
  sub_18025EA80(Src);
  return 0;
}

