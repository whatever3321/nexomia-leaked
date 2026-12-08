#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <Windows.h>

#include "lua.h"
#include "lualib.h"
#include "lstate.h"

#include "Roblox.hpp"
#include "Objects/SynSignal.hpp"

namespace Latte
{
    enum class ObjectTag : uint8_t
    {
        Drawing            = 1,
        WebSocket          = 2,
        ProtoProxy         = 3,
        LuaStateProxy      = 4,
        SynConnection      = 5,
        SynSignal          = 6,
        SynConnectionAlt   = 7,
        NotFilter          = 8,
        AnyFilter          = 9,
        AllFilter          = 10,
        TypeFilter         = 11,
        NamecallFilter     = 12,

        UserdataTypeFilter = 14,
        ArgumentFilter     = 15,
        ArgCountFilter     = 16,
        CallerFilter       = 17,
    };

    static const char* TypeNameForTag(ObjectTag tag)
    {
        switch (tag)
        {
        case ObjectTag::Drawing:            return "Drawing";
        case ObjectTag::WebSocket:          return "WebSocket";
        case ObjectTag::ProtoProxy:         return "ProtoProxy";
        case ObjectTag::LuaStateProxy:      return "LuaStateProxy";
        case ObjectTag::SynConnection:
        case ObjectTag::SynConnectionAlt:   return "SynConnection";
        case ObjectTag::SynSignal:          return "SynSignal";
        case ObjectTag::NotFilter:          return "NotFilter";
        case ObjectTag::AnyFilter:          return "AnyFilter";
        case ObjectTag::AllFilter:          return "AllFilter";
        case ObjectTag::TypeFilter:         return "TypeFilter";
        case ObjectTag::NamecallFilter:     return "NamecallFilter";
        case ObjectTag::UserdataTypeFilter: return "UserdataTypeFilter";
        case ObjectTag::ArgumentFilter:     return "ArgumentFilter";
        case ObjectTag::ArgCountFilter:     return "ArgCountFilter";
        case ObjectTag::CallerFilter:       return "CallerFilter";
        default:                            return "Unknown";
        }
    }

    struct FilterEntry
    {
        std::shared_ptr<void> filter;
        uint64_t              kind;
    };

    struct Filter
    {
        void*        vtable;
        uint8_t      tag;
        uint8_t      pad0[0x10 - 0x09];
        FilterEntry* first;
        FilterEntry* last;
        FilterEntry* capacity;
    };

    static Filter* CheckFilter(lua_State* L, int index, ObjectTag tag);

    static bool FilterEquals(const FilterEntry& a, const FilterEntry& b);

    static int filter_index(lua_State* L)
    {
        Filter* self = CheckFilter(L, 1, ObjectTag::AllFilter);
        luaL_checktype(L, 2, LUA_TSTRING);

        const std::string key = lua_tostring(L, 2);
        if (key == "Filters")
        {
            lua_createtable(L, 0, 0);
            const size_t count = static_cast<size_t>(self->last - self->first);
            for (size_t i = 0; i < count; ++i)
            {
                PushFilter(L, self->first[i]);
                lua_rawseti(L, -2, static_cast<int>(i) + 1);
            }
            return 1;
        }

        luaL_error(L, "Unknown index method: {}", key.c_str());
        return 0;
    }

    static int filter_newindex(lua_State* L)
    {
        Filter* self = CheckFilter(L, 1, ObjectTag::AllFilter);
        luaL_checktype(L, 2, LUA_TSTRING);

        const std::string key = lua_tostring(L, 2);
        if (key != "Filters")
            luaL_error(L, "Unknown index method: {}", key.c_str());

        luaL_checktype(L, 3, LUA_TTABLE);
        ReplaceFilters(L, self, 3);
        return 0;
    }

    static int filter_eq(lua_State* L)
    {
        Filter* a = CheckFilter(L, 1, ObjectTag::AllFilter);
        Filter* b = CheckFilter(L, 2, ObjectTag::AllFilter);

        const size_t countA = static_cast<size_t>(a->last - a->first);
        const size_t countB = static_cast<size_t>(b->last - b->first);

        bool equal = (countA == countB);
        for (size_t i = 0; equal && i < countA; ++i)
            equal = FilterEquals(a->first[i], b->first[i]);

        lua_pushboolean(L, equal);
        return 1;
    }

    static void RegisterFilterMetatable(lua_State* L,
                                        const char*   metatableName,
                                        ObjectTag     tag,
                                        lua_CFunction index,
                                        lua_CFunction newindex,
                                        lua_CFunction eq)
    {
        NewNativeMetatable(L, metatableName);

        lua_pushcclosure(L, index, nullptr, 0);
        lua_setfield(L, -2, "__index");

        lua_pushcclosure(L, newindex, nullptr, 0);
        lua_setfield(L, -2, "__newindex");

        lua_pushstring(L, TypeNameForTag(tag));
        lua_setfield(L, -2, "__type");

        lua_pushcclosure(L, eq, nullptr, 0);
        lua_setfield(L, -2, "__eq");

        lua_pop(L, 1);
    }

    void RegisterObjectMetatables(lua_State* L)
    {
        RegisterDrawingMetatable(L);
        RegisterFilterMetatable(L, "AllFilterMt",          ObjectTag::AllFilter,          filter_index,     filter_newindex,     filter_eq);
        RegisterFilterMetatable(L, "ArgCountFilterMt",      ObjectTag::ArgCountFilter,     argcount_index,   argcount_newindex,   argcount_eq);
        RegisterFilterMetatable(L, "ArgumentFilterMt",      ObjectTag::ArgumentFilter,     argument_index,   argument_newindex,   argument_eq);
        RegisterFilterMetatable(L, "CallerFilterMt",        ObjectTag::CallerFilter,       caller_index,     caller_newindex,     caller_eq);
        RegisterSynConnectionMetatable(L);
        RegisterFilterMetatable(L, "InstanceTypeFilterMt",  kInstanceTypeFilterTag,        insttype_index,   insttype_newindex,   insttype_eq);
        RegisterFilterMetatable(L, "NamecallFilterMt",      ObjectTag::NamecallFilter,     namecall_index,   namecall_newindex,   namecall_eq);
        RegisterFilterMetatable(L, "NotFilterMt",           ObjectTag::NotFilter,          not_index,        not_newindex,        not_eq);
        RegisterLuaStateProxyMetatable(L);
        RegisterSynCustomConnectionMetatable(L);
        RegisterSynSignalMetatable(L);
        RegisterFilterMetatable(L, "TypeFilterMt",          ObjectTag::TypeFilter,         type_index,       type_newindex,       type_eq);
        RegisterFilterMetatable(L, "UserdataTypeFilterMt",  ObjectTag::UserdataTypeFilter, udtype_index,     udtype_newindex,     udtype_eq);
        RegisterProtoProxyMetatable(L);
        RegisterWebSocketMetatable(L);
    }
}
