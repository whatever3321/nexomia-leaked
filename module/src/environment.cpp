#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "lua.h"
#include "lualib.h"
#include "lapi.h"
#include "lgc.h"
#include "lmem.h"
#include "lobject.h"
#include "lstate.h"

#include "Security.hpp"

extern const uintptr_t g_robloxBase;

namespace RBX
{
    struct Instance;

    struct ClassDescriptor
    {
        uint8_t pad0[0x1B8];
        ClassDescriptor* base;
        uint16_t classId;
    };

    struct Primitive
    {
        uint8_t pad0[0x200];
        void* world;
    };

    struct Instance
    {
        void* vtable;
        std::weak_ptr<Instance> self;
        ClassDescriptor* classDescriptor;
        uint8_t pad0[0x60 - 0x20];
        Instance* parent;
        uint8_t pad1[0x118 - 0x68];
        int32_t runContext;
        uint8_t pad2[0x178 - 0x11C];
        Primitive* primitive;
    };

    struct ScriptContextView
    {
        uint8_t pad0[0x70];
        void* globalKey;
    };

    struct ScriptContextSlot
    {
        uint8_t pad0[0x48];
        ScriptContextView* context;
    };

    struct ScriptContextHolder
    {
        uint8_t pad0[0x1D8];
        uint32_t encodedContext[2];
    };

    struct ThreadGroup;

    struct ExtraSpace
    {
        ExtraSpace* next;
        uint8_t pad0[0x18 - 0x08];
        ThreadGroup* group;
        uint8_t pad1[0x38 - 0x20];
        uint64_t capabilities;
        int32_t identity;
        uint8_t pad2[0x78 - 0x44];
        std::weak_ptr<Instance> script;
    };

    struct ThreadGroup
    {
        uint8_t pad0[0x10];
        ExtraSpace* threads;
        uint8_t pad1[0x20 - 0x18];
        ScriptContextHolder* holder;
    };

    struct GlobalStateView
    {
        uint8_t pad0[0x70];
        void* key;
    };

    struct FastVariable
    {
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void SetValue(const std::string& value, int flags, const std::string& name) = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void slot11() = 0;
        virtual void GetValue(std::string* out) = 0;
        virtual void slot13() = 0;
        virtual void slot14() = 0;
        virtual void slot15() = 0;
        virtual void slot16() = 0;
        virtual void slot17() = 0;
        virtual void slot18() = 0;
        virtual void slot19() = 0;
        virtual int GetFlags() = 0;
        virtual void slot21() = 0;
        virtual void slot22() = 0;
        virtual void slot23() = 0;
        virtual int GetType() = 0;
    };

    struct StringFastVariable
    {
        uint8_t pad0[0x600];
        std::string* value;
    };

    using FastVariableMap = std::unordered_map<std::string, FastVariable*>;
}

namespace Latte
{
    using RBX::Instance;

    struct ClosureCollector
    {
        void PushObject(lua_State* L, GCObject* object);
    };

    static ClosureCollector* activeClosureCollector = nullptr;

    static ClosureCollector* GetClosureCollector()
    {
        if (!activeClosureCollector)
            activeClosureCollector = new ClosureCollector();
        return activeClosureCollector;
    }

    struct FunctionFilterContext
    {
        inline static FunctionFilterContext* instance = nullptr;

        static FunctionFilterContext* Get()
        {
            if (!instance)
                instance = new FunctionFilterContext();
            return instance;
        }
    };

    struct FunctionFilter
    {
        std::optional<const char*> name;
        std::optional<const char*> source;
        std::vector<TValue> constants;
        std::vector<TValue> upvalues;
        std::optional<std::string> hash;
        bool ignoreExecutor = true;
        std::optional<Table*> environment;
        std::optional<int> startLine;
        std::optional<int> upvalueCount;
        std::optional<int> constantCount;
    };

    struct TableFilter
    {
        std::vector<TValue> keys;
        std::vector<TValue> values;
        std::vector<std::pair<TValue, TValue>> keyValuePairs;
        std::optional<Table*> metatable;
    };

    struct FunctionFilterCaptures
    {
        lua_State** L;
        FunctionFilter** filter;
        int* index;
        bool* returnFirst;
        FunctionFilterContext** context;
        ClosureCollector** collector;
        bool* found;
    };

    struct TableFilterCaptures
    {
        lua_State** L;
        TableFilter** filter;
        int* index;
        bool* returnFirst;
        ClosureCollector** collector;
        bool* found;
    };

    bool sub_180327850(FunctionFilterCaptures* captures, GCObject* object, int blockSize);
    bool sub_180328490(TableFilterCaptures* captures, GCObject* object, int blockSize);
    int* sub_180325FB0(Instance* moduleScript, void* globalKey);

    constexpr int kInstanceTag = 25;

    constexpr uint16_t kClickDetectorClassId = 152;
    constexpr uint16_t kScriptClassId = 434;
    constexpr uint16_t kLocalScriptClassId = 435;
    constexpr uint16_t kModuleScriptClassId = 436;
    constexpr uint16_t kBasePartClassId = 488;
    constexpr uint16_t kProximityPromptClassId = 595;

    constexpr int32_t kRunContextClient = 2;
    constexpr int kModuleLoaded = 3;
    constexpr int kStringFastVariable = 2;

    constexpr uint64_t kCapabilityFlag40 = 0x40;
    constexpr int kElevatedIdentity = 8;

    constexpr uintptr_t kRva_PushInstance = 0x1ECCD50;
    constexpr uintptr_t kRva_FireMouseClick = 0x4163DC0;
    constexpr uintptr_t kRva_FireRightMouseClick = 0x4163F60;
    constexpr uintptr_t kRva_FireMouseHoverEnter = 0x4165330;
    constexpr uintptr_t kRva_FireMouseHoverLeave = 0x41654D0;
    constexpr uintptr_t kRva_FireProximityPrompt = 0x35D9900;
    constexpr uintptr_t kRva_ReportTouch = 0x14888D0;
    constexpr uintptr_t kRva_FastVariables = 0x86780E8;

    using PushInstanceFn = void (*)(lua_State*, std::shared_ptr<Instance>);
    using FireClickFn = void (*)(Instance*, float, Instance*);
    using FireHoverFn = void (*)(Instance*, Instance*);
    using FireProximityPromptFn = void (*)(Instance*);
    using ReportTouchFn = void (*)(void*, RBX::Primitive*, RBX::Primitive*, int, bool);

    static const auto pushInstance = reinterpret_cast<PushInstanceFn>(g_robloxBase + kRva_PushInstance);
    static const auto fireMouseClick = reinterpret_cast<FireClickFn>(g_robloxBase + kRva_FireMouseClick);
    static const auto fireRightMouseClick = reinterpret_cast<FireClickFn>(g_robloxBase + kRva_FireRightMouseClick);
    static const auto fireMouseHoverEnter = reinterpret_cast<FireHoverFn>(g_robloxBase + kRva_FireMouseHoverEnter);
    static const auto fireMouseHoverLeave = reinterpret_cast<FireHoverFn>(g_robloxBase + kRva_FireMouseHoverLeave);
    static const auto fireProximityPrompt = reinterpret_cast<FireProximityPromptFn>(g_robloxBase + kRva_FireProximityPrompt);
    static const auto reportTouch = reinterpret_cast<ReportTouchFn>(g_robloxBase + kRva_ReportTouch);
    static RBX::FastVariableMap* const* const fastVariables = reinterpret_cast<RBX::FastVariableMap* const*>(g_robloxBase + kRva_FastVariables);

    static bool isBasePartClass(const RBX::ClassDescriptor* descriptor)
    {
        for (; descriptor; descriptor = descriptor->base)
        {
            if (descriptor->classId == kBasePartClassId)
                return true;
        }
        return false;
    }

    static int PushInstanceCache(lua_State* L)
    {
        lua_pushlightuserdata(L, reinterpret_cast<void*>(pushInstance));
        lua_rawget(L, LUA_REGISTRYINDEX);
        return 1;
    }

    static void PushWeakTable(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        lua_createtable(L, 0, 0);
        lua_pushstring(L, "kvs");
        lua_setfield(L, -2, "__mode");
        lua_setmetatable(L, -2);
    }

    static uintptr_t DecodePointer(const uint32_t* field)
    {
        uint32_t self = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        return static_cast<uint32_t>(field[0] - self) | (static_cast<uint64_t>(static_cast<uint32_t>(field[1] - self)) << 32);
    }

    template <typename Visitor>
    static void VisitObjects(lua_State* L, Visitor&& visitor)
    {
        global_State* g = L->global;
        size_t threshold = g->GCthreshold;
        g->GCthreshold = SIZE_MAX;

        bool stop = false;
        for (lua_Page* page = g->allgcopages; page; page = page->listnext)
        {
            if (stop)
                break;

            char* start;
            char* end;
            int busyBlocks;
            int blockSize;
            luaM_getpagewalkinfo(page, &start, &end, &busyBlocks, &blockSize);
            if (busyBlocks == 0)
                continue;

            for (char* position = start; position != end; position += blockSize)
            {
                GCObject* object = reinterpret_cast<GCObject*>(position);
                if (object->gch.tt != LUA_TNIL && !isdead(g, object))
                    stop = visitor(object, blockSize);
            }
        }

        g->GCthreshold = threshold;
    }

    static void ReadValueList(lua_State* L, std::vector<TValue>& list)
    {
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (!lua_isnoneornil(L, -1))
                list.push_back(*luaA_toobject(L, -1));
            lua_pop(L, 1);
        }
    }

    static std::string StripFlagPrefix(std::string flag)
    {
        if (flag.find("DFInt") == 0)
            flag = flag.substr(5);
        else if (flag.find("DFFlag") == 0)
            flag = flag.substr(6);
        else if (flag.find("SFlag") == 0)
            flag = flag.substr(5);
        else if (flag.find("FInt") == 0)
            flag = flag.substr(4);
        else if (flag.find("FFlag") == 0)
            flag = flag.substr(5);
        return flag;
    }

    int __iter(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);

        if (lua_getmetatable(L, 1) && lua_getfield(L, -1, "__index") == LUA_TTABLE)
        {
            PushWeakTable(L);

            lua_pushnil(L);
            while (lua_next(L, -3))
            {
                lua_pushvalue(L, -2);
                lua_pushvalue(L, -2);
                lua_settable(L, -5);
                lua_pop(L, 1);
            }

            lua_pushnil(L);
            while (lua_next(L, 1))
            {
                lua_pushvalue(L, -2);
                lua_pushvalue(L, -2);
                lua_settable(L, -5);
                lua_pop(L, 1);
            }
        }

        lua_getfield(L, LUA_GLOBALSINDEX, "next");
        lua_pushvalue(L, -2);
        lua_pushnil(L);
        return 3;
    }

    int filtergc(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TTABLE);
        const char* type = luaL_checkstring(L, 1);
        bool returnFirst = luaL_optboolean(L, 3, false);

        if (strcmp(type, "function") == 0)
        {
            FunctionFilter* filter = new FunctionFilter();

            lua_getfield(L, 2, "Name");
            if (!lua_isnoneornil(L, -1))
                filter->name = lua_tostring(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "Source");
            if (!lua_isnoneornil(L, -1))
                filter->source = lua_tostring(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "Constants");
            if (!lua_isnoneornil(L, -1))
                ReadValueList(L, filter->constants);
            lua_pop(L, 1);

            lua_getfield(L, 2, "Upvalues");
            if (!lua_isnoneornil(L, -1))
                ReadValueList(L, filter->upvalues);
            lua_pop(L, 1);

            lua_getfield(L, 2, "Hash");
            if (!lua_isnoneornil(L, -1))
            {
                size_t length = 0;
                const char* hash = lua_tolstring(L, -1, &length);
                filter->hash = std::string(hash, length);
            }
            lua_pop(L, 1);

            lua_getfield(L, 2, "IgnoreExecutor");
            if (!lua_isnoneornil(L, -1))
                filter->ignoreExecutor = lua_toboolean(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "IgnoreSyn");
            if (!lua_isnoneornil(L, -1))
                filter->ignoreExecutor = lua_toboolean(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "StartLine");
            if (!lua_isnoneornil(L, -1))
                filter->startLine = lua_tointeger(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "UpvalueCount");
            if (!lua_isnoneornil(L, -1))
                filter->upvalueCount = lua_tointeger(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "ConstantCount");
            if (!lua_isnoneornil(L, -1))
                filter->constantCount = lua_tointeger(L, -1);
            lua_pop(L, 1);

            lua_getfield(L, 2, "Environment");
            if (lua_istable(L, -1))
                filter->environment = hvalue(luaA_toobject(L, -1));
            lua_pop(L, 1);

            bool found = false;
            if (!returnFirst)
                lua_createtable(L, 0, 0);

            int index = 1;
            FunctionFilterContext* context = FunctionFilterContext::Get();
            ClosureCollector* collector = GetClosureCollector();
            FunctionFilterCaptures captures{&L, &filter, &index, &returnFirst, &context, &collector, &found};

            VisitObjects(L, [&](GCObject* object, int blockSize) {
                return sub_180327850(&captures, object, blockSize);
            });

            if (returnFirst && !found)
                lua_pushnil(L);

            delete filter;
            return 1;
        }

        if (strcmp(type, "table") != 0)
            luaL_argerrorL(L, 1, "'function' or 'table'");

        TableFilter* filter = new TableFilter();

        lua_getfield(L, 2, "Keys");
        if (!lua_isnoneornil(L, -1))
            ReadValueList(L, filter->keys);
        lua_pop(L, 1);

        lua_getfield(L, 2, "Values");
        if (!lua_isnoneornil(L, -1))
            ReadValueList(L, filter->values);
        lua_pop(L, 1);

        lua_getfield(L, 2, "KeyValuePairs");
        if (!lua_isnoneornil(L, -1))
        {
            lua_pushnil(L);
            while (lua_next(L, -2))
            {
                if (!lua_isnoneornil(L, -1))
                    filter->keyValuePairs.emplace_back(*luaA_toobject(L, -2), *luaA_toobject(L, -1));
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        lua_getfield(L, 2, "Metatable");
        if (lua_istable(L, -1))
            filter->metatable = hvalue(luaA_toobject(L, -1));
        lua_pop(L, 1);

        bool found = false;
        if (!returnFirst)
            lua_createtable(L, 0, 0);

        int index = 1;
        ClosureCollector* collector = GetClosureCollector();
        TableFilterCaptures captures{&L, &filter, &index, &returnFirst, &collector, &found};

        VisitObjects(L, [&](GCObject* object, int blockSize) {
            return sub_180328490(&captures, object, blockSize);
        });

        if (returnFirst && !found)
            lua_pushnil(L);

        delete filter;
        return 1;
    }

    int fireclickdetector(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerrorL(L, 1, "Instance");

        Instance* detector = *static_cast<Instance**>(lua_touserdata(L, 1));
        if (detector->classDescriptor->classId != kClickDetectorClassId)
            luaL_errorL(L, "Instance<1> excepted ClickDetector");

        float distance = static_cast<float>(luaL_optnumber(L, 2, 0));
        std::string event = luaL_optstring(L, 3, "MouseClick");

        Security* security = Security::Get();
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
        int previousIdentity = extraSpace->identity;
        bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
        security->SetIdentity(L, kElevatedIdentity, true, keepFlag);

        lua_getfield(L, LUA_GLOBALSINDEX, "game");
        lua_getfield(L, -1, "GetService");
        lua_pushvalue(L, -2);
        lua_pushstring(L, "Players");
        lua_call(L, 2, 1);
        lua_getfield(L, -1, "LocalPlayer");

        security->SetIdentity(L, previousIdentity, true, keepFlag);

        if (lua_userdatatag(L, -1) != kInstanceTag)
            luaL_errorL(L, "LocalPlayer not present");

        Instance* localPlayer = *static_cast<Instance**>(lua_touserdata(L, -1));
        lua_pop(L, 3);

        if (event == "MouseClick")
            fireMouseClick(detector, distance, localPlayer);
        else if (event == "RightMouseClick")
            fireRightMouseClick(detector, distance, localPlayer);
        else if (event == "MouseHoverEnter")
            fireMouseHoverEnter(detector, localPlayer);
        else if (event == "MouseHoverLeave")
            fireMouseHoverLeave(detector, localPlayer);

        return 0;
    }

    int fireproximityprompt(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerrorL(L, 1, "Instance");

        Instance* prompt = *static_cast<Instance**>(lua_touserdata(L, 1));
        if (prompt->classDescriptor->classId != kProximityPromptClassId)
            luaL_errorL(L, "Instance<1> excepted ProximityPrompt");

        fireProximityPrompt(prompt);
        return 0;
    }

    int firetouchinterest(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerrorL(L, 1, "Instance");
        if (lua_userdatatag(L, 2) != kInstanceTag)
            luaL_typeerrorL(L, 2, "Instance");

        int touching = lua_isnumber(L, 3) ? lua_tointeger(L, 3) : lua_toboolean(L, 3);

        Instance* part = *static_cast<Instance**>(lua_touserdata(L, 1));
        if (!isBasePartClass(part->classDescriptor))
            luaL_errorL(L, "BasePart<1> excepted basepart");

        Instance* other = *static_cast<Instance**>(lua_touserdata(L, 2));
        if (!isBasePartClass(other->classDescriptor))
            luaL_errorL(L, "BasePart<2> excepted basepart");

        RBX::Primitive* primitive = part->primitive;
        RBX::Primitive* otherPrimitive;
        if (!primitive || !(otherPrimitive = other->primitive) || primitive->world != otherPrimitive->world)
            luaL_errorL(L, "overlap in a different world");

        reportTouch(primitive->world, primitive, otherPrimitive, touching, true);
        return 0;
    }

    int getallthreads(lua_State* L)
    {
        ClosureCollector* collector = GetClosureCollector();
        PushWeakTable(L);

        int index = 1;
        VisitObjects(L, [&](GCObject* object, int) {
            if (object->gch.tt == LUA_TTHREAD)
            {
                collector->PushObject(L, object);
                lua_rawseti(L, -2, index++);
            }
            return false;
        });

        return 1;
    }

    int getgc(lua_State* L)
    {
        bool includeTables = luaL_optboolean(L, 1, false);
        ClosureCollector* collector = GetClosureCollector();
        PushWeakTable(L);

        int index = 1;
        VisitObjects(L, [&](GCObject* object, int) {
            uint8_t tt = object->gch.tt;
            if (tt == LUA_TFUNCTION ||
                (includeTables && (tt == LUA_TTABLE || tt == LUA_TUSERDATA || tt == LUA_TTHREAD || tt == LUA_TBUFFER)))
            {
                collector->PushObject(L, object);
                lua_rawseti(L, -2, index++);
            }
            return false;
        });

        return 1;
    }

    int getgenv(lua_State* L)
    {
        lua_pushvalue(L, LUA_ENVIRONINDEX);
        return 1;
    }

    int getrenv(lua_State* L)
    {
        lua_getfield(L, LUA_GLOBALSINDEX, "SynRobloxGlobals");
        return 1;
    }

    int gettenv(lua_State* L)
    {
        lua_State* thread = lua_isthread(L, 1) ? lua_tothread(L, 1) : L;
        lua_pushvalue(thread, LUA_GLOBALSINDEX);
        lua_xmove(thread, L, 1);
        return 1;
    }

    int getreg(lua_State* L)
    {
        lua_pushvalue(L, LUA_REGISTRYINDEX);
        return 1;
    }

    int getinstances(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        PushInstanceCache(L);

        int index = 1;
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (lua_userdatatag(L, -1) == kInstanceTag)
                lua_rawseti(L, 1, index++);
            else
                lua_pop(L, 1);
        }
        lua_pop(L, 1);

        return 1;
    }

    int getnilinstances(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        PushInstanceCache(L);

        int index = 1;
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (lua_userdatatag(L, -1) == kInstanceTag && !(*static_cast<Instance**>(lua_touserdata(L, -1)))->parent)
                lua_rawseti(L, 1, index++);
            else
                lua_pop(L, 1);
        }
        lua_pop(L, 1);

        return 1;
    }

    int getmodules(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        PushInstanceCache(L);

        int index = 1;
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (lua_userdatatag(L, -1) == kInstanceTag &&
                (*static_cast<Instance**>(lua_touserdata(L, -1)))->classDescriptor->classId == kModuleScriptClassId)
                lua_rawseti(L, 1, index++);
            else
                lua_pop(L, 1);
        }
        lua_pop(L, 1);

        return 1;
    }

    int getloadedmodules(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        PushInstanceCache(L);

        int index = 1;
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            Instance* instance;
            int* state;
            if (lua_userdatatag(L, -1) == kInstanceTag &&
                (instance = *static_cast<Instance**>(lua_touserdata(L, -1)))->classDescriptor->classId == kModuleScriptClassId &&
                (state = sub_180325FB0(instance, reinterpret_cast<RBX::GlobalStateView*>(L->global)->key)) != nullptr &&
                *state == kModuleLoaded)
                lua_rawseti(L, 1, index++);
            else
                lua_pop(L, 1);
        }
        lua_pop(L, 1);

        return 1;
    }

    int getscripts(lua_State* L)
    {
        lua_createtable(L, 0, 0);
        PushInstanceCache(L);

        int index = 0;
        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            Instance* instance;
            uint16_t classId;
            if (lua_userdatatag(L, -1) == kInstanceTag &&
                (instance = *static_cast<Instance**>(lua_touserdata(L, -1))) != nullptr &&
                ((classId = instance->classDescriptor->classId) == kModuleScriptClassId || classId == kLocalScriptClassId ||
                 (classId == kScriptClassId && instance->runContext == kRunContextClient)))
                lua_rawseti(L, 1, ++index);
            else
                lua_pop(L, 1);
        }
        lua_pop(L, 1);

        return 1;
    }

    int getrunningscripts(lua_State* L)
    {
        RBX::ExtraSpace* head = reinterpret_cast<RBX::ExtraSpace*>(&static_cast<RBX::ExtraSpace*>(L->userdata)->group->threads);
        RBX::ExtraSpace* node = head->next;
        void* globalKey = reinterpret_cast<RBX::GlobalStateView*>(L->global)->key;

        std::set<std::weak_ptr<Instance>, std::owner_less<std::weak_ptr<Instance>>> seen;

        lua_createtable(L, 0, 0);
        int index = 1;
        while (node && node != head)
        {
            std::weak_ptr<Instance> script = node->script;
            if (!script.expired())
            {
                auto* slot = reinterpret_cast<RBX::ScriptContextSlot*>(DecodePointer(node->group->holder->encodedContext));
                RBX::ScriptContextView* context = slot->context;
                if (context && context->globalKey == globalKey)
                {
                    seen.insert(script);
                    pushInstance(L, script.lock());
                    lua_rawseti(L, 1, index++);
                }
            }
            node = node->next;
        }

        return 1;
    }

    int getfflag(lua_State* L)
    {
        RBX::FastVariableMap* variables = *fastVariables;

        size_t length = 0;
        const char* name = luaL_checklstring(L, 1, &length);
        std::string flag = StripFlagPrefix(std::string(name, length));

        auto it = variables->find(flag);
        if (it == variables->end())
            luaL_errorL(L, "FFlag is nonexistant");

        RBX::FastVariable* variable = it->second;
        if (variable->GetType() == kStringFastVariable)
        {
            std::string* value = reinterpret_cast<RBX::StringFastVariable*>(variable)->value;
            if (!value)
                luaL_errorL(L, "Failed to get string fflags data");
            lua_pushlstring(L, value->c_str(), value->size());
        }
        else
        {
            std::string value;
            variable->GetValue(&value);
            lua_pushlstring(L, value.c_str(), value.size());
        }

        return 1;
    }

    int setfflag(lua_State* L)
    {
        RBX::FastVariableMap* variables = *fastVariables;

        size_t length = 0;
        const char* name = luaL_checklstring(L, 1, &length);
        std::string flag = StripFlagPrefix(std::string(name, length));

        auto it = variables->find(flag);
        if (it == variables->end())
            luaL_errorL(L, "FFlag is nonexistant");

        RBX::FastVariable* variable = it->second;
        int flags = variable->GetFlags();

        std::string value;
        if (lua_isboolean(L, 2))
        {
            value = lua_toboolean(L, 2) ? "true" : "false";
        }
        else if (lua_isnumber(L, 2))
        {
            value = std::to_string(lua_tointeger(L, 2));
        }
        else
        {
            if (!lua_isstring(L, 2))
                luaL_errorL(L, "Unknown flag type");

            size_t valueLength = 0;
            const char* text = lua_tolstring(L, 2, &valueLength);
            std::string input(text, valueLength);
            flag = input;
        }

        variable->SetValue(value, flags, flag);
        return 0;
    }
}
