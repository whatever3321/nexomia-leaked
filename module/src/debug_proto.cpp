#include <cstdint>
#include <mutex>
#include <new>
#include <string>
#include <unordered_map>

#include "lua.h"
#include "lualib.h"
#include "lapi.h"
#include "ldebug.h"
#include "ldo.h"
#include "lgc.h"
#include "lobject.h"
#include "lstate.h"

#include "NativeObject.hpp"
#include "Objects/ProtoProxy.hpp"

namespace RBX
{
    struct Instance;
}

namespace Latte
{
    struct RuntimeState
    {
        uint8_t pad0[0x90];
        std::unordered_map<RBX::Instance*, std::unordered_map<std::string, bool>> scriptableOverrides;
        std::mutex scriptableMutex;
        uint8_t pad1[0x400 - 0x120];
        std::unordered_map<lua_State*, lua_State*> threadRedirects;
        uint8_t pad2[0x4C0 - 0x440];

        RuntimeState();

        inline static RuntimeState* instance = nullptr;

        static RuntimeState* Get()
        {
            if (!instance)
                instance = new RuntimeState();
            return instance;
        }
    };

    bool IsClosureStackHidden(Closure* closure);
    void HideClosureStack(Closure* closure);
    void UnhideClosureStack(Closure* closure);

    void sub_180323790(void* collector, lua_State* L, void* captures);

    static void* activeClosureCollector = nullptr;

    struct ActiveClosureCaptures
    {
        Proto** proto;
        lua_State** L;
        int* count;
    };

    enum class DebugTargetKind
    {
        Function,
        Level,
        ProtoProxy,
    };

    struct DebugTarget
    {
        CallInfo* ci;
        Closure* closure;

        Closure* function() const
        {
            return ci ? clvalue(ci->func) : closure;
        }
    };

    static int callDepth(lua_State* thread)
    {
        return static_cast<int>(thread->ci - thread->base_ci);
    }

    static Proto* callInfoProto(CallInfo* ci)
    {
        return *reinterpret_cast<Proto**>(ci);
    }

    static TString* closureDebugName(Closure* closure)
    {
        return closure->isC ? reinterpret_cast<TString*>(closure->c.debugname) : closure->l.p->debugname;
    }

    static void pushStringOrEmpty(lua_State* L, TString* value)
    {
        if (value)
            lua_pushlstring(L, getstr(value), value->len);
        else
            lua_pushlstring(L, "", 0);
    }

    static void pushObject(lua_State* L, const TValue* value)
    {
        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        if (L->top + 1 > L->ci->top && !lua_checkstack(L, 1))
        {
            luaG_pusherror(L, "stack overflow");
            lua_error(L);
        }
        setobj2s(L, L->top, value);
        api_incr_top(L);
    }

    static void pushClosure(lua_State* L, Closure* closure)
    {
        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        setclvalue(L, L->top, closure);
        incr_top(L);
    }

    static lua_State* redirectThread(lua_State* key, lua_State* fallback)
    {
        std::unordered_map<lua_State*, lua_State*> redirects = RuntimeState::Get()->threadRedirects;
        auto it = redirects.find(key);
        return it != redirects.end() ? it->second : fallback;
    }

    static DebugTargetKind checkDebugTarget(lua_State* L, int idx, int& level)
    {
        switch (lua_type(L, idx))
        {
        case LUA_TFUNCTION:
            return DebugTargetKind::Function;

        case LUA_TNUMBER:
            level = lua_tointeger(L, idx);
            if (level < 1)
                luaL_argerror(L, idx, "Stack level must be positive");
            return DebugTargetKind::Level;
        }

        if (!IsNativeObject(L, idx, ObjectType::ProtoProxy))
            luaL_argerror(L, idx, "Expected function, stack level, or ProtoProxy");
        return DebugTargetKind::ProtoProxy;
    }

    static DebugTarget resolveDebugTarget(lua_State* L, int idx, lua_State* thread)
    {
        int level = 0;
        DebugTargetKind kind = checkDebugTarget(L, idx, level);
        lua_State* target = redirectThread(L, thread);

        DebugTarget result{ nullptr, nullptr };
        switch (kind)
        {
        case DebugTargetKind::Level:
            if (level >= callDepth(target))
                luaL_error(L, "No Lua closure found at the specified level.");
            result.ci = target->ci - level;
            break;

        case DebugTargetKind::Function:
            result.closure = clvalue(luaA_toobject(L, idx));
            break;

        case DebugTargetKind::ProtoProxy:
        {
            Objects::ProtoProxy* proxy = ToProtoProxy(L, idx);
            if (!proxy || !proxy->closure)
                luaL_error(L, "Invalid ProtoProxy.");
            result.closure = proxy->closure;
            break;
        }
        }

        return result;
    }

    static Closure* checkLuaClosure(lua_State* L, const DebugTarget& target)
    {
        Closure* closure = target.function();
        if (closure->isC)
            luaL_argerror(L, 1, "Closure cannot be a C closure.");
        return closure;
    }

    static void pushConstant(lua_State* L, const TValue* constant)
    {
        if (!ttisnil(constant) && !ttistable(constant) && !ttisfunction(constant))
            pushObject(L, constant);
        else
            lua_pushnil(L);
    }

    static void pushDebugInfo(lua_State* L, Closure* closure, CallInfo* ci)
    {
        lua_createtable(L, 0, 0);
        pushClosure(L, closure);
        lua_setfield(L, -2, "func");
        if (!closure)
            luaL_argerror(L, 1, "invalid level");

        if (closure->isC)
        {
            lua_pushstring(L, "=[C]");
            lua_setfield(L, -2, "source");
            lua_pushstring(L, "[C]");
            lua_setfield(L, -2, "short_src");
            lua_pushstring(L, "C");
            lua_setfield(L, -2, "what");
            lua_pushnumber(L, -1);
            lua_setfield(L, -2, "currentline");
            pushStringOrEmpty(L, closureDebugName(closure));
            lua_setfield(L, -2, "name");
            lua_pushnumber(L, closure->nupvalues);
            lua_setfield(L, -2, "nups");
            lua_pushnumber(L, 0);
            lua_setfield(L, -2, "numparams");
            lua_pushnumber(L, 1);
            lua_setfield(L, -2, "is_vararg");
            return;
        }

        Proto* p = closure->l.p;
        char buffer[256];
        const char* shortSrc = p->source ? luaO_chunkid(buffer, sizeof(buffer), getstr(p->source), p->source->len) : "";

        int currentline = p->linedefined;
        if (ci && isLua(ci))
        {
            Proto* running = callInfoProto(ci);
            currentline = luaG_getline(running, pcRel(ci->savedpc, running));
        }
        Closure* owner = ci ? clvalue(ci->func) : closure;

        pushStringOrEmpty(L, p->source);
        lua_setfield(L, -2, "source");
        lua_pushstring(L, shortSrc);
        lua_setfield(L, -2, "short_src");
        lua_pushstring(L, "Lua");
        lua_setfield(L, -2, "what");
        lua_pushnumber(L, currentline);
        lua_setfield(L, -2, "currentline");
        pushStringOrEmpty(L, closureDebugName(owner));
        lua_setfield(L, -2, "name");
        lua_pushnumber(L, closure->nupvalues);
        lua_setfield(L, -2, "nups");
        lua_pushnumber(L, p->numparams);
        lua_setfield(L, -2, "numparams");
        lua_pushnumber(L, p->is_vararg);
        lua_setfield(L, -2, "is_vararg");
    }

    static void raiseInvalidLevel(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        lua_pushlstring(L, "", 0);
        lua_setfield(L, -2, "func");
        luaL_argerror(L, 1, "invalid level");
    }

    int debug_setmetatable(lua_State* L)
    {
        luaL_checkany(L, 1);
        if (!lua_istable(L, 2) && !lua_isnil(L, 2))
            luaL_argerror(L, 2, "Table or nil.");

        lua_setmetatable(L, 1);
        lua_pushvalue(L, 1);
        return 1;
    }

    int getcallstack(lua_State* L)
    {
        lua_State* thread = L;
        if (lua_isthread(L, 1))
            thread = lua_tothread(L, 1);
        thread = redirectThread(thread, thread);

        lua_createtable(L, 0, 0);

        int count = 0;
        int depth = callDepth(thread);
        for (int level = 1; level < depth; ++level)
        {
            CallInfo* ci = thread->ci - level;
            pushDebugInfo(L, clvalue(ci->func), ci);
            lua_rawseti(L, -2, ++count);
        }

        return 1;
    }

    int getconstant(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        int index = luaL_checkinteger(L, 2);
        Proto* p = closure->l.p;
        if (p->sizek > 0)
        {
            if (index - 1 < 0 || index - 1 >= p->sizek)
                luaL_error(L, "Constant index out of range.");

            pushConstant(L, &p->k[index - 1]);
            return 1;
        }

        lua_pushnil(L);
        return 1;
    }

    int getconstantcount(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        lua_pushinteger(L, closure->l.p->sizek);
        return 1;
    }

    int getconstants(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        Proto* p = closure->l.p;
        int count = p->sizek;
        lua_createtable(L, 0, 0);

        for (int i = 0; i < count; ++i)
        {
            pushConstant(L, &p->k[i]);
            lua_rawseti(L, -2, i + 1);
        }

        return 1;
    }

    int getinfo(lua_State* L)
    {
        lua_State* thread = redirectThread(L, L);

        CallInfo* ci = nullptr;
        Closure* closure = nullptr;
        switch (lua_type(L, 1))
        {
        case LUA_TFUNCTION:
            closure = clvalue(luaA_toobject(L, 1));
            break;

        case LUA_TNUMBER:
        {
            int level = lua_tointeger(L, 1);
            if (level < 1)
                luaL_argerror(L, 1, "Stack level must be positive");
            if (level >= callDepth(thread))
                raiseInvalidLevel(L);

            ci = thread->ci - level;
            closure = clvalue(ci->func);
            break;
        }

        default:
        {
            if (!IsNativeObject(L, 1, ObjectType::ProtoProxy))
                luaL_argerror(L, 1, "Expected function, stack level, or ProtoProxy");

            Objects::ProtoProxy* proxy = ToProtoProxy(L, 1);
            if (!proxy || !proxy->closure)
                raiseInvalidLevel(L);
            closure = proxy->closure;
            break;
        }
        }

        pushDebugInfo(L, closure, ci);
        return 1;
    }

    int getproto(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        Proto* p = closure->l.p;
        int index = luaL_checkinteger(L, 2);

        bool active = false;
        if (!lua_isnoneornil(L, 3))
        {
            luaL_checktype(L, 3, LUA_TBOOLEAN);
            active = lua_toboolean(L, 3);
        }

        if (index - 1 < 0 || index - 1 >= p->sizep)
            luaL_argerror(L, 2, "Proto index out of range.");

        Proto* proto = p->p[index - 1];
        if (active)
        {
            lua_createtable(L, 0, 0);

            int count = 0;
            if (!activeClosureCollector)
                activeClosureCollector = operator new(1);

            ActiveClosureCaptures captures{ &proto, &L, &count };
            sub_180323790(activeClosureCollector, L, &captures);
        }
        else
        {
            PushProtoProxy(L, proto, closure);
        }

        return 1;
    }

    int getprotos(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        Proto* p = closure->l.p;
        lua_createtable(L, 0, 0);

        for (int i = 0; i < p->sizep; ++i)
        {
            PushProtoProxy(L, p->p[i], closure);
            lua_rawseti(L, -2, i + 1);
        }

        return 1;
    }

    int getstack(lua_State* L)
    {
        lua_State* thread = L;
        int hasThread = 0;
        if (lua_isthread(L, 1))
        {
            hasThread = 1;
            thread = lua_tothread(L, 1);
            lua_rawcheckstack(thread, 1);
        }

        int levelIdx = hasThread + 1;
        luaL_checktype(L, levelIdx, LUA_TNUMBER);

        CallInfo* ci = resolveDebugTarget(L, levelIdx, thread).ci;
        if (!ci)
            luaL_argerror(L, 1, "Stack level must be valid");

        int indexIdx = hasThread + 2;
        if (lua_isnumber(L, indexIdx))
        {
            int index = lua_tointeger(L, indexIdx);
            if (index - 1 >= static_cast<int>(ci->top - ci->base) || index - 1 < 0)
                luaL_argerror(L, 2, "Stack index out of range.");

            pushObject(L, &ci->base[index - 1]);
            return 1;
        }

        lua_createtable(L, 0, 0);

        int index = 1;
        for (StkId slot = ci->base; slot < ci->top; ++slot)
        {
            pushObject(L, slot);
            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getstackcount(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);

        CallInfo* ci = resolveDebugTarget(L, 1, L).ci;
        if (!ci)
            luaL_argerror(L, 1, "Stack level must be valid");

        lua_pushinteger(L, static_cast<int>(ci->top - ci->base));
        return 1;
    }

    int getupvalue(lua_State* L)
    {
        int index = luaL_checkinteger(L, 2);

        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = target.function();

        if (index < 1 || index > closure->nupvalues)
            luaL_error(L, "Upvalue index out of range.");

        const TValue* value;
        if (closure->isC)
        {
            value = &closure->c.upvals[index - 1];
        }
        else if (index <= closure->l.p->nups)
        {
            value = &closure->l.uprefs[index - 1];
            if (ttisupval(value))
                value = upvalue(value)->v;
        }

        if (value)
            pushObject(L, value);
        else
            lua_pushnil(L);
        return 1;
    }

    int getupvaluecount(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = target.function();

        lua_pushinteger(L, closure->nupvalues);
        return 1;
    }

    int getupvalues(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = target.function();

        lua_createtable(L, 0, 0);

        for (int index = 1; index <= closure->nupvalues; ++index)
        {
            const TValue* value = nullptr;
            if (closure->isC)
            {
                value = &closure->c.upvals[index - 1];
            }
            else if (index <= closure->l.p->nups)
            {
                value = &closure->l.uprefs[index - 1];
                if (ttisupval(value))
                    value = upvalue(value)->v;
            }
            else
            {
                continue;
            }

            if (value)
            {
                pushObject(L, value);
                lua_rawseti(L, -2, index);
            }
        }

        return 1;
    }

    int ishiddenstack(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = target.function();

        lua_pushboolean(L, IsClosureStackHidden(closure));
        return 1;
    }

    int setconstant(lua_State* L)
    {
        luaL_checkany(L, 3);

        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        int index = luaL_checkinteger(L, 2);
        Proto* p = closure->l.p;
        if (p->sizek <= 0)
            luaL_argerror(L, 1, "Closure has no constants.");
        if (index - 1 < 0 || index - 1 >= p->sizek)
            luaL_argerror(L, 2, "Stack index out of range.");

        TValue* constant = &p->k[index - 1];
        if (!ttisfunction(constant) && !ttistable(constant))
        {
            const TValue* value = luaA_toobject(L, 3);
            if (ttype(constant) != ttype(value))
                luaL_argerror(L, 3, "Toset value cant have different type.");

            setobj(L, constant, value);
            luaC_barrier(L, p, value);
        }

        return 0;
    }

    int sethiddenstack(lua_State* L)
    {
        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = target.function();

        bool hide = true;
        if (!lua_isnoneornil(L, 2))
        {
            luaL_checktype(L, 2, LUA_TBOOLEAN);
            hide = lua_toboolean(L, 2);
        }

        if (hide)
            HideClosureStack(closure);
        else
            UnhideClosureStack(closure);
        return 0;
    }

    int setstack(lua_State* L)
    {
        lua_State* thread = L;
        int hasThread = 0;
        if (lua_isthread(L, 1))
        {
            hasThread = 1;
            thread = lua_tothread(L, 1);
            lua_rawcheckstack(thread, 1);
        }

        int levelIdx = hasThread + 1;
        luaL_checktype(L, levelIdx, LUA_TNUMBER);
        luaL_checkany(L, hasThread + 3);

        CallInfo* ci = resolveDebugTarget(L, levelIdx, thread).ci;
        if (!ci)
            luaL_argerror(L, levelIdx, "Stack level must be valid");

        int index = luaL_checkinteger(L, hasThread + 2);
        const TValue* value = luaA_toobject(L, hasThread + 3);
        if (index - 1 < 0 || index - 1 >= static_cast<int>(ci->top - ci->base))
            luaL_error(L, "Stack index out of range.");

        TValue* slot = &ci->base[index - 1];
        if (ttype(slot) != ttype(value))
            luaL_error(L, "Value type mismatch with destination slot.");

        luaC_threadbarrier(L);
        setobj(L, slot, value);
        return 0;
    }

    int setupvalue(lua_State* L)
    {
        luaL_checkany(L, 3);
        int index = luaL_checkinteger(L, 2);

        DebugTarget target = resolveDebugTarget(L, 1, L);
        Closure* closure = checkLuaClosure(L, target);

        if (closure->nupvalues == 0)
            luaL_argerror(L, 1, "Closure has no upvalues.");
        if (index < 1 || index > closure->nupvalues)
            luaL_error(L, "Upvalue index out of range.");

        if (index <= closure->l.p->nups)
        {
            TValue* slot = &closure->l.uprefs[index - 1];
            if (ttisupval(slot))
                slot = upvalue(slot)->v;

            if (slot)
            {
                const TValue* value = luaA_toobject(L, 3);
                setobj(L, slot, value);
                luaC_barrier(L, closure, value);
            }
        }

        return 0;
    }

    int validlevel(lua_State* L)
    {
        int level = luaL_checkinteger(L, 1);

        lua_State* thread = L;
        if (lua_isthread(L, 2))
            thread = lua_tothread(L, 2);

        lua_pushboolean(L, level >= 0 && level < callDepth(thread));
        return 1;
    }
}
