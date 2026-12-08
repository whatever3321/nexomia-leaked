#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

#include <openssl/evp.h>
#include <xxhash.h>
#include <zstd.h>

#include "lua.h"
#include "lualib.h"
#include "lapi.h"
#include "ldo.h"
#include "lfunc.h"
#include "lgc.h"
#include "lobject.h"
#include "lstate.h"
#include "lstring.h"
#include "ltable.h"

#include "Compiler.hpp"
#include "Security.hpp"

namespace RBX
{
    struct ClassDescriptor
    {
        uint8_t pad0[0x1C0];
        uint16_t classId;
    };

    struct Instance
    {
        void* vtable;
        std::weak_ptr<Instance> self;
        ClassDescriptor* classDescriptor;
        uint8_t pad0[0x118 - 0x20];
        int32_t runContext;
    };

    struct ProtectedString
    {
        uint8_t pad0[0x18];
        std::string source;
    };

    struct ExtraSpace
    {
        uint8_t pad0[0x38];
        uint64_t capabilities;
        int32_t identity;
        uint8_t pad1[0x78 - 0x44];
        std::weak_ptr<Instance> script;
    };
}

namespace Latte
{
    namespace Objects
    {
        struct NativeObject
        {
            virtual ~NativeObject() = default;
            virtual const char* GetTypeName() const = 0;

            uint8_t type;
        };

        struct NamecallFilter;
        struct TypeFilter;
        struct InstanceTypeFilter;
        struct UserdataTypeFilter;
        struct ArgumentFilter;
        struct ArgCountFilter;
        struct CallerFilter;
        struct NotFilter;
        struct AllFilter;

        using Filter = std::variant<
            std::monostate,
            std::shared_ptr<NamecallFilter>,
            std::shared_ptr<TypeFilter>,
            std::shared_ptr<InstanceTypeFilter>,
            std::shared_ptr<UserdataTypeFilter>,
            std::shared_ptr<ArgumentFilter>,
            std::shared_ptr<ArgCountFilter>,
            std::shared_ptr<CallerFilter>,
            std::shared_ptr<NotFilter>,
            std::shared_ptr<AllFilter>>;

        struct NamecallFilter : NativeObject
        {
            NamecallFilter(std::string name);
            std::string name;
        };

        struct TypeFilter : NativeObject
        {
            TypeFilter(std::string typeName, int index);
            std::string typeName;
            int index;
        };

        struct InstanceTypeFilter : NativeObject
        {
            InstanceTypeFilter(std::string className, int index);
            std::string className;
            int index;
        };

        struct UserdataTypeFilter : NativeObject
        {
            UserdataTypeFilter(std::string typeName, int index);
            std::string typeName;
            int index;
        };

        struct ArgumentFilter : NativeObject
        {
            ArgumentFilter(int index, int ref);
            int index;
            int ref;
        };

        struct ArgCountFilter : NativeObject
        {
            ArgCountFilter(int count);
            int count;
        };

        struct CallerFilter : NativeObject
        {
            CallerFilter(bool checkCaller);
            bool checkCaller;
        };

        struct NotFilter : NativeObject
        {
            NotFilter(Filter filter);
            Filter filter;
        };

        struct AllFilter : NativeObject
        {
            AllFilter(std::vector<Filter> filters);
            std::vector<Filter> filters;
        };

        struct ProtoProxy : NativeObject
        {
            Proto* proto;
        };
    }

    using Objects::Filter;

    struct HookContext
    {
        Closure* original;
        Closure* hook;
        Filter filter;
    };

    struct OthContext
    {
        Closure* original;
        Closure* hook;
    };

    struct OthThread
    {
        lua_State* original;
        Closure* rootCallback;
    };

    struct RuntimeState
    {
        uint8_t pad0[0x120];
        std::unordered_map<Closure*, int> wrappedRefs;
        std::unordered_map<Closure*, HookContext> hookContexts;
        std::unordered_map<Closure*, Closure*> hookedOriginals;
        std::unordered_map<Closure*, Closure*> luaHooks;
        std::unordered_map<Proto*, Proto*> hookedProtos;
        uint8_t pad1[0x400 - 0x260];
        std::unordered_map<lua_State*, OthThread> othThreads;
        std::unordered_map<Closure*, OthContext> othContexts;
        uint8_t pad2[0x4C0 - 0x480];

        RuntimeState();

        inline static RuntimeState* instance = nullptr;

        static RuntimeState* Get()
        {
            if (!instance)
                instance = new RuntimeState();
            return instance;
        }
    };

    class ThreadSecurity
    {
    public:
        inline static ThreadSecurity* instance = nullptr;

        static ThreadSecurity* Get()
        {
            if (!instance)
                instance = new ThreadSecurity();
            return instance;
        }

        bool IsExecutorThread(lua_State* L) const
        {
            auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
            return extraSpace != nullptr && (extraSpace->capabilities & 0x40) != 0;
        }

        void SetIdentity(lua_State* L, int32_t identity, uint64_t capabilities) const
        {
            auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
            extraSpace->identity = identity;
            extraSpace->capabilities = capabilities;
        }
    };

    class ClosureSecurity
    {
    public:
        inline static ClosureSecurity* instance = nullptr;

        static ClosureSecurity* Get()
        {
            if (!instance)
                instance = new ClosureSecurity();
            return instance;
        }

        bool IsExecutorClosure(Closure* closure);
    };

    class ScriptManager
    {
    public:
        inline static ScriptManager* instance = nullptr;

        static ScriptManager* Get()
        {
            if (!instance)
                instance = new ScriptManager();
            return instance;
        }

        RBX::ProtectedString* GetBytecode(uint8_t kind, RBX::Instance* script);
        lua_State* GetScriptThread(lua_State* L, uint8_t kind, RBX::Instance* script);
    };

    using PushInstanceFn = void (*)(lua_State* L, std::shared_ptr<RBX::Instance> instance);
    using LuaVMLoadFn = int (*)(lua_State* L, std::string_view* bytecode, const char* chunkName, int env);

    extern PushInstanceFn pushInstance;
    extern LuaVMLoadFn luavmLoad;

    constexpr int kNativeObjectTag = 127;
    constexpr int kInstanceTag = 25;

    constexpr uint16_t kLocalScriptClassId = 0x1B3;
    constexpr uint16_t kModuleScriptClassId = 0x1B4;
    constexpr uint16_t kCoreScriptClassId = 0x1B1;
    constexpr uint16_t kScriptClassId = 0x1B2;

    bool IsNativeObject(lua_State* L, int idx, uint8_t type);
    Closure* GetClosureFromRef(const int& ref, lua_State* L);
    bool FilterMatches(Filter filter, lua_State* L, int nargs);
    void CopyProto(lua_State* L, Proto* destination, Proto* source);
    void SerializeProto(Proto* proto, std::vector<uint8_t>& buffer);

    template <typename T, typename... Args>
    void CreateNativeObject(lua_State* L, Args... args);

    struct FilterPusher
    {
        lua_State* L;

        template <typename T>
        void operator()(const T& object) const;
    };

    int NewCClosureHandler(lua_State* L);
    int NewCClosureContinuation(lua_State* L, int status);
    int OthStub(lua_State* L);
    int sub_180336950(lua_State* L, int status);

    extern "C" char* sub_18008C090(const char* bytecode, size_t size);
    extern "C" void sub_18008C160(char* source);

    int HookProxy(lua_State* L);

    template <typename T>
    static std::shared_ptr<T> GetNativeObject(lua_State* L, int idx)
    {
        return *static_cast<std::shared_ptr<T>*>(lua_touserdata(L, idx));
    }

    static Proto* GetProtoProxy(lua_State* L, int idx)
    {
        auto* object = static_cast<std::shared_ptr<Objects::NativeObject>*>(lua_touserdata(L, idx))->get();
        return static_cast<Objects::ProtoProxy*>(object)->proto;
    }

    static RBX::Instance* GetInstance(lua_State* L, int idx)
    {
        return static_cast<std::shared_ptr<RBX::Instance>*>(lua_touserdata(L, idx))->get();
    }

    static void PushClosure(lua_State* L, Closure* closure)
    {
        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        setclvalue(L, L->top, closure);
        incr_top(L);
    }

    static Closure* CloneClosure(lua_State* L, Closure* closure)
    {
        if (closure->isC)
        {
            Closure* clone = luaF_newCclosure(L, closure->nupvalues, closure->env);
            clone->c.f = closure->c.f;
            clone->c.cont = closure->c.cont;
            clone->c.debugname = closure->c.debugname;
            for (int i = 0; i < closure->nupvalues; ++i)
                setobj2n(L, &clone->c.upvals[i], &closure->c.upvals[i]);
            return clone;
        }

        Closure* clone = luaF_newLclosure(L, closure->nupvalues, closure->env, closure->l.p);
        for (int i = 0; i < closure->nupvalues; ++i)
            setobj2n(L, &clone->l.uprefs[i], &closure->l.uprefs[i]);
        return clone;
    }

    static Closure* CloneFunction(lua_State* L, Closure* closure)
    {
        RuntimeState* runtime = RuntimeState::Get();

        if (closure->isC && closure->c.f == HookProxy)
        {
            PushClosure(L, CloneClosure(L, closure));
            lua_ref(L, -1);
            Closure* clone = clvalue(L->top - 1);

            auto it = runtime->hookContexts.find(closure);
            if (it == runtime->hookContexts.end())
                luaL_error(L, "Failed to get hookingcontext.");

            HookContext context = it->second;
            runtime->hookContexts[clone] = context;
            return clone;
        }

        if (closure->isC && closure->c.f == OthStub)
        {
            PushClosure(L, CloneClosure(L, closure));
            lua_ref(L, -1);
            Closure* clone = clvalue(L->top - 1);

            auto it = runtime->othContexts.find(closure);
            if (it == runtime->othContexts.end())
                luaL_error(L, "Failed to get othhookingcontext.");

            runtime->wrappedRefs[clone] = lua_ref(L, 1);
            runtime->othContexts[clone] = it->second;
            return clone;
        }

        if (closure->isC && closure->c.f == NewCClosureHandler)
        {
            PushClosure(L, CloneClosure(L, closure));
            lua_ref(L, -1);
            Closure* clone = clvalue(L->top - 1);

            runtime->wrappedRefs[clone] = lua_ref(L, 1);
            return clone;
        }

        PushClosure(L, CloneClosure(L, closure));
        lua_ref(L, -1);
        return clvalue(L->top - 1);
    }

    static uint8_t GetScriptKind(lua_State* L, RBX::Instance* script)
    {
        switch (script->classDescriptor->classId)
        {
        case kLocalScriptClassId:
            return 0;
        case kModuleScriptClassId:
            return 1;
        case kCoreScriptClassId:
            return 2;
        default:
            if (script->classDescriptor->classId != kScriptClassId || script->runContext != 2)
                luaL_argerror(L, 1, "Invalid Script Type");
            return 3;
        }
    }

    static std::string DecompressBytecode(const std::string& compressed)
    {
        std::string data = compressed;

        uint8_t key[4];
        std::memcpy(key, data.data(), sizeof(key));
        for (int i = 0; i < 4; ++i)
            key[i] = static_cast<uint8_t>((key[i] ^ "RSB1"[i]) - 41 * i);

        for (size_t i = 0; i < data.size(); ++i)
            data[i] ^= static_cast<char>(key[i & 3] + 41 * i);

        XXH32(data.data(), data.size(), 42);

        uint32_t size = *reinterpret_cast<const uint32_t*>(data.data() + 4);
        std::vector<char> buffer(size);
        ZSTD_decompress(buffer.data(), size, data.data() + 8, data.size() - 8);

        return std::string(buffer.data(), size);
    }

    static std::string LoadScriptBytecode(uint8_t kind, RBX::ProtectedString* protectedString)
    {
        std::string bytecode;
        if (kind == 2)
            bytecode = protectedString->source.substr(8);
        else
            bytecode = DecompressBytecode(protectedString->source);
        return bytecode;
    }

    static std::string Sha384Hex(const std::string& data)
    {
        std::string digest;
        digest.resize(64);

        unsigned int length = 0;
        if (EVP_Digest(data.data(), data.size(), reinterpret_cast<unsigned char*>(digest.data()), &length, EVP_sha384(), nullptr) != 1)
            return std::string();

        digest.resize(length);

        std::string hex;
        hex.resize(2 * length);
        for (size_t i = 0; i < length; ++i)
        {
            uint8_t byte = static_cast<uint8_t>(digest[i]);
            hex[2 * i] = "0123456789abcdef"[byte >> 4];
            hex[2 * i + 1] = "0123456789abcdef"[byte & 0xF];
        }
        return hex;
    }

    int AllFilter_new(lua_State* L)
    {
        using namespace Objects;

        std::vector<Filter> filters;

        if (!lua_isnoneornil(L, 1))
        {
            luaL_checktype(L, 1, LUA_TTABLE);

            int count = lua_objlen(L, 1);
            filters.reserve(count);

            for (int i = 1; i <= count; ++i)
            {
                lua_rawgeti(L, 1, i);

                if (lua_userdatatag(L, -1) != kNativeObjectTag)
                    luaL_argerror(L, 1, "excepted native object");

                NativeObject* object = static_cast<std::shared_ptr<NativeObject>*>(lua_touserdata(L, -1))->get();

                if (object->type == 12)
                    filters.emplace_back(GetNativeObject<NamecallFilter>(L, -1));
                else if (object->type == 11)
                    filters.emplace_back(GetNativeObject<TypeFilter>(L, -1));
                else if (object->type == 13)
                    filters.emplace_back(GetNativeObject<InstanceTypeFilter>(L, -1));
                else if (object->type == 14)
                    filters.emplace_back(GetNativeObject<UserdataTypeFilter>(L, -1));
                else if (object->type == 15)
                    filters.emplace_back(GetNativeObject<ArgumentFilter>(L, -1));
                else if (IsNativeObject(L, -1, 16))
                    filters.emplace_back(GetNativeObject<ArgCountFilter>(L, -1));
                else if (IsNativeObject(L, -1, 17))
                    filters.emplace_back(GetNativeObject<CallerFilter>(L, -1));
                else if (IsNativeObject(L, -1, 8))
                    filters.emplace_back(GetNativeObject<NotFilter>(L, -1));
                else if (IsNativeObject(L, -1, 10))
                    filters.emplace_back(GetNativeObject<AllFilter>(L, -1));
                else
                    luaL_argerror(L, 1, "unsupported filter type.");

                lua_pop(L, 1);
            }
        }

        CreateNativeObject<AllFilter>(L, std::vector<Filter>(filters));
        return 1;
    }

    int ArgCountFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        CreateNativeObject<Objects::ArgCountFilter>(L, static_cast<int>(lua_tointeger(L, 1)));
        return 1;
    }

    int ArgumentFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checkany(L, 2);

        int index = static_cast<int>(lua_tointeger(L, 1));
        int ref = lua_ref(L, 2);
        CreateNativeObject<Objects::ArgumentFilter>(L, index, ref);
        return 1;
    }

    int CallerFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TBOOLEAN);
        CreateNativeObject<Objects::CallerFilter>(L, lua_toboolean(L, 1) != 0);
        return 1;
    }

    int InstanceTypeFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checktype(L, 2, LUA_TSTRING);

        size_t length = 0;
        const char* className = lua_tolstring(L, 2, &length);
        CreateNativeObject<Objects::InstanceTypeFilter>(L, std::string(className, length), static_cast<int>(lua_tointeger(L, 1)));
        return 1;
    }

    int NamecallFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TSTRING);

        size_t length = 0;
        const char* name = lua_tolstring(L, 1, &length);
        CreateNativeObject<Objects::NamecallFilter>(L, std::string(name, length));
        return 1;
    }

    int NotFilter_new(lua_State* L)
    {
        using namespace Objects;

        if (lua_userdatatag(L, 1) != kNativeObjectTag)
            luaL_argerror(L, 1, "excepted a native object");

        Filter filter;
        if (IsNativeObject(L, 1, 12))
            filter = GetNativeObject<NamecallFilter>(L, 1);
        else if (IsNativeObject(L, 1, 11))
            filter = GetNativeObject<TypeFilter>(L, 1);
        else if (IsNativeObject(L, 1, 13))
            filter = GetNativeObject<InstanceTypeFilter>(L, 1);
        else if (IsNativeObject(L, 1, 8))
            filter = GetNativeObject<NotFilter>(L, 1);
        else if (IsNativeObject(L, 1, 14))
            filter = GetNativeObject<UserdataTypeFilter>(L, 1);
        else if (IsNativeObject(L, 1, 15))
            filter = GetNativeObject<ArgumentFilter>(L, 1);
        else if (IsNativeObject(L, 1, 16))
            filter = GetNativeObject<ArgCountFilter>(L, 1);
        else if (IsNativeObject(L, 1, 17))
            filter = GetNativeObject<CallerFilter>(L, 1);
        else
            luaL_argerror(L, 1, "unsupported filter type");

        CreateNativeObject<NotFilter>(L, filter);
        return 1;
    }

    int TypeFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checktype(L, 2, LUA_TSTRING);

        size_t length = 0;
        const char* typeName = lua_tolstring(L, 2, &length);
        CreateNativeObject<Objects::TypeFilter>(L, std::string(typeName, length), static_cast<int>(lua_tointeger(L, 1)));
        return 1;
    }

    int UserdataTypeFilter_new(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checktype(L, 2, LUA_TSTRING);

        size_t length = 0;
        const char* typeName = lua_tolstring(L, 2, &length);
        CreateNativeObject<Objects::UserdataTypeFilter>(L, std::string(typeName, length), static_cast<int>(lua_tointeger(L, 1)));
        return 1;
    }

    int checkcaller(lua_State* L)
    {
        lua_pushboolean(L, ThreadSecurity::Get()->IsExecutorThread(L));
        return 1;
    }

    int checkcallstack(lua_State* L)
    {
        unsigned int level = 2;
        if (!lua_isnoneornil(L, 1))
        {
            level = static_cast<unsigned int>(luaL_checkinteger(L, 1));
            if (static_cast<int>(level) < 1)
                luaL_argerror(L, 1, "Level can't be negative or 0");
        }

        std::unordered_map<lua_State*, OthThread> othThreads = RuntimeState::Get()->othThreads;
        auto it = othThreads.find(L);
        lua_State* thread = it != othThreads.end() ? it->second.original : L;

        if (!ThreadSecurity::Get()->IsExecutorThread(thread))
        {
            lua_pushboolean(L, false);
            return 1;
        }

        unsigned int depth = static_cast<unsigned int>(thread->ci - thread->base_ci);
        for (; level < depth; ++level)
        {
            CallInfo* ci = thread->ci - level;
            if (ci < thread->base_ci || ci->func == nullptr || !ttisfunction(ci->func) || clvalue(ci->func) == nullptr
                || !ClosureSecurity::Get()->IsExecutorClosure(clvalue(ci->func)))
            {
                lua_pushboolean(L, false);
                return 1;
            }
        }

        lua_pushboolean(L, true);
        return 1;
    }

    int checkclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);
        lua_pushboolean(L, ClosureSecurity::Get()->IsExecutorClosure(clvalue(luaA_toobject(L, 1))));
        return 1;
    }

    int checkthread(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTHREAD);
        lua_State* thread = lua_tothread(L, 1);
        lua_pushboolean(L, ThreadSecurity::Get()->IsExecutorThread(thread));
        return 1;
    }

    int clonefunction(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        if (closure->c.f == HookProxy)
        {
            PushClosure(L, CloneClosure(L, closure));
            lua_ref(L, -1);
            Closure* clone = clvalue(L->top - 1);

            auto it = runtime->hookContexts.find(closure);
            if (it == runtime->hookContexts.end())
                luaL_error(L, "Failed to get hookingcontext.");

            HookContext context = it->second;
            runtime->hookContexts[clone] = context;
            return 1;
        }

        if (closure->c.f == OthStub)
        {
            PushClosure(L, CloneClosure(L, closure));
            lua_ref(L, -1);
            Closure* clone = clvalue(L->top - 1);

            auto it = runtime->othContexts.find(closure);
            if (it == runtime->othContexts.end())
                luaL_error(L, "Failed to get othhookingcontext.");

            runtime->wrappedRefs[clone] = lua_ref(L, 1);
            runtime->othContexts[clone] = it->second;
            return 1;
        }

        if (!closure->isC || closure->c.f != NewCClosureHandler)
        {
            PushClosure(L, CloneClosure(L, closure));
            return 1;
        }

        PushClosure(L, CloneClosure(L, closure));
        lua_ref(L, -1);

        auto it = runtime->wrappedRefs.find(closure);
        if (it == runtime->wrappedRefs.end())
            luaL_error(L, "Failed to get original wrapped.");

        PushClosure(L, GetClosureFromRef(it->second, L));
        PushClosure(L, CloneClosure(L, clvalue(L->top - 1)));
        lua_remove(L, -2);

        Closure* clone = clvalue(L->top - 2);
        runtime->wrappedRefs[clone] = lua_ref(L, -1);
        lua_pop(L, 1);
        return 1;
    }

    int comparefunctions(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);
        luaL_checktype(L, 2, LUA_TFUNCTION);

        Closure* first = clvalue(luaA_toobject(L, 1));
        Closure* second = clvalue(luaA_toobject(L, 2));

        if (!first->isC)
            lua_pushboolean(L, first->l.p == second->l.p);
        else if (second->isC)
            lua_pushboolean(L, first == second);
        else
            lua_pushboolean(L, false);

        return 1;
    }

    int dumpbytecode(lua_State* L)
    {
        if (lua_userdatatag(L, 1) == kInstanceTag)
        {
            RBX::Instance* script = GetInstance(L, 1);
            ScriptManager* scriptManager = ScriptManager::Get();

            uint8_t kind = GetScriptKind(L, script);
            RBX::ProtectedString* protectedString = scriptManager->GetBytecode(kind, script);
            if (protectedString == nullptr)
            {
                lua_pushnil(L);
                return 1;
            }

            std::string bytecode = LoadScriptBytecode(kind, protectedString);
            lua_pushlstring(L, bytecode.data(), bytecode.size());
        }
        else if (lua_isfunction(L, 1))
        {
            Closure* closure = clvalue(luaA_toobject(L, 1));
            if (closure == nullptr || closure->isC)
                luaL_argerror(L, 1, "expected a Luau closure");

            Proto* proto = closure->l.p;
            if (proto != nullptr && proto->code != nullptr)
            {
                lua_pushlstring(L, reinterpret_cast<const char*>(proto->code), 4 * proto->sizecode);
                return 1;
            }

            lua_pushnil(L);
            return 1;
        }

        luaL_error(L, "function or script excepted");
    }

    int dumpstring(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind = GetScriptKind(L, script);
        RBX::ProtectedString* protectedString = scriptManager->GetBytecode(kind, script);
        if (protectedString != nullptr)
        {
            std::string bytecode = LoadScriptBytecode(kind, protectedString);
            lua_pushlstring(L, bytecode.data(), bytecode.size());
        }
        else
        {
            lua_pushnil(L);
        }

        return 1;
    }

    int getcallingscript(lua_State* L)
    {
        std::unordered_map<lua_State*, OthThread> othThreads = RuntimeState::Get()->othThreads;
        auto it = othThreads.find(L);
        lua_State* thread = it != othThreads.end() ? it->second.original : L;

        std::weak_ptr<RBX::Instance> script = static_cast<RBX::ExtraSpace*>(thread->userdata)->script;
        if (!script.expired())
            pushInstance(L, script.lock());
        else
            lua_pushnil(L);

        return 1;
    }

    int getfilter(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        if (closure->isC)
        {
            auto it = runtime->hookContexts.find(closure);
            if (it == runtime->hookContexts.end())
                luaL_error(L, "Closure is not hooked.");

            HookContext context = it->second;
            Filter filter = context.filter;
            if (filter.index() != 0)
                std::visit(FilterPusher{ L }, filter);
            else
                lua_pushnil(L);

            return 1;
        }

        auto hook = runtime->luaHooks.find(closure);
        if (hook == runtime->luaHooks.end())
            luaL_error(L, "Closure is not hooked.");

        auto it = runtime->hookContexts.find(hook->second);
        if (it == runtime->hookContexts.end())
            luaL_error(L, "Failed to get closure context.");

        HookContext context = it->second;
        Filter filter = context.filter;
        if (filter.index() != 0)
            std::visit(FilterPusher{ L }, filter);
        else
            lua_pushnil(L);

        return 1;
    }

    int getfunctionbytecode(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        if (closure == nullptr || closure->isC)
            luaL_argerror(L, 1, "expected a Luau closure");

        TString* source = closure->l.p->source;
        lua_pushlstring(L, getstr(source), source->len);
        return 1;
    }

    int getfunctionhash(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        if (closure->isC)
            luaL_argerror(L, 1, "Expected Luau Closure");

        std::vector<uint8_t> buffer;
        Proto* proto = closure->l.p;

        buffer.push_back(reinterpret_cast<uint8_t*>(proto)[4]);
        buffer.push_back(reinterpret_cast<uint8_t*>(proto)[5]);

        for (int i = 0; i < proto->sizek; ++i)
        {
            TValue* constant = &proto->k[i];
            switch (ttype(constant))
            {
            case LUA_TNIL:
                buffer.push_back(0);
                break;
            case LUA_TBOOLEAN:
                buffer.push_back(bvalue(constant) != 0);
                break;
            case LUA_TNUMBER:
            {
                const uint8_t* bytes = reinterpret_cast<const uint8_t*>(constant);
                buffer.insert(buffer.end(), bytes, bytes + 8);
                break;
            }
            case LUA_TVECTOR:
            {
                const uint8_t* bytes = reinterpret_cast<const uint8_t*>(constant);
                buffer.insert(buffer.end(), bytes, bytes + 12);
                const uint8_t* extra = reinterpret_cast<const uint8_t*>(&constant->extra);
                buffer.insert(buffer.end(), extra, extra + 4);
                break;
            }
            case LUA_TSTRING:
            {
                TString* string = tsvalue(constant);
                const uint8_t* bytes = reinterpret_cast<const uint8_t*>(getstr(string));
                buffer.insert(buffer.end(), bytes, bytes + string->len);
                break;
            }
            case LUA_TTABLE:
            {
                LuaTable* table = hvalue(constant);
                if (table->node != dummynode)
                {
                    for (int n = 0; n < sizenode(table); ++n)
                    {
                        LuaNode* node = &table->node[n];
                        if (ttype(gkey(node)) == LUA_TSTRING)
                        {
                            TString* key = tsvalue(gkey(node));
                            const uint8_t* bytes = reinterpret_cast<const uint8_t*>(getstr(key));
                            buffer.insert(buffer.end(), bytes, bytes + key->len);
                        }
                    }
                }
                break;
            }
            case LUA_TFUNCTION:
            {
                Closure* function = clvalue(constant);
                if (function->isC)
                    buffer.push_back('C');
                else
                    SerializeProto(function->l.p, buffer);
                break;
            }
            default:
                break;
            }
        }

        for (int i = 0; i < proto->sizep; ++i)
            SerializeProto(proto->p[i], buffer);

        const uint8_t* code = reinterpret_cast<const uint8_t*>(proto->code);
        buffer.insert(buffer.end(), code, code + 4 * proto->sizecode);

        std::string data(buffer.begin(), buffer.end());
        std::string hash = Sha384Hex(data);
        lua_pushlstring(L, hash.data(), hash.size());
        return 1;
    }

    int getmenv(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind = GetScriptKind(L, script);
        lua_State* thread = scriptManager->GetScriptThread(L, kind, script);
        if (thread == nullptr)
        {
            lua_pushnil(L);
            return 1;
        }

        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        lua_rawcheckstack(thread, 1);
        luaC_threadbarrier(thread);
        lua_pushvalue(thread, LUA_GLOBALSINDEX);
        lua_xmove(thread, L, 1);
        return 1;
    }

    int getscriptclosure(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind;
        uint16_t classId = script->classDescriptor->classId;
        if (classId == kLocalScriptClassId)
        {
            kind = 0;
        }
        else if (classId == kModuleScriptClassId)
        {
            kind = 1;
        }
        else
        {
            if (classId == kCoreScriptClassId || classId != kScriptClassId || script->runContext != 2)
                luaL_argerror(L, 1, "Invalid Script Type");
            kind = 3;
        }

        RBX::ProtectedString* protectedString = scriptManager->GetBytecode(kind, script);
        if (protectedString == nullptr)
        {
            lua_pushnil(L);
            return 1;
        }

        std::string bytecode = protectedString->source;
        if (bytecode.size() == 0)
        {
            lua_pushnil(L);
            return 1;
        }

        std::string_view bytecodeView(bytecode.data(), bytecode.size());

        lua_State* thread = lua_newthread(L);
        luaL_sandboxthread(thread);
        ThreadSecurity::Get()->SetIdentity(thread, 2, 0x3FFFFFFFFFFF00);

        lua_State* scriptThread = ScriptManager::Get()->GetScriptThread(L, kind, script);
        bool hasEnvironment = false;
        if (scriptThread != nullptr)
        {
            lua_pushvalue(scriptThread, LUA_GLOBALSINDEX);
            lua_xmove(scriptThread, thread, 1);
            hasEnvironment = lua_istable(thread, -1);
        }

        if (!hasEnvironment)
        {
            lua_pop(L, 1);
            lua_pushvalue(L, 1);
            lua_xmove(L, thread, 1);
            lua_setfield(thread, LUA_GLOBALSINDEX, "script");
            lua_getfield(L, LUA_GLOBALSINDEX, "require");
            lua_xmove(L, thread, 1);
            lua_setfield(thread, LUA_GLOBALSINDEX, "require");
        }

        if (luavmLoad(thread, &bytecodeView, "=", 0) == 0 && lua_isfunction(thread, -1))
        {
            Closure* closure = clvalue(luaA_toobject(thread, -1));
            if (lua_istable(thread, -2))
            {
                closure->env = hvalue(luaA_toobject(thread, -2));
                lua_remove(thread, -2);
            }

            Security::Get()->ElevateProto(closure->l.p);
            lua_xmove(thread, L, 1);
            return 1;
        }

        if (lua_isstring(thread, -1))
        {
            const char* error = lua_tostring(thread, -1);
            lua_settop(thread, 0);
            lua_pushstring(L, error);
            return 1;
        }

        lua_pushnil(L);
        return 1;
    }

    int getscriptfromstate(lua_State* L)
    {
        lua_State* thread = L;
        if (lua_isthread(L, 1))
            thread = thvalue(luaA_toobject(L, 1));

        std::weak_ptr<RBX::Instance> script = static_cast<RBX::ExtraSpace*>(thread->userdata)->script;
        if (!script.expired())
            pushInstance(L, script.lock());
        else
            lua_pushnil(L);

        return 1;
    }

    int getscripthash(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind = GetScriptKind(L, script);
        RBX::ProtectedString* protectedString = scriptManager->GetBytecode(kind, script);
        if (protectedString == nullptr)
        {
            lua_pushnil(L);
            return 1;
        }

        std::string bytecode = LoadScriptBytecode(kind, protectedString);
        if (bytecode.size() != 0)
        {
            std::string hash = Sha384Hex(bytecode);
            lua_pushlstring(L, hash.data(), hash.size());
        }
        else
        {
            lua_pushnil(L);
        }

        return 1;
    }

    int getscriptthread(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind = GetScriptKind(L, script);
        lua_State* thread = scriptManager->GetScriptThread(L, kind, script);
        if (thread == nullptr)
        {
            lua_pushnil(L);
            return 1;
        }

        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        lua_rawcheckstack(thread, 1);
        luaC_threadbarrier(thread);
        lua_pushthread(thread);
        lua_xmove(thread, L, 1);
        return 1;
    }

    int hookfunc(lua_State* L)
    {
        using namespace Objects;

        luaL_checktype(L, 1, LUA_TFUNCTION);
        luaL_checktype(L, 2, LUA_TFUNCTION);

        Closure* target = clvalue(luaA_toobject(L, 1));
        Closure* hook = clvalue(luaA_toobject(L, 2));

        lua_ref(L, 1);
        lua_ref(L, 2);

        RuntimeState* runtime = RuntimeState::Get();

        Filter filter;
        if (IsNativeObject(L, 3, 8))
            filter = GetNativeObject<NotFilter>(L, 3);
        else if (IsNativeObject(L, 3, 10))
            filter = GetNativeObject<AllFilter>(L, 3);
        else if (IsNativeObject(L, 3, 12))
            filter = GetNativeObject<NamecallFilter>(L, 3);
        else if (IsNativeObject(L, 3, 11))
            filter = GetNativeObject<TypeFilter>(L, 3);
        else if (IsNativeObject(L, 3, 13))
            filter = GetNativeObject<InstanceTypeFilter>(L, 3);
        else if (IsNativeObject(L, 3, 14))
            filter = GetNativeObject<UserdataTypeFilter>(L, 3);
        else if (IsNativeObject(L, 3, 15))
            filter = GetNativeObject<ArgumentFilter>(L, 3);
        else if (IsNativeObject(L, 3, 16))
            filter = GetNativeObject<ArgCountFilter>(L, 3);
        else if (IsNativeObject(L, 3, 17))
            filter = GetNativeObject<CallerFilter>(L, 3);

        Closure* original = CloneFunction(L, target);
        lua_pop(L, 1);

        runtime->hookedOriginals.emplace(target, original);

        if (target->isC)
        {
            if (target->c.f == NewCClosureHandler)
                runtime->wrappedRefs[original] = runtime->wrappedRefs[target];

            if (target->c.f == HookProxy)
                runtime->hookContexts[original] = runtime->hookContexts[target];

            runtime->hookContexts[target] = HookContext{ original, hook, filter };

            target->c.f = HookProxy;
            target->c.cont = NewCClosureContinuation;

            PushClosure(L, original);
            return 1;
        }

        lua_pushcclosurek(L, HookProxy, nullptr, 0, NewCClosureContinuation);
        lua_ref(L, -1);
        Closure* proxy = clvalue(L->top - 1);

        static const std::string bytecode = Compiler::Get()->Compile("return NewLuaClosure(...)");

        lua_createtable(L, 0, 0);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, LUA_GLOBALSINDEX);
        lua_setfield(L, -2, "__index");
        lua_setreadonly(L, hvalue(L->top - 1), true);
        lua_setmetatable(L, -2);

        PushClosure(L, proxy);
        lua_setfield(L, -2, "NewLuaClosure");

        luau_load(L, "=UndetectedBoii", bytecode.data(), bytecode.size(), -1);
        Closure* loaded = clvalue(L->top - 1);
        lua_ref(L, -1);
        lua_pop(L, 1);

        Proto* proto = loaded->l.p;
        if (!proxy->isC)
        {
            Proto* source = proxy->l.p;
            proto->linedefined = source->linedefined;

            if (proto->source != source->source)
                proto->source = source->source;
            luaC_objbarrier(L, proto, proto->source);

            if (proto->debugname != source->debugname)
            {
                proto->debugname = source->debugname;
                luaC_objbarrier(L, proto, proto->debugname);
            }
        }

        Security::Get()->ElevateProto(proto);

        runtime->hookContexts[proxy] = HookContext{ original, hook, filter };
        runtime->luaHooks[target] = proxy;

        Proto* targetProto = target->l.p;
        proto->source = targetProto->source;
        luaC_objbarrier(L, proto, proto->source);
        proto->debugname = targetProto->debugname;
        luaC_objbarrier(L, proto, proto->debugname);
        proto->linedefined = targetProto->linedefined;

        target->env = loaded->env;
        luaC_objbarrier(L, target, target->env);
        target->stacksize = loaded->stacksize;
        target->preload = loaded->preload;
        target->nupvalues = loaded->nupvalues;
        for (int i = 0; i < loaded->nupvalues; ++i)
            setobj(L, &target->l.uprefs[i], &loaded->l.uprefs[i]);
        target->l.p = proto;

        PushClosure(L, original);
        return 1;
    }

    int hookmetamethod(lua_State* L)
    {
        luaL_checkany(L, 1);
        luaL_checktype(L, 2, LUA_TSTRING);
        luaL_checktype(L, 3, LUA_TFUNCTION);

        const char* name = lua_tostring(L, 2);
        if (!luaL_getmetafield(L, 1, name))
            luaL_argerror(L, 2, "metamethod does not exist");

        if (!lua_isfunction(L, -1))
            luaL_argerror(L, 2, "metamethod is not a function");

        lua_pushcclosurek(L, hookfunc, nullptr, 0, nullptr);
        lua_pushvalue(L, -2);
        lua_remove(L, -3);
        lua_pushvalue(L, 3);

        if (lua_userdatatag(L, 4) == kNativeObjectTag)
        {
            lua_pushvalue(L, 4);
            lua_call(L, 3, 1);
        }
        else
        {
            lua_call(L, 2, 1);
        }

        return 1;
    }

    int hookproto(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TFUNCTION);

        RuntimeState* runtime = RuntimeState::Get();

        Proto* proto = GetProtoProxy(L, 1);
        Closure* closure = clvalue(luaA_toobject(L, 2));
        if (closure->isC)
            luaL_error(L, "Invalid closure type provided for hooking.");

        if (runtime->hookedProtos.contains(proto))
            luaL_error(L, "protos cant be hooked twice.");

        Proto* replacement = closure->l.p;
        Proto* backup = luaF_newproto(L);
        CopyProto(L, backup, proto);
        CopyProto(L, proto, replacement);

        runtime->hookedProtos.emplace(proto, backup);
        return 0;
    }

    int iscclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);
        lua_pushboolean(L, clvalue(luaA_toobject(L, 1))->isC != 0);
        return 1;
    }

    int isfunctionhooked(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        lua_pushboolean(L, runtime->hookedOriginals.find(closure) != runtime->hookedOriginals.end() || closure->c.f == OthStub);
        return 1;
    }

    int islclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);
        lua_pushboolean(L, clvalue(luaA_toobject(L, 1))->isC == 0);
        return 1;
    }

    int isnewcclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        lua_pushboolean(L, runtime->wrappedRefs.find(closure) != runtime->wrappedRefs.end());
        return 1;
    }

    int isprotohooked(lua_State* L)
    {
        Proto* proto = GetProtoProxy(L, 1);
        lua_pushboolean(L, RuntimeState::Get()->hookedProtos.contains(proto));
        return 1;
    }

    int loadcode(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TSTRING);
        const char* chunkName = luaL_optstring(L, 2, "=UndetectedBoii");

        Compiler* compiler = Compiler::Get();
        const char* source = luaL_checkstring(L, 1);
        std::string bytecode = compiler->Compile(std::string(source));

        if (luau_load(L, chunkName, bytecode.data(), bytecode.size(), 0) != 0)
        {
            lua_pushnil(L);
            lua_insert(L, -2);
            return 2;
        }

        Closure* closure = clvalue(luaA_toobject(L, -1));
        if (closure->l.p != nullptr)
            Security::Get()->ElevateProto(closure->l.p);

        return 1;
    }

    int newcclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        const char* name = nullptr;
        if (lua_isstring(L, 2))
            name = lua_tostring(L, 2);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        if (!closure->isC)
        {
            lua_pushcclosurek(L, NewCClosureHandler, name, 0, NewCClosureContinuation);
            lua_ref(L, -1);
            Closure* wrapper = clvalue(L->top - 1);
            runtime->wrappedRefs[wrapper] = lua_ref(L, 1);
            return 1;
        }

        CloneFunction(L, closure);
        return 1;
    }

    int newlclosure(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        const char* name = nullptr;
        if (lua_isstring(L, 2))
            name = lua_tostring(L, 2);

        Closure* closure = clvalue(luaA_toobject(L, 1));

        static const std::string bytecode = Compiler::Get()->Compile("return NewLuaClosure(...)");

        lua_createtable(L, 0, 0);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, LUA_GLOBALSINDEX);
        lua_setfield(L, -2, "__index");
        lua_setreadonly(L, hvalue(L->top - 1), true);
        lua_setmetatable(L, -2);

        PushClosure(L, closure);
        lua_setfield(L, -2, "NewLuaClosure");

        luau_load(L, "=UndetectedBoii", bytecode.data(), bytecode.size(), -1);
        Closure* loaded = clvalue(L->top - 1);
        lua_ref(L, -1);
        lua_pop(L, 1);

        Proto* proto = loaded->l.p;
        if (!closure->isC)
        {
            Proto* source = closure->l.p;
            proto->linedefined = source->linedefined;

            if (proto->source != source->source)
                proto->source = source->source;
            luaC_objbarrier(L, proto, proto->source);

            if (proto->debugname != source->debugname)
            {
                proto->debugname = name != nullptr ? luaS_new(L, name) : source->debugname;
                luaC_objbarrier(L, proto, proto->debugname);
            }
        }

        Security::Get()->ElevateProto(proto);

        PushClosure(L, loaded);
        return 1;
    }

    int oth_getoriginalthread(lua_State* L)
    {
        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->othThreads.find(L);
        if (it == runtime->othThreads.end())
        {
            lua_pushnil(L);
            return 1;
        }

        lua_State* original = it->second.original;
        lua_rawcheckstack(original, 1);
        luaC_threadbarrier(original);
        lua_rawcheckstack(L, 1);
        luaC_threadbarrier(L);
        lua_pushthread(original);
        lua_xmove(original, L, 1);
        return 1;
    }

    int oth_getrootcallback(lua_State* L)
    {
        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->othThreads.find(L);
        if (it == runtime->othThreads.end())
        {
            lua_pushnil(L);
            return 1;
        }

        PushClosure(L, it->second.rootCallback);
        return 1;
    }

    int oth_hook(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);
        luaL_checktype(L, 2, LUA_TFUNCTION);

        Closure* target = clvalue(luaA_toobject(L, 1));
        if (!target->isC)
            luaL_error(L, "Expected C closure");

        if (clvalue(luaA_toobject(L, 2))->isC)
            luaL_error(L, "Expected Luau closure");

        lua_ref(L, 1);
        lua_ref(L, 2);

        RuntimeState* runtime = RuntimeState::Get();

        Closure* original = CloneFunction(L, target);
        lua_pop(L, 1);

        lua_pushcclosurek(L, NewCClosureHandler, nullptr, 0, NewCClosureContinuation);
        lua_ref(L, -1);
        Closure* wrapper = clvalue(L->top - 1);
        runtime->wrappedRefs[wrapper] = lua_ref(L, 2);
        wrapper->c.cont = sub_180336950;
        lua_pop(L, 1);

        OthContext context{ original, wrapper };

        if (target->c.f == NewCClosureHandler)
            runtime->wrappedRefs[original] = runtime->wrappedRefs[target];

        if (target->c.f == HookProxy)
            runtime->hookContexts[original] = runtime->hookContexts[target];

        if (target->c.f == OthStub)
            runtime->othContexts[original] = runtime->othContexts[target];

        auto it = runtime->wrappedRefs.find(wrapper);
        if (it != runtime->wrappedRefs.end())
        {
            target->c.f = OthStub;
            runtime->wrappedRefs[target] = it->second;
        }

        runtime->othContexts[target] = context;

        PushClosure(L, original);
        return 1;
    }

    int oth_ishookthread(lua_State* L)
    {
        RuntimeState* runtime = RuntimeState::Get();
        lua_pushboolean(L, runtime->othThreads.find(L) != runtime->othThreads.end());
        return 1;
    }

    int oth_unhook(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        if (!closure->isC)
        {
            lua_pushboolean(L, false);
            return 1;
        }

        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->othContexts.find(closure);
        if (it == runtime->othContexts.end())
        {
            lua_pushboolean(L, false);
            return 1;
        }

        Closure* original = it->second.original;
        closure->c.f = original->c.f;
        closure->c.cont = original->c.cont;

        if (closure->c.f == NewCClosureHandler)
        {
            auto wrapped = runtime->wrappedRefs.find(original);
            if (wrapped == runtime->wrappedRefs.end())
            {
                lua_pushboolean(L, false);
                return 1;
            }

            runtime->wrappedRefs[closure] = wrapped->second;
        }

        if (closure->c.f == HookProxy)
        {
            auto wrapped = runtime->wrappedRefs.find(original);
            if (wrapped == runtime->wrappedRefs.end())
            {
                lua_pushboolean(L, false);
                return 1;
            }

            runtime->wrappedRefs[closure] = wrapped->second;
        }

        if (closure->c.f == OthStub)
        {
            auto wrapped = runtime->wrappedRefs.find(original);
            if (wrapped == runtime->wrappedRefs.end())
            {
                lua_pushboolean(L, false);
                return 1;
            }

            runtime->othContexts[closure] = runtime->othContexts[original];
            runtime->wrappedRefs[closure] = wrapped->second;
        }

        lua_pushboolean(L, true);
        return 1;
    }

    int restorefunc(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TFUNCTION);

        Closure* closure = clvalue(luaA_toobject(L, 1));
        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->hookedOriginals.find(closure);
        if (it == runtime->hookedOriginals.end())
            luaL_error(L, "Function is not hooked.");

        Closure* original = it->second;
        runtime->hookedOriginals.erase(closure);

        if (closure->isC)
        {
            closure->c.f = original->c.f;
            closure->c.cont = original->c.cont;
            return 0;
        }

        closure->env = original->env;
        luaC_objbarrier(L, closure, closure->env);
        closure->stacksize = original->stacksize;
        closure->preload = original->preload;
        closure->nupvalues = original->nupvalues;
        for (int i = 0; i < original->nupvalues; ++i)
            setobj(L, &closure->l.uprefs[i], &original->l.uprefs[i]);
        closure->l.p = original->l.p;
        return 0;
    }

    int restoreproto(lua_State* L)
    {
        Proto* proto = GetProtoProxy(L, 1);
        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->hookedProtos.find(proto);
        if (it == runtime->hookedProtos.end())
            luaL_error(L, "Proto is not hooked.");

        CopyProto(L, proto, it->second);
        runtime->hookedProtos.erase(proto);
        return 0;
    }

    int unluau(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        RBX::Instance* script = GetInstance(L, 1);
        ScriptManager* scriptManager = ScriptManager::Get();

        uint8_t kind = GetScriptKind(L, script);
        RBX::ProtectedString* protectedString = scriptManager->GetBytecode(kind, script);
        if (protectedString == nullptr)
        {
            lua_pushnil(L);
            return 1;
        }

        std::string bytecode = LoadScriptBytecode(kind, protectedString);

        char* decompiled = sub_18008C090(bytecode.data(), bytecode.size());
        std::string source(decompiled);
        sub_18008C160(decompiled);

        lua_pushlstring(L, source.data(), source.size());
        return 1;
    }

    int HookProxy(lua_State* L)
    {
        Closure* self = clvalue(L->ci->func);
        RuntimeState* runtime = RuntimeState::Get();

        auto it = runtime->hookContexts.find(self);
        if (it == runtime->hookContexts.end())
            luaL_error(L, "Failed to get hookingcontext.");

        HookContext context = it->second;
        int nargs = lua_gettop(L);

        Closure* function = FilterMatches(context.filter, L, nargs) ? context.hook : context.original;

        if (function->isC && function->c.f == NewCClosureHandler)
        {
            RuntimeState* state = RuntimeState::Get();
            auto wrapped = state->wrappedRefs.find(function);
            if (wrapped == state->wrappedRefs.end())
                luaL_error(L, "Failed to get wrapped orig.");

            PushClosure(L, GetClosureFromRef(wrapped->second, L));
        }
        else
        {
            PushClosure(L, function);
        }

        lua_insert(L, 1);

        int results;
        if (L->nCcalls < 199)
        {
            results = lua_pcall(L, nargs, LUA_MULTRET, 0);
        }
        else
        {
            L->nCcalls -= 2;
            L->baseCcalls -= 2;
            results = lua_pcall(L, nargs, LUA_MULTRET, 0);
            L->nCcalls += 2;
            L->baseCcalls += 2;
        }

        return results;
    }
}
