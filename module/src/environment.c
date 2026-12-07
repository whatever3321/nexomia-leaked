#include <lua.h>

int __iter(lua_State *L)
{
  unsigned __int64 v1;
  _QWORD *v3;
  __int64 v4;
  int v5;
  _OWORD *v6;
  __int64 v7;
  __int64 v8;
  _OWORD *v9;
  __int64 v10;
  _OWORD *v11;
  __int64 v12;
  __int64 v13;
  _QWORD *v14;
  unsigned __int64 v15;
  int v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  __int64 v22;

  v1 = *(_QWORD *)(L + 88);
  if ( v1 >= *(_QWORD *)(L + 96) || v1 == qword_180999D30 || *(_DWORD *)(v1 + 12) != 6 )
    tag_error(L, 1, 6);
  if ( (unsigned int)sub_1802B38C0(L, 1) != 0 && (unsigned int)lua_getfield(L, 0xFFFFFFFFLL, "__index") == 6 )
  {
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 0);
    lua_pushlstring(L, "kvs", 3);
    lua_setfield(L, 4294967294LL, "__mode");
    lua_setmetatable(L, 4294967294LL);
    v3 = (_QWORD *)(L + 96);
    if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL) )
    {
      if ( (unsigned int)luaD_checkstack(L, 1) == 0 )
        goto LABEL_52;
      v3 = (_QWORD *)(L + 96);
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    for ( *v3 += 16LL; ; *v3 -= 48LL )
    {
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v4 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v4 + 48);
        *(_QWORD *)(v4 + 48) = L;
      }
      if ( (unsigned __int64)(*v3 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_52;
      }
      v5 = sub_1802CD800(L, *(_QWORD *)(*v3 - 48LL), *v3 - 16LL);
      v6 = (_OWORD *)*v3;
      if ( v5 == 0 )
        break;
      *v3 = v6 + 1;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v7 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v7 + 48);
        *(_QWORD *)(v7 + 48) = L;
      }
      if ( (unsigned __int64)(*v3 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_52;
      }
      *(_OWORD *)*v3 = *(_OWORD *)(*v3 - 32LL);
      *v3 += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v8 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v8 + 48);
        *(_QWORD *)(v8 + 48) = L;
      }
      if ( (unsigned __int64)(*v3 + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_52;
      }
      *(_OWORD *)*v3 = *(_OWORD *)(*v3 - 32LL);
      v9 = (_OWORD *)*v3;
      v10 = *v3 - 16LL;
      *v3 += 16LL;
      luaV_settable(L, v9 - 4, v10);
    }
    v11 = v6 - 1;
    v12 = *(_QWORD *)(L + 56);
    *v3 = v11;
    if ( (unsigned __int64)(v11 + 1) > *(_QWORD *)(v12 + 16) && (unsigned int)luaD_checkstack(L, 1) == 0 )
    {
LABEL_52:
      luaG_pusherror(L, "stack overflow");
      lua_error(L);
    }
    *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
    for ( *(_QWORD *)(L + 96) += 16LL; ; *(_QWORD *)(L + 96) -= 48LL )
    {
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v13 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v13 + 48);
        *(_QWORD *)(v13 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_52;
      }
      v14 = *(_QWORD **)(L + 88);
      v15 = *(_QWORD *)(L + 96);
      if ( (unsigned __int64)v14 >= v15 )
        v14 = (_QWORD *)qword_180999D30;
      v16 = sub_1802CD800(L, *v14, v15 - 16);
      v17 = *(_QWORD *)(L + 96);
      if ( v16 == 0 )
        break;
      *(_QWORD *)(L + 96) = v17 + 16;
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
        goto LABEL_52;
      }
      *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
      *(_QWORD *)(L + 96) += 16LL;
      if ( (*(_BYTE *)L & 4) != 0 )
      {
        v19 = *(_QWORD *)(L + 72);
        *(_BYTE *)L &= ~4u;
        *(_QWORD *)(L + 8) = *(_QWORD *)(v19 + 48);
        *(_QWORD *)(v19 + 48) = L;
      }
      if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
        && (unsigned int)luaD_checkstack(L, 1) == 0 )
      {
        goto LABEL_52;
      }
      *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
      v20 = *(_QWORD *)(L + 96);
      *(_QWORD *)(L + 96) = v20 + 16;
      luaV_settable(L, v20 - 64, v20 - 16);
    }
    *(_QWORD *)(L + 96) = v17 - 16;
  }
  lua_getfield(L, 4294957294LL, "next");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v21 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v21 + 48);
    *(_QWORD *)(v21 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_52;
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  v22 = *(_QWORD *)(L + 96) + 16LL;
  *(_QWORD *)(L + 96) = v22;
  if ( (unsigned __int64)(v22 + 16) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    goto LABEL_52;
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  return 3;
}

int filtergc(lua_State *L)
{
  unsigned __int64 v2;
  const char *v3;
  _DWORD *v4;
  unsigned __int64 v5;
  __int64 v6;
  __int64 v7;
  int v8;
  char v9;
  _BYTE *v10;
  _QWORD *v11;
  __int64 v12;
  _QWORD *v13;
  __int64 v14;
  _QWORD *v15;
  __int64 v16;
  _QWORD *v17;
  __int64 v18;
  int v19;
  __int64 v20;
  __int64 v21;
  char *v22;
  _OWORD *v23;
  _QWORD *v24;
  __int64 v25;
  _QWORD *v26;
  __int64 v27;
  int v28;
  __int64 v29;
  __int64 v30;
  char *v31;
  _OWORD *v32;
  _QWORD *v33;
  __int64 v34;
  _OWORD *v35;
  _QWORD *v36;
  _DWORD *v37;
  int v38;
  bool v39;
  _QWORD *v40;
  _DWORD *v41;
  int v42;
  bool v43;
  _QWORD *v44;
  __int64 v45;
  _QWORD *v46;
  __int64 v47;
  _QWORD *v48;
  __int64 v49;
  _QWORD *v50;
  __int64 v51;
  int v52;
  void *v53;
  void *v54;
  __int64 *v55;
  __int64 v56;
  char v57;
  __int64 i;
  unsigned __int64 v59;
  __int64 v60;
  _BYTE *v61;
  _BYTE *v62;
  _QWORD *v63;
  char *v64;
  __int64 v65;
  char v66;
  char *v67;
  _QWORD *v68;
  __int64 v69;
  _QWORD *v70;
  __int64 v71;
  int v72;
  __int64 v73;
  __int64 v74;
  _QWORD *v75;
  _OWORD *v76;
  _QWORD *v77;
  __int64 v78;
  _QWORD *v79;
  __int64 v80;
  int v81;
  __int64 v82;
  __int64 v83;
  char *v84;
  _OWORD *v85;
  _QWORD *v86;
  __int64 v87;
  _QWORD *v88;
  __int64 v89;
  int v90;
  __int64 v91;
  __int64 v92;
  __int64 v93;
  char *v94;
  _OWORD *v95;
  _OWORD *v96;
  _QWORD *v97;
  __int64 v98;
  int v99;
  void *v100;
  __int64 *v101;
  __int64 v102;
  char v103;
  __int64 j;
  unsigned __int64 v105;
  __int64 v106;
  _BYTE *v107;
  _BYTE *v108;
  _QWORD *v109;
  __int128 v111;
  __int128 v112;
  __int128 v113;
  void **v114;
  void **v115;
  _BYTE *v116;
  _QWORD *v117;
  void *v118;
  __int128 v119;
  char v120;
  _BYTE v121[7];
  void *Block;
  int v123;

  v117 = L;
  v2 = L[11] + 16LL;
  if ( v2 >= L[12] )
    v2 = qword_180999D30;
  if ( v2 == qword_180999D30 || *(_DWORD *)(v2 + 12) != 6 )
    tag_error(L, 2, 6);
  v3 = (const char *)lua_tolstring(L, 1, 0);
  if ( v3 == nullptr )
    tag_error(L, 1, 5);
  v4 = (_DWORD *)(v117[11] + 32LL);
  v5 = v117[12];
  v6 = (__int64)v4;
  if ( (unsigned __int64)v4 >= v5 )
    v6 = qword_180999D30;
  if ( v6 == qword_180999D30 || *(int *)(v6 + 12) <= 0 )
    goto LABEL_20;
  v7 = v117[11] + 32LL;
  if ( (unsigned __int64)v4 >= v5 )
    v7 = qword_180999D30;
  if ( v7 == qword_180999D30 || *(_DWORD *)(v7 + 12) != 1 )
    tag_error(v117, 3, 1);
  if ( (unsigned __int64)v4 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  v8 = v4[3];
  if ( v8 == 0 || v8 == 1 && *v4 == 0 )
LABEL_20:
    v9 = 0;
  else
    v9 = 1;
  v120 = v9;
  if ( strcmp(v3, "function") == 0 )
  {
    v10 = operator new(0xA8u);
    memset(v10, 0, 0xA8u);
    v10[120] = 1;
    Block = v10;
    lua_getfield(v117, 2, "Name");
    v11 = v117;
    v12 = v117[12] - 16LL;
    if ( v12 != qword_180999D30 && *(int *)(v12 + 12) > 0 )
    {
      *(_QWORD *)&v111 = lua_tolstring(v117, 0xFFFFFFFFLL, 0);
      BYTE8(v111) = 1;
      *(_OWORD *)Block = v111;
      v11 = v117;
    }
    v11[12] -= 16LL;
    lua_getfield(v117, 2, "Source");
    v13 = v117;
    v14 = v117[12] - 16LL;
    if ( v14 != qword_180999D30 && *(int *)(v14 + 12) > 0 )
    {
      *(_QWORD *)&v111 = lua_tolstring(v117, 0xFFFFFFFFLL, 0);
      BYTE8(v111) = 1;
      *((_OWORD *)Block + 1) = v111;
      v13 = v117;
    }
    v13[12] -= 16LL;
    lua_getfield(v117, 2, "Constants");
    v15 = v117;
    v16 = v117[12];
    if ( v16 - 16 != qword_180999D30 && *(int *)(v16 - 16 + 12) > 0 )
    {
      if ( (unsigned __int64)(v16 + 16) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
      {
        luaG_pusherror(v117, "stack overflow");
        lua_error(v117);
      }
      *(_DWORD *)(v117[12] + 12LL) = 0;
      v15[12] += 16LL;
      while ( 1 )
      {
        while ( 1 )
        {
          v17 = v117;
          if ( (*(_BYTE *)v117 & 4) != 0 )
          {
            *(_BYTE *)v117 &= ~4u;
            v18 = v17[9];
            v17[1] = *(_QWORD *)(v18 + 48);
            *(_QWORD *)(v18 + 48) = v17;
          }
          if ( (unsigned __int64)(v17[12] + 16LL) > *(_QWORD *)(v17[7] + 16LL)
            && (unsigned int)luaD_checkstack(v17, 1) == 0 )
          {
            luaG_pusherror(v17, "stack overflow");
            lua_error(v17);
          }
          v19 = sub_1802CD800(v17, *(_QWORD *)(v17[12] - 32LL), v17[12] - 16LL);
          v20 = v17[12];
          if ( v19 == 0 )
          {
            v17[12] = v20 - 16;
            v15 = v117;
            goto LABEL_47;
          }
          v17[12] = v20 + 16;
          v21 = v117[12] - 16LL;
          if ( v21 != qword_180999D30 && *(int *)(v21 + 12) > 0 )
            break;
LABEL_45:
          v117[12] -= 16LL;
        }
        v22 = (char *)Block + 32;
        if ( v21 == qword_180999D30 )
          v21 = 0;
        v23 = *((_OWORD **)Block + 5);
        if ( v23 == *((_OWORD **)Block + 6) )
        {
          sub_1802867E0(v22, v23, v21);
          goto LABEL_45;
        }
        *v23 = *(_OWORD *)v21;
        *((_QWORD *)v22 + 1) += 16LL;
        v117[12] -= 16LL;
      }
    }
LABEL_47:
    v15[12] -= 16LL;
    lua_getfield(v117, 2, "Upvalues");
    v24 = v117;
    v25 = v117[12];
    if ( v25 - 16 != qword_180999D30 && *(int *)(v25 - 16 + 12) > 0 )
    {
      if ( (unsigned __int64)(v25 + 16) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
      {
        luaG_pusherror(v117, "stack overflow");
        lua_error(v117);
      }
      *(_DWORD *)(v117[12] + 12LL) = 0;
      v24[12] += 16LL;
      while ( 1 )
      {
        while ( 1 )
        {
          v26 = v117;
          if ( (*(_BYTE *)v117 & 4) != 0 )
          {
            *(_BYTE *)v117 &= ~4u;
            v27 = v26[9];
            v26[1] = *(_QWORD *)(v27 + 48);
            *(_QWORD *)(v27 + 48) = v26;
          }
          if ( (unsigned __int64)(v26[12] + 16LL) > *(_QWORD *)(v26[7] + 16LL)
            && (unsigned int)luaD_checkstack(v26, 1) == 0 )
          {
            luaG_pusherror(v26, "stack overflow");
            lua_error(v26);
          }
          v28 = sub_1802CD800(v26, *(_QWORD *)(v26[12] - 32LL), v26[12] - 16LL);
          v29 = v26[12];
          if ( v28 == 0 )
          {
            v26[12] = v29 - 16;
            v24 = v117;
            goto LABEL_66;
          }
          v26[12] = v29 + 16;
          v30 = v117[12] - 16LL;
          if ( v30 != qword_180999D30 && *(int *)(v30 + 12) > 0 )
            break;
LABEL_64:
          v117[12] -= 16LL;
        }
        v31 = (char *)Block + 56;
        if ( v30 == qword_180999D30 )
          v30 = 0;
        v32 = *((_OWORD **)Block + 8);
        if ( v32 == *((_OWORD **)Block + 9) )
        {
          sub_1802867E0(v31, v32, v30);
          goto LABEL_64;
        }
        *v32 = *(_OWORD *)v30;
        *((_QWORD *)v31 + 1) += 16LL;
        v117[12] -= 16LL;
      }
    }
LABEL_66:
    v24[12] -= 16LL;
    lua_getfield(v117, 2, "Hash");
    v33 = v117;
    v34 = v117[12] - 16LL;
    if ( v34 != qword_180999D30 && *(int *)(v34 + 12) > 0 )
    {
      *(_QWORD *)&v111 = 0;
      lua_tolstring(v117, 0xFFFFFFFFLL, &v111);
      v112 = 0;
      v113 = 0u;
      sub_18025BD60(&v112);
      v35 = Block;
      if ( *((_BYTE *)Block + 112) != 0 )
      {
        sub_18025BAB0((char *)Block + 80, &v112);
      }
      else
      {
        *((_OWORD *)Block + 5) = v112;
        v35[6] = v113;
        *(_QWORD *)&v113 = 0;
        *((_QWORD *)&v113 + 1) = 15;
        LOBYTE(v112) = 0;
        *((_BYTE *)v35 + 112) = 1;
      }
      sub_18025EA80(&v112);
      v33 = v117;
    }
    v33[12] -= 16LL;
    lua_getfield(v117, 2, "IgnoreExecutor");
    v36 = v117;
    v37 = (_DWORD *)(v117[12] - 16LL);
    if ( v37 != (_DWORD *)qword_180999D30 )
    {
      v38 = v37[3];
      if ( v38 > 0 )
      {
        v39 = v38 != 1 || *v37 != 0;
        *((_BYTE *)Block + 120) = v39;
        v36 = v117;
      }
    }
    v36[12] -= 16LL;
    lua_getfield(v117, 2, "IgnoreSyn");
    v40 = v117;
    v41 = (_DWORD *)(v117[12] - 16LL);
    if ( v41 != (_DWORD *)qword_180999D30 )
    {
      v42 = v41[3];
      if ( v42 > 0 )
      {
        v43 = v42 != 1 || *v41 != 0;
        *((_BYTE *)Block + 120) = v43;
        v40 = v117;
      }
    }
    v40[12] -= 16LL;
    lua_getfield(v117, 2, "StartLine");
    v44 = v117;
    v45 = v117[12] - 16LL;
    if ( v45 != qword_180999D30 && *(int *)(v45 + 12) > 0 )
    {
      LODWORD(v111) = lua_tointegerx(v117, 0xFFFFFFFFLL, 0);
      BYTE4(v111) = 1;
      *((_QWORD *)Block + 18) = v111;
      v44 = v117;
    }
    v44[12] -= 16LL;
    lua_getfield(v117, 2, "UpvalueCount");
    v46 = v117;
    v47 = v117[12] - 16LL;
    if ( v47 != qword_180999D30 && *(int *)(v47 + 12) > 0 )
    {
      LODWORD(v111) = lua_tointegerx(v117, 0xFFFFFFFFLL, 0);
      BYTE4(v111) = 1;
      *((_QWORD *)Block + 19) = v111;
      v46 = v117;
    }
    v46[12] -= 16LL;
    lua_getfield(v117, 2, "ConstantCount");
    v48 = v117;
    v49 = v117[12] - 16LL;
    if ( v49 != qword_180999D30 && *(int *)(v49 + 12) > 0 )
    {
      LODWORD(v111) = lua_tointegerx(v117, 0xFFFFFFFFLL, 0);
      BYTE4(v111) = 1;
      *((_QWORD *)Block + 20) = v111;
      v48 = v117;
    }
    v48[12] -= 16LL;
    lua_getfield(v117, 2, "Environment");
    v50 = v117;
    v51 = v117[12] - 16LL;
    if ( v51 != qword_180999D30 )
    {
      v52 = *(_DWORD *)(v51 + 12);
      if ( v52 > 0 && v51 != qword_180999D30 && v52 == 6 )
      {
        if ( v51 == qword_180999D30 )
          v51 = 0;
        *(_QWORD *)&v111 = *(_QWORD *)v51;
        BYTE8(v111) = 1;
        *((_OWORD *)Block + 8) = v111;
        v50 = v117;
      }
    }
    v50[12] -= 16LL;
    v121[0] = 0;
    if ( v120 == 0 )
      lua_createtable(v117, 0, 0);
    v123 = 1;
    v53 = (void *)qword_18099F350;
    if ( qword_18099F350 == 0 )
    {
      v53 = operator new(1u);
      qword_18099F350 = (__int64)v53;
    }
    *(_QWORD *)&v119 = v53;
    v54 = (void *)qword_18099F338;
    if ( qword_18099F338 == 0 )
    {
      v54 = operator new(1u);
      qword_18099F338 = (__int64)v54;
    }
    v118 = v54;
    *(_QWORD *)&v112 = &v117;
    *((_QWORD *)&v112 + 1) = &Block;
    *(_QWORD *)&v113 = &v123;
    *((_QWORD *)&v113 + 1) = &v120;
    v114 = (void **)&v119;
    v115 = &v118;
    v116 = v121;
    v55 = (__int64 *)v117[9];
    v56 = *v55;
    *v55 = -1;
    v57 = 0;
    for ( i = v55[101]; i != 0; i = *(_QWORD *)(i + 8) )
    {
      if ( v57 != 0 )
        break;
      _mm_prefetch(*(const char **)(i + 8), 1);
      v59 = *(int *)(i + 36);
      if ( byte_18098CA58 != 0 && *(_DWORD *)(i + 56) == 1 )
        v60 = *(_QWORD *)(i + 64);
      else
        v60 = i + 64;
      v61 = (_BYTE *)(v60 + v59 + *(int *)(i + 48));
      v62 = (_BYTE *)(v60 + (int)((*(int *)(i + 32) - 64LL) / v59 * v59));
      if ( *(_DWORD *)(i + 52) != 0 && v61 != v62 )
      {
        do
        {
          if ( v61[1] != 0 && ((*v61 ^ ~*((_BYTE *)v55 + 68) & 3) & 0xB) != 0 )
            v57 = sub_180327850(&v112, v61, (unsigned int)v59);
          v61 += v59;
        }
        while ( v61 != v62 );
      }
    }
    *v55 = v56;
    if ( v120 != 0 && v121[0] == 0 )
    {
      v63 = v117;
      if ( (unsigned __int64)(v117[12] + 16LL) > *(_QWORD *)(v117[7] + 16LL)
        && (unsigned int)luaD_checkstack(v117, 1) == 0 )
      {
        luaG_pusherror(v63, "stack overflow");
        lua_error(v63);
      }
      *(_DWORD *)(v63[12] + 12LL) = 0;
      v63[12] += 16LL;
    }
    v64 = (char *)Block;
    if ( Block != nullptr )
    {
      if ( *((_BYTE *)Block + 112) != 0 )
        sub_18025EA80((char *)Block + 80);
      sub_18025E580(v64 + 56);
      sub_18025E580(v64 + 32);
      goto LABEL_223;
    }
    return 1;
  }
  v65 = 0;
  do
  {
    v66 = v3[v65++];
    if ( v66 != aTable_0[v65 - 1] )
      luaL_argerrorL(v117, 1, "'function' or 'table'");
  }
  while ( v65 != 6 );
  v67 = (char *)operator new(0x58u);
  *((_QWORD *)v67 + 9) = 0;
  *(_DWORD *)(v67 + 81) = 0;
  *(_WORD *)(v67 + 85) = 0;
  v67[87] = 0;
  *(_QWORD *)v67 = 0;
  *((_QWORD *)v67 + 1) = 0;
  *((_QWORD *)v67 + 2) = 0;
  *((_QWORD *)v67 + 3) = 0;
  *((_QWORD *)v67 + 4) = 0;
  *((_QWORD *)v67 + 5) = 0;
  *((_QWORD *)v67 + 6) = 0;
  *((_QWORD *)v67 + 7) = 0;
  *((_QWORD *)v67 + 8) = 0;
  v67[80] = 0;
  Block = v67;
  lua_getfield(v117, 2, "Keys");
  v68 = v117;
  v69 = v117[12];
  if ( v69 - 16 != qword_180999D30 && *(int *)(v69 - 16 + 12) > 0 )
  {
    if ( (unsigned __int64)(v69 + 16) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
    {
      luaG_pusherror(v117, "stack overflow");
      lua_error(v117);
    }
    *(_DWORD *)(v117[12] + 12LL) = 0;
    v68[12] += 16LL;
    while ( 1 )
    {
      while ( 1 )
      {
        v70 = v117;
        if ( (*(_BYTE *)v117 & 4) != 0 )
        {
          *(_BYTE *)v117 &= ~4u;
          v71 = v70[9];
          v70[1] = *(_QWORD *)(v71 + 48);
          *(_QWORD *)(v71 + 48) = v70;
        }
        if ( (unsigned __int64)(v70[12] + 16LL) > *(_QWORD *)(v70[7] + 16LL) && (unsigned int)luaD_checkstack(v70, 1) == 0 )
        {
          luaG_pusherror(v70, "stack overflow");
          lua_error(v70);
        }
        v72 = sub_1802CD800(v70, *(_QWORD *)(v70[12] - 32LL), v70[12] - 16LL);
        v73 = v70[12];
        if ( v72 == 0 )
        {
          v70[12] = v73 - 16;
          v68 = v117;
          goto LABEL_152;
        }
        v70[12] = v73 + 16;
        v74 = v117[12] - 16LL;
        if ( v74 != qword_180999D30 && *(int *)(v74 + 12) > 0 )
          break;
LABEL_150:
        v117[12] -= 16LL;
      }
      if ( v74 == qword_180999D30 )
        v74 = 0;
      v75 = Block;
      v76 = *((_OWORD **)Block + 1);
      if ( v76 == *((_OWORD **)Block + 2) )
      {
        sub_1802867E0(Block, v76, v74);
        goto LABEL_150;
      }
      *v76 = *(_OWORD *)v74;
      v75[1] += 16LL;
      v117[12] -= 16LL;
    }
  }
LABEL_152:
  v68[12] -= 16LL;
  lua_getfield(v117, 2, "Values");
  v77 = v117;
  v78 = v117[12];
  if ( v78 - 16 != qword_180999D30 && *(int *)(v78 - 16 + 12) > 0 )
  {
    if ( (unsigned __int64)(v78 + 16) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
    {
      luaG_pusherror(v117, "stack overflow");
      lua_error(v117);
    }
    *(_DWORD *)(v117[12] + 12LL) = 0;
    v77[12] += 16LL;
    while ( 1 )
    {
      while ( 1 )
      {
        v79 = v117;
        if ( (*(_BYTE *)v117 & 4) != 0 )
        {
          *(_BYTE *)v117 &= ~4u;
          v80 = v79[9];
          v79[1] = *(_QWORD *)(v80 + 48);
          *(_QWORD *)(v80 + 48) = v79;
        }
        if ( (unsigned __int64)(v79[12] + 16LL) > *(_QWORD *)(v79[7] + 16LL) && (unsigned int)luaD_checkstack(v79, 1) == 0 )
        {
          luaG_pusherror(v79, "stack overflow");
          lua_error(v79);
        }
        v81 = sub_1802CD800(v79, *(_QWORD *)(v79[12] - 32LL), v79[12] - 16LL);
        v82 = v79[12];
        if ( v81 == 0 )
        {
          v79[12] = v82 - 16;
          v77 = v117;
          goto LABEL_171;
        }
        v79[12] = v82 + 16;
        v83 = v117[12] - 16LL;
        if ( v83 != qword_180999D30 && *(int *)(v83 + 12) > 0 )
          break;
LABEL_169:
        v117[12] -= 16LL;
      }
      v84 = (char *)Block + 24;
      if ( v83 == qword_180999D30 )
        v83 = 0;
      v85 = *((_OWORD **)Block + 4);
      if ( v85 == *((_OWORD **)Block + 5) )
      {
        sub_1802867E0(v84, v85, v83);
        goto LABEL_169;
      }
      *v85 = *(_OWORD *)v83;
      *((_QWORD *)v84 + 1) += 16LL;
      v117[12] -= 16LL;
    }
  }
LABEL_171:
  v77[12] -= 16LL;
  lua_getfield(v117, 2, "KeyValuePairs");
  v86 = v117;
  v87 = v117[12];
  if ( v87 - 16 != qword_180999D30 && *(int *)(v87 - 16 + 12) > 0 )
  {
    if ( (unsigned __int64)(v87 + 16) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
    {
      luaG_pusherror(v117, "stack overflow");
      lua_error(v117);
    }
    *(_DWORD *)(v117[12] + 12LL) = 0;
    v86[12] += 16LL;
    while ( 1 )
    {
      while ( 1 )
      {
        v88 = v117;
        if ( (*(_BYTE *)v117 & 4) != 0 )
        {
          *(_BYTE *)v117 &= ~4u;
          v89 = v88[9];
          v88[1] = *(_QWORD *)(v89 + 48);
          *(_QWORD *)(v89 + 48) = v88;
        }
        if ( (unsigned __int64)(v88[12] + 16LL) > *(_QWORD *)(v88[7] + 16LL) && (unsigned int)luaD_checkstack(v88, 1) == 0 )
        {
          luaG_pusherror(v88, "stack overflow");
          lua_error(v88);
        }
        v90 = sub_1802CD800(v88, *(_QWORD *)(v88[12] - 32LL), v88[12] - 16LL);
        v91 = v88[12];
        if ( v90 == 0 )
        {
          v88[12] = v91 - 16;
          v86 = v117;
          goto LABEL_192;
        }
        v88[12] = v91 + 16;
        v92 = v117[12];
        v93 = v92 - 16;
        if ( v92 - 16 != qword_180999D30 && *(int *)(v93 + 12) > 0 )
          break;
LABEL_190:
        v117[12] -= 16LL;
      }
      v94 = (char *)Block + 48;
      if ( v93 == qword_180999D30 )
        v93 = 0;
      v95 = (_OWORD *)(v92 - 32);
      if ( v95 == (_OWORD *)qword_180999D30 )
        v95 = nullptr;
      v96 = *((_OWORD **)Block + 7);
      if ( v96 == *((_OWORD **)Block + 8) )
      {
        sub_18032AE50(v94, v96, v95, v93);
        goto LABEL_190;
      }
      *v96 = *v95;
      v96[1] = *(_OWORD *)v93;
      *((_QWORD *)v94 + 1) += 32LL;
      v117[12] -= 16LL;
    }
  }
LABEL_192:
  v86[12] -= 16LL;
  lua_getfield(v117, 2, "Metatable");
  v97 = v117;
  v98 = v117[12] - 16LL;
  if ( v98 != qword_180999D30 )
  {
    v99 = *(_DWORD *)(v98 + 12);
    if ( v99 > 0 && v98 != qword_180999D30 && v99 == 6 )
    {
      if ( v98 == qword_180999D30 )
        v98 = 0;
      *(_QWORD *)&v119 = *(_QWORD *)v98;
      BYTE8(v119) = 1;
      *(_OWORD *)((char *)Block + 72) = v119;
      v97 = v117;
    }
  }
  v97[12] -= 16LL;
  v121[0] = 0;
  if ( v120 == 0 )
    lua_createtable(v117, 0, 0);
  v123 = 1;
  v100 = (void *)qword_18099F338;
  if ( qword_18099F338 == 0 )
  {
    v100 = operator new(1u);
    qword_18099F338 = (__int64)v100;
  }
  v118 = v100;
  *(_QWORD *)&v112 = &v117;
  *((_QWORD *)&v112 + 1) = &Block;
  *(_QWORD *)&v113 = &v123;
  *((_QWORD *)&v113 + 1) = &v120;
  v114 = &v118;
  v115 = (void **)v121;
  v101 = (__int64 *)v117[9];
  v102 = *v101;
  *v101 = -1;
  v103 = 0;
  for ( j = v101[101]; j != 0; j = *(_QWORD *)(j + 8) )
  {
    if ( v103 != 0 )
      break;
    _mm_prefetch(*(const char **)(j + 8), 1);
    v105 = *(int *)(j + 36);
    if ( byte_18098CA58 != 0 && *(_DWORD *)(j + 56) == 1 )
      v106 = *(_QWORD *)(j + 64);
    else
      v106 = j + 64;
    v107 = (_BYTE *)(v105 + v106 + *(int *)(j + 48));
    v108 = (_BYTE *)(v106 + (int)(v105 * ((*(int *)(j + 32) - 64LL) / v105)));
    if ( *(_DWORD *)(j + 52) != 0 && v107 != v108 )
    {
      do
      {
        if ( v107[1] != 0 && ((*v107 ^ ~*((_BYTE *)v101 + 68) & 3) & 0xB) != 0 )
          v103 = sub_180328490(&v112, v107, (unsigned int)v105);
        v107 += v105;
      }
      while ( v107 != v108 );
    }
  }
  *v101 = v102;
  if ( v120 != 0 && v121[0] == 0 )
  {
    v109 = v117;
    if ( (unsigned __int64)(v117[12] + 16LL) > *(_QWORD *)(v117[7] + 16LL) && (unsigned int)luaD_checkstack(v117, 1) == 0 )
    {
      luaG_pusherror(v109, "stack overflow");
      lua_error(v109);
    }
    *(_DWORD *)(v109[12] + 12LL) = 0;
    v109[12] += 16LL;
  }
  v64 = (char *)Block;
  if ( Block != nullptr )
  {
    sub_18025E8D0((char *)Block + 48);
    sub_18025E580(v64 + 24);
    sub_18025E580(v64);
LABEL_223:
    j_j_free_0(v64);
  }
  return 1;
}

int fireclickdetector(lua_State *L)
{
  _DWORD *v2;
  unsigned __int64 v3;
  _DWORD *v4;
  __int64 v5;
  __int64 v6;
  int v7;
  __int64 v8;
  __int64 v9;
  __int64 v10;
  unsigned __int64 v11;
  const char *v12;
  __int64 v13;
  __int64 v14;
  int v15;
  char v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  int v20;
  int v21;
  __int64 v22;
  __int64 v23;
  __int64 v24;
  void **v25;
  void **v26;
  unsigned __int64 v27;
  size_t v28;
  __int64 v29;
  void **v30;
  __int64 v31;
  void **v32;
  void **v33;
  void *Buf1[2];
  size_t Size;
  unsigned __int64 v37;

  v2 = *(_DWORD **)(L + 88);
  v3 = *(_QWORD *)(L + 96);
  v4 = v2;
  v5 = qword_180999D30;
  if ( (unsigned __int64)v2 >= v3 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v6 = (__int64)v2;
  if ( (unsigned __int64)v2 >= v3 )
    v6 = qword_180999D30;
  v7 = *(_DWORD *)(v6 + 12);
  if ( v7 == 8 )
  {
    v8 = *(_QWORD *)v6 + 16LL;
  }
  else if ( v7 == 2 )
  {
    v8 = *(_QWORD *)v6;
  }
  else
  {
    v8 = 0;
  }
  v9 = *(_QWORD *)v8;
  if ( *(_WORD *)(*(_QWORD *)(*(_QWORD *)v8 + 24LL) + 448LL) != 152 )
    luaL_errorL(L, "Instance<1> excepted ClickDetector");
  v10 = (__int64)(v2 + 4);
  if ( (unsigned __int64)(v2 + 4) >= v3 )
    v10 = qword_180999D30;
  if ( v10 != qword_180999D30 && *(int *)(v10 + 12) > 0 )
  {
    luaL_checknumber(L, 2);
    v5 = qword_180999D30;
  }
  v11 = *(_QWORD *)(L + 88) + 32LL;
  if ( v11 >= *(_QWORD *)(L + 96) )
    v11 = v5;
  if ( v11 == v5 || *(int *)(v11 + 12) <= 0 )
  {
    v12 = "MouseClick";
  }
  else
  {
    v12 = (const char *)lua_tolstring(L, 3, 0);
    if ( v12 == nullptr )
      tag_error(L, 3, 5);
  }
  *(_OWORD *)Buf1 = 0;
  Size = 0;
  v37 = 0;
  v13 = -1;
  do
    ++v13;
  while ( v12[v13] != 0 );
  sub_18025BD60(Buf1);
  if ( qword_18099F348 == 0 )
    qword_18099F348 = (__int64)operator new(1u);
  v14 = *(_QWORD *)(L + 16);
  v15 = *(_DWORD *)(v14 + 64);
  if ( v14 != 0 && (*(_BYTE *)(v14 + 56) & 0x40) != 0 )
  {
    v16 = 1;
    v17 = 0x203FFFFFFFFFFF7FLL;
  }
  else
  {
    v16 = 0;
    v17 = 0x203FFFFFFFFFFF3FLL;
  }
  *(_DWORD *)(v14 + 64) = 8;
  *(_QWORD *)(v14 + 56) = v17;
  v18 = qword_18099F098(*(_QWORD *)qword_18099F080);
  if ( v18 != 0 )
  {
    *(_DWORD *)v18 = 8;
    *(_QWORD *)(v18 + 40) = v17;
  }
  lua_getfield(L, 4294957294LL, "game");
  lua_getfield(L, 0xFFFFFFFFLL, "GetService");
  if ( (*(_BYTE *)L & 4) != 0 )
  {
    *(_BYTE *)L &= ~4u;
    v19 = *(_QWORD *)(L + 72);
    *(_QWORD *)(L + 8) = *(_QWORD *)(v19 + 48);
    *(_QWORD *)(v19 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_OWORD *)*(_QWORD *)(L + 96) = *(_OWORD *)(*(_QWORD *)(L + 96) - 32LL);
  *(_QWORD *)(L + 96) += 16LL;
  lua_pushlstring(L, "Players", 7);
  sub_1802C1410(L, *(_QWORD *)(L + 96) - 48LL, 1, 0);
  lua_getfield(L, 0xFFFFFFFFLL, "LocalPlayer");
  LOBYTE(v20) = 1;
  sub_1803B6D20(v21, L, v15, v20, v16);
  v22 = *(_QWORD *)(L + 96);
  if ( *(_DWORD *)(v22 - 4) != 8 || *(_BYTE *)((v23 = *(_QWORD *)(v22 - 16)) + 3) != 25 )
    luaL_errorL(L, "LocalPlayer not present");
  v24 = *(_QWORD *)(v23 + 16);
  *(_QWORD *)(L + 96) = v22 - 48;
  v25 = Buf1;
  v26 = (void **)Buf1[0];
  v27 = v37;
  if ( v37 > 0xF )
    v25 = (void **)Buf1[0];
  v28 = Size;
  if ( Size == 10 && memcmp(v25, "MouseClick", 0xAu) == 0 )
  {
    qword_18099C8F8(v9, v29, v24);
  }
  else
  {
    v30 = Buf1;
    if ( v27 > 0xF )
      v30 = v26;
    if ( v28 == 15 && memcmp(v30, "RightMouseClick", 0xFu) == 0 )
    {
      qword_18099C858(v9, v31, v24);
    }
    else
    {
      v32 = Buf1;
      if ( v27 > 0xF )
        v32 = v26;
      if ( v28 == 15 && memcmp(v32, "MouseHoverEnter", 0xFu) == 0 )
      {
        qword_18099C8B8(v9, v24);
      }
      else
      {
        v33 = Buf1;
        if ( v27 > 0xF )
          v33 = v26;
        if ( v28 == 15 && memcmp(v33, "MouseHoverLeave", 0xFu) == 0 )
          qword_18099C898(v9, v24);
      }
    }
  }
  sub_18025EA80(Buf1);
  return 0;
}

int fireproximityprompt(lua_State *L)
{
  unsigned __int64 v1;
  unsigned __int64 v2;
  _DWORD *v3;
  int v4;
  _QWORD *v5;

  v1 = *(_QWORD *)(L + 88);
  v2 = *(_QWORD *)(L + 96);
  v3 = (_DWORD *)v1;
  if ( v1 >= v2 )
    v3 = (_DWORD *)qword_180999D30;
  if ( v3[3] != 8 || *(_BYTE *)(*(_QWORD *)v3 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  if ( v1 >= v2 )
    v1 = qword_180999D30;
  v4 = *(_DWORD *)(v1 + 12);
  if ( v4 == 8 )
  {
    v5 = (_QWORD *)(*(_QWORD *)v1 + 16LL);
  }
  else if ( v4 == 2 )
  {
    v5 = *(_QWORD **)v1;
  }
  else
  {
    v5 = nullptr;
  }
  if ( *(_WORD *)(*(_QWORD *)(*v5 + 24LL) + 448LL) != 595 )
    luaL_errorL(L, "Instance<1> excepted ProximityPrompt");
  qword_18099C938(*v5);
  return 0;
}

int firetouchinterest(lua_State *L)
{
  __int64 v1;
  _DWORD *v3;
  _DWORD *v4;
  unsigned __int64 v5;
  _DWORD *v6;
  _DWORD *v7;
  __int64 v8;
  int v9;
  _DWORD *v10;
  int v11;
  __int64 v12;
  unsigned int v13;
  unsigned __int64 v14;
  __int64 v15;
  int v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  __int64 v20;
  __int64 v21;
  int v22;
  __int64 v23;
  __int64 v24;
  __int64 v25;
  __int64 v26;
  __int64 v27;
  __int64 v28;

  v1 = qword_180999D30;
  v3 = *(_DWORD **)(L + 88);
  v4 = v3;
  v5 = *(_QWORD *)(L + 96);
  if ( (unsigned __int64)v3 >= v5 )
    v4 = (_DWORD *)qword_180999D30;
  if ( v4[3] != 8 || *(_BYTE *)(*(_QWORD *)v4 + 3LL) != 25 )
    luaL_typeerrorL(L, 1, "Instance");
  v6 = v3 + 4;
  if ( (unsigned __int64)(v3 + 4) >= v5 )
    v6 = (_DWORD *)qword_180999D30;
  if ( v6[3] != 8 || *(_BYTE *)(*(_QWORD *)v6 + 3LL) != 25 )
    luaL_typeerrorL(L, 2, "Instance");
  v7 = v3 + 8;
  if ( (unsigned __int64)v7 >= v5 )
    v7 = (_DWORD *)qword_180999D30;
  v8 = 0;
  v9 = v7[3];
  if ( v9 == 3 )
    goto LABEL_22;
  if ( v9 == 5 )
  {
    if ( (unsigned int)sub_1802C66E0((char *)(*(_QWORD *)v7 + 24LL)) == 0 )
    {
      v1 = qword_180999D30;
      goto LABEL_15;
    }
LABEL_22:
    v13 = lua_tointegerx(L, 3, 0);
    v1 = qword_180999D30;
    v12 = v13;
    goto LABEL_23;
  }
LABEL_15:
  v10 = (_DWORD *)(*(_QWORD *)(L + 88) + 32LL);
  if ( (unsigned __int64)v10 >= *(_QWORD *)(L + 96) )
    v10 = (_DWORD *)v1;
  v11 = v10[3];
  v12 = v11 != 0 && (v11 != 1 || *v10 != 0);
LABEL_23:
  v14 = *(_QWORD *)(L + 88);
  v15 = v14;
  if ( v14 >= *(_QWORD *)(L + 96) )
    v15 = v1;
  v16 = *(_DWORD *)(v15 + 12);
  if ( v16 == 8 )
  {
    v17 = *(_QWORD *)v15 + 16LL;
  }
  else if ( v16 == 2 )
  {
    v17 = *(_QWORD *)v15;
  }
  else
  {
    v17 = 0;
  }
  v18 = *(_QWORD *)v17;
  v19 = *(_QWORD *)(*(_QWORD *)v17 + 24LL);
  if ( *(_WORD *)(v19 + 448) != 488 )
  {
    v20 = *(_QWORD *)(v19 + 440);
    if ( v20 == 0 || (unsigned __int8)sub_18032AA10(v20, v5, v1, v12) == 0 )
      luaL_errorL(L, "BasePart<1> excepted basepart", v1, v12);
  }
  v21 = v14 + 16;
  if ( v14 + 16 >= *(_QWORD *)(L + 96) )
    v21 = v1;
  v22 = *(_DWORD *)(v21 + 12);
  if ( v22 == 8 )
  {
    v8 = *(_QWORD *)v21 + 16LL;
  }
  else if ( v22 == 2 )
  {
    v8 = *(_QWORD *)v21;
  }
  v23 = *(_QWORD *)v8;
  v24 = *(_QWORD *)(*(_QWORD *)v8 + 24LL);
  if ( *(_WORD *)(v24 + 448) != 488 )
  {
    v25 = *(_QWORD *)(v24 + 440);
    if ( v25 == 0 || (unsigned __int8)sub_18032AA10(v25, v5, v23, v12) == 0 )
      luaL_errorL(L, "BasePart<2> excepted basepart");
  }
  v26 = *(_QWORD *)(v18 + 376);
  if ( v26 == 0 || (v27 = *(_QWORD *)(v23 + 376)) == 0 || (v28 = *(_QWORD *)(v26 + 512)) != *(_QWORD *)(v27 + 512) )
    luaL_errorL(L, "overlap in a different world");
  qword_18099C7F0(v28, v26, v27, v12, 1);
  return 0;
}

int getallthreads(lua_State *L)
{
  void *v1;
  _QWORD v3[3];
  __int64 v4;
  void *v5;
  int v6;

  v1 = (void *)qword_18099F338;
  v4 = L;
  if ( qword_18099F338 == 0 )
  {
    v1 = operator new(1u);
    L = v4;
    qword_18099F338 = (__int64)v1;
  }
  v5 = v1;
  lua_createtable(L, 0, 0);
  lua_createtable(v4, 0, 0);
  lua_pushlstring(v4, "kvs", 3);
  lua_setfield(v4, 4294967294LL, "__mode");
  lua_setmetatable(v4, 4294967294LL);
  v3[0] = &v5;
  v6 = 1;
  v3[1] = &v4;
  v3[2] = &v6;
  sub_18032A860(&v6, v4, v3);
  return 1;
}

int getfflag(lua_State *L)
{
  _QWORD *v2;
  void **v3;
  size_t v4;
  size_t v5;
  __int64 v6;
  void *v7;
  void **v8;
  __int64 v9;
  size_t i;
  __int64 v11;
  __int64 v12;
  _QWORD *v13;
  _QWORD *v14;
  _QWORD *v15;
  _QWORD *v16;
  void **v17;
  void **v18;
  __int64 v19;
  void **v20;
  __int64 v21;
  void **v22;
  __int64 v23;
  void **v24;
  __int64 v25;
  _QWORD *v26;
  _QWORD *v27;
  __int64 v28;
  __int128 *v30;
  __int64 v31;
  void *Buf1[2];
  size_t Size[2];
  __int128 v34;
  __m128i v35;

  v2 = *(_QWORD **)qword_18099CCB8;
  v31 = 0;
  if ( lua_tolstring(L, 1, &v31) == 0 )
    tag_error(L, 1, 5);
  *(_OWORD *)Buf1 = 0;
  Size[0] = 0;
  Size[1] = 0;
  sub_18025BD60(Buf1);
  v3 = Buf1;
  if ( Size[1] > 0xF )
    v3 = (void **)Buf1[0];
  v4 = Size[0];
  if ( Size[0] >= 5 )
  {
    v5 = (size_t)v3 + Size[0];
    v6 = sub_18067AA40(v3, (char *)v3 + Size[0], "DFInt", 5);
    if ( v6 != v5 && (void **)v6 == v3 )
    {
LABEL_7:
      v35 = 0;
      v34 = 0;
      if ( Size[0] >= 5 )
        goto LABEL_8;
LABEL_78:
      sub_18028EB10();
    }
    v4 = Size[0];
  }
  v18 = Buf1;
  if ( Size[1] > 0xF )
    v18 = (void **)Buf1[0];
  if ( v4 >= 6 )
  {
    v19 = sub_18067AA40(v18, (char *)v18 + v4, "DFFlag", 6);
    if ( (void **)v19 != (void **)((char *)v18 + v4) && (void **)v19 == v18 )
    {
      v34 = 0;
      v35 = 0;
      if ( Size[0] < 6 )
        goto LABEL_78;
      goto LABEL_8;
    }
    v4 = Size[0];
  }
  v20 = Buf1;
  if ( Size[1] > 0xF )
    v20 = (void **)Buf1[0];
  if ( v4 >= 5 )
  {
    v21 = sub_18067AA40(v20, (char *)v20 + v4, "SFlag", 5);
    if ( (void **)v21 != (void **)((char *)v20 + v4) && (void **)v21 == v20 )
      goto LABEL_7;
    v4 = Size[0];
  }
  v22 = Buf1;
  if ( Size[1] > 0xF )
    v22 = (void **)Buf1[0];
  if ( v4 >= 4 )
  {
    v23 = sub_18067AA40(v22, (char *)v22 + v4, "FInt", 4);
    if ( (void **)v23 != (void **)((char *)v22 + v4) && (void **)v23 == v22 )
    {
      v34 = 0;
      v35 = 0;
      if ( Size[0] < 4 )
        goto LABEL_78;
LABEL_8:
      sub_18025BD60(&v34);
      if ( Size[1] <= 0xF )
      {
LABEL_12:
        *(_OWORD *)Buf1 = v34;
        *(__m128i *)Size = v35;
        v35 = (__m128i)xmmword_18091A890;
        LOBYTE(v34) = 0;
        sub_18025EA80(&v34);
LABEL_13:
        v4 = Size[0];
        goto LABEL_14;
      }
      v7 = Buf1[0];
      if ( Size[1] + 1 < 0x1000
        || (v7 = *((void **)Buf1[0] - 1), (unsigned __int64)((char *)Buf1[0] - (char *)v7 - 8) <= 0x1F) )
      {
LABEL_11:
        j_j_free_0(v7);
        goto LABEL_12;
      }
LABEL_61:
      invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    v4 = Size[0];
  }
  v24 = Buf1;
  if ( Size[1] > 0xF )
    v24 = (void **)Buf1[0];
  if ( v4 >= 5 )
  {
    v25 = sub_18067AA40(v24, (char *)v24 + v4, "FFlag", 5);
    if ( (void **)v25 == (void **)((char *)v24 + v4) || (void **)v25 != v24 )
      goto LABEL_13;
    v34 = 0;
    v35 = 0;
    if ( Size[0] >= 5 )
    {
      sub_18025BD60(&v34);
      if ( Size[1] <= 0xF )
        goto LABEL_12;
      v7 = Buf1[0];
      if ( Size[1] + 1 < 0x1000 )
        goto LABEL_11;
      v7 = *((void **)Buf1[0] - 1);
      if ( (unsigned __int64)((char *)Buf1[0] - (char *)v7 - 8) <= 0x1F )
        goto LABEL_11;
      goto LABEL_61;
    }
    goto LABEL_78;
  }
LABEL_14:
  v8 = Buf1;
  if ( Size[1] > 0xF )
    v8 = (void **)Buf1[0];
  v9 = 0xCBF29CE484222325uLL;
  for ( i = 0; i < v4; ++i )
    v9 = 0x100000001B3LL * (*((unsigned __int8 *)v8 + i) ^ (unsigned __int64)v9);
  v11 = 2 * (v9 & v2[6]);
  v12 = v2[3];
  v13 = *(_QWORD **)(v12 + 16 * (v9 & v2[6]) + 8);
  v14 = (_QWORD *)v2[1];
  if ( v13 == v14 )
  {
LABEL_62:
    v13 = nullptr;
  }
  else
  {
    v15 = *(_QWORD **)(v12 + 8 * v11);
    while ( 1 )
    {
      v16 = v13 + 2;
      if ( v13[5] > 0xFu )
        v16 = (_QWORD *)*v16;
      v17 = Buf1;
      if ( Size[1] > 0xF )
        v17 = (void **)Buf1[0];
      if ( v4 == v13[4] && (v4 == 0 || memcmp(v17, v16, v4) == 0) )
        break;
      if ( v13 == v15 )
        goto LABEL_62;
      v13 = (_QWORD *)v13[1];
    }
  }
  if ( v13 == nullptr )
    v13 = v14;
  if ( v13 == v14 )
    luaL_errorL(L, "FFlag is nonexistant", v8);
  v26 = (_QWORD *)v13[6];
  if ( (*(unsigned int (**)(_QWORD *))(*v26 + 192LL))(v26) == 2 )
  {
    v27 = (_QWORD *)v26[192];
    if ( v27 == nullptr )
      luaL_errorL(L, "Failed to get string fflags data");
    v28 = v27[2];
    if ( v27[3] > 0xFu )
      v27 = (_QWORD *)*v27;
    lua_pushlstring(L, v27, v28);
  }
  else
  {
    v34 = 0;
    v35.m128i_i64[0] = 0;
    v35.m128i_i64[1] = 15;
    LOBYTE(v34) = 0;
    (*(void (**)(_QWORD *, __int128 *))(*v26 + 96LL))(v26, &v34);
    v30 = &v34;
    if ( v35.m128i_i64[1] > 0xFuLL )
      v30 = (__int128 *)v34;
    lua_pushlstring(L, v30, v35.m128i_i64[0]);
    sub_18025EA80(&v34);
  }
  sub_18025EA80(Buf1);
  return 1;
}

int getgc(lua_State *L)
{
  _DWORD *v1;
  unsigned __int64 v2;
  __int64 v3;
  __int64 v4;
  int v5;
  char v6;
  void *v7;
  __int64 v8;
  _QWORD v10[4];
  __int64 v11;
  void *v12;
  char v13;
  int v14;

  v11 = L;
  v1 = *(_DWORD **)(L + 88);
  v2 = *(_QWORD *)(L + 96);
  v3 = (__int64)v1;
  if ( (unsigned __int64)v1 >= v2 )
    v3 = qword_180999D30;
  if ( v3 == qword_180999D30 || *(int *)(v3 + 12) <= 0 )
    goto LABEL_15;
  v4 = *(_QWORD *)(L + 88);
  if ( (unsigned __int64)v1 >= v2 )
    v4 = qword_180999D30;
  if ( v4 == qword_180999D30 || *(_DWORD *)(v4 + 12) != 1 )
    tag_error(L, 1, 1);
  if ( (unsigned __int64)v1 >= v2 )
    v1 = (_DWORD *)qword_180999D30;
  v5 = v1[3];
  if ( v5 == 0 || v5 == 1 && *v1 == 0 )
LABEL_15:
    v6 = 0;
  else
    v6 = 1;
  v13 = v6;
  v7 = (void *)qword_18099F338;
  if ( qword_18099F338 == 0 )
  {
    v7 = operator new(1u);
    L = v11;
    qword_18099F338 = (__int64)v7;
  }
  v12 = v7;
  lua_createtable(L, 0, 0);
  lua_createtable(v11, 0, 0);
  lua_pushlstring(v11, "kvs", 3);
  lua_setfield(v11, 4294967294LL, "__mode");
  lua_setmetatable(v11, 4294967294LL);
  v10[0] = &v13;
  v14 = 1;
  v10[1] = &v12;
  v10[2] = &v11;
  v10[3] = &v14;
  sub_18032A690(v8, v11, v10);
  return 1;
}

int getgenv(lua_State *L)
{
  __int64 v2;
  __int128 v3;

  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v2 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v2 + 48);
    *(_QWORD *)(v2 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = *(_OWORD *)index2addr(L, 4294957295LL);
  *(_OWORD *)*(_QWORD *)(L + 96) = v3;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int getinstances(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  int v4;
  _DWORD *v5;
  __int64 v6;

  lua_createtable(L, 0, 0);
  sub_180328A00(L);
  v2 = 1;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_15:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  while ( 1 )
  {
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
      goto LABEL_15;
    }
    v4 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
    v5 = *(_DWORD **)(L + 96);
    if ( v4 == 0 )
      break;
    *(_QWORD *)(L + 96) = v5 + 4;
    if ( v5 != (_DWORD *)qword_180999D30 && v5[3] == 8 && *(_BYTE *)(*(_QWORD *)v5 + 3LL) == 25 )
    {
      v6 = v2++;
      sub_1802B3BD0(L, 1, v6);
    }
    else
    {
      *(_QWORD *)(L + 96) = v5;
    }
  }
  *(_QWORD *)(L + 96) = v5 - 8;
  return 1;
}

int getloadedmodules(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  int v4;
  _DWORD *v5;
  __int64 v6;
  __int64 v7;
  _DWORD *v8;
  unsigned __int64 v9;
  char **v10;
  __int64 v11;
  __int64 v12;
  char *v13;
  char v14;
  __int64 v15;
  __int64 v16;

  lua_createtable(L, 0, 0);
  sub_180328A00(L);
  v2 = 1;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_27:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  while ( 1 )
  {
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
      goto LABEL_27;
    }
    v4 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
    v5 = *(_DWORD **)(L + 96);
    if ( v4 == 0 )
      break;
    v6 = qword_180999D30;
    *(_QWORD *)(L + 96) = v5 + 4;
    if ( v5 != (_DWORD *)v6
      && v5[3] == 8
      && *(_BYTE *)(*(_QWORD *)v5 + 3LL) == 25
      && *(_WORD *)(*(_QWORD *)((v7 = *(_QWORD *)(*(_QWORD *)v5 + 16LL)) + 24) + 448LL) == 436
      && (v8 = (_DWORD *)sub_180325FB0(v7, *(_QWORD *)(*(_QWORD *)(L + 72) + 112LL))) != nullptr
      && *v8 == 3 )
    {
      v10 = *(char ***)(L + 88);
      v11 = v2++;
      if ( (unsigned __int64)v10 >= v9 )
        v10 = (char **)v6;
      if ( (*v10)[4] != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, *v10, v11) = *(_OWORD *)v5;
      v12 = *(_QWORD *)(L + 96);
      if ( *(int *)(v12 - 4) >= 5
        && (v13 = *v10, ((v14 = **v10) & 4) != 0)
        && (*(_BYTE *)(v15 = *(_QWORD *)(v12 - 16)) & 3) != 0 )
      {
        v16 = *(_QWORD *)(L + 72);
        if ( *(_BYTE *)(v16 + 70) != 2 )
        {
          *v13 = v14 & 0xFB;
          *((_QWORD *)v13 + 5) = *(_QWORD *)(v16 + 48);
          *(_QWORD *)(v16 + 48) = v13;
          goto LABEL_24;
        }
        sub_1802C2780(v16, v15);
        *(_QWORD *)(L + 96) -= 16LL;
      }
      else
      {
LABEL_24:
        *(_QWORD *)(L + 96) -= 16LL;
      }
    }
    else
    {
      *(_QWORD *)(L + 96) = v5;
    }
  }
  *(_QWORD *)(L + 96) = v5 - 8;
  return 1;
}

int getmodules(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  int v4;
  _DWORD *v5;
  __int64 v6;

  lua_createtable(L, 0, 0);
  sub_180328A00(L);
  v2 = 1;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_16:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  while ( 1 )
  {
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
      goto LABEL_16;
    }
    v4 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
    v5 = *(_DWORD **)(L + 96);
    if ( v4 == 0 )
      break;
    *(_QWORD *)(L + 96) = v5 + 4;
    if ( v5 != (_DWORD *)qword_180999D30
      && v5[3] == 8
      && *(_BYTE *)(*(_QWORD *)v5 + 3LL) == 25
      && *(_WORD *)(*(_QWORD *)(*(_QWORD *)(*(_QWORD *)v5 + 16LL) + 24LL) + 448LL) == 436 )
    {
      v6 = v2++;
      sub_1802B3BD0(L, 1, v6);
    }
    else
    {
      *(_QWORD *)(L + 96) = v5;
    }
  }
  *(_QWORD *)(L + 96) = v5 - 8;
  return 1;
}

int getnilinstances(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  int v4;
  _DWORD *v5;
  __int64 v6;

  lua_createtable(L, 0, 0);
  sub_180328A00(L);
  v2 = 1;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_16:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  while ( 1 )
  {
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
      goto LABEL_16;
    }
    v4 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
    v5 = *(_DWORD **)(L + 96);
    if ( v4 == 0 )
      break;
    *(_QWORD *)(L + 96) = v5 + 4;
    if ( v5 == (_DWORD *)qword_180999D30
      || v5[3] != 8
      || *(_BYTE *)(*(_QWORD *)v5 + 3LL) != 25
      || *(_QWORD *)(*(_QWORD *)(*(_QWORD *)v5 + 16LL) + 96LL) != 0 )
    {
      *(_QWORD *)(L + 96) = v5;
    }
    else
    {
      v6 = v2++;
      sub_1802B3BD0(L, 1, v6);
    }
  }
  *(_QWORD *)(L + 96) = v5 - 8;
  return 1;
}

int getreg(lua_State *L)
{
  __int64 v2;
  __int128 v3;

  if ( (*(_BYTE *)L & 4) != 0 )
  {
    v2 = *(_QWORD *)(L + 72);
    *(_BYTE *)L &= ~4u;
    *(_QWORD *)(L + 8) = *(_QWORD *)(v2 + 48);
    *(_QWORD *)(v2 + 48) = L;
  }
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  v3 = *(_OWORD *)index2addr(L, 4294957296LL);
  *(_OWORD *)*(_QWORD *)(L + 96) = v3;
  *(_QWORD *)(L + 96) += 16LL;
  return 1;
}

int getrenv(lua_State *L)
{
  lua_getfield(L, 4294957294LL, "SynRobloxGlobals");
  return 1;
}

int getrunningscripts(lua_State *L)
{
  _QWORD *v2;
  _QWORD *v3;
  __int64 v4;
  _QWORD *v5;
  unsigned int v6;
  __m128i v7;
  volatile signed __int32 *v8;
  __int64 v9;
  _DWORD *v10;
  __int64 v11;
  __int64 *v12;
  __int64 v13;
  char v14;
  __int64 *v15;
  __int64 v16;
  __int64 v17;
  __int64 v18;
  __int64 v19;
  _QWORD *v20;
  void (*v21)(__int64, __m128i *);
  signed __int32 v22;
  signed __int32 v23;
  __int64 v24;
  __m128i v26;
  __m128i v27;
  __int64 v28;
  __m128i v29;
  __int128 *v30;
  __int64 v31;
  __int128 v32;

  v2 = (_QWORD *)(*(_QWORD *)(*(_QWORD *)(L + 16) + 24LL) + 16LL);
  v3 = (_QWORD *)*v2;
  v4 = *(_QWORD *)(*(_QWORD *)(L + 72) + 112LL);
  v28 = v4;
  v32 = 0u;
  v5 = operator new(0x30u);
  *v5 = v5;
  v5[1] = v5;
  v5[2] = v5;
  *((_WORD *)v5 + 12) = 257;
  *(_QWORD *)&v32 = v5;
  lua_createtable(L, 0, 0);
  v6 = 1;
  while ( v3 != nullptr && v3 != v2 )
  {
    v7 = 0;
    v27 = 0;
    v8 = (volatile signed __int32 *)v3[16];
    if ( v8 != nullptr )
    {
      v9 = v3[15];
      v27.m128i_i64[0] = v9;
      v27.m128i_i64[1] = (__int64)v8;
      _InterlockedIncrement(v8 + 3);
      v7 = v27;
    }
    else
    {
      v8 = (volatile signed __int32 *)_mm_srli_si128((__m128i)0LL, 8).m128i_u64[0];
      v9 = 0;
    }
    if ( v8 != nullptr && *((_DWORD *)v8 + 2) != 0 )
    {
      v10 = (_DWORD *)(*(_QWORD *)(v3[3] + 32LL) + 472LL);
      v11 = *(_QWORD *)(((unsigned int)(*v10 - (_DWORD)v10)
                       | ((unsigned __int64)(unsigned int)(*(_DWORD *)(*(_QWORD *)(v3[3] + 32LL) + 476LL) - (_DWORD)v10) << 32))
                      + 0x48);
      if ( v11 != 0 && *(_QWORD *)(v11 + 112) == v4 )
      {
        v12 = (__int64 *)v32;
        v13 = *(_QWORD *)(v32 + 8);
        v14 = *(_BYTE *)(v13 + 25);
        if ( v14 == 0 )
        {
          v15 = *(__int64 **)(v32 + 8);
          do
          {
            if ( v15[5] >= (unsigned __int64)v8 )
              v12 = v15;
            else
              v15 += 2;
            v15 = (__int64 *)*v15;
          }
          while ( *((_BYTE *)v15 + 25) == 0 );
        }
        if ( *((_BYTE *)v12 + 25) != 0 || (unsigned __int64)v8 < v12[5] )
        {
          v16 = 0;
          v17 = v32;
          if ( v14 == 0 )
          {
            v18 = *(_QWORD *)(v32 + 8);
            do
            {
              v13 = v18;
              if ( *(_QWORD *)(v18 + 40) >= (unsigned __int64)v8 )
              {
                v16 = 1;
                v17 = v18;
              }
              else
              {
                v16 = 0;
                v18 += 16;
              }
              v18 = *(_QWORD *)v18;
            }
            while ( *(_BYTE *)(v18 + 25) == 0 );
          }
          v29.m128i_i64[0] = v13;
          v29.m128i_i32[2] = v16;
          if ( *(_BYTE *)(v17 + 25) != 0 || (unsigned __int64)v8 < *(_QWORD *)(v17 + 40) )
          {
            if ( *((_QWORD *)&v32 + 1) == 0x555555555555555LL )
              sub_18023DBB0(v16, v17);
            v19 = v32;
            v30 = &v32;
            v31 = 0;
            v20 = operator new(0x30u);
            v20[4] = v9;
            v20[5] = v8;
            _InterlockedIncrement(v8 + 3);
            *v20 = v19;
            v20[1] = v19;
            v20[2] = v19;
            *((_WORD *)v20 + 12) = 0;
            v31 = 0;
            v26 = v29;
            sub_180261400(&v32, &v26, v20);
            v4 = v28;
          }
          v21 = (void (*)(__int64, __m128i *))qword_18099C8E0;
          v26 = 0;
          v22 = *((_DWORD *)v8 + 2);
          if ( v22 != 0 )
          {
            while ( 1 )
            {
              v23 = v22;
              v22 = _InterlockedCompareExchange(v8 + 2, v22 + 1, v22);
              if ( v23 == v22 )
                break;
              if ( v22 == 0 )
                goto LABEL_34;
            }
            v26 = v7;
          }
LABEL_34:
          v21(L, &v26);
          v24 = v6++;
          sub_1802B3BD0(L, 1, v24);
        }
      }
    }
    v3 = (_QWORD *)*v3;
    if ( v8 != nullptr && _InterlockedExchangeAdd(v8 + 3, 0xFFFFFFFF) == 1 )
      (*(void (**)(volatile signed __int32 *))(*(_QWORD *)v8 + 8LL))(v8);
  }
  sub_18032AA40(&v32);
  return 1;
}

int getscripts(lua_State *L)
{
  unsigned int v2;
  __int64 v3;
  int v4;
  char **v5;
  __int64 v6;
  __int64 v7;
  __int16 v8;
  char **v9;
  __int64 v10;
  char *v11;
  char v12;
  __int64 v13;
  __int64 v14;

  lua_createtable(L, 0, 0);
  sub_180328A00(L);
  v2 = 0;
  if ( (unsigned __int64)(*(_QWORD *)(L + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(L + 56) + 16LL)
    && (unsigned int)luaD_checkstack(L, 1) == 0 )
  {
LABEL_29:
    luaG_pusherror(L, "stack overflow");
    lua_error(L);
  }
  *(_DWORD *)(*(_QWORD *)(L + 96) + 12LL) = 0;
  *(_QWORD *)(L + 96) += 16LL;
  while ( 1 )
  {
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
      goto LABEL_29;
    }
    v4 = sub_1802CD800(L, *(_QWORD *)(*(_QWORD *)(L + 96) - 32LL), *(_QWORD *)(L + 96) - 16LL);
    v5 = *(char ***)(L + 96);
    if ( v4 == 0 )
      break;
    v6 = qword_180999D30;
    *(_QWORD *)(L + 96) = v5 + 2;
    if ( v5 != (char **)v6
      && *((_DWORD *)v5 + 3) == 8
      && (*v5)[3] == 25
      && (v7 = *((_QWORD *)*v5 + 2)) != 0
      && ((v8 = *(_WORD *)(*(_QWORD *)(v7 + 24) + 448LL)) == 436 || v8 == 435 || v8 == 434 && *(_DWORD *)(v7 + 280) == 2) )
    {
      v9 = *(char ***)(L + 88);
      ++v2;
      if ( v9 >= v5 + 2 )
        v9 = (char **)v6;
      if ( (*v9)[4] != 0 )
        sub_1802C0D00(L);
      *(_OWORD *)sub_1802CED20(L, *v9, v2) = *(_OWORD *)v5;
      v10 = *(_QWORD *)(L + 96);
      if ( *(int *)(v10 - 4) >= 5
        && (v11 = *v9, ((v12 = **v9) & 4) != 0)
        && (*(_BYTE *)(v13 = *(_QWORD *)(v10 - 16)) & 3) != 0 )
      {
        v14 = *(_QWORD *)(L + 72);
        if ( *(_BYTE *)(v14 + 70) != 2 )
        {
          *v11 = v12 & 0xFB;
          *((_QWORD *)v11 + 5) = *(_QWORD *)(v14 + 48);
          *(_QWORD *)(v14 + 48) = v11;
          goto LABEL_26;
        }
        sub_1802C2780(v14, v13);
        *(_QWORD *)(L + 96) -= 16LL;
      }
      else
      {
LABEL_26:
        *(_QWORD *)(L + 96) -= 16LL;
      }
    }
    else
    {
      *(_QWORD *)(L + 96) = v5;
    }
  }
  *(_QWORD *)(L + 96) = v5 - 4;
  return 1;
}

int gettenv(lua_State *L)
{
  __int64 *v1;
  __int64 v3;
  __int64 v4;

  v1 = *(__int64 **)(L + 88);
  v3 = L;
  if ( (unsigned __int64)v1 < *(_QWORD *)(L + 96) && v1 != (__int64 *)qword_180999D30 && *((_DWORD *)v1 + 3) == 9 )
    v3 = *v1;
  if ( (*(_BYTE *)v3 & 4) != 0 )
  {
    v4 = *(_QWORD *)(v3 + 72);
    *(_BYTE *)v3 &= ~4u;
    *(_QWORD *)(v3 + 8) = *(_QWORD *)(v4 + 48);
    *(_QWORD *)(v4 + 48) = v3;
  }
  if ( (unsigned __int64)(*(_QWORD *)(v3 + 96) + 16LL) > *(_QWORD *)(*(_QWORD *)(v3 + 56) + 16LL)
    && (unsigned int)luaD_checkstack(v3, 1) == 0 )
  {
    luaG_pusherror(v3, "stack overflow");
    lua_error(v3);
  }
  *(_OWORD *)*(_QWORD *)(v3 + 96) = *(_OWORD *)index2addr(v3, 4294957294LL);
  *(_QWORD *)(v3 + 96) += 16LL;
  sub_1802B2350(v3, L, 1);
  return 1;
}

int setfflag(lua_State *L)
{
  int v2;
  _QWORD *v3;
  void **v4;
  size_t v5;
  size_t v6;
  size_t v7;
  __int64 v8;
  void *v9;
  void **v10;
  __int64 v11;
  size_t i;
  __int64 v13;
  __int64 v14;
  _QWORD *v15;
  _QWORD *v16;
  _QWORD *v17;
  _QWORD *v18;
  void **v19;
  void **v20;
  char *v21;
  __int64 v22;
  void **v23;
  char *v24;
  __int64 v25;
  void **v26;
  char *v27;
  __int64 v28;
  void **v29;
  char *v30;
  __int64 v31;
  __int64 v32;
  unsigned int v33;
  _DWORD *v34;
  __int64 v35;
  int v36;
  unsigned __int64 v37;
  int v38;
  void **v39;
  char *v40;
  unsigned int v41;
  __int64 v42;
  void *v43;
  __int64 v45;
  void *Buf1[2];
  size_t Size[2];
  void *Src[2];
  size_t v49[2];
  void *Block[2];
  __m128i v51;

  v2 = 0;
  v3 = *(_QWORD **)qword_18099CCB8;
  v45 = 0;
  if ( lua_tolstring(L, 1, &v45) == 0 )
    tag_error(L, 1, 5);
  *(_OWORD *)Buf1 = 0;
  Size[0] = 0;
  Size[1] = 0;
  sub_18025BD60(Buf1);
  v4 = Buf1;
  if ( Size[1] > 0xF )
    v4 = (void **)Buf1[0];
  v5 = -1;
  v6 = Size[0];
  if ( Size[0] >= 5 )
  {
    v7 = (size_t)v4 + Size[0];
    v8 = sub_18067AA40(v4, (char *)v4 + Size[0], "DFInt", 5);
    if ( v8 != v7 && v8 == (_QWORD)v4 )
    {
LABEL_7:
      *(__m128i *)v49 = 0;
      *(_OWORD *)Src = 0;
      if ( Size[0] >= 5 )
        goto LABEL_8;
LABEL_97:
      sub_18028EB10();
    }
    v6 = Size[0];
  }
  v20 = Buf1;
  if ( Size[1] > 0xF )
    v20 = (void **)Buf1[0];
  if ( v6 >= 6 )
  {
    v21 = (char *)v20 + v6;
    v22 = sub_18067AA40(v20, v21, "DFFlag", 6);
    if ( (char *)v22 != v21 && v22 == (_QWORD)v20 )
    {
      *(_OWORD *)Src = 0;
      *(__m128i *)v49 = 0;
      if ( Size[0] < 6 )
        goto LABEL_97;
      goto LABEL_8;
    }
    v6 = Size[0];
  }
  v23 = Buf1;
  if ( Size[1] > 0xF )
    v23 = (void **)Buf1[0];
  if ( v6 >= 5 )
  {
    v24 = (char *)v23 + v6;
    v25 = sub_18067AA40(v23, v24, "SFlag", 5);
    if ( (char *)v25 != v24 && v25 == (_QWORD)v23 )
      goto LABEL_7;
    v6 = Size[0];
  }
  v26 = Buf1;
  if ( Size[1] > 0xF )
    v26 = (void **)Buf1[0];
  if ( v6 >= 4 )
  {
    v27 = (char *)v26 + v6;
    v28 = sub_18067AA40(v26, v27, "FInt", 4);
    if ( (char *)v28 != v27 && v28 == (_QWORD)v26 )
    {
      *(_OWORD *)Src = 0;
      *(__m128i *)v49 = 0;
      if ( Size[0] < 4 )
        goto LABEL_97;
LABEL_8:
      sub_18025BD60(Src);
      if ( Size[1] <= 0xF )
      {
LABEL_12:
        *(_OWORD *)Buf1 = *(_OWORD *)Src;
        *(_OWORD *)Size = *(_OWORD *)v49;
        *(__int128 *)v49 = xmmword_18091A890;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
LABEL_13:
        v6 = Size[0];
        goto LABEL_14;
      }
      v9 = Buf1[0];
      if ( Size[1] + 1 < 0x1000
        || (v9 = *((void **)Buf1[0] - 1), (unsigned __int64)((char *)Buf1[0] - (char *)v9 - 8) <= 0x1F) )
      {
LABEL_11:
        j_j_free_0(v9);
        goto LABEL_12;
      }
LABEL_61:
      invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    v6 = Size[0];
  }
  v29 = Buf1;
  if ( Size[1] > 0xF )
    v29 = (void **)Buf1[0];
  if ( v6 >= 5 )
  {
    v30 = (char *)v29 + v6;
    v31 = sub_18067AA40(v29, v30, "FFlag", 5);
    if ( (char *)v31 == v30 || v31 != (_QWORD)v29 )
      goto LABEL_13;
    *(_OWORD *)Src = 0;
    *(__m128i *)v49 = 0;
    if ( Size[0] >= 5 )
    {
      sub_18025BD60(Src);
      if ( Size[1] <= 0xF )
        goto LABEL_12;
      v9 = Buf1[0];
      if ( Size[1] + 1 < 0x1000 )
        goto LABEL_11;
      v9 = *((void **)Buf1[0] - 1);
      if ( (unsigned __int64)((char *)Buf1[0] - (char *)v9 - 8) <= 0x1F )
        goto LABEL_11;
      goto LABEL_61;
    }
    goto LABEL_97;
  }
LABEL_14:
  v10 = Buf1;
  if ( Size[1] > 0xF )
    v10 = (void **)Buf1[0];
  v11 = 0xCBF29CE484222325uLL;
  for ( i = 0; i < v6; ++i )
    v11 = 0x100000001B3LL * (*((unsigned __int8 *)v10 + i) ^ (unsigned __int64)v11);
  v13 = 2 * (v11 & v3[6]);
  v14 = v3[3];
  v15 = *(_QWORD **)(v14 + 16 * (v11 & v3[6]) + 8);
  v16 = (_QWORD *)v3[1];
  if ( v15 == v16 )
  {
LABEL_62:
    v15 = nullptr;
  }
  else
  {
    v17 = *(_QWORD **)(v14 + 8 * v13);
    while ( 1 )
    {
      v18 = v15 + 2;
      if ( v15[5] > 0xFu )
        v18 = (_QWORD *)*v18;
      v19 = Buf1;
      if ( Size[1] > 0xF )
        v19 = (void **)Buf1[0];
      if ( v6 == v15[4] && (v6 == 0 || memcmp(v19, v18, v6) == 0) )
        break;
      if ( v15 == v17 )
        goto LABEL_62;
      v15 = (_QWORD *)v15[1];
    }
  }
  if ( v15 == nullptr )
    v15 = v16;
  if ( v15 == v16 )
    luaL_errorL(L, "FFlag is nonexistant", v10);
  v32 = v15[6];
  v33 = (*(__int64 (**)(__int64))(*(_QWORD *)v32 + 160LL))(v32);
  *(_OWORD *)Block = 0;
  v51 = (__m128i)xmmword_18091A890;
  LOBYTE(Block[0]) = 0;
  v34 = (_DWORD *)(*(_QWORD *)(L + 88) + 16LL);
  v35 = qword_180999D30;
  if ( (unsigned __int64)v34 >= *(_QWORD *)(L + 96) )
  {
    v34 = (_DWORD *)qword_180999D30;
  }
  else if ( v34 != (_DWORD *)qword_180999D30 && *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL) == 1 )
  {
    LOBYTE(v2) = *v34 != 0;
    v40 = "fals";
    if ( v2 != 0 )
      v40 = "true";
    do
      ++v5;
    while ( v40[v5] != 0 );
    sub_18025EB00(Block, v40, v5);
LABEL_93:
    (*(void (**)(__int64, void **, _QWORD, void **))(*(_QWORD *)v32 + 32LL))(v32, Block, v33, Buf1);
    sub_18025EA80(Block);
    sub_18025EA80(Buf1);
    return 0;
  }
  v36 = v34[3];
  if ( v36 != 3 )
  {
    if ( v36 != 5 )
      goto LABEL_72;
    if ( (unsigned int)sub_1802C66E0((char *)(*(_QWORD *)v34 + 24LL)) == 0 )
    {
      v35 = qword_180999D30;
LABEL_72:
      v37 = *(_QWORD *)(L + 88) + 16LL;
      if ( v37 >= *(_QWORD *)(L + 96)
        || v37 == v35
        || (v38 = *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL)) != 5 && v38 != 3 )
      {
        luaL_errorL(L, "Unknown flag type");
      }
      v45 = 0;
      lua_tolstring(L, 2, &v45);
      *(_OWORD *)Src = 0;
      v49[0] = 0;
      v49[1] = 0;
      sub_18025BD60(Src);
      v39 = Src;
      if ( v49[1] > 0xF )
        v39 = (void **)Src[0];
      sub_18025EB00(Buf1, v39, v49[0]);
LABEL_92:
      sub_18025EA80(Src);
      goto LABEL_93;
    }
  }
  v41 = lua_tointegerx(L, 2, 0);
  v42 = sub_180286F20(Src, v41);
  if ( Block != (void **)v42 )
  {
    if ( v51.m128i_i64[1] > 0xFuLL )
    {
      v43 = Block[0];
      if ( (unsigned __int64)(v51.m128i_i64[1] + 1) >= 0x1000 )
      {
        v43 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v43 - 8) > 0x1F )
          invoke_watson(nullptr, nullptr, nullptr, 0, 0);
      }
      j_j_free_0(v43);
    }
    v51 = (__m128i)xmmword_18091A890;
    LOBYTE(Block[0]) = 0;
    *(_OWORD *)Block = *(_OWORD *)v42;
    v51 = *(__m128i *)(v42 + 16);
    *(_QWORD *)(v42 + 16) = 0;
    *(_QWORD *)(v42 + 24) = 15;
    *(_BYTE *)v42 = 0;
  }
  goto LABEL_92;
}

