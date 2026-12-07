#include <lua.h>

int base64decode(lua_State *L)
{
  unsigned __int64 v2;
  __int128 *v3;
  __int128 *v4;
  unsigned __int64 v5;
  _BOOL8 v6;
  _BOOL8 v7;
  __int128 *v8;
  size_t v9;
  unsigned __int64 v10;
  size_t i;
  __int128 *v12;
  __int64 v13;
  __int128 *v14;
  __int64 v15;
  __int128 *v16;
  __int64 v17;
  __int128 *v18;
  __int64 v19;
  int v20;
  int v21;
  unsigned __int8 v22;
  unsigned __int8 v23;
  int v24;
  _BYTE *v25;
  _BYTE *v26;
  _BYTE *v27;
  __int128 *v28;
  __int64 v30;
  __int128 v31;
  __m128i v32;
  _QWORD Src[2];
  __m128i v34;
  __int128 v35;
  __m128i v36;

  v30 = 0;
  if ( lua_tolstring(L, 1, &v30) == 0 )
    tag_error(L, 1, 5);
  v31 = 0;
  v32 = 0;
  sub_18025BD60(&v31);
  v2 = v32.m128i_i64[0];
  if ( v32.m128i_i64[0] == 0 || (v32.m128i_i8[0] & 3) != 0 )
  {
    v35 = 0;
    v36 = (__m128i)xmmword_18091A890;
    LOBYTE(v35) = 0;
  }
  else
  {
    v3 = &v31;
    v4 = (__int128 *)v31;
    v5 = v32.m128i_u64[1];
    if ( v32.m128i_i64[1] > 0xFuLL )
      v3 = (__int128 *)v31;
    v6 = *((_BYTE *)v3 + v32.m128i_i64[0] - 1) == 61;
    v7 = v6;
    if ( v32.m128i_i64[0] >= 2uLL )
    {
      v8 = &v31;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v8 = (__int128 *)v31;
      if ( *((_BYTE *)v8 + v32.m128i_i64[0] - 2) == 61 )
        v7 = v6 + 1;
    }
    v9 = 3 * ((unsigned __int64)v32.m128i_i64[0] >> 2) - v7;
    *(_OWORD *)Src = 0;
    v34.m128i_i64[0] = 0;
    v34.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( v9 != 0 )
    {
      if ( v9 > 0xF )
      {
        sub_18025DE80(Src, 0);
      }
      else
      {
        v34.m128i_i64[0] = 3 * ((unsigned __int64)v32.m128i_i64[0] >> 2) - v7;
        memset(Src, 0, v9);
        *((_BYTE *)Src + v9) = 0;
      }
    }
    else
    {
      v34.m128i_i64[0] = 0;
      LOBYTE(Src[0]) = 0;
    }
    v10 = 0;
    for ( i = 0; v10 < v2; v10 += 4LL )
    {
      v12 = &v31;
      if ( v5 > 0xF )
        v12 = v4;
      v13 = *((unsigned __int8 *)v12 + v10);
      v14 = &v31;
      if ( v5 > 0xF )
        v14 = v4;
      v15 = *((unsigned __int8 *)v14 + v10 + 1);
      v16 = &v31;
      if ( v5 > 0xF )
        v16 = v4;
      v17 = *((unsigned __int8 *)v16 + v10 + 2);
      v18 = &v31;
      if ( v5 > 0xF )
        v18 = v4;
      v19 = *((unsigned __int8 *)v18 + v10 + 3);
      if ( (_BYTE)v13 == 61
        || (_BYTE)v15 == 61
        || (v20 = byte_1808A45A0[v13], v21 = byte_1808A45A0[v15], (_BYTE)v20 == 0xFF)
        || (_BYTE)v21 == 0xFF )
      {
LABEL_33:
        v35 = 0;
        v36 = (__m128i)xmmword_18091A890;
        LOBYTE(v35) = 0;
        sub_18025EA80(Src);
        goto LABEL_54;
      }
      v22 = 0;
      v23 = 0;
      if ( (_BYTE)v17 == 61 )
      {
        if ( v10 + 4 != v2 || (_BYTE)v19 != 61 )
          goto LABEL_33;
      }
      else
      {
        v22 = byte_1808A45A0[v17];
        if ( v22 == 0xFF )
          goto LABEL_33;
        if ( (_BYTE)v19 != 61 )
        {
          v23 = byte_1808A45A0[v19];
          if ( v23 == 0xFF )
            goto LABEL_33;
          goto LABEL_37;
        }
      }
      if ( v10 + 4 != v2 )
        goto LABEL_33;
LABEL_37:
      v24 = v23 | ((v22 | ((v21 | (v20 << 6)) << 6)) << 6);
      if ( i < v9 )
      {
        v25 = Src;
        if ( v34.m128i_i64[1] > 0xFuLL )
          v25 = (_BYTE *)Src[0];
        v25[i++] = BYTE2(v24);
      }
      if ( (_BYTE)v17 != 61 && i < v9 )
      {
        v26 = Src;
        if ( v34.m128i_i64[1] > 0xFuLL )
          v26 = (_BYTE *)Src[0];
        v26[i++] = BYTE1(v24);
      }
      if ( (_BYTE)v19 != 61 && i < v9 )
      {
        v27 = Src;
        if ( v34.m128i_i64[1] > 0xFuLL )
          v27 = (_BYTE *)Src[0];
        v27[i++] = v24;
      }
    }
    v35 = *(_OWORD *)Src;
    v36 = v34;
    v34.m128i_i64[0] = 0;
    v34.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    sub_18025EA80(Src);
  }
LABEL_54:
  sub_18025EA80(&v31);
  v28 = &v35;
  if ( v36.m128i_i64[1] > 0xFuLL )
    v28 = (__int128 *)v35;
  lua_pushlstring(L, v28, v36.m128i_i64[0]);
  sub_18025EA80(&v35);
  return 1;
}

int base64encode(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  __int64 v5;
  __int64 v6;
  unsigned __int8 *v7;
  unsigned __int64 v8;
  _BYTE *v9;
  _BYTE *v10;
  _BYTE *v11;
  _BYTE *v12;
  __int64 v13;
  unsigned __int64 v14;
  _BYTE *v15;
  _BYTE *v16;
  _BYTE *v17;
  unsigned __int64 v18;
  _BYTE *v19;
  _BYTE *v20;
  _BYTE *v21;
  _BYTE *v22;
  __int128 *v23;
  unsigned __int64 v25;
  _QWORD Src[2];
  __m128i v27;
  __int128 v28;
  __m128i v29;

  v25 = 0;
  v2 = lua_tolstring(L, 1, &v25);
  if ( v2 == 0 )
    tag_error(L, 1, 5);
  v3 = v25;
  if ( v25 != 0 )
  {
    v4 = 4 * ((v25 + 2) / 3);
    *(_OWORD *)Src = 0;
    v27.m128i_i64[0] = 0;
    v27.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( v4 != 0 )
    {
      if ( v4 > 0xF )
      {
        sub_18025DE80(Src, 0);
      }
      else
      {
        v27.m128i_i64[0] = 4 * ((v25 + 2) / 3);
        memset(Src, 0, v27.m128i_u64[0]);
        *((_BYTE *)Src + v4) = 0;
      }
    }
    else
    {
      v27.m128i_i64[0] = 0;
      LOBYTE(Src[0]) = 0;
    }
    v5 = 0;
    v6 = 0;
    if ( v3 >= 3 )
    {
      v7 = (unsigned __int8 *)(v2 + 2);
      do
      {
        v8 = *v7 | ((*(v7 - 1) | ((unsigned __int64)*(v7 - 2) << 8)) << 8);
        v9 = Src;
        if ( v27.m128i_i64[1] > 0xFuLL )
          v9 = (_BYTE *)Src[0];
        v9[v6] = aAbcdefghijklmn[(*(v7 - 1) | ((unsigned __int64)*(v7 - 2) << 8)) << 8 >> 18];
        v10 = Src;
        if ( v27.m128i_i64[1] > 0xFuLL )
          v10 = (_BYTE *)Src[0];
        v10[v6 + 1] = aAbcdefghijklmn[(v8 >> 12) & 0x3F];
        v11 = Src;
        if ( v27.m128i_i64[1] > 0xFuLL )
          v11 = (_BYTE *)Src[0];
        v11[v6 + 2] = aAbcdefghijklmn[(v8 >> 6) & 0x3F];
        v12 = Src;
        if ( v27.m128i_i64[1] > 0xFuLL )
          v12 = (_BYTE *)Src[0];
        v12[v6 + 3] = aAbcdefghijklmn[v8 & 0x3F];
        v6 += 4;
        v5 += 3;
        v7 += 3;
      }
      while ( (unsigned __int64)&v7[1 - v2] <= v3 );
    }
    v13 = v3 - v5;
    if ( v13 == 1 )
    {
      v14 = (unsigned __int64)*(unsigned __int8 *)(v5 + v2) << 16;
      v15 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v15 = (_BYTE *)Src[0];
      v15[v6] = aAbcdefghijklmn[(unsigned __int64)*(unsigned __int8 *)(v5 + v2) << 16 >> 18];
      v16 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v16 = (_BYTE *)Src[0];
      v16[v6 + 1] = aAbcdefghijklmn[(v14 >> 12) & 0x3F];
      v17 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v17 = (_BYTE *)Src[0];
      v17[v6 + 2] = 61;
    }
    else
    {
      if ( v13 != 2 )
      {
LABEL_38:
        v28 = *(_OWORD *)Src;
        v29 = v27;
        v27.m128i_i64[0] = 0;
        v27.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
        goto LABEL_40;
      }
      v18 = (((unsigned __int64)*(unsigned __int8 *)(v5 + v2) << 8) | *(unsigned __int8 *)(v5 + v2 + 1)) << 8;
      v19 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v19 = (_BYTE *)Src[0];
      v19[v6] = aAbcdefghijklmn[(((unsigned __int64)*(unsigned __int8 *)(v5 + v2) << 8)
                               | *(unsigned __int8 *)(v5 + v2 + 1)) << 8 >> 18];
      v20 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v20 = (_BYTE *)Src[0];
      v20[v6 + 1] = aAbcdefghijklmn[(v18 >> 12) & 0x3F];
      v21 = Src;
      if ( v27.m128i_i64[1] > 0xFuLL )
        v21 = (_BYTE *)Src[0];
      v21[v6 + 2] = aAbcdefghijklmn[(v18 >> 6) & 0x3F];
    }
    v22 = Src;
    if ( v27.m128i_i64[1] > 0xFuLL )
      v22 = (_BYTE *)Src[0];
    v22[v6 + 3] = 61;
    goto LABEL_38;
  }
  v28 = 0;
  v29 = (__m128i)xmmword_18091A890;
  LOBYTE(v28) = 0;
LABEL_40:
  v23 = &v28;
  if ( v29.m128i_i64[1] > 0xFuLL )
    v23 = (__int128 *)v28;
  lua_pushlstring(L, v23, v29.m128i_i64[0]);
  sub_18025EA80(&v28);
  return 1;
}

int crypt_decrypt(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  void *v4;
  unsigned __int64 v5;
  int v6;
  void *v7;
  void **v8;
  char *v9;
  unsigned __int64 v10;
  unsigned __int64 v11;
  unsigned __int64 v12;
  __int64 v13;
  char *v14;
  char *v15;
  __m128i v16;
  void **v17;
  __int64 v18;
  __int64 v19;
  unsigned __int64 i;
  void **v21;
  unsigned __int64 j;
  __int64 v23;
  __int128 *v24;
  __int128 *v25;
  size_t v26;
  unsigned __int64 v27;
  size_t v28;
  unsigned __int64 v29;
  unsigned __int64 v30;
  __int128 *v31;
  __int128 *v32;
  __int64 v33;
  __int128 *v34;
  __int64 v35;
  __int128 *v36;
  __int64 v37;
  __int128 *v38;
  __int64 v39;
  int v40;
  int v41;
  unsigned __int8 v42;
  unsigned __int8 v43;
  int v44;
  void **v45;
  void **v46;
  void **v47;
  void *v48;
  __int64 v49;
  __int128 *v50;
  __int128 *v51;
  size_t v52;
  unsigned __int64 v53;
  size_t v54;
  unsigned __int64 v55;
  unsigned __int64 v56;
  __int128 *v57;
  __int128 *v58;
  __int64 v59;
  __int128 *v60;
  __int64 v61;
  __int128 *v62;
  __int64 v63;
  __int128 *v64;
  __int64 v65;
  int v66;
  int v67;
  unsigned __int8 v68;
  unsigned __int8 v69;
  int v70;
  void **v71;
  void **v72;
  void **v73;
  void *v74;
  __int64 v75;
  void **v76;
  void **v77;
  size_t v78;
  unsigned __int64 v79;
  size_t v80;
  unsigned __int64 v81;
  unsigned __int64 v82;
  void **v83;
  void **v84;
  __int64 v85;
  void **v86;
  __int64 v87;
  void **v88;
  __int64 v89;
  void **v90;
  __int64 v91;
  int v92;
  int v93;
  unsigned __int8 v94;
  unsigned __int8 v95;
  int v96;
  void **v97;
  void **v98;
  void **v99;
  void *v100;
  unsigned int v101;
  char v102;
  __int64 v103;
  __int64 v104;
  __int64 v105;
  __int64 v106;
  unsigned __int64 v107;
  __int64 v108;
  void *v109;
  char *v110;
  __int64 v111;
  int v112;
  bool v113;
  int v114;
  void **v115;
  __int128 *v116;
  int v117;
  __int128 *v118;
  int v119;
  __int128 *v120;
  int v121;
  int v122;
  unsigned __int64 v123;
  unsigned __int64 v124;
  _BYTE *v125;
  __int64 v126;
  _BYTE *v127;
  _QWORD *v128;
  size_t Size_8[2];
  __m128i v131;
  __int64 v132;
  __int64 v133;
  int v134;
  void *v135[2];
  __m128i v136;
  __int128 v137;
  __m128i v138;
  void *Block[2];
  __m128i v140;
  __int128 v141;
  __m128i v142;
  _QWORD v143[2];
  unsigned __int64 v144;
  unsigned __int64 v145;
  int v146;
  void *Src[2];
  __m128i v148;

  v132 = L;
  v133 = 0;
  Size_8[0] = 0;
  if ( lua_tolstring(L, 1, &v133) == 0 )
    tag_error(L, 1, 5);
  if ( lua_tolstring(L, 2, Size_8) == 0 )
    tag_error(L, 2, 5);
  v137 = 0;
  v138 = 0u;
  sub_18025BD60(&v137);
  v141 = 0;
  v142 = 0u;
  sub_18025BD60(&v141);
  *(_OWORD *)Block = 0;
  v140.m128i_i64[0] = 0;
  v140.m128i_i64[1] = 15;
  LOBYTE(Block[0]) = 0;
  *(_OWORD *)Src = 0;
  v148 = 0u;
  sub_18025BD60(Src);
  v2 = *(_QWORD *)(L + 88) + 32LL;
  if ( v2 < *(_QWORD *)(L + 96) && v2 != qword_180999D30 )
  {
    v3 = *(_DWORD *)(*(_QWORD *)(L + 88) + 44LL);
    if ( v3 == 5 || v3 == 3 )
    {
      Size_8[0] = 0;
      v4 = (void *)lua_tolstring(L, 3, Size_8);
      sub_18025EB00(Block, v4, Size_8[0]);
    }
  }
  v5 = *(_QWORD *)(L + 88) + 48LL;
  if ( v5 < *(_QWORD *)(L + 96) && v5 != qword_180999D30 )
  {
    v6 = *(_DWORD *)(*(_QWORD *)(L + 88) + 60LL);
    if ( v6 == 5 || v6 == 3 )
    {
      Size_8[0] = 0;
      v7 = (void *)lua_tolstring(L, 4, Size_8);
      sub_18025EB00(Src, v7, Size_8[0]);
    }
  }
  *(_OWORD *)v135 = 0;
  v136 = 0u;
  v8 = Src;
  v9 = (char *)Src[0];
  v10 = v148.m128i_u64[1];
  if ( v148.m128i_i64[1] > 0xFuLL )
    v8 = (void **)Src[0];
  v11 = v148.m128i_i64[0];
  if ( v148.m128i_i64[0] > 0x7FFFFFFFFFFFFFFFuLL )
    sub_18023DBD0();
  if ( v148.m128i_i64[0] > 0xFuLL )
  {
    v12 = v148.m128i_i64[0] | 0xF;
    if ( (v148.m128i_i64[0] | 0xFuLL) <= 0x7FFFFFFFFFFFFFFFLL )
    {
      if ( v12 < 0x16 )
        v12 = 22;
    }
    else
    {
      v12 = 0x7FFFFFFFFFFFFFFFLL;
    }
    v135[0] = (void *)sub_180262340(v12 + 1);
    v136.m128i_i64[0] = v11;
    v136.m128i_i64[1] = v12;
    memcpy(v135[0], v8, v11 + 1);
  }
  else
  {
    v136.m128i_i64[0] = v148.m128i_i64[0];
    v136.m128i_i64[1] = 15;
    *(_OWORD *)v135 = *(_OWORD *)v8;
  }
  v13 = sub_180360350(Size_8, v135);
  if ( Src != (void **)v13 )
  {
    if ( v10 > 0xF )
    {
      v14 = v9;
      if ( v10 + 1 >= 0x1000 )
      {
        v9 = *((char **)v9 - 1);
        if ( (unsigned __int64)(v14 - v9 - 8) > 0x1F )
          invoke_watson(nullptr, nullptr, nullptr, 0, 0);
      }
      j_j_free_0(v9);
    }
    *(_OWORD *)Src = *(_OWORD *)v13;
    v15 = (char *)Src[0];
    v148 = *(__m128i *)(v13 + 16);
    v16 = v148;
    *(_QWORD *)(v13 + 16) = 0;
    *(_QWORD *)(v13 + 24) = 15;
    *(_BYTE *)v13 = 0;
    v10 = _mm_srli_si128(v16, 8).m128i_u64[0];
    v11 = v16.m128i_i64[0];
    v9 = v15;
  }
  sub_18025EA80(Size_8);
  v17 = Src;
  if ( v10 > 0xF )
    v17 = (void **)v9;
  v18 = 0xCBF29CE484222325uLL;
  v19 = 0xCBF29CE484222325uLL;
  for ( i = 0; i < v11; ++i )
    v19 = 0x100000001B3LL * (*((unsigned __int8 *)v17 + i) ^ (unsigned __int64)v19);
  if ( *(_QWORD *)(sub_18036A000(i, Size_8, Src, v19) + 8) == 0 )
    luaL_argerrorL(L, 4, "algorithm doesn't exist");
  v21 = Src;
  if ( v10 > 0xF )
    v21 = (void **)v9;
  for ( j = 0; j < v11; ++j )
    v18 = 0x100000001B3LL * (*((unsigned __int8 *)v21 + j) ^ (unsigned __int64)v18);
  sub_18036A000(j, Size_8, Src, v18);
  if ( Size_8[1] == 0 )
  {
    std::_Xout_of_range("invalid unordered_map<K, T> key");
LABEL_287:
    sub_1804579D0(v18);
    goto LABEL_288;
  }
  LODWORD(v133) = *(_DWORD *)(Size_8[1] + 48);
  if ( (_DWORD)v133 == 5 )
    luaL_errorL(L, "unsupported");
  if ( v138.m128i_i64[0] == 0 || (v138.m128i_i8[0] & 3) != 0 )
  {
    *(_OWORD *)Size_8 = 0;
    v131 = (__m128i)xmmword_18091A890;
    LOBYTE(Size_8[0]) = 0;
  }
  else
  {
    v23 = 0;
    v24 = &v137;
    if ( v138.m128i_i64[1] > 0xFuLL )
      v24 = (__int128 *)v137;
    if ( *((_BYTE *)v24 + v138.m128i_i64[0] - 1) == 61 )
      v23 = 1;
    if ( v138.m128i_i64[0] >= 2uLL )
    {
      v25 = &v137;
      if ( v138.m128i_i64[1] > 0xFuLL )
        v25 = (__int128 *)v137;
      if ( *((_BYTE *)v25 + v138.m128i_i64[0] - 2) == 61 )
        ++v23;
    }
    v26 = 3 * ((unsigned __int64)v138.m128i_i64[0] >> 2) - v23;
    *(_OWORD *)v135 = 0;
    v136.m128i_i64[0] = 0;
    v136.m128i_i64[1] = 15;
    LOBYTE(v135[0]) = 0;
    if ( 3 * ((unsigned __int64)v138.m128i_i64[0] >> 2) == v23 )
    {
      v136.m128i_i64[0] = 3 * ((unsigned __int64)v138.m128i_i64[0] >> 2) - v23;
      *((_BYTE *)v135 + v26) = 0;
    }
    else if ( v26 > 0xF )
    {
      sub_18025DE80(v135, 0);
    }
    else
    {
      v136.m128i_i64[0] = 3 * ((unsigned __int64)v138.m128i_i64[0] >> 2) - v23;
      memset(v135, 0, v26);
      *((_BYTE *)v135 + v26) = 0;
    }
    v27 = 0;
    v28 = 0;
    v29 = v138.m128i_i64[0];
    if ( v138.m128i_i64[0] != 0 )
    {
      v30 = v138.m128i_u64[1];
      v31 = (__int128 *)v137;
      do
      {
        v32 = &v137;
        if ( v30 > 0xF )
          v32 = v31;
        v33 = *((unsigned __int8 *)v32 + v27);
        v34 = &v137;
        if ( v30 > 0xF )
          v34 = v31;
        v35 = *((unsigned __int8 *)v34 + v27 + 1);
        v36 = &v137;
        if ( v30 > 0xF )
          v36 = v31;
        v37 = *((unsigned __int8 *)v36 + v27 + 2);
        v38 = &v137;
        if ( v30 > 0xF )
          v38 = v31;
        v39 = *((unsigned __int8 *)v38 + v27 + 3);
        if ( (_BYTE)v33 == 61
          || (_BYTE)v35 == 61
          || (v40 = byte_1808A45A0[v33], v41 = byte_1808A45A0[v35], (_BYTE)v40 == 0xFF)
          || (_BYTE)v41 == 0xFF )
        {
LABEL_76:
          *(_OWORD *)Size_8 = 0;
          v131 = (__m128i)xmmword_18091A890;
          LOBYTE(Size_8[0]) = 0;
          goto LABEL_98;
        }
        v42 = 0;
        v43 = 0;
        if ( (_BYTE)v37 == 61 )
        {
          if ( v27 + 4 != v29 || (_BYTE)v39 != 61 )
          {
LABEL_96:
            *(_OWORD *)Size_8 = 0;
            v131 = (__m128i)xmmword_18091A890;
            LOBYTE(Size_8[0]) = 0;
            goto LABEL_98;
          }
        }
        else
        {
          v42 = byte_1808A45A0[v37];
          if ( v42 == 0xFF )
            goto LABEL_96;
          if ( (_BYTE)v39 != 61 )
          {
            v43 = byte_1808A45A0[v39];
            if ( v43 == 0xFF )
              goto LABEL_76;
            goto LABEL_80;
          }
        }
        if ( v27 + 4 != v29 )
          goto LABEL_96;
LABEL_80:
        v44 = v43 | ((v42 | ((v41 | (v40 << 6)) << 6)) << 6);
        if ( v28 < v26 )
        {
          v45 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v45 = (void **)v135[0];
          *((_BYTE *)v45 + v28++) = BYTE2(v44);
          v30 = v138.m128i_u64[1];
          v29 = v138.m128i_i64[0];
          v31 = (__int128 *)v137;
        }
        if ( (_BYTE)v37 != 61 && v28 < v26 )
        {
          v46 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v46 = (void **)v135[0];
          *((_BYTE *)v46 + v28++) = BYTE1(v44);
          v30 = v138.m128i_u64[1];
          v29 = v138.m128i_i64[0];
          v31 = (__int128 *)v137;
        }
        if ( (_BYTE)v39 != 61 && v28 < v26 )
        {
          v47 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v47 = (void **)v135[0];
          *((_BYTE *)v47 + v28++) = v44;
          v30 = v138.m128i_u64[1];
          v29 = v138.m128i_i64[0];
          v31 = (__int128 *)v137;
        }
        v27 += 4LL;
      }
      while ( v27 < v29 );
    }
    *(_OWORD *)Size_8 = *(_OWORD *)v135;
    v131 = v136;
    v136.m128i_i64[0] = 0;
    v136.m128i_i64[1] = 15;
    LOBYTE(v135[0]) = 0;
LABEL_98:
    sub_18025EA80(v135);
  }
  if ( v138.m128i_i64[1] > 0xFuLL )
  {
    v48 = (void *)v137;
    if ( (unsigned __int64)(v138.m128i_i64[1] + 1) >= 0x1000 )
    {
      v48 = *(void **)(v137 - 8);
      if ( (unsigned __int64)(v137 - (_QWORD)v48 - 8) > 0x1F )
        goto LABEL_226;
    }
    j_j_free_0(v48);
  }
  v137 = *(_OWORD *)Size_8;
  v138 = v131;
  v131.m128i_i64[0] = 0;
  v131.m128i_i64[1] = 15;
  LOBYTE(Size_8[0]) = 0;
  sub_18025EA80(Size_8);
  if ( v142.m128i_i64[0] == 0 || (v142.m128i_i8[0] & 3) != 0 )
  {
    *(_OWORD *)Size_8 = 0;
    v131 = (__m128i)xmmword_18091A890;
    LOBYTE(Size_8[0]) = 0;
    goto LABEL_159;
  }
  v49 = 0;
  v50 = &v141;
  if ( v142.m128i_i64[1] > 0xFuLL )
    v50 = (__int128 *)v141;
  if ( *((_BYTE *)v50 + v142.m128i_i64[0] - 1) == 61 )
    v49 = 1;
  if ( v142.m128i_i64[0] >= 2uLL )
  {
    v51 = &v141;
    if ( v142.m128i_i64[1] > 0xFuLL )
      v51 = (__int128 *)v141;
    if ( *((_BYTE *)v51 + v142.m128i_i64[0] - 2) == 61 )
      ++v49;
  }
  v52 = 3 * ((unsigned __int64)v142.m128i_i64[0] >> 2) - v49;
  *(_OWORD *)v135 = 0;
  v136.m128i_i64[0] = 0;
  v136.m128i_i64[1] = 15;
  LOBYTE(v135[0]) = 0;
  if ( 3 * ((unsigned __int64)v142.m128i_i64[0] >> 2) == v49 )
  {
    v136.m128i_i64[0] = 3 * ((unsigned __int64)v142.m128i_i64[0] >> 2) - v49;
    *((_BYTE *)v135 + v52) = 0;
  }
  else if ( v52 > 0xF )
  {
    sub_18025DE80(v135, 0);
  }
  else
  {
    v136.m128i_i64[0] = 3 * ((unsigned __int64)v142.m128i_i64[0] >> 2) - v49;
    memset(v135, 0, v52);
    *((_BYTE *)v135 + v52) = 0;
  }
  v53 = 0;
  v54 = 0;
  v55 = v142.m128i_i64[0];
  if ( v142.m128i_i64[0] != 0 )
  {
    v56 = v142.m128i_u64[1];
    v57 = (__int128 *)v141;
    do
    {
      v58 = &v141;
      if ( v56 > 0xF )
        v58 = v57;
      v59 = *((unsigned __int8 *)v58 + v53);
      v60 = &v141;
      if ( v56 > 0xF )
        v60 = v57;
      v61 = *((unsigned __int8 *)v60 + v53 + 1);
      v62 = &v141;
      if ( v56 > 0xF )
        v62 = v57;
      v63 = *((unsigned __int8 *)v62 + v53 + 2);
      v64 = &v141;
      if ( v56 > 0xF )
        v64 = v57;
      v65 = *((unsigned __int8 *)v64 + v53 + 3);
      if ( (_BYTE)v59 == 61 || (_BYTE)v61 == 61 )
      {
LABEL_138:
        *(_OWORD *)Size_8 = 0;
        v131 = (__m128i)xmmword_18091A890;
        LOBYTE(Size_8[0]) = 0;
        goto LABEL_158;
      }
      v66 = byte_1808A45A0[v59];
      v67 = byte_1808A45A0[v61];
      if ( (_BYTE)v66 == 0xFF || (_BYTE)v67 == 0xFF )
      {
        *(_OWORD *)Size_8 = 0;
        v131 = (__m128i)xmmword_18091A890;
        LOBYTE(Size_8[0]) = 0;
        sub_18025EA80(v135);
        goto LABEL_159;
      }
      v68 = 0;
      v69 = 0;
      if ( (_BYTE)v63 == 61 )
      {
        if ( v53 + 4 != v55 || (_BYTE)v65 != 61 )
        {
LABEL_165:
          *(_OWORD *)Size_8 = 0;
          v131 = (__m128i)xmmword_18091A890;
          LOBYTE(Size_8[0]) = 0;
          goto LABEL_158;
        }
      }
      else
      {
        v68 = byte_1808A45A0[v63];
        if ( v68 == 0xFF )
          goto LABEL_165;
        if ( (_BYTE)v65 != 61 )
        {
          v69 = byte_1808A45A0[v65];
          if ( v69 == 0xFF )
            goto LABEL_138;
          goto LABEL_142;
        }
      }
      if ( v53 + 4 != v55 )
        goto LABEL_165;
LABEL_142:
      v70 = v69 | ((v68 | ((v67 | (v66 << 6)) << 6)) << 6);
      if ( v54 < v52 )
      {
        v71 = v135;
        if ( v136.m128i_i64[1] > 0xFuLL )
          v71 = (void **)v135[0];
        *((_BYTE *)v71 + v54++) = BYTE2(v70);
        v56 = v142.m128i_u64[1];
        v55 = v142.m128i_i64[0];
        v57 = (__int128 *)v141;
      }
      if ( (_BYTE)v63 != 61 && v54 < v52 )
      {
        v72 = v135;
        if ( v136.m128i_i64[1] > 0xFuLL )
          v72 = (void **)v135[0];
        *((_BYTE *)v72 + v54++) = BYTE1(v70);
        v56 = v142.m128i_u64[1];
        v55 = v142.m128i_i64[0];
        v57 = (__int128 *)v141;
      }
      if ( (_BYTE)v65 != 61 && v54 < v52 )
      {
        v73 = v135;
        if ( v136.m128i_i64[1] > 0xFuLL )
          v73 = (void **)v135[0];
        *((_BYTE *)v73 + v54++) = v70;
        v56 = v142.m128i_u64[1];
        v55 = v142.m128i_i64[0];
        v57 = (__int128 *)v141;
      }
      v53 += 4LL;
    }
    while ( v53 < v55 );
  }
  *(_OWORD *)Size_8 = *(_OWORD *)v135;
  v131 = v136;
  v136.m128i_i64[0] = 0;
  v136.m128i_i64[1] = 15;
  LOBYTE(v135[0]) = 0;
LABEL_158:
  sub_18025EA80(v135);
LABEL_159:
  if ( v142.m128i_i64[1] > 0xFuLL )
  {
    v74 = (void *)v141;
    if ( (unsigned __int64)(v142.m128i_i64[1] + 1) < 0x1000
      || (v74 = *(void **)(v141 - 8), (unsigned __int64)(v141 - (_QWORD)v74 - 8) <= 0x1F) )
    {
      j_j_free_0(v74);
      goto LABEL_163;
    }
LABEL_226:
    invoke_watson(nullptr, nullptr, nullptr, 0, 0);
  }
LABEL_163:
  v141 = *(_OWORD *)Size_8;
  v142 = v131;
  v131.m128i_i64[0] = 0;
  v131.m128i_i64[1] = 15;
  LOBYTE(Size_8[0]) = 0;
  sub_18025EA80(Size_8);
  if ( v140.m128i_i64[0] == 0 || (v140.m128i_i8[0] & 3) != 0 )
  {
    *(_OWORD *)Size_8 = 0;
    v131 = (__m128i)xmmword_18091A890;
    LOBYTE(Size_8[0]) = 0;
  }
  else
  {
    v75 = 0;
    v76 = Block;
    if ( v140.m128i_i64[1] > 0xFuLL )
      v76 = (void **)Block[0];
    if ( *((_BYTE *)v76 + v140.m128i_i64[0] - 1) == 61 )
      v75 = 1;
    if ( v140.m128i_i64[0] >= 2uLL )
    {
      v77 = Block;
      if ( v140.m128i_i64[1] > 0xFuLL )
        v77 = (void **)Block[0];
      if ( *((_BYTE *)v77 + v140.m128i_i64[0] - 2) == 61 )
        ++v75;
    }
    v78 = 3 * ((unsigned __int64)v140.m128i_i64[0] >> 2) - v75;
    *(_OWORD *)v135 = 0;
    v136.m128i_i64[0] = 0;
    v136.m128i_i64[1] = 15;
    LOBYTE(v135[0]) = 0;
    if ( 3 * ((unsigned __int64)v140.m128i_i64[0] >> 2) == v75 )
    {
      v136.m128i_i64[0] = 3 * ((unsigned __int64)v140.m128i_i64[0] >> 2) - v75;
      *((_BYTE *)v135 + v78) = 0;
    }
    else if ( v78 > 0xF )
    {
      sub_18025DE80(v135, 0);
    }
    else
    {
      v136.m128i_i64[0] = 3 * ((unsigned __int64)v140.m128i_i64[0] >> 2) - v75;
      memset(v135, 0, v78);
      *((_BYTE *)v135 + v78) = 0;
    }
    v79 = 0;
    v80 = 0;
    v81 = v140.m128i_i64[0];
    if ( v140.m128i_i64[0] != 0 )
    {
      v82 = v140.m128i_u64[1];
      v83 = (void **)Block[0];
      do
      {
        v84 = Block;
        if ( v82 > 0xF )
          v84 = v83;
        v85 = *((unsigned __int8 *)v84 + v79);
        v86 = Block;
        if ( v82 > 0xF )
          v86 = v83;
        v87 = *((unsigned __int8 *)v86 + v79 + 1);
        v88 = Block;
        if ( v82 > 0xF )
          v88 = v83;
        v89 = *((unsigned __int8 *)v88 + v79 + 2);
        v90 = Block;
        if ( v82 > 0xF )
          v90 = v83;
        v91 = *((unsigned __int8 *)v90 + v79 + 3);
        if ( (_BYTE)v85 == 61
          || (_BYTE)v87 == 61
          || (v92 = byte_1808A45A0[v85], v93 = byte_1808A45A0[v87], (_BYTE)v92 == 0xFF)
          || (_BYTE)v93 == 0xFF )
        {
LABEL_200:
          *(_OWORD *)Size_8 = 0;
          v131 = (__m128i)xmmword_18091A890;
          LOBYTE(Size_8[0]) = 0;
          goto LABEL_222;
        }
        v94 = 0;
        v95 = 0;
        if ( (_BYTE)v89 == 61 )
        {
          if ( v79 + 4 != v81 || (_BYTE)v91 != 61 )
          {
LABEL_220:
            *(_OWORD *)Size_8 = 0;
            v131 = (__m128i)xmmword_18091A890;
            LOBYTE(Size_8[0]) = 0;
            goto LABEL_222;
          }
        }
        else
        {
          v94 = byte_1808A45A0[v89];
          if ( v94 == 0xFF )
            goto LABEL_220;
          if ( (_BYTE)v91 != 61 )
          {
            v95 = byte_1808A45A0[v91];
            if ( v95 == 0xFF )
              goto LABEL_200;
            goto LABEL_204;
          }
        }
        if ( v79 + 4 != v81 )
          goto LABEL_220;
LABEL_204:
        v96 = v95 | ((v94 | ((v93 | (v92 << 6)) << 6)) << 6);
        if ( v80 < v78 )
        {
          v97 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v97 = (void **)v135[0];
          *((_BYTE *)v97 + v80++) = BYTE2(v96);
          v82 = v140.m128i_u64[1];
          v81 = v140.m128i_i64[0];
          v83 = (void **)Block[0];
        }
        if ( (_BYTE)v89 != 61 && v80 < v78 )
        {
          v98 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v98 = (void **)v135[0];
          *((_BYTE *)v98 + v80++) = BYTE1(v96);
          v82 = v140.m128i_u64[1];
          v81 = v140.m128i_i64[0];
          v83 = (void **)Block[0];
        }
        if ( (_BYTE)v91 != 61 && v80 < v78 )
        {
          v99 = v135;
          if ( v136.m128i_i64[1] > 0xFuLL )
            v99 = (void **)v135[0];
          *((_BYTE *)v99 + v80++) = v96;
          v82 = v140.m128i_u64[1];
          v81 = v140.m128i_i64[0];
          v83 = (void **)Block[0];
        }
        v79 += 4LL;
      }
      while ( v79 < v81 );
    }
    *(_OWORD *)Size_8 = *(_OWORD *)v135;
    v131 = v136;
    v136.m128i_i64[0] = 0;
    v136.m128i_i64[1] = 15;
    LOBYTE(v135[0]) = 0;
LABEL_222:
    sub_18025EA80(v135);
  }
  if ( v140.m128i_i64[1] > 0xFuLL )
  {
    v100 = Block[0];
    if ( (unsigned __int64)(v140.m128i_i64[1] + 1) >= 0x1000 )
    {
      v100 = *((void **)Block[0] - 1);
      if ( (unsigned __int64)((char *)Block[0] - (char *)v100 - 8) > 0x1F )
        goto LABEL_226;
    }
    j_j_free_0(v100);
  }
  *(_OWORD *)Block = *(_OWORD *)Size_8;
  v140 = v131;
  v131.m128i_i64[0] = 0;
  v131.m128i_i64[1] = 15;
  LOBYTE(Size_8[0]) = 0;
  sub_18025EA80(Size_8);
  v101 = v133;
  if ( (unsigned int)v133 > 4 && (_DWORD)v133 != 6 )
  {
    v102 = 0;
    if ( v142.m128i_i64[0] >= 4uLL && v142.m128i_i64[0] <= 0x38uLL )
      goto LABEL_235;
LABEL_289:
    luaL_errorL(v132, "invalid key");
  }
  v102 = 1;
  if ( ((v142.m128i_i64[0] - 16) & 0xFFFFFFFFFFFFFFE7uLL) != 0 || v142.m128i_i64[0] == 40 )
    goto LABEL_289;
LABEL_235:
  if ( v138.m128i_i64[0] > 0x7FFFFFFFuLL )
    luaL_errorL(v132, "data is too large");
  v103 = sub_180360410((unsigned int)v133);
  if ( v103 == 0 )
    luaL_errorL(v132, "cipher is not available");
  v104 = sub_180360640(v101);
  if ( v101 == 4 )
  {
    if ( (unsigned __int64)(v140.m128i_i64[0] - 1) > 0xF )
      luaL_errorL(v132, "invalid gcm len");
    if ( v138.m128i_i64[0] < 0x10uLL )
      luaL_errorL(v132, "data too short");
  }
  else if ( v104 != 0 && v140.m128i_i64[0] != v104 )
  {
    luaL_errorL(v132, "invalid iv length");
  }
  v105 = 0;
  if ( v101 == 4 )
    v105 = 16;
  v106 = v138.m128i_i64[0] - v105;
  v107 = v138.m128i_i64[0] - v105 + 32;
  *(_OWORD *)v143 = 0;
  v144 = 0;
  v145 = 0;
  v108 = 0x7FFFFFFFFFFFFFFFLL;
  if ( v107 > 0x7FFFFFFFFFFFFFFFLL )
    sub_18023DBD0();
  if ( v107 > 0xF )
  {
    if ( (v107 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
    {
      v108 = v107 | 0xF;
      if ( (v107 | 0xF) < 0x16 )
        v108 = 22;
    }
    v109 = (void *)sub_180262340(v108 + 1);
    v143[0] = v109;
    v144 = v106 + 32;
    v145 = v108;
    memset(v109, 0, v106 + 32);
    *((_BYTE *)v109 + v107) = 0;
  }
  else
  {
    v144 = v106 + 32;
    v145 = 15;
    memset(v143, 0, v106 + 32);
    *((_BYTE *)v143 + v107) = 0;
  }
  v110 = (char *)v143;
  if ( v145 > 0xF )
    v110 = (char *)v143[0];
  v134 = 0;
  v146 = 0;
  v111 = sub_180457A30();
  v18 = v111;
  if ( v111 == 0 || (unsigned int)sub_180458420(v111, v103, 0, 0, nullptr) != 1 )
    goto LABEL_287;
  if ( v101 != 4 || (v112 = sub_180457140(v18, 9, v140.m128i_u32[0], 0), v113 = v112 == 1) )
  {
    if ( v102 != 0 || (v114 = sub_180457BE0(v18, v142.m128i_u32[0]), v113 = v114 == 1) )
    {
      v115 = Block;
      if ( v140.m128i_i64[1] > 0xFuLL )
        v115 = (void **)Block[0];
      v116 = &v141;
      if ( v142.m128i_i64[1] > 0xFuLL )
        LODWORD(v116) = v141;
      v117 = sub_180458420(v18, 0, 0, (_DWORD)v116, v115);
      v113 = v117 == 1;
      if ( v117 == 1 )
      {
        v118 = &v137;
        if ( v138.m128i_i64[1] > 0xFuLL )
          v118 = (__int128 *)v137;
        v119 = sub_180458450(v18, v110, &v134, v118, v106);
        v113 = v119 == 1;
        if ( v119 == 1 )
        {
          if ( v101 != 4 )
            goto LABEL_272;
          v120 = &v137;
          if ( v138.m128i_i64[1] > 0xFuLL )
            v120 = (__int128 *)v137;
          v121 = sub_180457140(v18, 17, 16, (char *)v120 + v106);
          v113 = v121 == 1;
          if ( v121 == 1 )
LABEL_272:
            v113 = (unsigned int)sub_1804580B0(v18, &v110[v134], &v146) == 1;
        }
      }
    }
  }
  sub_1804579D0(v18);
  if ( !v113 )
LABEL_288:
    luaL_errorL(v132, "decryption failed");
  v122 = v134 + v146;
  v123 = v134 + v146;
  v124 = v144;
  if ( v123 > v144 )
  {
    v126 = v122 - v144;
    if ( v123 - v144 > v145 - v144 )
    {
      sub_18025DE80(v143, 0);
    }
    else
    {
      v144 = v134 + v146;
      v127 = v143;
      if ( v145 > 0xF )
        v127 = (_BYTE *)v143[0];
      memset(&v127[v124], 0, v123 - v124);
      v127[v126 + v124] = 0;
    }
  }
  else
  {
    v144 = v122;
    v125 = v143;
    if ( v145 > 0xF )
      v125 = (_BYTE *)v143[0];
    v125[v122] = 0;
  }
  v128 = v143;
  if ( v145 > 0xF )
    v128 = (_QWORD *)v143[0];
  lua_pushlstring(v132, v128, v144);
  sub_18025EA80(v143);
  sub_18025EA80(Src);
  sub_18025EA80(Block);
  sub_18025EA80(&v141);
  sub_18025EA80(&v137);
  return 1;
}

int crypt_encrypt(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  int v4;
  void *v5;
  __int64 v6;
  __int64 v7;
  unsigned __int64 v8;
  void *v9;
  void **v10;
  void **v11;
  unsigned __int64 v12;
  __int64 v13;
  __int64 v14;
  unsigned __int64 v15;
  unsigned __int64 i;
  void **v17;
  unsigned __int64 j;
  __int64 v19;
  void **v20;
  void **v21;
  size_t v22;
  unsigned __int64 v23;
  size_t v24;
  unsigned __int64 v25;
  unsigned __int64 v26;
  void **v27;
  void **v28;
  __int64 v29;
  void **v30;
  __int64 v31;
  void **v32;
  __int64 v33;
  void **v34;
  __int64 v35;
  int v36;
  unsigned __int8 v37;
  unsigned __int8 v38;
  int v39;
  _BYTE *v40;
  _BYTE *v41;
  _BYTE *v42;
  void *v43;
  unsigned int v44;
  size_t v45;
  unsigned __int64 v46;
  int v47;
  void *v48;
  __int64 v49;
  void **v50;
  void **v51;
  size_t v52;
  unsigned __int64 v53;
  size_t v54;
  unsigned __int64 v55;
  unsigned __int64 v56;
  void **v57;
  void **v58;
  int v59;
  void **v60;
  int v61;
  void **v62;
  __int64 v63;
  void **v64;
  __int64 v65;
  int v66;
  unsigned __int8 v67;
  unsigned __int8 v68;
  int v69;
  _BYTE *v70;
  _BYTE *v71;
  _BYTE *v72;
  void *v73;
  __int64 v74;
  size_t v75;
  __int64 v76;
  void **v77;
  void *v78;
  char *v79;
  __int64 v80;
  int v81;
  bool v82;
  int v83;
  void **v84;
  void **v85;
  int v86;
  __int128 *v87;
  int v88;
  int v89;
  int v90;
  int v91;
  __int64 v92;
  size_t v93;
  _BYTE *v94;
  size_t v95;
  _BYTE *v96;
  unsigned __int64 v97;
  char *v98;
  size_t v99;
  __int64 v100;
  __int64 v101;
  unsigned __int8 *v102;
  unsigned __int64 v103;
  _BYTE *v104;
  _BYTE *v105;
  _BYTE *v106;
  _BYTE *v107;
  __int64 v108;
  unsigned __int64 v109;
  _BYTE *v110;
  _BYTE *v111;
  _BYTE *v112;
  unsigned __int64 v113;
  _BYTE *v114;
  _BYTE *v115;
  _BYTE *v116;
  _BYTE *v117;
  unsigned __int64 v118;
  void **v119;
  unsigned __int64 v120;
  __int64 v121;
  __int64 v122;
  unsigned __int8 *v123;
  unsigned __int64 v124;
  _BYTE *v125;
  _BYTE *v126;
  _BYTE *v127;
  _BYTE *v128;
  __int64 v129;
  unsigned __int64 v130;
  _BYTE *v131;
  _BYTE *v132;
  _BYTE *v133;
  unsigned __int64 v134;
  _BYTE *v135;
  _BYTE *v136;
  _BYTE *v137;
  _BYTE *v138;
  __m128i v139;
  _QWORD *v140;
  _QWORD *v141;
  unsigned __int8 v143;
  char v144;
  unsigned __int8 v145;
  size_t Size;
  __int64 v148;
  size_t v149;
  int v150;
  int v151;
  _QWORD v152[2];
  __m128i v153;
  _QWORD Src[2];
  __m128i v155;
  void *v156[2];
  __m128i v157;
  _QWORD v158[2];
  __m128i v159;
  void *v160[2];
  __m128i v161;
  _QWORD v162[2];
  size_t v163;
  unsigned __int64 v164;
  void *Block[2];
  __m128i v166;
  __int128 v167;
  __m128i v168;

  v2 = 0;
  v148 = 0;
  Size = 0;
  if ( lua_tolstring(L, 1, &v148) == 0 )
    tag_error(L, 1, 5);
  if ( lua_tolstring(L, 2, &Size) == 0 )
    tag_error(L, 2, 5);
  v167 = 0;
  v168 = 0;
  sub_18025BD60(&v167);
  *(_OWORD *)v160 = 0;
  v161 = 0u;
  sub_18025BD60(v160);
  *(_OWORD *)Block = 0;
  v166 = 0;
  sub_18025BD60(Block);
  v3 = (unsigned __int64)L[11] + 48;
  if ( v3 < (unsigned __int64)L[12] && v3 != qword_180999D30 )
  {
    v4 = *((_DWORD *)L[11] + 15);
    if ( v4 == 5 || v4 == 3 )
    {
      Size = 0;
      v5 = (void *)lua_tolstring(L, 4, &Size);
      sub_18025EB00(Block, v5, Size);
    }
  }
  v6 = sub_18025BB90(v158, Block);
  v7 = sub_180360350(Src, v6);
  v8 = 15;
  if ( Block != (void **)v7 )
  {
    if ( v166.m128i_i64[1] > 0xFuLL )
    {
      v9 = Block[0];
      if ( (unsigned __int64)(v166.m128i_i64[1] + 1) >= 0x1000 )
      {
        v9 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v9 - 8) > 0x1F )
          invoke_watson(nullptr, nullptr, nullptr, 0, 0);
      }
      j_j_free_0(v9);
    }
    *(_OWORD *)Block = *(_OWORD *)v7;
    v166 = *(__m128i *)(v7 + 16);
    *(_QWORD *)(v7 + 16) = 0;
    *(_QWORD *)(v7 + 24) = 15;
    *(_BYTE *)v7 = 0;
  }
  sub_18025EA80(Src);
  v10 = Block;
  v11 = (void **)Block[0];
  v12 = v166.m128i_u64[1];
  if ( v166.m128i_i64[1] > 0xFuLL )
    v10 = (void **)Block[0];
  v13 = 0xCBF29CE484222325uLL;
  v14 = 0xCBF29CE484222325uLL;
  v15 = 0;
  for ( i = v166.m128i_i64[0]; v15 < v166.m128i_i64[0]; ++v15 )
    v14 = 0x100000001B3LL * (*((unsigned __int8 *)v10 + v15) ^ (unsigned __int64)v14);
  if ( *(_QWORD *)(sub_18036A000(v15, v152, Block, v14) + 8) == 0 )
    luaL_argerrorL(L, 4, "algorithm doesn't exist");
  v17 = Block;
  if ( v12 > 0xF )
    v17 = v11;
  for ( j = 0; j < i; ++j )
    v13 = 0x100000001B3LL * (*((unsigned __int8 *)v17 + j) ^ (unsigned __int64)v13);
  sub_18036A000(j, v152, Block, v13);
  if ( v152[1] == 0 )
  {
    std::_Xout_of_range("invalid unordered_map<K, T> key");
LABEL_309:
    sub_1804579D0(v13);
    goto LABEL_310;
  }
  LODWORD(v148) = *(_DWORD *)(v152[1] + 48LL);
  if ( (_DWORD)v148 == 5 )
    luaL_errorL(L, "unsopperted");
  if ( v161.m128i_i64[0] == 0 || (v161.m128i_i8[0] & 3) != 0 )
  {
    *(_OWORD *)v152 = 0;
    v153 = (__m128i)xmmword_18091A890;
    LOBYTE(v152[0]) = 0;
  }
  else
  {
    v19 = 0;
    v20 = v160;
    if ( v161.m128i_i64[1] > 0xFuLL )
      v20 = (void **)v160[0];
    if ( *((_BYTE *)v20 + v161.m128i_i64[0] - 1) == 61 )
      v19 = 1;
    if ( v161.m128i_i64[0] >= 2uLL )
    {
      v21 = v160;
      if ( v161.m128i_i64[1] > 0xFuLL )
        v21 = (void **)v160[0];
      if ( *((_BYTE *)v21 + v161.m128i_i64[0] - 2) == 61 )
        ++v19;
    }
    v22 = 3 * ((unsigned __int64)v161.m128i_i64[0] >> 2) - v19;
    *(_OWORD *)Src = 0;
    v155.m128i_i64[0] = 0;
    v155.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( 3 * ((unsigned __int64)v161.m128i_i64[0] >> 2) == v19 )
    {
      v155.m128i_i64[0] = 3 * ((unsigned __int64)v161.m128i_i64[0] >> 2) - v19;
      *((_BYTE *)Src + v22) = 0;
    }
    else if ( v22 > 0xF )
    {
      sub_18025DE80(Src, 0);
    }
    else
    {
      v155.m128i_i64[0] = 3 * ((unsigned __int64)v161.m128i_i64[0] >> 2) - v19;
      memset(Src, 0, v22);
      *((_BYTE *)Src + v22) = 0;
    }
    v23 = 0;
    v24 = 0;
    v25 = v161.m128i_i64[0];
    if ( v161.m128i_i64[0] != 0 )
    {
      v26 = v161.m128i_u64[1];
      v27 = (void **)v160[0];
      while ( 1 )
      {
        v28 = v160;
        if ( v26 > 0xF )
          v28 = v27;
        v29 = *((unsigned __int8 *)v28 + v23);
        v30 = v160;
        if ( v26 > 0xF )
          v30 = v27;
        v31 = *((unsigned __int8 *)v30 + v23 + 1);
        v32 = v160;
        if ( v26 > 0xF )
          v32 = v27;
        v33 = *((unsigned __int8 *)v32 + v23 + 2);
        v34 = v160;
        if ( v26 > 0xF )
          v34 = v27;
        v35 = *((unsigned __int8 *)v34 + v23 + 3);
        if ( (_BYTE)v29 == 61
          || (_BYTE)v31 == 61
          || (v143 = byte_1808A45A0[v29], v36 = byte_1808A45A0[v31], v143 == 0xFF)
          || (_BYTE)v36 == 0xFF )
        {
LABEL_61:
          *(_OWORD *)v152 = 0;
          LOBYTE(v152[0]) = 0;
LABEL_62:
          v153 = (__m128i)xmmword_18091A890;
          sub_18025EA80(Src);
          v8 = 15;
          goto LABEL_86;
        }
        v37 = 0;
        v38 = 0;
        if ( (_BYTE)v33 == 61 )
        {
          if ( v23 + 4 != v25 || (_BYTE)v35 != 61 )
          {
            *(_OWORD *)v152 = 0;
            LOBYTE(v152[0]) = 0;
            goto LABEL_62;
          }
        }
        else
        {
          v37 = byte_1808A45A0[v33];
          if ( v37 == 0xFF )
            goto LABEL_82;
          if ( (_BYTE)v35 != 61 )
          {
            v38 = byte_1808A45A0[v35];
            if ( v38 == 0xFF )
              goto LABEL_61;
            goto LABEL_66;
          }
        }
        if ( v23 + 4 != v25 )
        {
LABEL_82:
          *(_OWORD *)v152 = 0;
          LOBYTE(v152[0]) = 0;
          goto LABEL_62;
        }
LABEL_66:
        v39 = v38 | ((v37 | ((v36 | (v143 << 6)) << 6)) << 6);
        if ( v24 < v22 )
        {
          v40 = Src;
          if ( v155.m128i_i64[1] > 0xFuLL )
            v40 = (_BYTE *)Src[0];
          v40[v24++] = BYTE2(v39);
          v26 = v161.m128i_u64[1];
          v25 = v161.m128i_i64[0];
          v27 = (void **)v160[0];
        }
        if ( (_BYTE)v33 != 61 && v24 < v22 )
        {
          v41 = Src;
          if ( v155.m128i_i64[1] > 0xFuLL )
            v41 = (_BYTE *)Src[0];
          v41[v24++] = BYTE1(v39);
          v26 = v161.m128i_u64[1];
          v25 = v161.m128i_i64[0];
          v27 = (void **)v160[0];
        }
        if ( (_BYTE)v35 != 61 && v24 < v22 )
        {
          v42 = Src;
          if ( v155.m128i_i64[1] > 0xFuLL )
            v42 = (_BYTE *)Src[0];
          v42[v24++] = v39;
          v26 = v161.m128i_u64[1];
          v25 = v161.m128i_i64[0];
          v27 = (void **)v160[0];
        }
        v23 += 4LL;
        if ( v23 >= v25 )
        {
          v8 = 15;
          break;
        }
      }
    }
    *(_OWORD *)v152 = *(_OWORD *)Src;
    v153 = v155;
    v155.m128i_i64[0] = 0;
    v155.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    sub_18025EA80(Src);
  }
LABEL_86:
  if ( v161.m128i_i64[1] > 0xFuLL )
  {
    v43 = v160[0];
    if ( (unsigned __int64)(v161.m128i_i64[1] + 1) >= 0x1000 )
    {
      v43 = *((void **)v160[0] - 1);
      if ( (unsigned __int64)((char *)v160[0] - (char *)v43 - 8) > 0x1F )
        invoke_watson(nullptr, nullptr, nullptr, 0, 0);
    }
    j_j_free_0(v43);
  }
  *(_OWORD *)v160 = *(_OWORD *)v152;
  v161 = v153;
  v153.m128i_i64[0] = 0;
  v153.m128i_i64[1] = 15;
  LOBYTE(v152[0]) = 0;
  sub_18025EA80(v152);
  v44 = v148;
  if ( (unsigned int)v148 > 4 && (_DWORD)v148 != 6 )
  {
    v144 = 0;
    if ( v161.m128i_i64[0] >= 4uLL && v161.m128i_i64[0] <= 0x38uLL )
      goto LABEL_98;
LABEL_311:
    luaL_errorL(L, "invalid key");
  }
  v144 = 1;
  if ( ((v161.m128i_i64[0] - 16) & 0xFFFFFFFFFFFFFFE7uLL) != 0 || v161.m128i_i64[0] == 40 )
    goto LABEL_311;
LABEL_98:
  if ( v168.m128i_i64[0] > 0x7FFFFFFFuLL )
    luaL_errorL(L, "data is too large");
  v152[0] = sub_180360410((unsigned int)v148);
  if ( v152[0] == 0 )
    luaL_errorL(L, "cipher is not available");
  v45 = sub_180360640(v44);
  v149 = v45;
  *(_OWORD *)v156 = 0;
  v157.m128i_i64[0] = 0;
  v157.m128i_i64[1] = 15;
  LOBYTE(v156[0]) = 0;
  v11 = L;
  if ( v45 != 0 )
  {
    v46 = (unsigned __int64)L[11] + 32;
    if ( v46 < (unsigned __int64)L[12] && v46 != qword_180999D30 )
    {
      v47 = *((_DWORD *)L[11] + 11);
      if ( v47 == 5 || v47 == 3 )
      {
        Size = 0;
        v48 = (void *)lua_tolstring(L, 3, &Size);
        sub_18025EB00(v156, v48, Size);
        if ( v157.m128i_i64[0] == 0 || (v157.m128i_i8[0] & 3) != 0 )
        {
          *(_OWORD *)Src = 0;
          v155 = (__m128i)xmmword_18091A890;
          LOBYTE(Src[0]) = 0;
        }
        else
        {
          v49 = 0;
          v50 = v156;
          if ( v157.m128i_i64[1] > 0xFuLL )
            v50 = (void **)v156[0];
          if ( *((_BYTE *)v50 + v157.m128i_i64[0] - 1) == 61 )
            v49 = 1;
          if ( v157.m128i_i64[0] >= 2uLL )
          {
            v51 = v156;
            if ( v157.m128i_i64[1] > 0xFuLL )
              v51 = (void **)v156[0];
            if ( *((_BYTE *)v51 + v157.m128i_i64[0] - 2) == 61 )
              ++v49;
          }
          v52 = 3 * ((unsigned __int64)v157.m128i_i64[0] >> 2) - v49;
          *(_OWORD *)v158 = 0;
          v159.m128i_i64[0] = 0;
          v159.m128i_i64[1] = 15;
          LOBYTE(v158[0]) = 0;
          if ( 3 * ((unsigned __int64)v157.m128i_i64[0] >> 2) == v49 )
          {
            v159.m128i_i64[0] = 3 * ((unsigned __int64)v157.m128i_i64[0] >> 2) - v49;
            *((_BYTE *)v158 + v52) = 0;
          }
          else if ( v52 > 0xF )
          {
            sub_18025DE80(v158, 0);
          }
          else
          {
            v159.m128i_i64[0] = 3 * ((unsigned __int64)v157.m128i_i64[0] >> 2) - v49;
            memset(v158, 0, v52);
            *((_BYTE *)v158 + v52) = 0;
          }
          v53 = 0;
          v54 = 0;
          v55 = v157.m128i_i64[0];
          if ( v157.m128i_i64[0] != 0 )
          {
            v56 = v157.m128i_u64[1];
            v57 = (void **)v156[0];
            while ( 1 )
            {
              v58 = v156;
              if ( v56 > 0xF )
                v58 = v57;
              v59 = *((unsigned __int8 *)v58 + v53);
              v60 = v156;
              if ( v56 > 0xF )
                v60 = v57;
              v61 = *((unsigned __int8 *)v60 + v53 + 1);
              v62 = v156;
              if ( v56 > 0xF )
                v62 = v57;
              v63 = *((unsigned __int8 *)v62 + v53 + 2);
              v64 = v156;
              if ( v56 > 0xF )
                v64 = v57;
              v65 = *((unsigned __int8 *)v64 + v53 + 3);
              if ( (_BYTE)v59 == 61
                || (_BYTE)v61 == 61
                || (v145 = byte_1808A45A0[v59], v66 = byte_1808A45A0[v61], v145 == 0xFF)
                || (_BYTE)v66 == 0xFF )
              {
LABEL_140:
                *(_OWORD *)Src = 0;
                LOBYTE(Src[0]) = 0;
LABEL_141:
                v155 = (__m128i)xmmword_18091A890;
                sub_18025EA80(v158);
                v8 = 15;
                goto LABEL_162;
              }
              v67 = 0;
              v68 = 0;
              if ( (_BYTE)v63 == 61 )
              {
                if ( v53 + 4 != v55 || (_BYTE)v65 != 61 )
                {
                  *(_OWORD *)Src = 0;
                  LOBYTE(Src[0]) = 0;
                  goto LABEL_141;
                }
              }
              else
              {
                v67 = byte_1808A45A0[v63];
                if ( v67 == 0xFF )
                  goto LABEL_166;
                if ( (_BYTE)v65 != 61 )
                {
                  v68 = byte_1808A45A0[v65];
                  if ( v68 == 0xFF )
                    goto LABEL_140;
                  goto LABEL_145;
                }
              }
              if ( v53 + 4 != v55 )
              {
LABEL_166:
                *(_OWORD *)Src = 0;
                LOBYTE(Src[0]) = 0;
                goto LABEL_141;
              }
LABEL_145:
              v69 = v68 | ((v67 | ((v66 | (v145 << 6)) << 6)) << 6);
              if ( v54 < v52 )
              {
                v70 = v158;
                if ( v159.m128i_i64[1] > 0xFuLL )
                  v70 = (_BYTE *)v158[0];
                v70[v54++] = BYTE2(v69);
                v56 = v157.m128i_u64[1];
                v55 = v157.m128i_i64[0];
                v57 = (void **)v156[0];
              }
              if ( (_BYTE)v63 != 61 && v54 < v52 )
              {
                v71 = v158;
                if ( v159.m128i_i64[1] > 0xFuLL )
                  v71 = (_BYTE *)v158[0];
                v71[v54++] = BYTE1(v69);
                v56 = v157.m128i_u64[1];
                v55 = v157.m128i_i64[0];
                v57 = (void **)v156[0];
              }
              if ( (_BYTE)v65 != 61 && v54 < v52 )
              {
                v72 = v158;
                if ( v159.m128i_i64[1] > 0xFuLL )
                  v72 = (_BYTE *)v158[0];
                v72[v54++] = v69;
                v56 = v157.m128i_u64[1];
                v55 = v157.m128i_i64[0];
                v57 = (void **)v156[0];
              }
              v53 += 4LL;
              if ( v53 >= v55 )
              {
                v8 = 15;
                break;
              }
            }
          }
          *(_OWORD *)Src = *(_OWORD *)v158;
          v155 = v159;
          v159.m128i_i64[0] = 0;
          v159.m128i_i64[1] = 15;
          LOBYTE(v158[0]) = 0;
          sub_18025EA80(v158);
        }
LABEL_162:
        if ( v157.m128i_i64[1] > 0xFuLL )
        {
          v73 = v156[0];
          if ( (unsigned __int64)(v157.m128i_i64[1] + 1) >= 0x1000 )
          {
            v73 = *((void **)v156[0] - 1);
            if ( (unsigned __int64)((char *)v156[0] - (char *)v73 - 8) > 0x1F )
              invoke_watson(nullptr, nullptr, nullptr, 0, 0);
          }
          j_j_free_0(v73);
        }
        *(_OWORD *)v156 = *(_OWORD *)Src;
        v157 = v155;
        v155.m128i_i64[0] = 0;
        v155.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
        v44 = v148;
        if ( (_DWORD)v148 == 4 )
        {
          if ( (unsigned __int64)(v157.m128i_i64[0] - 1) <= 0xF )
          {
LABEL_171:
            v11 = L;
            goto LABEL_172;
          }
        }
        else if ( v157.m128i_i64[0] == v149 )
        {
          goto LABEL_171;
        }
        luaL_errorL(L, "invalid iv");
      }
    }
    if ( v45 > 0xF )
    {
      sub_18025DE80(v156, 0);
    }
    else
    {
      v157.m128i_i64[0] = v45;
      memset(v156, 0, v45);
      *((_BYTE *)v156 + v45) = 0;
    }
    v77 = v156;
    if ( v157.m128i_i64[1] > 0xFuLL )
      v77 = (void **)v156[0];
    if ( (unsigned int)sub_18045DF50(v77, v157.m128i_u32[0]) != 1 )
      luaL_errorL(L, "failed to generate iv");
  }
LABEL_172:
  v74 = 0;
  if ( v44 == 4 )
    v74 = 16;
  v75 = v74 + v168.m128i_i64[0] + 32;
  *(_OWORD *)v162 = 0;
  v163 = 0;
  v164 = 0;
  v76 = 0x7FFFFFFFFFFFFFFFLL;
  if ( v75 > 0x7FFFFFFFFFFFFFFFLL )
    sub_18023DBD0();
  if ( v75 > 0xF )
  {
    if ( (v75 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
    {
      v76 = v75 | 0xF;
      if ( (v75 | 0xF) < 0x16 )
        v76 = 22;
    }
    v78 = (void *)sub_180262340(v76 + 1);
    v162[0] = v78;
    v163 = v75;
    v164 = v76;
    memset(v78, 0, v75);
    *((_BYTE *)v78 + v75) = 0;
  }
  else
  {
    v163 = v74 + v168.m128i_i64[0] + 32;
    v164 = 15;
    memset(v162, 0, v163);
    *((_BYTE *)v162 + v75) = 0;
  }
  v79 = (char *)v162;
  if ( v164 > 0xF )
    v79 = (char *)v162[0];
  v150 = 0;
  v151 = 0;
  v80 = sub_180457A30();
  v13 = v80;
  if ( v80 == 0 || (unsigned int)sub_180458B30(v80, v152[0], 0, 0, nullptr) != 1 )
    goto LABEL_309;
  if ( v44 != 4 || (v81 = sub_180457140(v13, 9, v157.m128i_u32[0], 0), v82 = v81 == 1) )
  {
    if ( v144 != 0 || (v83 = sub_180457BE0(v13, v161.m128i_u32[0]), v82 = v83 == 1) )
    {
      v84 = v156;
      if ( v157.m128i_i64[1] > 0xFuLL )
        v84 = (void **)v156[0];
      v85 = v160;
      if ( v161.m128i_i64[1] > 0xFuLL )
        LODWORD(v85) = v160[0];
      v86 = sub_180458B30(v13, 0, 0, (_DWORD)v85, v84);
      v82 = v86 == 1;
      if ( v86 == 1 )
      {
        v87 = &v167;
        if ( v168.m128i_i64[1] > 0xFuLL )
          LODWORD(v87) = v167;
        v88 = sub_180458B90(v13, (_DWORD)v79, (unsigned int)&v150, (_DWORD)v87, v168.m128i_i32[0]);
        v82 = v88 == 1;
        if ( v88 == 1 )
        {
          v89 = sub_1804588D0(v13, &v79[v150], &v151);
          v82 = v89 == 1;
          if ( v89 == 1 && v44 == 4 )
            v82 = (unsigned int)sub_180457140(v13, 16, 16, &v79[v151 + v150]) == 1;
        }
      }
    }
  }
  sub_1804579D0(v13);
  if ( !v82 )
LABEL_310:
    luaL_errorL(v11, "encryption failed");
  v90 = 0;
  if ( v44 == 4 )
    v90 = 16;
  v91 = v150 + v151 + v90;
  v92 = v91;
  v93 = v163;
  if ( v91 > v163 )
  {
    v95 = v91 - v163;
    if ( v95 > v164 - v163 )
    {
      sub_18025DE80(v162, 0);
    }
    else
    {
      v163 = v91;
      v96 = v162;
      if ( v164 > 0xF )
        v96 = (_BYTE *)v162[0];
      memset(&v96[v93], 0, v95);
      v96[v93 + v95] = 0;
    }
  }
  else
  {
    v163 = v91;
    v94 = v162;
    if ( v164 > 0xF )
      v94 = (_BYTE *)v162[0];
    v94[v92] = 0;
  }
  v97 = v163;
  v98 = (char *)v162;
  if ( v164 > 0xF )
    v98 = (char *)v162[0];
  if ( v98 != nullptr && v163 != 0 )
  {
    v99 = 4 * ((v163 + 2) / 3);
    *(_OWORD *)v152 = 0;
    v153.m128i_i64[0] = 0;
    v153.m128i_i64[1] = 15;
    LOBYTE(v152[0]) = 0;
    if ( v99 != 0 )
    {
      if ( v99 > 0xF )
      {
        sub_18025DE80(v152, 0);
      }
      else
      {
        v153.m128i_i64[0] = 4 * ((v163 + 2) / 3);
        memset(v152, 0, v153.m128i_u64[0]);
        *((_BYTE *)v152 + v99) = 0;
      }
    }
    else
    {
      v153.m128i_i64[0] = 0;
      LOBYTE(v152[0]) = 0;
    }
    v100 = 0;
    v101 = 0;
    if ( v97 >= 3 )
    {
      v102 = (unsigned __int8 *)(v98 + 2);
      do
      {
        v103 = *v102 | ((*(v102 - 1) | ((unsigned __int64)*(v102 - 2) << 8)) << 8);
        v104 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v104 = (_BYTE *)v152[0];
        v104[v101] = aAbcdefghijklmn[(*(v102 - 1) | ((unsigned __int64)*(v102 - 2) << 8)) << 8 >> 18];
        v105 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v105 = (_BYTE *)v152[0];
        v105[v101 + 1] = aAbcdefghijklmn[(v103 >> 12) & 0x3F];
        v106 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v106 = (_BYTE *)v152[0];
        v106[v101 + 2] = aAbcdefghijklmn[(v103 >> 6) & 0x3F];
        v107 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v107 = (_BYTE *)v152[0];
        v107[v101 + 3] = aAbcdefghijklmn[v103 & 0x3F];
        v101 += 4;
        v100 += 3;
        v102 += 3;
      }
      while ( (unsigned __int64)&v102[1LL - (_QWORD)v98] <= v97 );
    }
    v108 = v97 - v100;
    if ( v108 == 1 )
    {
      v109 = (unsigned __int64)(unsigned __int8)v98[v100] << 16;
      v110 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v110 = (_BYTE *)v152[0];
      v110[v101] = aAbcdefghijklmn[(unsigned __int64)(unsigned __int8)v98[v100] << 16 >> 18];
      v111 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v111 = (_BYTE *)v152[0];
      v111[v101 + 1] = aAbcdefghijklmn[(v109 >> 12) & 0x3F];
      v112 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v112 = (_BYTE *)v152[0];
      v112[v101 + 2] = 61;
    }
    else
    {
      if ( v108 != 2 )
      {
LABEL_260:
        *(_OWORD *)v158 = *(_OWORD *)v152;
        v159 = v153;
        v153.m128i_i64[0] = 0;
        v153.m128i_i64[1] = 15;
        LOBYTE(v152[0]) = 0;
        sub_18025EA80(v152);
        goto LABEL_262;
      }
      v113 = (((unsigned __int64)(unsigned __int8)v98[v100] << 8) | (unsigned __int8)v98[v100 + 1]) << 8;
      v114 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v114 = (_BYTE *)v152[0];
      v114[v101] = aAbcdefghijklmn[(((unsigned __int64)(unsigned __int8)v98[v100] << 8) | (unsigned __int8)v98[v100 + 1]) << 8 >> 18];
      v115 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v115 = (_BYTE *)v152[0];
      v115[v101 + 1] = aAbcdefghijklmn[(v113 >> 12) & 0x3F];
      v116 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v116 = (_BYTE *)v152[0];
      v116[v101 + 2] = aAbcdefghijklmn[(v113 >> 6) & 0x3F];
    }
    v117 = v152;
    if ( v153.m128i_i64[1] > 0xFuLL )
      v117 = (_BYTE *)v152[0];
    v117[v101 + 3] = 61;
    goto LABEL_260;
  }
  *(_OWORD *)v158 = 0;
  v159 = (__m128i)xmmword_18091A890;
  LOBYTE(v158[0]) = 0;
LABEL_262:
  v118 = v157.m128i_i64[0];
  v119 = v156;
  if ( v157.m128i_i64[1] > 0xFuLL )
    v119 = (void **)v156[0];
  if ( v119 != nullptr && v157.m128i_i64[0] != 0 )
  {
    v120 = 4 * ((v157.m128i_i64[0] + 2) / 3uLL);
    *(_OWORD *)v152 = 0;
    v153.m128i_i64[0] = 0;
    v153.m128i_i64[1] = 15;
    LOBYTE(v152[0]) = 0;
    if ( v120 != 0 )
    {
      if ( v120 > 0xF )
      {
        sub_18025DE80(v152, 0);
      }
      else
      {
        v153.m128i_i64[0] = 4 * ((v157.m128i_i64[0] + 2) / 3uLL);
        memset(v152, 0, v153.m128i_u64[0]);
        *((_BYTE *)v152 + v120) = 0;
      }
    }
    else
    {
      v153.m128i_i64[0] = 0;
      LOBYTE(v152[0]) = 0;
    }
    v121 = 0;
    v122 = 0;
    if ( v118 >= 3 )
    {
      v123 = (unsigned __int8 *)v119 + 2;
      do
      {
        v124 = *v123 | ((*(v123 - 1) | ((unsigned __int64)*(v123 - 2) << 8)) << 8);
        v125 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v125 = (_BYTE *)v152[0];
        v125[v122] = aAbcdefghijklmn[(*(v123 - 1) | ((unsigned __int64)*(v123 - 2) << 8)) << 8 >> 18];
        v126 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v126 = (_BYTE *)v152[0];
        v126[v122 + 1] = aAbcdefghijklmn[(v124 >> 12) & 0x3F];
        v127 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v127 = (_BYTE *)v152[0];
        v127[v122 + 2] = aAbcdefghijklmn[(v124 >> 6) & 0x3F];
        v128 = v152;
        if ( v153.m128i_i64[1] > 0xFuLL )
          v128 = (_BYTE *)v152[0];
        v128[v122 + 3] = aAbcdefghijklmn[v124 & 0x3F];
        v122 += 4;
        v121 += 3;
        v123 += 3;
      }
      while ( (unsigned __int64)&v123[1LL - (_QWORD)v119] <= v118 );
    }
    v129 = v118 - v121;
    if ( v129 == 1 )
    {
      v130 = (unsigned __int64)*((unsigned __int8 *)v119 + v121) << 16;
      v131 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v131 = (_BYTE *)v152[0];
      v131[v122] = aAbcdefghijklmn[(unsigned __int64)*((unsigned __int8 *)v119 + v121) << 16 >> 18];
      v132 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v132 = (_BYTE *)v152[0];
      v132[v122 + 1] = aAbcdefghijklmn[(v130 >> 12) & 0x3F];
      v133 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v133 = (_BYTE *)v152[0];
      v133[v122 + 2] = 61;
    }
    else
    {
      if ( v129 != 2 )
      {
LABEL_301:
        *(_OWORD *)Src = *(_OWORD *)v152;
        v139 = v153;
        v155 = v153;
        v153.m128i_i64[0] = 0;
        v153.m128i_i64[1] = 15;
        LOBYTE(v152[0]) = 0;
        sub_18025EA80(v152);
        v8 = _mm_srli_si128(v139, 8).m128i_u64[0];
        v2 = v139.m128i_i64[0];
        goto LABEL_303;
      }
      v134 = (((unsigned __int64)*((unsigned __int8 *)v119 + v121) << 8) | *((unsigned __int8 *)v119 + v121 + 1)) << 8;
      v135 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v135 = (_BYTE *)v152[0];
      v135[v122] = aAbcdefghijklmn[(((unsigned __int64)*((unsigned __int8 *)v119 + v121) << 8)
                                  | *((unsigned __int8 *)v119 + v121 + 1)) << 8 >> 18];
      v136 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v136 = (_BYTE *)v152[0];
      v136[v122 + 1] = aAbcdefghijklmn[(v134 >> 12) & 0x3F];
      v137 = v152;
      if ( v153.m128i_i64[1] > 0xFuLL )
        v137 = (_BYTE *)v152[0];
      v137[v122 + 2] = aAbcdefghijklmn[(v134 >> 6) & 0x3F];
    }
    v138 = v152;
    if ( v153.m128i_i64[1] > 0xFuLL )
      v138 = (_BYTE *)v152[0];
    v138[v122 + 3] = 61;
    goto LABEL_301;
  }
  *(_OWORD *)Src = 0;
  v155.m128i_i64[0] = 0;
  v155.m128i_i64[1] = 15;
  LOBYTE(Src[0]) = 0;
LABEL_303:
  v140 = v158;
  if ( v159.m128i_i64[1] > 0xFuLL )
    v140 = (_QWORD *)v158[0];
  lua_pushlstring(v11, v140, v159.m128i_i64[0]);
  v141 = Src;
  if ( v8 > 0xF )
    v141 = (_QWORD *)Src[0];
  lua_pushlstring(v11, v141, v2);
  sub_18025EA80(Src);
  sub_18025EA80(v158);
  sub_18025EA80(v162);
  sub_18025EA80(v156);
  sub_18025EA80(Block);
  sub_18025EA80(v160);
  sub_18025EA80(&v167);
  return 2;
}

int crypt_generatebytes(lua_State *L)
{
  int v2;
  size_t v3;
  __int64 v4;
  unsigned __int64 v5;
  void **v6;
  unsigned __int64 v7;
  void **v8;
  unsigned __int64 v9;
  __int64 v10;
  __int64 v11;
  unsigned __int8 *v12;
  unsigned __int64 v13;
  _BYTE *v14;
  _BYTE *v15;
  _BYTE *v16;
  _BYTE *v17;
  __int64 v18;
  unsigned __int64 v19;
  _BYTE *v20;
  _BYTE *v21;
  _BYTE *v22;
  unsigned __int64 v23;
  _BYTE *v24;
  _BYTE *v25;
  _BYTE *v26;
  _BYTE *v27;
  __int128 *v28;
  _QWORD Src[2];
  __m128i v31;
  void *v32[2];
  __m128i v33;
  __int128 v34;
  __m128i v35;

  v2 = luaL_checkinteger(L, 1);
  v3 = v2;
  if ( v2 <= 0 )
    luaL_errorL(L, "unexcepted size");
  *(_OWORD *)v32 = 0;
  v33 = 0;
  v4 = 0x7FFFFFFFFFFFFFFFLL;
  if ( (unsigned __int64)v2 > 0x7FFFFFFFFFFFFFFFLL )
    sub_18023DBD0();
  if ( (unsigned __int64)v2 > 0xF )
  {
    v5 = v2 | 0xFLL;
    if ( (v3 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
    {
      v4 = v3 | 0xF;
      if ( v5 < 0x16 )
        v4 = 22;
    }
    v32[0] = (void *)sub_180262340(v4 + 1);
    v33.m128i_i64[0] = v3;
    v33.m128i_i64[1] = v4;
    memset(v32[0], 0, v3);
    *((_BYTE *)v32[0] + v3) = 0;
  }
  else
  {
    v33.m128i_i64[0] = v2;
    v33.m128i_i64[1] = 15;
    memset(v32, 0, v2);
    *((_BYTE *)v32 + v3) = 0;
  }
  v6 = v32;
  if ( v33.m128i_i64[1] > 0xFuLL )
    v6 = (void **)v32[0];
  if ( (unsigned int)sub_18045DF50(v6, (unsigned int)v3) != 1 )
    luaL_errorL(L, "RAND_bytes failed");
  v7 = v33.m128i_i64[0];
  v8 = v32;
  if ( v33.m128i_i64[1] > 0xFuLL )
    v8 = (void **)v32[0];
  if ( v8 != nullptr && v33.m128i_i64[0] != 0 )
  {
    v9 = 4 * ((v33.m128i_i64[0] + 2) / 3uLL);
    *(_OWORD *)Src = 0;
    v31.m128i_i64[0] = 0;
    v31.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( v9 != 0 )
    {
      if ( v9 > 0xF )
      {
        sub_18025DE80(Src, 0);
      }
      else
      {
        v31.m128i_i64[0] = 4 * ((v33.m128i_i64[0] + 2) / 3uLL);
        memset(Src, 0, v31.m128i_u64[0]);
        *((_BYTE *)Src + v9) = 0;
      }
    }
    else
    {
      v31.m128i_i64[0] = 0;
      LOBYTE(Src[0]) = 0;
    }
    v10 = 0;
    v11 = 0;
    if ( v7 >= 3 )
    {
      v12 = (unsigned __int8 *)v8 + 2;
      do
      {
        v13 = *v12 | ((*(v12 - 1) | ((unsigned __int64)*(v12 - 2) << 8)) << 8);
        v14 = Src;
        if ( v31.m128i_i64[1] > 0xFuLL )
          v14 = (_BYTE *)Src[0];
        v14[v11] = aAbcdefghijklmn[(*(v12 - 1) | ((unsigned __int64)*(v12 - 2) << 8)) << 8 >> 18];
        v15 = Src;
        if ( v31.m128i_i64[1] > 0xFuLL )
          v15 = (_BYTE *)Src[0];
        v15[v11 + 1] = aAbcdefghijklmn[(v13 >> 12) & 0x3F];
        v16 = Src;
        if ( v31.m128i_i64[1] > 0xFuLL )
          v16 = (_BYTE *)Src[0];
        v16[v11 + 2] = aAbcdefghijklmn[(v13 >> 6) & 0x3F];
        v17 = Src;
        if ( v31.m128i_i64[1] > 0xFuLL )
          v17 = (_BYTE *)Src[0];
        v17[v11 + 3] = aAbcdefghijklmn[v13 & 0x3F];
        v11 += 4;
        v10 += 3;
        v12 += 3;
      }
      while ( (unsigned __int64)&v12[1LL - (_QWORD)v8] <= v7 );
    }
    v18 = v7 - v10;
    if ( v18 == 1 )
    {
      v19 = (unsigned __int64)*((unsigned __int8 *)v8 + v10) << 16;
      v20 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v20 = (_BYTE *)Src[0];
      v20[v11] = aAbcdefghijklmn[(unsigned __int64)*((unsigned __int8 *)v8 + v10) << 16 >> 18];
      v21 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v21 = (_BYTE *)Src[0];
      v21[v11 + 1] = aAbcdefghijklmn[(v19 >> 12) & 0x3F];
      v22 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v22 = (_BYTE *)Src[0];
      v22[v11 + 2] = 61;
    }
    else
    {
      if ( v18 != 2 )
      {
LABEL_51:
        v34 = *(_OWORD *)Src;
        v35 = v31;
        v31.m128i_i64[0] = 0;
        v31.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
        goto LABEL_53;
      }
      v23 = (((unsigned __int64)*((unsigned __int8 *)v8 + v10) << 8) | *((unsigned __int8 *)v8 + v10 + 1)) << 8;
      v24 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v24 = (_BYTE *)Src[0];
      v24[v11] = aAbcdefghijklmn[(((unsigned __int64)*((unsigned __int8 *)v8 + v10) << 8)
                                | *((unsigned __int8 *)v8 + v10 + 1)) << 8 >> 18];
      v25 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v25 = (_BYTE *)Src[0];
      v25[v11 + 1] = aAbcdefghijklmn[(v23 >> 12) & 0x3F];
      v26 = Src;
      if ( v31.m128i_i64[1] > 0xFuLL )
        v26 = (_BYTE *)Src[0];
      v26[v11 + 2] = aAbcdefghijklmn[(v23 >> 6) & 0x3F];
    }
    v27 = Src;
    if ( v31.m128i_i64[1] > 0xFuLL )
      v27 = (_BYTE *)Src[0];
    v27[v11 + 3] = 61;
    goto LABEL_51;
  }
  v34 = 0;
  v35 = (__m128i)xmmword_18091A890;
  LOBYTE(v34) = 0;
LABEL_53:
  v28 = &v34;
  if ( v35.m128i_i64[1] > 0xFuLL )
    v28 = (__int128 *)v34;
  lua_pushlstring(L, v28, v35.m128i_i64[0]);
  sub_18025EA80(&v34);
  sub_18025EA80(v32);
  return 1;
}

int crypt_generatekey(lua_State *L)
{
  __int64 v2;
  __int128 *v3;
  unsigned __int64 v4;
  __int128 *v5;
  unsigned __int64 v6;
  __int64 v7;
  __int64 v8;
  unsigned __int8 *v9;
  unsigned __int64 v10;
  _BYTE *v11;
  _BYTE *v12;
  _BYTE *v13;
  _BYTE *v14;
  __int64 v15;
  unsigned __int64 v16;
  _BYTE *v17;
  _BYTE *v18;
  _BYTE *v19;
  unsigned __int64 v20;
  _BYTE *v21;
  _BYTE *v22;
  _BYTE *v23;
  _BYTE *v24;
  __int128 *v25;
  _QWORD Src[2];
  __m128i v28;
  __int128 v29;
  __m128i v30;
  __int128 v31;
  __m128i v32;

  v29 = 0;
  v30 = 0;
  v2 = sub_180262340(48);
  *(_QWORD *)&v29 = v2;
  v30 = (__m128i)xmmword_18091A8A0;
  *(_OWORD *)v2 = 0;
  *(_OWORD *)(v2 + 16) = 0;
  *(_BYTE *)(v2 + 32) = 0;
  v3 = &v29;
  if ( v30.m128i_i64[1] > 0xFuLL )
    v3 = (__int128 *)v29;
  if ( (unsigned int)sub_18045DF50(v3, 32) != 1 )
    luaL_errorL(L, "RAND_bytes failed");
  v4 = v30.m128i_i64[0];
  v5 = &v29;
  if ( v30.m128i_i64[1] > 0xFuLL )
    v5 = (__int128 *)v29;
  if ( v5 != nullptr && v30.m128i_i64[0] != 0 )
  {
    v6 = 4 * ((v30.m128i_i64[0] + 2) / 3uLL);
    *(_OWORD *)Src = 0;
    v28.m128i_i64[0] = 0;
    v28.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( v6 != 0 )
    {
      if ( v6 > 0xF )
      {
        sub_18025DE80(Src, 0);
      }
      else
      {
        v28.m128i_i64[0] = 4 * ((v30.m128i_i64[0] + 2) / 3uLL);
        memset(Src, 0, v28.m128i_u64[0]);
        *((_BYTE *)Src + v6) = 0;
      }
    }
    else
    {
      v28.m128i_i64[0] = 0;
      LOBYTE(Src[0]) = 0;
    }
    v7 = 0;
    v8 = 0;
    if ( v4 >= 3 )
    {
      v9 = (unsigned __int8 *)v5 + 2;
      do
      {
        v10 = *v9 | ((*(v9 - 1) | ((unsigned __int64)*(v9 - 2) << 8)) << 8);
        v11 = Src;
        if ( v28.m128i_i64[1] > 0xFuLL )
          v11 = (_BYTE *)Src[0];
        v11[v8] = aAbcdefghijklmn[(*(v9 - 1) | ((unsigned __int64)*(v9 - 2) << 8)) << 8 >> 18];
        v12 = Src;
        if ( v28.m128i_i64[1] > 0xFuLL )
          v12 = (_BYTE *)Src[0];
        v12[v8 + 1] = aAbcdefghijklmn[(v10 >> 12) & 0x3F];
        v13 = Src;
        if ( v28.m128i_i64[1] > 0xFuLL )
          v13 = (_BYTE *)Src[0];
        v13[v8 + 2] = aAbcdefghijklmn[(v10 >> 6) & 0x3F];
        v14 = Src;
        if ( v28.m128i_i64[1] > 0xFuLL )
          v14 = (_BYTE *)Src[0];
        v14[v8 + 3] = aAbcdefghijklmn[v10 & 0x3F];
        v8 += 4;
        v7 += 3;
        v9 += 3;
      }
      while ( (unsigned __int64)&v9[1LL - (_QWORD)v5] <= v4 );
    }
    v15 = v4 - v7;
    if ( v15 == 1 )
    {
      v16 = (unsigned __int64)*((unsigned __int8 *)v5 + v7) << 16;
      v17 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v17 = (_BYTE *)Src[0];
      v17[v8] = aAbcdefghijklmn[(unsigned __int64)*((unsigned __int8 *)v5 + v7) << 16 >> 18];
      v18 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v18 = (_BYTE *)Src[0];
      v18[v8 + 1] = aAbcdefghijklmn[(v16 >> 12) & 0x3F];
      v19 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v19 = (_BYTE *)Src[0];
      v19[v8 + 2] = 61;
    }
    else
    {
      if ( v15 != 2 )
      {
LABEL_43:
        v31 = *(_OWORD *)Src;
        v32 = v28;
        v28.m128i_i64[0] = 0;
        v28.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
        goto LABEL_45;
      }
      v20 = (((unsigned __int64)*((unsigned __int8 *)v5 + v7) << 8) | *((unsigned __int8 *)v5 + v7 + 1)) << 8;
      v21 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v21 = (_BYTE *)Src[0];
      v21[v8] = aAbcdefghijklmn[(((unsigned __int64)*((unsigned __int8 *)v5 + v7) << 8)
                               | *((unsigned __int8 *)v5 + v7 + 1)) << 8 >> 18];
      v22 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v22 = (_BYTE *)Src[0];
      v22[v8 + 1] = aAbcdefghijklmn[(v20 >> 12) & 0x3F];
      v23 = Src;
      if ( v28.m128i_i64[1] > 0xFuLL )
        v23 = (_BYTE *)Src[0];
      v23[v8 + 2] = aAbcdefghijklmn[(v20 >> 6) & 0x3F];
    }
    v24 = Src;
    if ( v28.m128i_i64[1] > 0xFuLL )
      v24 = (_BYTE *)Src[0];
    v24[v8 + 3] = 61;
    goto LABEL_43;
  }
  v31 = 0;
  v32 = (__m128i)xmmword_18091A890;
  LOBYTE(v31) = 0;
LABEL_45:
  v25 = &v31;
  if ( v32.m128i_i64[1] > 0xFuLL )
    v25 = (__int128 *)v31;
  lua_pushlstring(L, v25, v32.m128i_i64[0]);
  sub_18025EA80(&v31);
  sub_18025EA80(&v29);
  return 1;
}

int crypt_hash(lua_State *L)
{
  unsigned __int64 v2;
  int v3;
  void *v4;
  __int64 v5;
  __int64 v6;
  void *v7;
  void **v8;
  void **v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  unsigned __int64 v13;
  unsigned __int64 i;
  void **v15;
  unsigned __int64 j;
  __int64 v17;
  __m128i v18;
  __int64 v19;
  _QWORD *v20;
  __int128 *v21;
  __int128 v22;
  _QWORD *v23;
  __int64 v24;
  _BYTE *v25;
  size_t v26;
  _BYTE *v27;
  unsigned __int64 v28;
  unsigned __int64 k;
  _BYTE *v30;
  unsigned __int8 v31;
  _BYTE *v32;
  _BYTE *v33;
  __int64 v34;
  _QWORD *v35;
  __int128 *v36;
  __int64 v37;
  _BYTE *v38;
  size_t v39;
  _BYTE *v40;
  unsigned __int64 v41;
  unsigned __int64 m;
  _BYTE *v43;
  unsigned __int8 v44;
  _BYTE *v45;
  _BYTE *v46;
  __int64 v47;
  _QWORD *v48;
  __int128 *v49;
  __int64 v50;
  _BYTE *v51;
  unsigned __int64 v52;
  char *v53;
  char *v54;
  unsigned __int64 v55;
  unsigned __int64 n;
  _BYTE *v57;
  unsigned __int8 v58;
  _BYTE *v59;
  _BYTE *v60;
  __int64 v61;
  _QWORD *v62;
  __int128 *v63;
  __int64 v64;
  _BYTE *v65;
  unsigned __int64 v66;
  char *v67;
  char *v68;
  unsigned __int64 v69;
  unsigned __int64 ii;
  _BYTE *v71;
  unsigned __int8 v72;
  _BYTE *v73;
  _BYTE *v74;
  __int64 v75;
  _QWORD *v76;
  __int128 *v77;
  __int64 v78;
  _BYTE *v79;
  unsigned __int64 v80;
  char *v81;
  char *v82;
  unsigned __int64 v83;
  unsigned __int64 jj;
  _BYTE *v85;
  unsigned __int8 v86;
  _BYTE *v87;
  _BYTE *v88;
  __int64 v89;
  _QWORD *v90;
  __int128 *v91;
  __int64 v92;
  _BYTE *v93;
  unsigned __int64 v94;
  char *v95;
  char *v96;
  unsigned __int64 v97;
  unsigned __int64 kk;
  _BYTE *v99;
  unsigned __int8 v100;
  _BYTE *v101;
  _BYTE *v102;
  __int64 v103;
  _QWORD *v104;
  __int128 *v105;
  __int64 v106;
  _BYTE *v107;
  unsigned __int64 v108;
  char *v109;
  char *v110;
  unsigned __int64 v111;
  unsigned __int64 mm;
  _BYTE *v113;
  unsigned __int8 v114;
  _BYTE *v115;
  _BYTE *v116;
  __int64 v117;
  _QWORD *v118;
  __int128 *v119;
  __int64 v120;
  _BYTE *v121;
  unsigned __int64 v122;
  char *v123;
  char *v124;
  unsigned __int64 v125;
  unsigned __int64 nn;
  _BYTE *v127;
  unsigned __int8 v128;
  _BYTE *v129;
  _BYTE *v130;
  __int64 v131;
  _QWORD *v132;
  __int128 *v133;
  __int64 v134;
  _BYTE *v135;
  size_t v136;
  _BYTE *v137;
  unsigned __int64 v138;
  unsigned __int64 i1;
  _BYTE *v140;
  unsigned __int8 v141;
  _BYTE *v142;
  _BYTE *v143;
  __int64 v144;
  _QWORD *v145;
  __int128 *v146;
  __int64 v147;
  _BYTE *v148;
  size_t v149;
  _BYTE *v150;
  unsigned __int64 v151;
  unsigned __int64 i2;
  _BYTE *v153;
  unsigned __int8 v154;
  _BYTE *v155;
  _BYTE *v156;
  __int128 *v157;
  __int128 v159;
  __m128i v160;
  _QWORD Src_8[2];
  __m128i v162;
  _QWORD v163[2];
  __m128i v164;
  size_t Size;
  __int64 v166;
  __int128 v167;
  __m128i v168;
  __int128 v169;
  __m128i v170;
  void *Block[2];
  __m128i v172;

  Size = 0;
  if ( lua_tolstring(L, 1, &Size) == 0 )
    tag_error(L, 1, 5);
  v167 = 0;
  v168 = 0;
  sub_18025BD60(&v167);
  *(_OWORD *)Block = 0;
  v172 = 0;
  sub_18025BD60(Block);
  v2 = *(_QWORD *)(L + 88) + 16LL;
  if ( v2 < *(_QWORD *)(L + 96) && v2 != qword_180999D30 )
  {
    v3 = *(_DWORD *)(*(_QWORD *)(L + 88) + 28LL);
    if ( v3 == 5 || v3 == 3 )
    {
      Size = 0;
      v4 = (void *)lua_tolstring(L, 2, &Size);
      sub_18025EB00(Block, v4, Size);
    }
  }
  v5 = sub_18025BB90(&v159, Block);
  v6 = sub_180360350(Src_8, v5);
  if ( Block != (void **)v6 )
  {
    if ( v172.m128i_i64[1] > 0xFuLL )
    {
      v7 = Block[0];
      if ( (unsigned __int64)(v172.m128i_i64[1] + 1) >= 0x1000 )
      {
        v7 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v7 - 8) > 0x1F )
          invoke_watson(nullptr, nullptr, nullptr, 0, 0);
      }
      j_j_free_0(v7);
    }
    *(_OWORD *)Block = *(_OWORD *)v6;
    v172 = *(__m128i *)(v6 + 16);
    *(_QWORD *)(v6 + 16) = 0;
    *(_QWORD *)(v6 + 24) = 15;
    *(_BYTE *)v6 = 0;
  }
  sub_18025EA80(Src_8);
  v8 = Block;
  v9 = (void **)Block[0];
  v10 = v172.m128i_u64[1];
  if ( v172.m128i_i64[1] > 0xFuLL )
    v8 = (void **)Block[0];
  v11 = 0xCBF29CE484222325uLL;
  v12 = 0xCBF29CE484222325uLL;
  v13 = 0;
  for ( i = v172.m128i_i64[0]; v13 < v172.m128i_i64[0]; ++v13 )
    v12 = 0x100000001B3LL * (*((unsigned __int8 *)v8 + v13) ^ (unsigned __int64)v12);
  if ( *(_QWORD *)(sub_180369F20(v13, &Size, Block, v12) + 8) == 0 )
    luaL_argerrorL(L, 2, "non-existent algorithm");
  v15 = Block;
  if ( v10 > 0xF )
    v15 = v9;
  for ( j = 0; j < i; ++j )
    v11 = 0x100000001B3LL * (*((unsigned __int8 *)v15 + j) ^ (unsigned __int64)v11);
  sub_180369F20(j, &Size, Block, v11);
  if ( v166 == 0 )
  {
    std::_Xout_of_range("invalid unordered_map<K, T> key");
LABEL_321:
    luaL_errorL(L, "unsupported hash algorithm");
  }
  v17 = *(int *)(v166 + 48);
  v169 = 0;
  v18 = (__m128i)xmmword_18091A890;
  v170 = (__m128i)xmmword_18091A890;
  LOBYTE(v169) = 0;
  if ( (unsigned int)v17 > 9 )
    goto LABEL_321;
  switch ( v17 )
  {
    case 0LL:
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      sub_18025DE80(Src_8, 0);
      LODWORD(Size) = 0;
      v19 = sub_18045FFD0();
      v20 = Src_8;
      if ( v162.m128i_i64[1] > 0xFuLL )
        LODWORD(v20) = Src_8[0];
      v21 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v21) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v21, v168.m128i_i32[0], (_DWORD)v20, (unsigned int)&Size, v19, 0) == 1 )
      {
        v24 = v162.m128i_i64[0];
        if ( (unsigned __int64)(unsigned int)Size > v162.m128i_i64[0] )
        {
          v26 = (unsigned int)Size - v162.m128i_i64[0];
          if ( v26 > v162.m128i_i64[1] - v162.m128i_i64[0] )
          {
            sub_18025DE80(Src_8, 0);
          }
          else
          {
            v162.m128i_i64[0] = (unsigned int)Size;
            v27 = Src_8;
            if ( v162.m128i_i64[1] > 0xFuLL )
              v27 = (_BYTE *)Src_8[0];
            memset(&v27[v24], 0, v26);
            v27[v24 + v26] = 0;
          }
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)Size;
          v25 = Src_8;
          if ( v162.m128i_i64[1] > 0xFuLL )
            v25 = (_BYTE *)Src_8[0];
          v25[(unsigned int)Size] = 0;
        }
        *(_OWORD *)v163 = 0;
        v164.m128i_i64[0] = 0;
        v164.m128i_i64[1] = 15;
        LOBYTE(v163[0]) = 0;
        v28 = (unsigned int)(2 * Size);
        if ( 2 * (_DWORD)Size != 0 )
        {
          if ( v28 > 0xF )
          {
            sub_18025DE80(v163, 0);
          }
          else
          {
            v164.m128i_i64[0] = (unsigned int)(2 * Size);
            memset(v163, 0, v164.m128i_u64[0]);
            *((_BYTE *)v163 + v28) = 0;
          }
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)(2 * Size);
          *((_BYTE *)v163 + v164.m128i_i64[0]) = 0;
        }
        for ( k = 0; k < (unsigned int)Size; v33[2 * k++ + 1] = a0123456789abcd_12[v31 & 0xF] )
        {
          v30 = Src_8;
          if ( v162.m128i_i64[1] > 0xFuLL )
            v30 = (_BYTE *)Src_8[0];
          v31 = v30[k];
          v32 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v32 = (_BYTE *)v163[0];
          v32[2 * k] = a0123456789abcd_12[(unsigned __int64)v31 >> 4];
          v33 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v33 = (_BYTE *)v163[0];
        }
        v22 = *(_OWORD *)v163;
        v159 = *(_OWORD *)v163;
        v18 = v164;
        v160 = v164;
        v164.m128i_i64[0] = 0;
        v164.m128i_i64[1] = 15;
        LOBYTE(v163[0]) = 0;
        sub_18025EA80(v163);
        v23 = Src_8;
      }
      else
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        v23 = Src_8;
      }
      goto LABEL_317;
    case 1LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v34 = sub_180456C80();
      v35 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v35) = v163[0];
      v36 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v36) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v36, v168.m128i_i32[0], (_DWORD)v35, (unsigned int)&Size, v34, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v37 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v39 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v39 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v40 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v40 = (_BYTE *)v163[0];
          memset(&v40[v37], 0, v39);
          v40[v37 + v39] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v38 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v38 = (_BYTE *)v163[0];
        v38[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v41 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v41 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v41) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( m = 0; m < (unsigned int)Size; v46[2 * m++ + 1] = a0123456789abcd_12[v44 & 0xF] )
      {
        v43 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v43 = (_BYTE *)v163[0];
        v44 = v43[m];
        v45 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v45 = (_BYTE *)Src_8[0];
        v45[2 * m] = a0123456789abcd_12[(unsigned __int64)v44 >> 4];
        v46 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v46 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 2LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v47 = sub_180456C90();
      v48 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v48) = v163[0];
      v49 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v49) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v49, v168.m128i_i32[0], (_DWORD)v48, (unsigned int)&Size, v47, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v50 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v52 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v52 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v53 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v53 = (char *)v163[0];
          v54 = &v53[v50];
          memset(v54, 0, (unsigned int)Size - v50);
          v54[v52] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v51 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v51 = (_BYTE *)v163[0];
        v51[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v55 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v55 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v55) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( n = 0; n < (unsigned int)Size; v60[2 * n++ + 1] = a0123456789abcd_12[v58 & 0xF] )
      {
        v57 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v57 = (_BYTE *)v163[0];
        v58 = v57[n];
        v59 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v59 = (_BYTE *)Src_8[0];
        v59[2 * n] = a0123456789abcd_12[(unsigned __int64)v58 >> 4];
        v60 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v60 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 3LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v61 = sub_180456CA0();
      v62 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v62) = v163[0];
      v63 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v63) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v63, v168.m128i_i32[0], (_DWORD)v62, (unsigned int)&Size, v61, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v64 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v66 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v66 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v67 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v67 = (char *)v163[0];
          v68 = &v67[v64];
          memset(v68, 0, (unsigned int)Size - v64);
          v68[v66] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v65 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v65 = (_BYTE *)v163[0];
        v65[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v69 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v69 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v69) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( ii = 0; ii < (unsigned int)Size; v74[2 * ii++ + 1] = a0123456789abcd_12[v72 & 0xF] )
      {
        v71 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v71 = (_BYTE *)v163[0];
        v72 = v71[ii];
        v73 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v73 = (_BYTE *)Src_8[0];
        v73[2 * ii] = a0123456789abcd_12[(unsigned __int64)v72 >> 4];
        v74 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v74 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 4LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v75 = sub_180456CB0();
      v76 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v76) = v163[0];
      v77 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v77) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v77, v168.m128i_i32[0], (_DWORD)v76, (unsigned int)&Size, v75, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v78 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v80 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v80 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v81 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v81 = (char *)v163[0];
          v82 = &v81[v78];
          memset(v82, 0, (unsigned int)Size - v78);
          v82[v80] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v79 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v79 = (_BYTE *)v163[0];
        v79[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v83 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v83 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v83) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( jj = 0; jj < (unsigned int)Size; v88[2 * jj++ + 1] = a0123456789abcd_12[v86 & 0xF] )
      {
        v85 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v85 = (_BYTE *)v163[0];
        v86 = v85[jj];
        v87 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v87 = (_BYTE *)Src_8[0];
        v87[2 * jj] = a0123456789abcd_12[(unsigned __int64)v86 >> 4];
        v88 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v88 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 5LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v89 = sub_180456D00();
      v90 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v90) = v163[0];
      v91 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v91) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v91, v168.m128i_i32[0], (_DWORD)v90, (unsigned int)&Size, v89, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v92 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v94 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v94 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v95 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v95 = (char *)v163[0];
          v96 = &v95[v92];
          memset(v96, 0, (unsigned int)Size - v92);
          v96[v94] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v93 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v93 = (_BYTE *)v163[0];
        v93[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v97 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v97 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v97) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( kk = 0; kk < (unsigned int)Size; v102[2 * kk++ + 1] = a0123456789abcd_12[v100 & 0xF] )
      {
        v99 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v99 = (_BYTE *)v163[0];
        v100 = v99[kk];
        v101 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v101 = (_BYTE *)Src_8[0];
        v101[2 * kk] = a0123456789abcd_12[(unsigned __int64)v100 >> 4];
        v102 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v102 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 6LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v103 = sub_180456CC0();
      v104 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v104) = v163[0];
      v105 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v105) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v105, v168.m128i_i32[0], (_DWORD)v104, (unsigned int)&Size, v103, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v106 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v108 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v108 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v109 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v109 = (char *)v163[0];
          v110 = &v109[v106];
          memset(v110, 0, (unsigned int)Size - v106);
          v110[v108] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v107 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v107 = (_BYTE *)v163[0];
        v107[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v111 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v111 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v111) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( mm = 0; mm < (unsigned int)Size; v116[2 * mm++ + 1] = a0123456789abcd_12[v114 & 0xF] )
      {
        v113 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v113 = (_BYTE *)v163[0];
        v114 = v113[mm];
        v115 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v115 = (_BYTE *)Src_8[0];
        v115[2 * mm] = a0123456789abcd_12[(unsigned __int64)v114 >> 4];
        v116 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v116 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 7LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v117 = sub_180456CD0();
      v118 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v118) = v163[0];
      v119 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v119) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v119, v168.m128i_i32[0], (_DWORD)v118, (unsigned int)&Size, v117, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v120 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v122 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v122 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v123 = (char *)v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v123 = (char *)v163[0];
          v124 = &v123[v120];
          memset(v124, 0, (unsigned int)Size - v120);
          v124[v122] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v121 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v121 = (_BYTE *)v163[0];
        v121[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v125 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v125 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v125) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( nn = 0; nn < (unsigned int)Size; v130[2 * nn++ + 1] = a0123456789abcd_12[v128 & 0xF] )
      {
        v127 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v127 = (_BYTE *)v163[0];
        v128 = v127[nn];
        v129 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v129 = (_BYTE *)Src_8[0];
        v129[2 * nn] = a0123456789abcd_12[(unsigned __int64)v128 >> 4];
        v130 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v130 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 8LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v131 = sub_180456CE0();
      v132 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v132) = v163[0];
      v133 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v133) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v133, v168.m128i_i32[0], (_DWORD)v132, (unsigned int)&Size, v131, 0) != 1 )
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
        goto LABEL_316;
      }
      v134 = v164.m128i_i64[0];
      if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
      {
        v136 = (unsigned int)Size - v164.m128i_i64[0];
        if ( v136 > v164.m128i_i64[1] - v164.m128i_i64[0] )
        {
          sub_18025DE80(v163, 0);
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v137 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v137 = (_BYTE *)v163[0];
          memset(&v137[v134], 0, v136);
          v137[v136 + v134] = 0;
        }
      }
      else
      {
        v164.m128i_i64[0] = (unsigned int)Size;
        v135 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v135 = (_BYTE *)v163[0];
        v135[(unsigned int)Size] = 0;
      }
      *(_OWORD *)Src_8 = 0;
      v162.m128i_i64[0] = 0;
      v162.m128i_i64[1] = 15;
      LOBYTE(Src_8[0]) = 0;
      v138 = (unsigned int)(2 * Size);
      if ( 2 * (_DWORD)Size != 0 )
      {
        if ( v138 > 0xF )
        {
          sub_18025DE80(Src_8, 0);
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          memset(Src_8, 0, v162.m128i_u64[0]);
          *((_BYTE *)Src_8 + v138) = 0;
        }
      }
      else
      {
        v162.m128i_i64[0] = (unsigned int)(2 * Size);
        *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
      }
      for ( i1 = 0; i1 < (unsigned int)Size; v143[2 * i1++ + 1] = a0123456789abcd_12[v141 & 0xF] )
      {
        v140 = v163;
        if ( v164.m128i_i64[1] > 0xFuLL )
          v140 = (_BYTE *)v163[0];
        v141 = v140[i1];
        v142 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v142 = (_BYTE *)Src_8[0];
        v142[2 * i1] = a0123456789abcd_12[(unsigned __int64)v141 >> 4];
        v143 = Src_8;
        if ( v162.m128i_i64[1] > 0xFuLL )
          v143 = (_BYTE *)Src_8[0];
      }
      goto LABEL_315;
    case 9LL:
      *(_OWORD *)v163 = 0;
      v164.m128i_i64[0] = 0;
      v164.m128i_i64[1] = 15;
      LOBYTE(v163[0]) = 0;
      sub_18025DE80(v163, 0);
      LODWORD(Size) = 0;
      v144 = sub_180456CF0();
      v145 = v163;
      if ( v164.m128i_i64[1] > 0xFuLL )
        LODWORD(v145) = v163[0];
      v146 = &v167;
      if ( v168.m128i_i64[1] > 0xFuLL )
        LODWORD(v146) = v167;
      if ( (unsigned int)sub_180454730((_DWORD)v146, v168.m128i_i32[0], (_DWORD)v145, (unsigned int)&Size, v144, 0) == 1 )
      {
        v147 = v164.m128i_i64[0];
        if ( (unsigned __int64)(unsigned int)Size > v164.m128i_i64[0] )
        {
          v149 = (unsigned int)Size - v164.m128i_i64[0];
          if ( v149 > v164.m128i_i64[1] - v164.m128i_i64[0] )
          {
            sub_18025DE80(v163, 0);
          }
          else
          {
            v164.m128i_i64[0] = (unsigned int)Size;
            v150 = v163;
            if ( v164.m128i_i64[1] > 0xFuLL )
              v150 = (_BYTE *)v163[0];
            memset(&v150[v147], 0, v149);
            v150[v147 + v149] = 0;
          }
        }
        else
        {
          v164.m128i_i64[0] = (unsigned int)Size;
          v148 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v148 = (_BYTE *)v163[0];
          v148[(unsigned int)Size] = 0;
        }
        *(_OWORD *)Src_8 = 0;
        v162.m128i_i64[0] = 0;
        v162.m128i_i64[1] = 15;
        LOBYTE(Src_8[0]) = 0;
        v151 = (unsigned int)(2 * Size);
        if ( 2 * (_DWORD)Size != 0 )
        {
          if ( v151 > 0xF )
          {
            sub_18025DE80(Src_8, 0);
          }
          else
          {
            v162.m128i_i64[0] = (unsigned int)(2 * Size);
            memset(Src_8, 0, v162.m128i_u64[0]);
            *((_BYTE *)Src_8 + v151) = 0;
          }
        }
        else
        {
          v162.m128i_i64[0] = (unsigned int)(2 * Size);
          *((_BYTE *)Src_8 + v162.m128i_i64[0]) = 0;
        }
        for ( i2 = 0; i2 < (unsigned int)Size; v156[2 * i2++ + 1] = a0123456789abcd_12[v154 & 0xF] )
        {
          v153 = v163;
          if ( v164.m128i_i64[1] > 0xFuLL )
            v153 = (_BYTE *)v163[0];
          v154 = v153[i2];
          v155 = Src_8;
          if ( v162.m128i_i64[1] > 0xFuLL )
            v155 = (_BYTE *)Src_8[0];
          v155[2 * i2] = a0123456789abcd_12[(unsigned __int64)v154 >> 4];
          v156 = Src_8;
          if ( v162.m128i_i64[1] > 0xFuLL )
            v156 = (_BYTE *)Src_8[0];
        }
LABEL_315:
        v22 = *(_OWORD *)Src_8;
        v159 = *(_OWORD *)Src_8;
        v18 = v162;
        v160 = v162;
        v162.m128i_i64[0] = 0;
        v162.m128i_i64[1] = 15;
        LOBYTE(Src_8[0]) = 0;
        sub_18025EA80(Src_8);
      }
      else
      {
        v159 = 0;
        v160 = (__m128i)xmmword_18091A890;
        LOBYTE(v159) = 0;
        v22 = v159;
      }
LABEL_316:
      v23 = v163;
LABEL_317:
      sub_18025EA80(v23);
      v169 = v22;
      v170 = v18;
      v160.m128i_i64[0] = 0;
      v160.m128i_i64[1] = 15;
      LOBYTE(v159) = 0;
      sub_18025EA80(&v159);
      v157 = &v169;
      if ( v170.m128i_i64[1] > 0xFuLL )
        v157 = (__int128 *)v169;
      lua_pushlstring(L, v157, v170.m128i_i64[0]);
      sub_18025EA80(&v169);
      sub_18025EA80(Block);
      sub_18025EA80(&v167);
      return 1;
  }
}

int crypt_hmac(lua_State *L)
{
  __int64 v2;
  __int64 v3;
  unsigned __int64 v4;
  int v5;
  void *v6;
  __int64 v7;
  __int64 v8;
  void *v9;
  void **v10;
  __int64 v11;
  unsigned __int64 i;
  __int64 v13;
  __int64 v14;
  __int64 v15;
  unsigned __int64 v16;
  unsigned __int64 v17;
  __int64 v18;
  __int64 v19;
  unsigned __int64 v20;
  size_t *v21;
  size_t *v22;
  size_t *v23;
  size_t *v24;
  __int64 v25;
  unsigned __int64 v26;
  size_t *v27;
  size_t *v28;
  size_t *v29;
  unsigned __int64 v30;
  size_t *v31;
  size_t *v32;
  size_t *v33;
  size_t *v34;
  __int128 *v35;
  unsigned __int64 v37;
  __int64 v38;
  _BYTE v39[32];
  unsigned int v40;
  size_t Src[2];
  __m128i v42;
  void *Block[2];
  __m128i v44;
  __int128 v45;
  __m128i v46;
  _BYTE v47[64];

  v37 = 0;
  v38 = 0;
  v2 = lua_tolstring(L, 1, &v37);
  if ( v2 == 0 )
    tag_error(L, 1, 5);
  v3 = lua_tolstring(L, 2, &v38);
  if ( v3 == 0 )
    tag_error(L, 2, 5);
  *(_OWORD *)Block = 0;
  v44 = 0;
  sub_18025BD60(Block);
  v4 = *(_QWORD *)(L + 88) + 32LL;
  if ( v4 < *(_QWORD *)(L + 96) && v4 != qword_180999D30 )
  {
    v5 = *(_DWORD *)(*(_QWORD *)(L + 88) + 44LL);
    if ( v5 == 5 || v5 == 3 )
    {
      Src[0] = 0;
      v6 = (void *)lua_tolstring(L, 3, Src);
      sub_18025EB00(Block, v6, Src[0]);
    }
  }
  v7 = sub_18025BB90(&v45, Block);
  v8 = sub_180360350(v39, v7);
  if ( Block != (void **)v8 )
  {
    if ( v44.m128i_i64[1] > 0xFuLL )
    {
      v9 = Block[0];
      if ( (unsigned __int64)(v44.m128i_i64[1] + 1) >= 0x1000 )
      {
        v9 = *((void **)Block[0] - 1);
        if ( (unsigned __int64)((char *)Block[0] - (char *)v9 - 8) > 0x1F )
          invoke_watson(nullptr, nullptr, nullptr, 0, 0);
      }
      j_j_free_0(v9);
    }
    *(_OWORD *)Block = *(_OWORD *)v8;
    v44 = *(__m128i *)(v8 + 16);
    *(_QWORD *)(v8 + 16) = 0;
    *(_QWORD *)(v8 + 24) = 15;
    *(_BYTE *)v8 = 0;
  }
  sub_18025EA80(v39);
  v10 = Block;
  if ( v44.m128i_i64[1] > 0xFuLL )
    v10 = (void **)Block[0];
  v11 = 0xCBF29CE484222325uLL;
  for ( i = 0; i < v44.m128i_i64[0]; ++i )
    v11 = 0x100000001B3LL * (*((unsigned __int8 *)v10 + i) ^ (unsigned __int64)v11);
  v13 = sub_180369F20(i, Src, Block, v11);
  v14 = qword_18099FED8;
  if ( *(_QWORD *)(v13 + 8) != 0 )
    v14 = *(_QWORD *)(v13 + 8);
  if ( v14 == qword_18099FED8 )
    luaL_argerrorL(L, 3, "non-existent algorithm");
  switch ( *(_DWORD *)(v14 + 48) )
  {
    case 0:
      v15 = sub_18045FFD0();
      goto LABEL_33;
    case 1:
      v15 = sub_180456C80();
      goto LABEL_33;
    case 2:
      v15 = sub_180456C90();
      goto LABEL_33;
    case 3:
      v15 = sub_180456CA0();
      goto LABEL_33;
    case 4:
      v15 = sub_180456CB0();
      goto LABEL_33;
    case 5:
      v15 = sub_180456D00();
      goto LABEL_33;
    case 6:
      v15 = sub_180456CC0();
      goto LABEL_33;
    case 7:
      v15 = sub_180456CD0();
      goto LABEL_33;
    case 8:
      v15 = sub_180456CE0();
      goto LABEL_33;
    case 9:
      v15 = sub_180456CF0();
LABEL_33:
      if ( v15 == 0 )
        goto LABEL_77;
      if ( v37 > 0x7FFFFFFF )
        luaL_errorL(L, "key is too large");
      v40 = 0;
      if ( sub_18045F7F0(v15, v2, v37, v3, v38, (__int64)v47, (__int64)&v40) == 0 )
        luaL_errorL(L, "hmac failed");
      v16 = v40;
      if ( v40 != 0 )
      {
        v17 = 4 * (((unsigned __int64)v40 + 2) / 3);
        *(_OWORD *)Src = 0;
        v42.m128i_i64[0] = 0;
        v42.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        if ( v17 != 0 )
        {
          if ( v17 > 0xF )
          {
            sub_18025DE80(Src, 0);
          }
          else
          {
            v42.m128i_i64[0] = 4 * (((unsigned __int64)v40 + 2) / 3);
            memset(Src, 0, v42.m128i_u64[0]);
            *((_BYTE *)Src + v17) = 0;
          }
        }
        else
        {
          v42.m128i_i64[0] = 0;
          LOBYTE(Src[0]) = 0;
        }
        v18 = 0;
        v19 = 0;
        if ( v16 >= 3 )
        {
          do
          {
            v20 = (unsigned __int8)v47[v18 + 2]
                | ((((unsigned __int64)(unsigned __int8)v47[v18] << 8) | (unsigned __int8)v47[v18 + 1]) << 8);
            v21 = Src;
            if ( v42.m128i_i64[1] > 0xFuLL )
              v21 = (size_t *)Src[0];
            *((_BYTE *)v21 + v19) = aAbcdefghijklmn[(((unsigned __int64)(unsigned __int8)v47[v18] << 8)
                                                   | (unsigned __int8)v47[v18 + 1]) << 8 >> 18];
            v22 = Src;
            if ( v42.m128i_i64[1] > 0xFuLL )
              v22 = (size_t *)Src[0];
            *((_BYTE *)v22 + v19 + 1) = aAbcdefghijklmn[(v20 >> 12) & 0x3F];
            v23 = Src;
            if ( v42.m128i_i64[1] > 0xFuLL )
              v23 = (size_t *)Src[0];
            *((_BYTE *)v23 + v19 + 2) = aAbcdefghijklmn[(v20 >> 6) & 0x3F];
            v24 = Src;
            if ( v42.m128i_i64[1] > 0xFuLL )
              v24 = (size_t *)Src[0];
            *((_BYTE *)v24 + v19 + 3) = aAbcdefghijklmn[v20 & 0x3F];
            v19 += 4;
            v18 += 3;
          }
          while ( v18 + 3 <= v16 );
        }
        v25 = v16 - v18;
        if ( v25 == 1 )
        {
          v26 = (unsigned __int64)(unsigned __int8)v47[v18] << 16;
          v27 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v27 = (size_t *)Src[0];
          *((_BYTE *)v27 + v19) = aAbcdefghijklmn[(unsigned __int64)(unsigned __int8)v47[v18] << 16 >> 18];
          v28 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v28 = (size_t *)Src[0];
          *((_BYTE *)v28 + v19 + 1) = aAbcdefghijklmn[(v26 >> 12) & 0x3F];
          v29 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v29 = (size_t *)Src[0];
          *((_BYTE *)v29 + v19 + 2) = 61;
        }
        else
        {
          if ( v25 != 2 )
          {
LABEL_71:
            v45 = *(_OWORD *)Src;
            v46 = v42;
            v42.m128i_i64[0] = 0;
            v42.m128i_i64[1] = 15;
            LOBYTE(Src[0]) = 0;
            sub_18025EA80(Src);
            goto LABEL_73;
          }
          v30 = ((unsigned __int8)v47[v18 + 1] | ((unsigned __int64)(unsigned __int8)v47[v18] << 8)) << 8;
          v31 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v31 = (size_t *)Src[0];
          *((_BYTE *)v31 + v19) = aAbcdefghijklmn[((unsigned __int8)v47[v18 + 1]
                                                 | ((unsigned __int64)(unsigned __int8)v47[v18] << 8)) << 8 >> 18];
          v32 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v32 = (size_t *)Src[0];
          *((_BYTE *)v32 + v19 + 1) = aAbcdefghijklmn[(v30 >> 12) & 0x3F];
          v33 = Src;
          if ( v42.m128i_i64[1] > 0xFuLL )
            v33 = (size_t *)Src[0];
          *((_BYTE *)v33 + v19 + 2) = aAbcdefghijklmn[(v30 >> 6) & 0x3F];
        }
        v34 = Src;
        if ( v42.m128i_i64[1] > 0xFuLL )
          v34 = (size_t *)Src[0];
        *((_BYTE *)v34 + v19 + 3) = 61;
        goto LABEL_71;
      }
      v45 = 0;
      v46 = (__m128i)xmmword_18091A890;
      LOBYTE(v45) = 0;
LABEL_73:
      v35 = &v45;
      if ( v46.m128i_i64[1] > 0xFuLL )
        v35 = (__int128 *)v45;
      lua_pushlstring(L, v35, v46.m128i_i64[0]);
      sub_18025EA80(&v45);
      sub_18025EA80(Block);
      return 1;
    default:
LABEL_77:
      luaL_errorL(L, "digest is not available");
  }
}

int crypt_random(lua_State *L)
{
  int v2;
  int v3;
  size_t v4;
  __int64 v5;
  unsigned __int64 v6;
  void **v7;
  unsigned __int64 v8;
  void **v9;
  unsigned __int64 v10;
  __int64 v11;
  __int64 v12;
  unsigned __int8 *v13;
  unsigned __int64 v14;
  _BYTE *v15;
  _BYTE *v16;
  _BYTE *v17;
  _BYTE *v18;
  __int64 v19;
  unsigned __int64 v20;
  _BYTE *v21;
  _BYTE *v22;
  _BYTE *v23;
  unsigned __int64 v24;
  _BYTE *v25;
  _BYTE *v26;
  _BYTE *v27;
  _BYTE *v28;
  __int128 *v29;
  _QWORD Src[2];
  __m128i v32;
  void *v33[2];
  __m128i v34;
  __int128 v35;
  __m128i v36;

  v2 = luaL_checkinteger(L, 1);
  if ( v2 <= 0 )
    luaL_errorL(L, "unexcepted size");
  v3 = 3 * v2 / 4;
  v4 = v3;
  *(_OWORD *)v33 = 0;
  v34 = 0;
  v5 = 0x7FFFFFFFFFFFFFFFLL;
  if ( (unsigned __int64)v3 > 0x7FFFFFFFFFFFFFFFLL )
    sub_18023DBD0();
  if ( (unsigned __int64)v3 > 0xF )
  {
    v6 = v3 | 0xFLL;
    if ( (v4 | 0xF) <= 0x7FFFFFFFFFFFFFFFLL )
    {
      v5 = v4 | 0xF;
      if ( v6 < 0x16 )
        v5 = 22;
    }
    v33[0] = (void *)sub_180262340(v5 + 1);
    v34.m128i_i64[0] = v4;
    v34.m128i_i64[1] = v5;
    memset(v33[0], 0, v4);
    *((_BYTE *)v33[0] + v4) = 0;
  }
  else
  {
    v34.m128i_i64[0] = v3;
    v34.m128i_i64[1] = 15;
    memset(v33, 0, v3);
    *((_BYTE *)v33 + v4) = 0;
  }
  v7 = v33;
  if ( v34.m128i_i64[1] > 0xFuLL )
    v7 = (void **)v33[0];
  if ( (unsigned int)sub_18045DF50(v7, (unsigned int)v4) != 1 )
    luaL_errorL(L, "RAND_bytes failed");
  v8 = v34.m128i_i64[0];
  v9 = v33;
  if ( v34.m128i_i64[1] > 0xFuLL )
    v9 = (void **)v33[0];
  if ( v9 != nullptr && v34.m128i_i64[0] != 0 )
  {
    v10 = 4 * ((v34.m128i_i64[0] + 2) / 3uLL);
    *(_OWORD *)Src = 0;
    v32.m128i_i64[0] = 0;
    v32.m128i_i64[1] = 15;
    LOBYTE(Src[0]) = 0;
    if ( v10 != 0 )
    {
      if ( v10 > 0xF )
      {
        sub_18025DE80(Src, 0);
      }
      else
      {
        v32.m128i_i64[0] = 4 * ((v34.m128i_i64[0] + 2) / 3uLL);
        memset(Src, 0, v32.m128i_u64[0]);
        *((_BYTE *)Src + v10) = 0;
      }
    }
    else
    {
      v32.m128i_i64[0] = 0;
      LOBYTE(Src[0]) = 0;
    }
    v11 = 0;
    v12 = 0;
    if ( v8 >= 3 )
    {
      v13 = (unsigned __int8 *)v9 + 2;
      do
      {
        v14 = *v13 | ((*(v13 - 1) | ((unsigned __int64)*(v13 - 2) << 8)) << 8);
        v15 = Src;
        if ( v32.m128i_i64[1] > 0xFuLL )
          v15 = (_BYTE *)Src[0];
        v15[v12] = aAbcdefghijklmn[(*(v13 - 1) | ((unsigned __int64)*(v13 - 2) << 8)) << 8 >> 18];
        v16 = Src;
        if ( v32.m128i_i64[1] > 0xFuLL )
          v16 = (_BYTE *)Src[0];
        v16[v12 + 1] = aAbcdefghijklmn[(v14 >> 12) & 0x3F];
        v17 = Src;
        if ( v32.m128i_i64[1] > 0xFuLL )
          v17 = (_BYTE *)Src[0];
        v17[v12 + 2] = aAbcdefghijklmn[(v14 >> 6) & 0x3F];
        v18 = Src;
        if ( v32.m128i_i64[1] > 0xFuLL )
          v18 = (_BYTE *)Src[0];
        v18[v12 + 3] = aAbcdefghijklmn[v14 & 0x3F];
        v12 += 4;
        v11 += 3;
        v13 += 3;
      }
      while ( (unsigned __int64)&v13[1LL - (_QWORD)v9] <= v8 );
    }
    v19 = v8 - v11;
    if ( v19 == 1 )
    {
      v20 = (unsigned __int64)*((unsigned __int8 *)v9 + v11) << 16;
      v21 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v21 = (_BYTE *)Src[0];
      v21[v12] = aAbcdefghijklmn[(unsigned __int64)*((unsigned __int8 *)v9 + v11) << 16 >> 18];
      v22 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v22 = (_BYTE *)Src[0];
      v22[v12 + 1] = aAbcdefghijklmn[(v20 >> 12) & 0x3F];
      v23 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v23 = (_BYTE *)Src[0];
      v23[v12 + 2] = 61;
    }
    else
    {
      if ( v19 != 2 )
      {
LABEL_51:
        v35 = *(_OWORD *)Src;
        v36 = v32;
        v32.m128i_i64[0] = 0;
        v32.m128i_i64[1] = 15;
        LOBYTE(Src[0]) = 0;
        sub_18025EA80(Src);
        goto LABEL_53;
      }
      v24 = (((unsigned __int64)*((unsigned __int8 *)v9 + v11) << 8) | *((unsigned __int8 *)v9 + v11 + 1)) << 8;
      v25 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v25 = (_BYTE *)Src[0];
      v25[v12] = aAbcdefghijklmn[(((unsigned __int64)*((unsigned __int8 *)v9 + v11) << 8)
                                | *((unsigned __int8 *)v9 + v11 + 1)) << 8 >> 18];
      v26 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v26 = (_BYTE *)Src[0];
      v26[v12 + 1] = aAbcdefghijklmn[(v24 >> 12) & 0x3F];
      v27 = Src;
      if ( v32.m128i_i64[1] > 0xFuLL )
        v27 = (_BYTE *)Src[0];
      v27[v12 + 2] = aAbcdefghijklmn[(v24 >> 6) & 0x3F];
    }
    v28 = Src;
    if ( v32.m128i_i64[1] > 0xFuLL )
      v28 = (_BYTE *)Src[0];
    v28[v12 + 3] = 61;
    goto LABEL_51;
  }
  v35 = 0;
  v36 = (__m128i)xmmword_18091A890;
  LOBYTE(v35) = 0;
LABEL_53:
  v29 = &v35;
  if ( v36.m128i_i64[1] > 0xFuLL )
    v29 = (__int128 *)v35;
  lua_pushlstring(L, v29, v36.m128i_i64[0]);
  sub_18025EA80(&v35);
  sub_18025EA80(v33);
  return 1;
}

int lz4compress(lua_State *L)
{
  int v2;
  size_t v3;
  __int64 v4;
  __int128 *v5;
  int v6;
  __int64 v8;
  __m128i v9;
  size_t v10;
  __int128 v11;
  __m128i v12;

  v8 = 0;
  if ( lua_tolstring(L, 1, &v8) == 0 )
    tag_error(L, 1, 5);
  v11 = 0;
  v12 = 0;
  sub_18025BD60(&v11);
  v2 = sub_18042B660((unsigned int)v8);
  v3 = v2;
  v9 = 0;
  v10 = 0;
  if ( v2 != 0 )
  {
    if ( (unsigned __int64)v2 > 0x7FFFFFFFFFFFFFFFLL )
      sub_180261660();
    v9.m128i_i64[0] = sub_180262340(v2);
    v4 = v9.m128i_i64[0] + v3;
    v10 = v9.m128i_i64[0] + v3;
    memset((void *)v9.m128i_i64[0], 0, v3);
    v9.m128i_i64[1] = v4;
  }
  v5 = &v11;
  if ( v12.m128i_i64[1] > 0xFuLL )
    v5 = (__int128 *)v11;
  v6 = sub_18042B6A0(v5, v9.m128i_i64[0], (unsigned int)v8, (unsigned int)v3);
  lua_pushlstring(L, v9.m128i_i64[0], v6);
  sub_18028ED80(&v9);
  sub_18025EA80(&v11);
  return 1;
}

int lz4decompress(lua_State *L)
{
  int v2;
  size_t v3;
  __int64 v4;
  __int128 *v5;
  int v6;
  __int64 v8;
  __m128i v9;
  size_t v10;
  __int128 v11;
  __m128i v12;

  v8 = 0;
  if ( lua_tolstring(L, 1, &v8) == 0 )
    tag_error(L, 1, 5);
  v11 = 0;
  v12 = 0;
  sub_18025BD60(&v11);
  v2 = luaL_checkinteger(L, 2);
  v3 = v2;
  if ( v2 <= 0 )
    luaL_argerrorL(L, 2, "invalid original size");
  v9 = 0;
  v10 = 0;
  if ( (unsigned __int64)v2 > 0x7FFFFFFFFFFFFFFFLL )
    sub_180261660();
  v9.m128i_i64[0] = sub_180262340(v2);
  v4 = v9.m128i_i64[0] + v3;
  v10 = v9.m128i_i64[0] + v3;
  memset((void *)v9.m128i_i64[0], 0, v3);
  v9.m128i_i64[1] = v4;
  v5 = &v11;
  if ( v12.m128i_i64[1] > 0xFuLL )
    v5 = (__int128 *)v11;
  v6 = sub_18042D6A0(v5, v9.m128i_i64[0], (unsigned int)v8, (unsigned int)v3);
  if ( v6 <= 0 )
    luaL_errorL(L, "failed to decompress");
  lua_pushlstring(L, v9.m128i_i64[0], v6);
  sub_18028ED80(&v9);
  sub_18025EA80(&v11);
  return 1;
}

int zstdcompress(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  int v4;
  size_t v5;
  __int64 v6;
  __int64 v7;
  const char *v9;
  __int64 v10;
  __m128i v11;
  size_t v12;

  v10 = 0;
  v2 = lua_tolstring(L, 1, &v10);
  if ( v2 == 0 )
    tag_error(L, 1, 5);
  v3 = *(_QWORD *)(L + 88) + 16LL;
  if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(*(_QWORD *)(L + 88) + 28LL) <= 0 )
    v4 = 3;
  else
    v4 = luaL_checkinteger(L, 2);
  if ( v4 < (int)sub_1803C7AA0() || v4 > (int)sub_1803C7A90() )
    luaL_argerrorL(L, 2, "invalid compression level");
  v5 = sub_1803C5C80(v10);
  v11 = 0;
  v12 = 0;
  if ( v5 != 0 )
  {
    if ( v5 > 0x7FFFFFFFFFFFFFFFLL )
      sub_180261660();
    v11.m128i_i64[0] = sub_180262340(v5);
    v6 = v11.m128i_i64[0] + v5;
    v12 = v11.m128i_i64[0] + v5;
    memset((void *)v11.m128i_i64[0], 0, v5);
    v11.m128i_i64[1] = v6;
  }
  else
  {
    LODWORD(v6) = v11.m128i_i32[2];
  }
  v7 = sub_1803C5480(v11.m128i_i32[0], (int)v6 - v11.m128i_i32[0], v2, v10, v4);
  if ( (unsigned int)sub_1803C9670(v7) != 0 )
  {
    v9 = (const char *)sub_1803C9650(v7);
    luaL_errorL(L, v9);
  }
  lua_pushlstring(L, v11.m128i_i64[0], v7);
  sub_18028ED80(&v11);
  return 1;
}

int zstddecompress(lua_State *L)
{
  __int64 v2;
  unsigned __int64 v3;
  unsigned __int64 v4;
  void *v5;
  size_t v6;
  char *v7;
  unsigned __int64 v8;
  __int64 v9;
  size_t v10;
  __int128 *v11;
  char *v12;
  __int128 *v13;
  const char *v15;
  __int128 v16;
  void *v17;
  signed __int64 v18;
  size_t Size;
  __int64 v20;
  unsigned __int64 v21;
  unsigned __int64 v22;
  void *Src[2];
  char *v24;
  __int128 v25;
  unsigned __int64 v26;
  unsigned __int64 v27;

  *(_QWORD *)&v16 = 0;
  v2 = lua_tolstring(L, 1, &v16);
  if ( v2 == 0 )
    tag_error(L, 1, 5);
  v3 = *(_QWORD *)(L + 88) + 16LL;
  v4 = v16;
  if ( v3 >= *(_QWORD *)(L + 96) || v3 == qword_180999D30 || *(int *)(*(_QWORD *)(L + 88) + 28LL) <= 0 )
  {
    sub_1803C37A0(v2, v16);
  }
  else if ( (int)luaL_checkinteger(L, 2) < 0 )
  {
    luaL_argerrorL(L, 2, "invalid size");
  }
  v16 = 0;
  v5 = (void *)sub_1803C0D90();
  *(_QWORD *)&v16 = sub_1803C3650;
  *((_QWORD *)&v16 + 1) = v5;
  if ( v5 == nullptr )
    luaL_errorL(L, "failed to alloc ctx");
  v25 = 0;
  v26 = 0;
  v27 = 15;
  LOBYTE(v25) = 0;
  sub_18028B950(&v25);
  *(_OWORD *)Src = 0;
  v24 = nullptr;
  v6 = sub_1803C0CD0();
  *(__m128i *)Src = 0;
  v24 = nullptr;
  if ( v6 != 0 )
  {
    if ( v6 > 0x7FFFFFFFFFFFFFFFLL )
      sub_180261660();
    Src[0] = (void *)sub_180262340(v6);
    v7 = (char *)Src[0] + v6;
    v24 = (char *)Src[0] + v6;
    memset(Src[0], 0, v6);
    Src[1] = v7;
  }
  v20 = v2;
  v21 = v4;
  v22 = 0;
  v8 = v26;
  do
  {
    v17 = Src[0];
    v18 = (char *)Src[1] - (char *)Src[0];
    Size = 0;
    v9 = sub_1803C2310(v5, &v17, &v20);
    if ( (unsigned int)sub_1803C9670(v9) != 0 )
    {
      v15 = (const char *)sub_1803C9650(v9);
      luaL_errorL(L, "%s", v15);
    }
    v10 = Size;
    if ( Size > v27 - v8 )
    {
      sub_18025DFE0(&v25, Size);
    }
    else
    {
      v26 = v8 + Size;
      v11 = &v25;
      if ( v27 > 0xF )
        v11 = (__int128 *)v25;
      v12 = (char *)v11 + v8;
      memmove(v12, Src[0], Size);
      v12[v10] = 0;
    }
    v8 = v26;
    if ( v26 > 0x40000000 )
      luaL_errorL(L, "too big");
  }
  while ( v22 < v21 || Size == v18 );
  if ( v9 != 0 )
    luaL_errorL(L, "fail nigger");
  v13 = &v25;
  if ( v27 > 0xF )
    v13 = (__int128 *)v25;
  lua_pushlstring(L, v13, v26);
  sub_18028ED80(Src);
  sub_18025EA80(&v25);
  sub_1803C3650(v5);
  return 1;
}

