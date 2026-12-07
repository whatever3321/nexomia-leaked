#include <lua.h>

int WebSocket_New(lua_State *L)
{
  unsigned __int64 v2;
  __int128 *v3;
  int v4;
  __int128 *v5;
  int v6;
  __int128 *v7;
  int v8;
  __int128 *v9;
  int v10;
  __int64 v11;
  void *v12;
  void *v13;
  __int128 v14;
  void *v16;
  _OWORD v17[2];
  __int64 (__fastcall **v18)();
  __int128 v19;
  __int128 v20;
  __int64 (__fastcall ***v21)();
  __int128 v22;
  __int128 v23;

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 5 )
    tag_error(L, 1, 5);
  v16 = nullptr;
  lua_tolstring(L, 1, &v16);
  v22 = 0;
  v23 = 0u;
  sub_18025BD60(&v22);
  v3 = &v22;
  if ( *((_QWORD *)&v23 + 1) > 0xFu )
    v3 = (__int128 *)v22;
  if ( (unsigned __int64)v23 >= 5 )
  {
    v4 = *(_DWORD *)v3 - 792359799;
    if ( *(_DWORD *)v3 == 792359799 )
      v4 = *((unsigned __int8 *)v3 + 4) - 47;
    if ( v4 == 0 )
      goto LABEL_27;
  }
  v5 = &v22;
  if ( *((_QWORD *)&v23 + 1) > 0xFu )
    v5 = (__int128 *)v22;
  if ( (unsigned __int64)v23 >= 6 )
  {
    v6 = *(_DWORD *)v5 - 980644727;
    if ( *(_DWORD *)v5 == 980644727 )
      v6 = *((unsigned __int16 *)v5 + 2) - 12079;
    if ( v6 == 0 )
    {
LABEL_27:
      v7 = &v22;
      if ( *((_QWORD *)&v23 + 1) > 0xFu )
        v7 = (__int128 *)v22;
      if ( (_QWORD)v23 != 5 )
        goto LABEL_40;
      v8 = *(_DWORD *)v7 - 792359799;
      if ( *(_DWORD *)v7 == 792359799 )
        v8 = *((unsigned __int8 *)v7 + 4) - 47;
      if ( v8 != 0 )
      {
LABEL_40:
        v9 = &v22;
        if ( *((_QWORD *)&v23 + 1) > 0xFu )
          v9 = (__int128 *)v22;
        if ( (_QWORD)v23 != 6 )
          goto LABEL_28;
        v10 = *(_DWORD *)v9 - 980644727;
        if ( *(_DWORD *)v9 == 980644727 )
          v10 = *((unsigned __int16 *)v9 + 2) - 12079;
        if ( v10 != 0 )
        {
LABEL_28:
          v11 = qword_18099F2F8;
          if ( qword_18099F2F8 == 0 )
          {
            v12 = operator new(0x440u, 0x40u);
            v13 = v12;
            v16 = v12;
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
          v17[0] = v22;
          v14 = v23;
          *(_QWORD *)&v23 = 0;
          *((_QWORD *)&v23 + 1) = 15;
          LOBYTE(v22) = 0;
          v18 = ??_7?$_Func_impl_no_alloc_V<lambda_1>_?1??WebSocketConnect_WebSocket_Objects_Latte__SAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
          v19 = v17[0];
          v20 = v14;
          v17[1] = xmmword_18091A890;
          LOBYTE(v17[0]) = 0;
          v21 = &v18;
          sub_1803B8AA0(v11, L, &v18);
          sub_18025EA80(v17);
          if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
            sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
          *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
          *(_BYTE *)(L + 3) = 1;
          sub_18025EA80(&v22);
          return 0xFFFFFFFFLL;
        }
      }
    }
  }
  luaL_argerrorL(L, 1, "Invalid URL");
}

int queueonteleport(lua_State *L)
{
  _QWORD *v2;
  void *v3;
  _QWORD *v4;
  __int64 v5;
  _QWORD *v7;
  _QWORD v8[4];

  v7 = nullptr;
  if ( lua_tolstring(L, 1, &v7) == 0 )
    tag_error(L, 1, 5);
  memset(v8, 0, sizeof(v8));
  sub_18025BD60(v8);
  v2 = (_QWORD *)qword_18099F2F8;
  if ( qword_18099F2F8 == 0 )
  {
    v2 = operator new(0x440u, 0x40u);
    v3 = v2;
    v7 = v2;
    if ( v2 != nullptr )
    {
      memset(v2, 0, 0x440u);
      memset(v3, 0, 0x440u);
      v2 = (_QWORD *)sub_180303020(v3);
    }
    qword_18099F2F8 = (__int64)v2;
  }
  v4 = v2 + 114;
  v5 = v2[115];
  if ( v5 == v4[2] )
  {
    sub_180264E60(v4, v5, v8);
  }
  else
  {
    sub_18025BB90(v5, v8);
    v4[1] += 32LL;
  }
  sub_18025EA80(v8);
  return 0;
}

int request(lua_State *L)
{
  unsigned __int64 v2;
  __int64 v3;
  int v4;
  __int128 *v5;
  __int128 *v6;
  __int64 v7;
  int v8;
  void **v9;
  void **v10;
  unsigned __int64 v11;
  void **v12;
  void **v13;
  __int64 v14;
  void **v15;
  signed __int64 v16;
  __int64 (__fastcall ***v17)();
  void **v18;
  size_t v19;
  __int64 (__fastcall **v20)();
  __int64 v21;
  char v22;
  __int64 v23;
  __int64 v24;
  char v25;
  __int64 v26;
  _QWORD *v27;
  __int64 v28;
  __int64 v29;
  __int64 v30;
  __int64 v31;
  int v32;
  __int64 v33;
  int v34;
  int v35;
  _BYTE *v36;
  __int64 v37;
  __int64 v38;
  void *v39;
  size_t v40;
  void **v41;
  void **v42;
  void **v43;
  void **v44;
  __int64 v45;
  __int64 v46;
  __int64 v47;
  int v48;
  __int64 v49;
  int v50;
  int v51;
  __int64 v52;
  __int64 v53;
  __int64 v54;
  __int64 v55;
  __int64 v56;
  int v57;
  void *v58;
  __int64 v59;
  void *v60;
  void *v61;
  char *v62;
  __int64 v63;
  __int64 v64;
  __int64 v65;
  __int64 v67;
  __int64 v68;
  __int64 v69;
  __int64 v70;
  __int64 v71;
  __int64 v72;
  _QWORD v73[4];
  __int128 v74;
  __m128i v75;
  __int128 v76;
  __m128i v77;
  __int128 v78;
  __m128i v79;
  __int128 *v80;
  __int128 v81;
  __m128i v82;
  __int128 v83;
  __m128i v84;
  _BYTE v85[32];
  __int128 v86;
  __m128i v87;
  _BYTE v88[16];
  __int128 v89;
  __m128i v90;
  char v91[8];
  __int64 v92;
  __int64 v93;
  __int64 v94;
  __int64 v95;
  size_t Size;
  __m128i v97;
  void *Buf2[2];
  __m128i v99;
  char v100[8];
  char v101[8];
  __int128 v102;
  unsigned __int64 v103;
  unsigned __int64 v104;
  __int64 v105;
  __m128i v106;
  __int64 v107;
  _OWORD v108[2];
  _BYTE v109[32];
  _BYTE v110[32];

  v2 = *(_QWORD *)(L + 88);
  if ( v2 >= *(_QWORD *)(L + 96) || v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 6 )
    tag_error(L, 1, 6);
  v76 = 0;
  v77 = 0;
  sub_18025BD60(&v76);
  Size = (size_t)"Url";
  lua_getfield(L, 1, "Url");
  v3 = *(_QWORD *)(L + 96) - 16LL;
  if ( v3 != qword_180999D30 )
  {
    if ( *(_DWORD *)(v3 + 12) == 0 )
    {
      v73[0] = "Options must have a {}";
      v73[1] = 22;
      v69 = sub_180369120(&v81, v73, &Size);
      v70 = sub_18025B7E0(v69);
      luaL_argerrorL(L, 1, v70);
    }
    if ( v3 != qword_180999D30 )
    {
      v4 = *(_DWORD *)(v3 + 12);
      if ( v4 == 5 || v4 == 3 )
      {
        Size = 0;
        lua_tolstring(L, 0xFFFFFFFFLL, &Size);
        *(_QWORD *)(L + 96) -= 16LL;
        v102 = 0;
        v103 = 0;
        v104 = 0;
        sub_18025BD60(&v102);
        sub_18025EA80(&v76);
        v5 = &v102;
        if ( v104 > 0xF )
          v5 = (__int128 *)v102;
        if ( v103 < 7 || *(_DWORD *)v5 != 1886680168 || *((_WORD *)v5 + 2) != 12090 || *((_BYTE *)v5 + 6) != 47 )
        {
          v6 = &v102;
          if ( v104 > 0xF )
            v6 = (__int128 *)v102;
          if ( v103 < 8 || *(_QWORD *)v6 != 0x2F2F3A7370747468LL )
            luaL_argerrorL(L, 1, "Url needs to start with http:
        }
        v74 = 0;
        v75 = 0;
        sub_18025BD60(&v74);
        Size = (size_t)"Method";
        lua_getfield(L, 1, "Method");
        v7 = *(_QWORD *)(L + 96) - 16LL;
        if ( v7 != qword_180999D30 )
        {
          if ( *(_DWORD *)(v7 + 12) == 0 )
          {
            *(_QWORD *)(L + 96) = v7;
            sub_18025BB90(Buf2, &v74);
            goto LABEL_26;
          }
          if ( v7 != qword_180999D30 )
          {
            v8 = *(_DWORD *)(v7 + 12);
            if ( v8 == 5 || v8 == 3 )
            {
              Size = 0;
              lua_tolstring(L, 0xFFFFFFFFLL, &Size);
              *(_QWORD *)(L + 96) -= 16LL;
              *(_OWORD *)Buf2 = 0;
              v99 = 0;
              sub_18025BD60(Buf2);
LABEL_26:
              sub_18025EA80(&v74);
              v9 = Buf2;
              v10 = (void **)Buf2[0];
              v11 = v99.m128i_u64[1];
              if ( v99.m128i_i64[1] > 0xFuLL )
                v9 = (void **)Buf2[0];
              v12 = Buf2;
              if ( v99.m128i_i64[1] > 0xFuLL )
                v12 = (void **)Buf2[0];
              v13 = Buf2;
              if ( v99.m128i_i64[1] > 0xFuLL )
                v13 = (void **)Buf2[0];
              v14 = v99.m128i_i64[0];
              v15 = (void **)((char *)v13 + v99.m128i_i64[0]);
              if ( v12 != v15 )
              {
                v16 = (char *)v9 - (char *)v12;
                do
                {
                  *((_BYTE *)v12 + v16) = tolower(*(char *)v12);
                  v12 = (void **)((char *)v12 + 1);
                }
                while ( v12 != v15 );
                v11 = v99.m128i_u64[1];
                v14 = v99.m128i_i64[0];
                v10 = (void **)Buf2[0];
              }
              v17 = (__int64 (__fastcall ***)())&unk_18098CEE0;
              while ( 1 )
              {
                v18 = Buf2;
                if ( v11 > 0xF )
                  v18 = v10;
                v19 = (size_t)v17[2];
                v20 = (__int64 (__fastcall **)())v17;
                if ( (unsigned __int64)v17[3] > 0xF )
                  v20 = *v17;
                if ( v19 == v14 && (v19 == 0 || memcmp(v20, v18, v19) == 0) )
                  break;
                v17 += 4;
                if ( v17 == &off_18098CFC0 )
                  goto LABEL_117;
              }
              if ( v17 == &off_18098CFC0 )
LABEL_117:
                luaL_argerrorL(
                  L,
                  1,
                  "Method must be one of these 'GET', 'POST', 'PUT', 'PATCH', 'DELETE', 'HEAD', 'OPTIONS'");
              sub_180359B70(v110, L);
              sub_180359AD0(v109, L);
              sub_1803085B0(v100, 0);
              Size = (size_t)v73;
              LOBYTE(v73[0]) = 0;
              v73[1] = 0;
              sub_180311340(v73, v110);
              v74 = 0;
              v75 = 0u;
              sub_18025BD60(&v74);
              v21 = sub_1803083F0(v100, &v74);
              v22 = *(_BYTE *)v21;
              *(_BYTE *)v21 = v73[0];
              LOBYTE(v73[0]) = v22;
              v23 = *(_QWORD *)(v21 + 8);
              *(_QWORD *)(v21 + 8) = v73[1];
              v73[1] = v23;
              sub_180308020(&v73[1], LOBYTE(v73[0]));
              v80 = (__int128 *)v73;
              LOBYTE(v73[0]) = 0;
              v73[1] = 0;
              sub_180311340(v73, v109);
              v74 = 0;
              v75 = 0u;
              sub_18025BD60(&v74);
              v24 = sub_1803083F0(v100, &v74);
              v25 = *(_BYTE *)v24;
              *(_BYTE *)v24 = v73[0];
              LOBYTE(v73[0]) = v25;
              v26 = *(_QWORD *)(v24 + 8);
              *(_QWORD *)(v24 + 8) = v73[1];
              v73[1] = v26;
              sub_180308020(&v73[1], LOBYTE(v73[0]));
              v97 = 0;
              v27 = operator new(0x60u);
              *v27 = v27;
              v27[1] = v27;
              v27[2] = v27;
              *((_WORD *)v27 + 12) = 257;
              v97.m128i_i64[0] = (__int64)v27;
              v76 = 0;
              v77 = 0;
              sub_18025BD60(&v76);
              v78 = 0;
              v79 = 0;
              sub_18025BD60(&v78);
              sub_180369170(&v97, v73, &v76);
              sub_18025EA80(&v78);
              sub_18025EA80(&v76);
              v28 = sub_1803693A0(v100, &v76);
              v81 = 0;
              v82 = 0;
              sub_18025BD60(&v81);
              v83 = 0;
              v84 = 0;
              v83 = *(_OWORD *)v28;
              v84 = *(__m128i *)(v28 + 16);
              *(_BYTE *)v28 = 0;
              *(_QWORD *)(v28 + 16) = 0;
              *(_QWORD *)(v28 + 24) = 15;
              sub_180369170(&v97, v73, &v81);
              sub_18025EA80(&v83);
              sub_18025EA80(&v81);
              sub_18025EA80(&v76);
              v76 = 0;
              v77 = 0;
              sub_18025BD60(&v76);
              sub_18025BB90(&v78, v109);
              sub_180369170(&v97, v73, &v76);
              sub_18025EA80(&v78);
              sub_18025EA80(&v76);
              v76 = 0;
              v77 = 0;
              sub_18025BD60(&v76);
              sub_18025BB90(&v78, v110);
              sub_180369170(&v97, v73, &v76);
              sub_18025EA80(&v78);
              sub_18025EA80(&v76);
              lua_getfield(L, 1, "Headers");
              v29 = *(_QWORD *)(L + 96);
              v30 = v29 - 16;
              if ( v29 - 16 != qword_180999D30 )
              {
                if ( *(_DWORD *)(v30 + 12) == 0 )
                  goto LABEL_71;
                if ( v30 != qword_180999D30 && *(_DWORD *)(v30 + 12) == 6 )
                {
                  if ( (unsigned __int64)(v29 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                    && (unsigned int)luaD_checkstack(L, 1) == 0 )
                  {
LABEL_120:
                    luaG_pusherror(L, "stack overflow");
                    lua_error(L);
                  }
                  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
                  for ( *(_QWORD *)(L + 96) += 16LL; ; *(_QWORD *)(L + 96) -= 16LL )
                  {
                    if ( (*(_BYTE *)L & 4) != 0 )
                    {
                      *(_BYTE *)L &= ~4u;
                      v31 = *(_QWORD *)(L + 72);
                      *(_QWORD *)(L + 8) = *(_QWORD *)(v31 + 48);
                      *(_QWORD *)(v31 + 48) = L;
                    }
                    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                      && (unsigned int)luaD_checkstack(L, 1) == 0 )
                    {
                      goto LABEL_120;
                    }
                    v32 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
                    v33 = *(_QWORD *)(L + 96);
                    if ( v32 == 0 )
                      break;
                    *(_QWORD *)(L + 96) = v33 + 16;
                    if ( v33 - 16 == qword_180999D30
                      || (v34 = *(_DWORD *)(v33 - 16 + 12)) != 5 && v34 != 3
                      || v33 == qword_180999D30
                      || (v35 = *(_DWORD *)(v33 + 12)) != 5 && v35 != 3 )
                    {
                      luaL_argerrorL(L, 1, "Header key and value must be strings");
                    }
                    v36 = (_BYTE *)lua_tolstring(L, 0xFFFFFFFFLL, 0);
                    v37 = lua_tolstring(L, 4294967294LL, 0);
                    v74 = 0;
                    v75 = 0;
                    v38 = -1;
                    do
                      ++v38;
                    while ( *(_BYTE *)(v37 + v38) != 0 );
                    sub_18025BD60(&v74);
                    v39 = (void *)sub_180369770(&v97, &v74);
                    v40 = -1;
                    do
                      ++v40;
                    while ( v36[v40] != 0 );
                    sub_18025EB00(v39, v36, v40);
                    sub_18025EA80(&v74);
                  }
                  v29 = v33 - 16;
LABEL_71:
                  *(_QWORD *)(L + 96) = v29 - 16;
                  v74 = 0;
                  v75 = 0;
                  sub_18025BD60(&v74);
                  v41 = (void **)sub_180369770(&v97, &v74);
                  v42 = &qword_18098D080;
                  if ( v41 != &qword_18098D080 )
                  {
                    v43 = &qword_18098D080;
                    if ( (unsigned __int64)qword_18098D098 > 0xF )
                      v43 = (void **)qword_18098D080;
                    sub_18025EB00(v41, v43, qword_18098D090);
                  }
                  sub_18025EA80(&v74);
                  v74 = 0;
                  v75 = 0;
                  sub_18025BD60(&v74);
                  v44 = (void **)sub_180369770(&v97, &v74);
                  if ( v44 != &qword_18098D080 )
                  {
                    if ( (unsigned __int64)qword_18098D098 > 0xF )
                      v42 = (void **)qword_18098D080;
                    sub_18025EB00(v44, v42, qword_18098D090);
                  }
                  sub_18025EA80(&v74);
                  v105 = 1;
                  v106 = 0;
                  v107 = 0;
                  lua_getfield(L, 1, "Cookies");
                  v45 = *(_QWORD *)(L + 96);
                  v46 = v45 - 16;
                  if ( v45 - 16 == qword_180999D30 )
                    goto LABEL_126;
                  if ( *(_DWORD *)(v46 + 12) != 0 )
                  {
                    if ( v46 != qword_180999D30 && *(_DWORD *)(v46 + 12) == 6 )
                    {
                      if ( (unsigned __int64)(v45 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                        && (unsigned int)luaD_checkstack(L, 1) == 0 )
                      {
LABEL_122:
                        luaG_pusherror(L, "stack overflow");
                        lua_error(L);
                      }
                      *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
                      for ( *(_QWORD *)(L + 96) += 16LL; ; *(_QWORD *)(L + 96) -= 16LL )
                      {
                        if ( (*(_BYTE *)L & 4) != 0 )
                        {
                          *(_BYTE *)L &= ~4u;
                          v47 = *(_QWORD *)(L + 72);
                          *(_QWORD *)(L + 8) = *(_QWORD *)(v47 + 48);
                          *(_QWORD *)(v47 + 48) = L;
                        }
                        if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
                          && (unsigned int)luaD_checkstack(L, 1) == 0 )
                        {
                          goto LABEL_122;
                        }
                        v48 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
                        v49 = *(_QWORD *)(L + 96);
                        if ( v48 == 0 )
                          break;
                        *(_QWORD *)(L + 96) = v49 + 16;
                        if ( v49 - 16 == qword_180999D30
                          || (v50 = *(_DWORD *)(v49 - 16 + 12)) != 5 && v50 != 3
                          || v49 == qword_180999D30
                          || (v51 = *(_DWORD *)(v49 + 12)) != 5 && v51 != 3 )
                        {
                          luaL_argerrorL(L, 1, "Cookie key and value must be strings");
                        }
                        v76 = 0;
                        v77 = 0;
                        sub_18025BD60(&v76);
                        v81 = 0;
                        v82 = 0;
                        sub_18025BD60(&v81);
                        v52 = lua_tolstring(L, 0xFFFFFFFFLL, 0);
                        memset(v73, 0, sizeof(v73));
                        v53 = -1;
                        do
                          ++v53;
                        while ( *(_BYTE *)(v52 + v53) != 0 );
                        sub_18025BD60(v73);
                        v54 = lua_tolstring(L, 4294967294LL, 0);
                        v74 = 0;
                        v75 = 0;
                        v55 = -1;
                        do
                          ++v55;
                        while ( *(_BYTE *)(v54 + v55) != 0 );
                        sub_18025BD60(&v74);
                        sub_18025BB90(v85, &v74);
                        sub_18025BB90(&v86, v73);
                        sub_18025BB90(v88, &v81);
                        v90.m128i_i8[0] = 0;
                        sub_18025BB90(&v90.m128i_u64[1], &v76);
                        LOBYTE(v94) = 0;
                        v95 = 0;
                        sub_1803BCD30(&v105, v85);
                        sub_18025EA80(&v90.m128i_u64[1]);
                        sub_18025EA80(v88);
                        sub_18025EA80(&v86);
                        sub_18025EA80(v85);
                        sub_18025EA80(&v74);
                        sub_18025EA80(v73);
                        sub_18025EA80(&v81);
                        sub_18025EA80(&v76);
                      }
                      v45 = v49 - 16;
                      goto LABEL_103;
                    }
LABEL_126:
                    luaL_argerrorL(L, 1, "Cookies must be a table");
                  }
LABEL_103:
                  *(_QWORD *)(L + 96) = v45 - 16;
                  v108[0] = 0;
                  v108[1] = xmmword_18091A890;
                  LOBYTE(v108[0]) = 0;
                  lua_getfield(L, 1, "Body");
                  v56 = *(_QWORD *)(L + 96) - 16LL;
                  if ( v56 != qword_180999D30 )
                  {
                    if ( *(_DWORD *)(v56 + 12) == 0 )
                      goto LABEL_109;
                    if ( v56 != qword_180999D30 )
                    {
                      v57 = *(_DWORD *)(v56 + 12);
                      if ( v57 == 5 || v57 == 3 )
                      {
                        Size = 0;
                        v58 = (void *)lua_tolstring(L, 0xFFFFFFFFLL, &Size);
                        sub_18025EB00(v108, v58, Size);
LABEL_109:
                        *(_QWORD *)(L + 96) -= 16LL;
                        v59 = qword_18099F2F8;
                        if ( qword_18099F2F8 == 0 )
                        {
                          v60 = operator new(0x440u, 0x40u);
                          v61 = v60;
                          v80 = (__int128 *)v60;
                          if ( v60 != nullptr )
                          {
                            memset(v60, 0, 0x440u);
                            memset(v61, 0, 0x440u);
                            v59 = sub_180303020(v61);
                          }
                          else
                          {
                            v59 = 0;
                          }
                          qword_18099F2F8 = v59;
                        }
                        v80 = &v76;
                        sub_18025BB90(v85, &v102);
                        sub_18025BB90(&v86, Buf2);
                        sub_1803698C0(v88, &v97);
                        sub_18025BB90(&v89, v108);
                        sub_18035E0D0(v91, &v105);
                        v79.m128i_i64[1] = 0;
                        v62 = (char *)operator new(0x98u);
                        Size = (size_t)v62;
                        *(_QWORD *)v62 = ??_7?$_Func_impl_no_alloc_V<lambda_2>_?1??request_Latte__YAHPEAUlua_State___Z_XV?$shared_ptr_UActiveYieldRequest___std___std__6B_;
                        v73[0] = v62 + 8;
                        sub_18025BB90(v62 + 8, v85);
                        *(_OWORD *)(v62 + 40) = v86;
                        *(__m128i *)(v62 + 56) = v87;
                        v87 = (__m128i)xmmword_18091A890;
                        LOBYTE(v86) = 0;
                        sub_18036D520(v62 + 72, v88);
                        *(_OWORD *)(v62 + 88) = v89;
                        *(__m128i *)(v62 + 104) = v90;
                        v90 = (__m128i)xmmword_18091A890;
                        LOBYTE(v89) = 0;
                        v62[120] = v91[0];
                        v63 = v94;
                        v94 = 0;
                        v64 = v93;
                        v93 = 0;
                        v65 = v92;
                        v92 = 0;
                        *((_QWORD *)v62 + 16) = v65;
                        *((_QWORD *)v62 + 17) = v64;
                        *((_QWORD *)v62 + 18) = v63;
                        v79.m128i_i64[1] = (__int64)v62;
                        sub_1803B8AA0(v59, L, &v76);
                        sub_18036AFD0(&v92);
                        sub_18025EA80(&v89);
                        sub_18036A4C0(v88, v88);
                        sub_18025EA80(&v86);
                        sub_18025EA80(v85);
                        if ( *(_WORD *)(L + 24) > *(_WORD *)(L + 26) )
                          sub_1802C0E50(L, "attempt to yield across metamethod/C-call boundary");
                        *(_QWORD *)(L + 88) = *(_QWORD *)(L + 96) - 16LL;
                        *(_BYTE *)(L + 3) = 1;
                        sub_18025EA80(v108);
                        sub_18036AFD0(&v106);
                        sub_18036A4C0(&v97, &v97);
                        sub_180308020(v101, (unsigned __int8)v100[0]);
                        sub_18025EA80(v109);
                        sub_18025EA80(v110);
                        sub_18025EA80(Buf2);
                        sub_18025EA80(&v102);
                        return 0xFFFFFFFFLL;
                      }
                    }
                  }
                  luaL_argerrorL(L, 1, "Body must be a string");
                }
              }
              luaL_argerrorL(L, 1, "Headers must be a table");
            }
          }
        }
        v73[0] = "{} must be a string";
        v73[1] = 19;
        v71 = sub_180369120(&v76, v73, &Size);
        v72 = sub_18025B7E0(v71);
        luaL_argerrorL(L, 1, v72);
      }
    }
  }
  v73[0] = "{} must be a string";
  v73[1] = 19;
  v67 = sub_180369120(&v81, v73, &Size);
  v68 = sub_18025B7E0(v67);
  luaL_argerrorL(L, 1, v68);
}

