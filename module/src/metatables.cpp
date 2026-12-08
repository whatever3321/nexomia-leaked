#include <format>
#include <memory>
#include <string>

#include "lua.h"
#include "lualib.h"
#include "lapi.h"
#include "lobject.h"
#include "lstate.h"
#include "ldebug.h"

#include "DrawingManager.hpp"
#include "NativeObject.hpp"
#include "Objects/Drawing.hpp"
#include "Objects/NamecallFilter.hpp"

namespace Latte
{
    int NamecallFilter__eq(lua_State* L)
    {
        CheckNativeObject(L, 1, ObjectType::NamecallFilter);
        CheckNativeObject(L, 2, ObjectType::NamecallFilter);

        Objects::NamecallFilter* a = static_cast<std::shared_ptr<Objects::NamecallFilter>*>(lua_touserdata(L, 1))->get();
        Objects::NamecallFilter* b = static_cast<std::shared_ptr<Objects::NamecallFilter>*>(lua_touserdata(L, 2))->get();

        lua_pushboolean(L, a->NamecallMethod == b->NamecallMethod);
        return 1;
    }

    int NamecallFilter__newindex(lua_State* L)
    {
        CheckNativeObject(L, 1, ObjectType::NamecallFilter);
        luaL_checktype(L, 2, LUA_TSTRING);
        luaL_checkany(L, 3);

        Objects::NamecallFilter* filter = static_cast<std::shared_ptr<Objects::NamecallFilter>*>(lua_touserdata(L, 1))->get();

        size_t length = 0;
        const char* data = lua_tolstring(L, 2, &length);
        std::string key(data, length);

        if (key == "NamecallMethod")
        {
            size_t valueLength = 0;
            const char* valueData = luaL_checklstring(L, 3, &valueLength);
            std::string value(valueData, valueLength);
            filter->NamecallMethod = value;
            return 0;
        }

        luaL_argerror(L, 1, std::format("Unknown newindex method: {}", key).c_str());
    }

    int Drawing__namecall(lua_State* L)
    {
        CheckNativeObject(L, 1, ObjectType::Drawing);

        std::shared_ptr<Objects::Drawing>* drawing = static_cast<std::shared_ptr<Objects::Drawing>*>(lua_touserdata(L, 1));

        if (!L->namecall)
            luaG_runerror(L, "Unknown method");

        std::string method(getstr(L->namecall), L->namecall->len);

        if (method == "Destroy" || method == "Remove")
        {
            DrawingManager::Get()->Remove(*drawing);
            return 0;
        }

        if ((*drawing)->Type == Objects::DrawingType::Shader)
        {
            if (method == "Create")
                return sub_1803A1540(L);
            if (method == "Set")
                return sub_1803A1850(L);
            if (method == "Get")
                return sub_1803A1C00(L);
        }

        luaG_runerror(L, "Unknown method");
    }

    int NativeObject__tostring(lua_State* L)
    {
        CheckNativeObject(L, 1, static_cast<ObjectType>(0));

        NativeObject* object = static_cast<std::shared_ptr<NativeObject>*>(lua_touserdata(L, 1))->get();

        std::string text = std::format("{}: 0x{:x}", ObjectTypeToString(object->type), reinterpret_cast<uintptr_t>(object));
        lua_pushlstring(L, text.c_str(), text.size());
        return 1;
    }

    int getrawmetatable(lua_State* L)
    {
        luaL_checkany(L, 1);

        if (!lua_getmetatable(L, 1))
            lua_pushnil(L);

        return 1;
    }

    int setrawmetatable(lua_State* L)
    {
        luaL_checkany(L, 1);

        if (!lua_istable(L, 2) && !lua_isnil(L, 2))
            luaL_argerror(L, 2, "Table or nil.");

        if (!lua_istable(L, 1))
        {
            lua_setmetatable(L, 1);
            lua_pushvalue(L, 1);
            return 1;
        }

        LuaTable* table = hvalue(luaA_toobject(L, 1));
        if (table->readonly)
        {
            lua_setreadonly(L, table, false);
            lua_setmetatable(L, 1);
            lua_setreadonly(L, hvalue(luaA_toobject(L, 1)), true);
        }
        else
        {
            lua_setmetatable(L, 1);
        }

        lua_pushvalue(L, 1);
        return 1;
    }

    int isreadonly(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_pushboolean(L, hvalue(luaA_toobject(L, 1))->readonly);
        return 1;
    }

    int setreadonly(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);
        luaL_checktype(L, 2, LUA_TBOOLEAN);

        lua_setreadonly(L, hvalue(luaA_toobject(L, 1)), lua_toboolean(L, 2));
        return 0;
    }

    int makereadonly(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_setreadonly(L, hvalue(luaA_toobject(L, 1)), true);
        return 0;
    }

    int makewritable(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_setreadonly(L, hvalue(luaA_toobject(L, 1)), false);
        return 0;
    }

    int isuntouched(lua_State* L)
    {
        const TValue* object = luaA_toobject(L, 1);

        switch (lua_type(L, 1))
        {
        case LUA_TTABLE:
            lua_pushboolean(L, hvalue(object)->safeenv);
            return 1;
        case LUA_TFUNCTION:
            lua_pushboolean(L, clvalue(object)->env->safeenv);
            return 1;
        case LUA_TTHREAD:
            lua_pushboolean(L, thvalue(object)->gt->safeenv);
            return 1;
        default:
            luaL_argerror(L, 1, "Function, thread or table expected.");
        }
    }

    int setuntouched(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TBOOLEAN);
        bool untouched = lua_toboolean(L, 2);

        const TValue* object = luaA_toobject(L, 1);

        switch (lua_type(L, 1))
        {
        case LUA_TTABLE:
            hvalue(object)->safeenv = untouched;
            return 0;
        case LUA_TFUNCTION:
            clvalue(object)->env->safeenv = untouched;
            return 0;
        case LUA_TTHREAD:
            thvalue(object)->gt->safeenv = untouched;
            return 0;
        default:
            luaL_argerror(L, 1, "Function, thread or table expected.");
        }
    }
}
