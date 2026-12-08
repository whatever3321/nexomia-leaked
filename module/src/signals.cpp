#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>

#include <Windows.h>

#include "lua.h"
#include "lualib.h"
#include "lstate.h"

#include "Security.hpp"

extern const uintptr_t g_robloxBase;

namespace RBX
{
    struct Instance;

    struct ExtraSpace
    {
        uint8_t pad0[0x38];
        uint64_t capabilities;
        int32_t identity;
        uint8_t pad1[0x78 - 0x44];
        std::weak_ptr<Instance> script;
    };

    struct Type
    {
        void* vtable;
        const std::string* name;
        uint8_t pad0[0x30 - 0x10];
        int32_t id;
    };

    struct Variant
    {
        const Type* type;
        uint8_t pad0[8];
        union
        {
            int32_t asInt;
            int64_t asInt64;
            float asFloat;
            uint8_t storage[64];
        };
    };

    struct EventArgument
    {
        const std::string* name;
        const Type* type;
        uint8_t pad0[112 - 16];
    };

    struct EventArguments
    {
        std::vector<EventArgument> list;
        std::vector<std::pair<void*, void*>> extra;
    };

    struct ClassDescriptor
    {
        void* vtable;
        const std::string* name;
    };

    struct EventDescriptor
    {
        void* vtable;
        const std::string* name;
        uint8_t pad0[0x30 - 0x10];
        ClassDescriptor* owner;
        uint8_t pad1[0x60 - 0x38];
        EventArguments arguments;
    };

    struct EventHandle
    {
        EventDescriptor* descriptor;
        uint8_t pad0[0x18 - 0x08];
        std::weak_ptr<Instance> instance;
    };

    struct SignalUserdata
    {
        EventHandle* handle;
        uint8_t pad0[0x18 - 0x08];
        bool connectOverride;
    };

    struct ReplicationTarget
    {
        void* first = nullptr;
        void* second = nullptr;
    };

    struct LuaFunctionRef
    {
        uint8_t pad0[0x28];
        lua_State* thread;
        uint8_t pad1[4];
        int32_t ref;
    };

    struct ConnectionSlot
    {
        void* vtable;
        uint8_t pad0[0x38 - 0x08];
        LuaFunctionRef* waitingRef;
        uint8_t pad1[0x68 - 0x40];
        LuaFunctionRef* functionRef;
    };

    struct ConnectionOwner
    {
        void* words[8];
    };

    struct Connection
    {
        void* vtable;
        void* callback;
        Connection* next;
        uint8_t pad0[0x20 - 0x18];
        void* signal;
        uint8_t pad1[0x30 - 0x28];
        void* slot;
        ConnectionOwner* owner;
    };

    struct WhitelistNode
    {
        WhitelistNode* next;
        WhitelistNode* prev;
        EventDescriptor* event;
    };

    struct EventWhitelist
    {
        void* vtable;
        WhitelistNode* head;
    };

    struct NetworkClient
    {
        uint8_t pad0[0x180];
        EventWhitelist* whitelist;
    };
}

namespace Latte
{
    template <int Type>
    struct NativeObject
    {
        virtual ~NativeObject() = default;
        virtual const char* GetMetatableName() = 0;

        uint8_t type = Type;
    };

    namespace Objects
    {
        struct SynConnection;

        struct SynSignal : NativeObject<6>
        {
            struct ConnectionEntry
            {
                void* reserved0 = nullptr;
                lua_State* thread = nullptr;
                std::weak_ptr<SynConnection> connection;
                uint8_t reserved1[0x38 - 0x20] = {};
                int32_t functionRef = 0;
                int32_t threadRef = 0;
                bool connected = true;
                bool enabled = true;
                bool valid = true;
                std::atomic<bool> firing = false;
            };

            std::shared_ptr<SynSignal> self;
            std::vector<std::shared_ptr<ConnectionEntry>> connections;
            uint8_t reserved[0x50 - 0x38] = {};
            std::mutex mutex;
            bool destroyed = false;

            const char* GetMetatableName() override;
        };

        struct SynConnection : NativeObject<7>
        {
            std::weak_ptr<SynSignal::ConnectionEntry> entry;
            uint8_t reserved[0x30 - 0x20] = {};

            const char* GetMetatableName() override;
        };

        struct ConnectionProxy : NativeObject<5>
        {
            RBX::Connection* connection = nullptr;
            lua_State* thread = nullptr;
            int32_t functionRef = 0;
            uint8_t invalid = 2;
            bool foreignState = false;
            bool slotFlag = false;
            bool waiting = false;

            const char* GetMetatableName() override;
        };
    }

    struct HookEntry
    {
        int32_t tableRef;
        int32_t originalRef;
        int32_t hookRef;
        RBX::LuaFunctionRef* functionRef;
        void* signal;
        lua_State* thread;
    };

    struct RuntimeState
    {
        uint8_t pad0[0x260];
        std::unordered_map<void*, HookEntry> signalHooks;
        uint8_t pad1[0x330 - 0x2A0];
        std::unordered_map<RBX::Connection*, void*> connectionCallbacks;
        std::mutex connectionMutex;
        uint8_t pad2[0x4C0 - 0x3C0];

        RuntimeState();

        inline static RuntimeState* instance = nullptr;

        static RuntimeState* Get()
        {
            if (!instance)
                instance = new RuntimeState();
            return instance;
        }
    };

    constexpr int kSignalTag = 57;
    constexpr int kConnectionTag = 8;
    constexpr int kNativeObjectTag = 127;
    constexpr uint64_t kCapabilityFlag40 = 0x40;
    constexpr int kElevatedIdentity = 8;

    constexpr int kTypeInt = 2;
    constexpr int kTypeInt64 = 3;
    constexpr int kTypeFloat = 4;
    constexpr int kTypeDouble = 5;

    constexpr size_t kFireEventSlot = 7;
    constexpr size_t kReplicateEventSlot = 3;
    constexpr size_t kCanReplicateSlot = 120;

    constexpr uintptr_t kRva_LuaToVariant = 0x1E3EAD0;
    constexpr uintptr_t kRva_WaitingConnectionVtable = 0x7197640;

    using LuaToVariantFn = void (*)(lua_State*, int, RBX::Variant*, bool, bool);
    using FireEventFn = void (*)(RBX::EventDescriptor*, RBX::Instance*, std::vector<RBX::Variant>*);
    using ReplicateEventFn = void (*)(RBX::Instance*, RBX::EventDescriptor*, std::vector<RBX::Variant>*, RBX::ReplicationTarget*);
    using CanReplicateFn = bool (*)(void*, RBX::Instance*);

    static const auto luaToVariant = reinterpret_cast<LuaToVariantFn>(g_robloxBase + kRva_LuaToVariant);
    static void* const* const waitingConnectionVtable = reinterpret_cast<void* const*>(g_robloxBase + kRva_WaitingConnectionVtable);

    int getsignals(lua_State* L);

    int PushConnectionProxy(lua_State* L, RBX::Connection* connection);
    void HookConnection(lua_State* L, RBX::Connection* connection, int index, int hookRef);

    static int EmptyFunction(lua_State* L)
    {
        return 0;
    }

    static void DisabledCallback()
    {
    }

    template <typename Fn>
    static Fn VirtualSlot(const void* object, size_t slot)
    {
        return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(object))[slot]);
    }

    static bool IsLuaConnection(RBX::Connection* connection)
    {
        void* slot = connection->slot;
        RBX::ConnectionOwner* owner = connection->owner;
        return !IsBadReadPtr(slot, 0x10) && !IsBadReadPtr(owner, sizeof(RBX::ConnectionOwner)) &&
               owner->words[2] != slot && owner->words[3] != slot && owner->words[7] != slot;
    }

    static RBX::ConnectionSlot* ResolveSlot(RBX::Connection* connection)
    {
        void* slot = connection->slot;
        if (slot != &connection->owner->words[3])
            slot = connection->owner;
        return static_cast<RBX::ConnectionSlot*>(slot);
    }

    static bool IsWaitingSlot(const RBX::ConnectionSlot* slot)
    {
        return slot->vtable == *waitingConnectionVtable;
    }

    static RBX::Connection* CheckConnection(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kConnectionTag)
            luaL_typeerrorL(L, 1, "RBXConnectionScript");
        return *static_cast<RBX::Connection**>(lua_touserdata(L, 1));
    }

    static RBX::Connection* CollectConnections(lua_State* L)
    {
        Security* security = Security::Get();
        auto* signal = static_cast<RBX::SignalUserdata*>(lua_touserdata(L, 1));
        bool previousOverride = signal->connectOverride;
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
        int previousIdentity = extraSpace->identity;
        bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
        security->SetIdentity(L, kElevatedIdentity, true, keepFlag);
        signal->connectOverride = true;

        lua_getfield(L, 1, "Connect");
        lua_pushvalue(L, 1);
        lua_pushcfunction(L, EmptyFunction, "");
        lua_pcall(L, 2, 1, 0);

        RBX::Connection* head = (*static_cast<RBX::Connection**>(lua_touserdata(L, -1)))->next;

        lua_getfield(L, -1, "Disconnect");
        lua_insert(L, -2);
        lua_pcall(L, 1, 0, 0);
        lua_remove(L, 1);

        signal->connectOverride = previousOverride;
        security->SetIdentity(L, previousIdentity, true, keepFlag);
        return head;
    }

    int Signal_new(lua_State* L)
    {
        std::shared_ptr<Objects::SynSignal> signal = std::make_shared<Objects::SynSignal>();
        signal->self = signal;

        std::shared_ptr<Objects::SynSignal> object = signal;
        new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<Objects::SynSignal>), kNativeObjectTag)) std::shared_ptr<Objects::SynSignal>(object);
        lua_getfield(L, LUA_REGISTRYINDEX, object->GetMetatableName());
        lua_setmetatable(L, -2);
        return 1;
    }

    int cansignalreplicate(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        Security* security = Security::Get();
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
        int previousIdentity = extraSpace->identity;
        bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
        security->SetIdentity(L, kElevatedIdentity, true, keepFlag);

        lua_getfield(L, LUA_GLOBALSINDEX, "game");
        lua_getfield(L, -1, "GetService");
        lua_pushvalue(L, -2);
        lua_pushstring(L, "NetworkClient");
        lua_pcall(L, 2, 1, 0);

        lua_getfield(L, LUA_GLOBALSINDEX, "cloneref");
        lua_insert(L, -2);
        lua_call(L, 1, 1);

        lua_getfield(L, -1, "ClientReplicator");
        security->SetIdentity(L, previousIdentity, true, keepFlag);

        void* replicator = *static_cast<void**>(lua_touserdata(L, -1));
        if (!replicator)
        {
            lua_pushboolean(L, false);
            return 1;
        }

        RBX::EventHandle* handle = *static_cast<RBX::EventHandle**>(lua_touserdata(L, 1));
        auto canReplicate = VirtualSlot<CanReplicateFn>(replicator, kCanReplicateSlot);
        std::shared_ptr<RBX::Instance> instance = handle->instance.lock();
        bool result = canReplicate(replicator, instance.get());
        lua_pushboolean(L, result);
        return 1;
    }

    static std::vector<RBX::Variant> ReadEventArguments(lua_State* L, RBX::EventDescriptor* descriptor)
    {
        std::vector<RBX::Variant> arguments;
        arguments.reserve(descriptor->arguments.list.size());

        int index = 2;
        for (const RBX::EventArgument& argument : descriptor->arguments.list)
        {
            RBX::Variant value{};
            luaToVariant(L, index, &value, true, false);

            const RBX::Type* expected = argument.type;
            if (!value.type || value.type->id != expected->id)
            {
                int actual;
                switch (expected->id)
                {
                case kTypeInt:
                    actual = value.type->id;
                    if (actual != kTypeInt && actual != kTypeFloat && actual != kTypeDouble)
                        luaL_errorL(L, "Unsupported argument type");
                    value.type = argument.type;
                    value.asInt = static_cast<int>(lua_tonumber(L, index));
                    break;

                case kTypeInt64:
                    actual = value.type->id;
                    if (actual != kTypeInt && actual != kTypeFloat && actual != kTypeDouble)
                        luaL_errorL(L, "Unsupported argument type");
                    value.type = argument.type;
                    value.asInt64 = llround(lua_tonumber(L, index));
                    break;

                case kTypeFloat:
                    actual = value.type->id;
                    if (actual != kTypeInt && actual != kTypeFloat && actual != kTypeDouble)
                        luaL_errorL(L, "Unsupported argument type");
                    value.type = argument.type;
                    value.asFloat = static_cast<float>(lua_tonumber(L, index));
                    break;

                default:
                    luaL_errorL(L, "Unsupported argument type");
                }
            }

            arguments.push_back(value);
            ++index;
        }

        return arguments;
    }

    int cfiresignal(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        int nargs = lua_gettop(L);
        RBX::EventHandle* handle = *static_cast<RBX::EventHandle**>(lua_touserdata(L, 1));
        RBX::EventDescriptor* descriptor = handle->descriptor;
        if (!descriptor)
            luaL_errorL(L, "no bitch");

        if (nargs - 1 != static_cast<int64_t>(descriptor->arguments.list.size()))
            luaL_errorL(L, "Excepted %d args, got %d args", descriptor->arguments.list.size(), nargs - 1);

        std::vector<RBX::Variant> arguments = ReadEventArguments(L, descriptor);

        auto fire = VirtualSlot<FireEventFn>(handle->descriptor, kFireEventSlot);
        RBX::Instance* instance = handle->instance.lock().get();
        fire(handle->descriptor, instance, &arguments);
        return 0;
    }

    int replicatesignal(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        int nargs = lua_gettop(L);
        RBX::EventHandle* handle = *static_cast<RBX::EventHandle**>(lua_touserdata(L, 1));
        RBX::EventDescriptor* descriptor = handle->descriptor;

        if (nargs - 1 != static_cast<int64_t>(descriptor->arguments.list.size()))
            luaL_errorL(L, "Excepted %d args, got %d args", descriptor->arguments.list.size(), nargs - 1);

        std::vector<RBX::Variant> arguments = ReadEventArguments(L, descriptor);

        RBX::ReplicationTarget target;
        RBX::Instance* instance = handle->instance.lock().get();
        VirtualSlot<ReplicateEventFn>(instance, kReplicateEventSlot)(instance, handle->descriptor, &arguments, &target);
        return 0;
    }

    int firesignal(lua_State* L)
    {
        int nargs = lua_gettop(L);

        lua_pushcfunction(L, getsignals, nullptr);
        lua_pushvalue(L, 1);
        lua_pcall(L, 1, 1, 0);

        if (!lua_istable(L, -1))
            luaL_errorL(L, "failed to get connections");

        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (lua_getfield(L, -1, "Fire") == LUA_TFUNCTION)
            {
                lua_pushvalue(L, -2);
                for (int i = 2; i <= nargs; ++i)
                    lua_pushvalue(L, i);
                lua_pcall(L, nargs, 0, 0);
            }
            lua_pop(L, 1);
        }

        return 0;
    }

    int defersignal(lua_State* L)
    {
        int nargs = lua_gettop(L);

        lua_pushcfunction(L, getsignals, nullptr);
        lua_pushvalue(L, 1);
        lua_pcall(L, 1, 1, 0);

        lua_pushnil(L);
        while (lua_next(L, -2))
        {
            if (lua_getfield(L, -1, "Defer") == LUA_TFUNCTION)
            {
                lua_pushvalue(L, -2);
                for (int i = 2; i <= nargs; ++i)
                    lua_pushvalue(L, i);
                lua_pcall(L, nargs, 0, 0);
            }
            lua_pop(L, 1);
        }

        return 0;
    }

    int getsignals(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        RBX::Connection* head = CollectConnections(L);

        lua_createtable(L, 0, 0);
        int index = 0;
        for (RBX::Connection* connection = head; connection; connection = connection->next)
        {
            if (PushConnectionProxy(L, connection))
                lua_rawseti(L, -2, ++index);
        }

        return 1;
    }

    int hooksignal(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");
        luaL_checktype(L, 2, LUA_TFUNCTION);

        int hookRef = lua_ref(L, 2);
        RBX::Connection* head = CollectConnections(L);

        int index = 0;
        for (RBX::Connection* connection = head; connection; connection = connection->next)
            HookConnection(L, connection, index++, hookRef);

        return 0;
    }

    int issignalhooked(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        lua_ref(L, 2);
        RBX::Connection* head = CollectConnections(L);
        if (!head)
            return 0;

        void* signal = head->signal;
        for (const auto& [key, hook] : RuntimeState::Get()->signalHooks)
        {
            if (hook.signal == signal)
            {
                lua_pushboolean(L, true);
                return 1;
            }
        }

        lua_pushboolean(L, false);
        return 1;
    }

    int restoresignal(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        lua_ref(L, 2);
        RBX::Connection* head = CollectConnections(L);
        if (!head)
            return 0;

        void* signal = head->signal;
        RuntimeState* state = RuntimeState::Get();
        for (auto it = state->signalHooks.begin(); it != state->signalHooks.end(); ++it)
        {
            void* key = it->first;
            if (it->second.signal != signal)
                continue;

            it->second.functionRef->ref = it->second.originalRef;
            state->signalHooks.erase(key);
        }

        return 0;
    }

    int getsignalarguments(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        RBX::EventHandle* handle = *static_cast<RBX::EventHandle**>(lua_touserdata(L, 1));
        RBX::EventArguments arguments = handle->descriptor->arguments;

        lua_createtable(L, 0, 0);
        int index = 0;
        for (const RBX::EventArgument& argument : arguments.list)
        {
            const std::string& typeName = *argument.type->name;
            lua_pushlstring(L, typeName.c_str(), typeName.size());
            lua_rawseti(L, -2, ++index);
        }

        return 1;
    }

    int getsignalargumentsinfo(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kSignalTag)
            luaL_typeerrorL(L, 1, "RBXSignalScript");

        RBX::EventHandle* handle = *static_cast<RBX::EventHandle**>(lua_touserdata(L, 1));
        RBX::EventArguments arguments = handle->descriptor->arguments;

        lua_createtable(L, 0, 0);
        int index = 1;
        for (const RBX::EventArgument& argument : arguments.list)
        {
            lua_createtable(L, 0, 0);

            const std::string& typeName = *argument.type->name;
            lua_pushlstring(L, typeName.c_str(), typeName.size());
            lua_setfield(L, -2, "Type");

            const std::string& name = *argument.name;
            lua_pushlstring(L, name.c_str(), name.size());
            lua_setfield(L, -2, "Name");

            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getsignalwhitelist(lua_State* L)
    {
        lua_getfield(L, LUA_GLOBALSINDEX, "game");
        lua_getfield(L, -1, "GetService");
        lua_pushvalue(L, -2);
        lua_pushstring(L, "NetworkClient");
        lua_pcall(L, 2, 1, 0);

        lua_getfield(L, LUA_GLOBALSINDEX, "cloneref");
        lua_insert(L, -2);
        lua_call(L, 1, 1);

        RBX::NetworkClient* networkClient = *static_cast<RBX::NetworkClient**>(lua_touserdata(L, -1));

        lua_createtable(L, 0, 0);
        if (networkClient && networkClient->whitelist)
        {
            RBX::WhitelistNode* head = networkClient->whitelist->head;
            int index = 1;
            for (RBX::WhitelistNode* node = head->next; node != head; node = node->next)
            {
                RBX::EventDescriptor* event = node->event;
                if (!event || !event->owner)
                    continue;

                std::string parent = *event->owner->name;
                std::string name = *event->name;

                lua_createtable(L, 0, 0);

                lua_pushstring(L, "Event");
                lua_pushlstring(L, name.c_str(), name.size());
                lua_settable(L, -3);

                lua_pushstring(L, "Parent");
                lua_pushlstring(L, parent.c_str(), parent.size());
                lua_settable(L, -3);

                lua_rawseti(L, -2, index++);
            }
        }

        return 1;
    }

    int getconnectionfunction(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);
        bool allowNonFunction = luaL_optboolean(L, 2, false);

        if (!IsLuaConnection(connection))
        {
            lua_pushnil(L);
            return 1;
        }

        RBX::ConnectionSlot* slot = ResolveSlot(connection);
        if (IsWaitingSlot(slot))
        {
            lua_pushnil(L);
            return 1;
        }

        lua_State* thread = slot->functionRef->thread;
        lua_rawgeti(thread, LUA_REGISTRYINDEX, slot->functionRef->ref);
        if (lua_isnone(thread, -1) || (!allowNonFunction && !lua_isfunction(thread, -1)))
        {
            lua_pop(thread, 1);
            lua_pushnil(L);
            return 1;
        }

        lua_xmove(thread, L, 1);
        return 1;
    }

    int getconnectionthread(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);

        if (!IsLuaConnection(connection))
        {
            lua_pushnil(L);
            return 1;
        }

        RBX::ConnectionSlot* slot = ResolveSlot(connection);
        lua_State* thread = IsWaitingSlot(slot) ? slot->waitingRef->thread : slot->functionRef->thread;
        lua_pushthread(thread);
        lua_xmove(thread, L, 1);
        return 1;
    }

    int isconnectionenabled(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);
        lua_pushboolean(L, connection->callback != reinterpret_cast<void*>(&DisabledCallback));
        return 1;
    }

    int setconnectionenabled(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kConnectionTag)
            luaL_typeerrorL(L, 1, "RBXConnectionScript");
        luaL_checktype(L, 2, LUA_TBOOLEAN);

        RBX::Connection* connection = *static_cast<RBX::Connection**>(lua_touserdata(L, 1));
        bool enabled = lua_toboolean(L, 2);

        RuntimeState* state = RuntimeState::Get();
        {
            std::lock_guard<std::mutex> lock(state->connectionMutex);
            state->connectionCallbacks.emplace(connection, connection->callback);
        }

        if (!enabled)
        {
            connection->callback = reinterpret_cast<void*>(&DisabledCallback);
            return 0;
        }

        void* original = nullptr;
        {
            std::lock_guard<std::mutex> lock(state->connectionMutex);
            auto it = state->connectionCallbacks.find(connection);
            if (it != state->connectionCallbacks.end())
                original = it->second;
        }

        if (original)
            connection->callback = original;
        return 0;
    }

    int isluaconnection(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);
        lua_pushboolean(L, IsLuaConnection(connection));
        return 1;
    }

    int iswaitingconnection(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);

        if (!IsLuaConnection(connection))
        {
            lua_pushboolean(L, false);
            return 1;
        }

        lua_pushboolean(L, IsWaitingSlot(ResolveSlot(connection)));
        return 1;
    }

    int isgamescriptconnection(lua_State* L)
    {
        RBX::Connection* connection = CheckConnection(L);

        if (!IsLuaConnection(connection))
        {
            lua_pushboolean(L, true);
            return 1;
        }

        RBX::ConnectionSlot* slot = ResolveSlot(connection);
        lua_State* thread = IsWaitingSlot(slot) ? slot->waitingRef->thread : slot->functionRef->thread;

        Security::Get();
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(thread->userdata);
        if (extraSpace && (extraSpace->capabilities & kCapabilityFlag40))
        {
            lua_pushboolean(L, false);
            return 1;
        }

        std::weak_ptr<RBX::Instance> script = extraSpace->script;
        if (script.expired())
        {
            lua_pushboolean(L, true);
            return 1;
        }

        (void)script.lock();
        lua_pushboolean(L, false);
        return 1;
    }
}
