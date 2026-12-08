#include <Windows.h>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "lua.h"
#include "lualib.h"
#include "lstate.h"
#include "lstring.h"
#include "ldo.h"
#include "ldebug.h"

#include "Roblox.hpp"
#include "RuntimeState.hpp"
#include "Yielder.hpp"
#include "Objects/SynSignal.hpp"

namespace Latte
{
    extern std::string g_hwid;
    extern bool byte_18098BC50;

    typedef int32_t SBits;
    typedef uint32_t UBits;

    typedef union
    {
        lua_Number n;
        UBits b;
    } BitNum;

    static UBits barg(lua_State* L, int idx)
    {
        BitNum bn;
        luaL_checktype(L, idx, LUA_TNUMBER);
        bn.n = lua_tonumber(L, idx);
        bn.n += 6755399441055744.0;
        return bn.b;
    }

    int bit_tobit(lua_State* L)
    {
        lua_pushnumber(L, (lua_Number)(SBits)barg(L, 1));
        return 1;
    }

    int bit_bnot(lua_State* L)
    {
        lua_pushnumber(L, (lua_Number)(SBits)~barg(L, 1));
        return 1;
    }

    int bit_band(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b &= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_bor(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b |= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_bxor(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b ^= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_badd(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b += barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_bsub(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b -= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_bmul(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b *= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_bdiv(lua_State* L)
    {
        UBits b = barg(L, 1);
        for (int i = lua_gettop(L); i > 1; i--)
            b /= barg(L, i);
        lua_pushnumber(L, (lua_Number)(SBits)b);
        return 1;
    }

    int bit_lshift(lua_State* L)
    {
        UBits b = barg(L, 1);
        UBits n = barg(L, 2) & 31;
        lua_pushnumber(L, (lua_Number)(SBits)(b << n));
        return 1;
    }

    int bit_rshift(lua_State* L)
    {
        UBits b = barg(L, 1);
        UBits n = barg(L, 2) & 31;
        lua_pushnumber(L, (lua_Number)(SBits)(b >> n));
        return 1;
    }

    int bit_arshift(lua_State* L)
    {
        UBits b = barg(L, 1);
        UBits n = barg(L, 2) & 31;
        lua_pushnumber(L, (lua_Number)((SBits)b >> n));
        return 1;
    }

    int bit_rol(lua_State* L)
    {
        UBits b = barg(L, 1);
        UBits n = barg(L, 2) & 31;
        lua_pushnumber(L, (lua_Number)(SBits)((b << n) | (b >> (32 - n))));
        return 1;
    }

    int bit_ror(lua_State* L)
    {
        UBits b = barg(L, 1);
        UBits n = barg(L, 2) & 31;
        lua_pushnumber(L, (lua_Number)(SBits)((b << (32 - n)) | (b >> n)));
        return 1;
    }

    int bit_bswap(lua_State* L)
    {
        UBits b = barg(L, 1);
        lua_pushnumber(L, (lua_Number)(SBits)_byteswap_ulong(b));
        return 1;
    }

    int bit_tohex(lua_State* L)
    {
        UBits b = barg(L, 1);
        SBits n = lua_isnoneornil(L, 2) ? 8 : (SBits)barg(L, 2);
        const char* hexdigits = "0123456789abcdef";
        char buf[8];

        if (n < 0)
        {
            n = -n;
            hexdigits = "0123456789ABCDEF";
        }
        if (n > 8)
            n = 8;

        for (int i = (int)n; --i >= 0;)
        {
            buf[i] = hexdigits[b & 15];
            b >>= 4;
        }

        lua_pushlstring(L, buf, (size_t)n);
        return 1;
    }

    int cache_invalidate(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* instance = static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1))->get();

        lua_pushlightuserdata(L, reinterpret_cast<void*>(pushInstance));
        lua_gettable(L, LUA_REGISTRYINDEX);

        lua_pushlightuserdata(L, instance);
        lua_pushnil(L);
        lua_settable(L, -3);

        return 0;
    }

    int cache_iscached(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* instance = static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1))->get();

        lua_pushlightuserdata(L, reinterpret_cast<void*>(pushInstance));
        lua_gettable(L, LUA_REGISTRYINDEX);

        lua_pushlightuserdata(L, instance);
        lua_gettable(L, -2);

        lua_pushboolean(L, !lua_isnil(L, -1));
        return 1;
    }

    int cache_replace(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");
        if (lua_userdatatag(L, 2) != kInstanceTag)
            luaL_typeerror(L, 2, "Instance");

        Instance* instance = static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1))->get();

        lua_pushlightuserdata(L, reinterpret_cast<void*>(pushInstance));
        lua_gettable(L, LUA_REGISTRYINDEX);

        lua_pushlightuserdata(L, instance);
        lua_pushvalue(L, 2);
        lua_settable(L, -3);

        return 0;
    }

    int clearteleportqueue(lua_State* L)
    {
        Yielder::Get()->teleportQueue.clear();
        return 0;
    }

    int close(lua_State* L)
    {
        static const char* const statnames[] = { "running", "suspended", "normal", "dead" };

        lua_State* co = lua_tothread(L, 1);
        luaL_argexpected(L, co, 1, "thread");

        if (co == L)
            luaL_error(L, "cannot close %s coroutine", statnames[0]);
        if (co->status == LUA_BREAK || (co->status == LUA_OK && co->ci != co->base_ci))
            luaL_error(L, "cannot close %s coroutine", statnames[2]);

        if (co->status == LUA_OK || co->status == LUA_YIELD)
        {
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(co) + 0x20) != nullptr)
            {
                lua_settop(L, 1);
                sub_1802C1560(L, co, 2);
                lua_resetthread(co);
                return sub_1802C1680(L, true);
            }

            lua_pushboolean(L, true);
            lua_resetthread(co);
            return 1;
        }

        lua_pushboolean(L, false);

        if (co->status == LUA_ERRMEM)
            lua_pushstring(L, LUA_MEMERRMSG);
        else if (co->status == LUA_ERRERR)
            lua_pushstring(L, LUA_ERRERRMSG);
        else if (lua_gettop(co))
            lua_xmove(co, L, 1);

        lua_resetthread(co);
        return 2;
    }

    int createcommchannel(lua_State* L)
    {
        std::shared_ptr<Objects::SynSignal> channel = std::make_shared<Objects::SynSignal>();
        channel->self = channel;

        RuntimeState* state = RuntimeState::Get();
        int id = static_cast<int>(state->commChannels.size()) + 1;
        state->commChannels.emplace(id, channel);

        lua_pushinteger(L, id);

        new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<Objects::SynSignal>), 127)) std::shared_ptr<Objects::SynSignal>(channel);
        lua_getfield(L, LUA_REGISTRYINDEX, channel->GetMetatableName());
        lua_setmetatable(L, -2);

        return 2;
    }

    int getcommchannel(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        int64_t id = lua_tointeger(L, 1);

        RuntimeState* state = RuntimeState::Get();
        auto it = state->commChannels.find(id);
        if (it == state->commChannels.end())
        {
            lua_pushnil(L);
            return 1;
        }

        std::shared_ptr<Objects::SynSignal> channel = it->second;

        new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<Objects::SynSignal>), 127)) std::shared_ptr<Objects::SynSignal>(channel);
        lua_getfield(L, LUA_REGISTRYINDEX, channel->GetMetatableName());
        lua_setmetatable(L, -2);

        return 1;
    }

    int getexecutorname(lua_State* L)
    {
        lua_pushlstring(L, "Nexomia.win", 11);
        return 1;
    }

    int getexecutorversion(lua_State* L)
    {
        lua_pushlstring(L, "0.0.1", 5);
        return 1;
    }

    int gethwid(lua_State* L)
    {
        lua_pushlstring(L, g_hwid.c_str(), g_hwid.size());
        return 1;
    }

    int getnamecallmethod(lua_State* L)
    {
        if (L->namecall)
            lua_pushlstring(L, getstr(L->namecall), L->namecall->len);
        else
            lua_pushnil(L);

        return 1;
    }

    int getpid(lua_State* L)
    {
        lua_pushinteger(L, GetCurrentProcessId());
        return 1;
    }

    int identifyexecutor(lua_State* L)
    {
        lua_pushlstring(L, "Nexomia.win", 11);
        lua_pushlstring(L, "0.5.0", 5);
        return 2;
    }

    int ipairs(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);
        lua_pushvalue(L, lua_upvalueindex(1));
        lua_pushvalue(L, 1);
        lua_pushinteger(L, 0);
        return 3;
    }

    int isbeta(lua_State* L)
    {
        lua_pushboolean(L, false);
        return 1;
    }

    int isluau(lua_State* L)
    {
        lua_pushboolean(L, true);
        return 1;
    }

    int newtable(lua_State* L)
    {
        int narray = luaL_checkinteger(L, 1);
        int nhash = luaL_checkinteger(L, 2);

        if (narray < 0)
            luaL_argerror(L, 1, "invalid array size");
        if (nhash < 0)
            luaL_argerror(L, 2, "invalid hash size");

        lua_createtable(L, narray, nhash);

        for (int i = 1; i <= narray; i++)
        {
            lua_pushboolean(L, false);
            lua_rawseti(L, -2, i);
        }

        for (int i = 0; i < nhash; i++)
        {
            float x = rand() / static_cast<float>(RAND_MAX);
            float y = rand() / static_cast<float>(RAND_MAX);
            float z = rand() / static_cast<float>(RAND_MAX);
            lua_pushvector(L, x, y, z);
            lua_pushboolean(L, false);
            lua_rawset(L, -3);
        }

        return 1;
    }

    int pairs(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);
        lua_pushvalue(L, lua_upvalueindex(1));
        lua_pushvalue(L, 1);
        lua_pushnil(L);
        return 3;
    }

    int pcall(lua_State* L)
    {
        luaL_checkany(L, 1);
        return lua_pcall(L, lua_gettop(L) - 1, LUA_MULTRET, 0);
    }

    int protectgui(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        std::shared_ptr<Instance> instance = *static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1));

        RuntimeState* state = RuntimeState::Get();
        std::lock_guard<std::mutex> lock(state->protectedGuisMutex);
        state->protectedGuis.insert(instance);

        return 0;
    }

    int resume(lua_State* L)
    {
        lua_State* co = lua_tothread(L, 1);
        luaL_argexpected(L, co, 1, "thread");
        int narg = lua_gettop(L) - 1;

        if (byte_18098BC50)
            return auxresume(L, co, narg);

        int r = auxresume(L, co, narg);
        if (r != CO_STATUS_BREAK)
            return coresumefinish(L, r);

        if (L->global->cb.debuginterrupt)
            luau_callhook(L, L->global->cb.debuginterrupt, co);

        lua_break(L);
        return -1;
    }

    int setnamecallmethod(lua_State* L)
    {
        size_t length = 0;
        const char* name = luaL_checklstring(L, 1, &length);

        TString* method = luaS_newlstr(L, name, length);
        L->namecall = method;

        std::unordered_map<lua_State*, OthThread> othThreads = RuntimeState::Get()->othThreads;
        auto it = othThreads.find(L);
        if (it != othThreads.end())
            it->second.original->namecall = method;

        return 0;
    }

    int unpack(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);
        LuaTable* t = hvalue(L->base);

        int i = luaL_optinteger(L, 2, 1);
        int e = luaL_opt(L, luaL_checkinteger, 3, luaL_getn(L, 1));
        if (i > e)
            return 0;

        unsigned n = (unsigned)e - i;
        if (n >= (unsigned int)INT_MAX || !lua_checkstack(L, (int)(++n)))
            luaL_error(L, "too many results to unpack");

        if (i == 1 && int(n) <= t->sizearray)
        {
            for (i = 0; i < int(n); i++)
                setobj2s(L, L->top + i, &t->array[i]);
            L->top += n;
        }
        else
        {
            for (; i < e; i++)
                lua_rawgeti(L, 1, i);
            lua_rawgeti(L, 1, e);
        }

        return (int)n;
    }

    int unprotectgui(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        std::shared_ptr<Instance> instance = *static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1));

        RuntimeState* state = RuntimeState::Get();
        std::lock_guard<std::mutex> lock(state->protectedGuisMutex);
        state->protectedGuis.erase(instance);

        return 0;
    }

    int xpcall(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TFUNCTION);

        lua_pushvalue(L, 1);
        lua_pushvalue(L, 2);
        lua_replace(L, 1);
        lua_replace(L, 2);

        return lua_pcall(L, lua_gettop(L) - 2, LUA_MULTRET, 1);
    }
}
