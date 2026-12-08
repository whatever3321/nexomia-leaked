#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>

#include "lua.h"
#include "lualib.h"
#include "lstate.h"

#include "Console.hpp"
#include "Security.hpp"
#include "Yielder.hpp"

extern const uintptr_t g_robloxBase;

namespace RBX
{
    struct Instance;
    struct ClassDescriptor;
    struct MemberDescriptor;

    struct PropertyType
    {
        uint8_t pad0[0x30];
        int32_t id;
    };

    struct PropertyGetSet
    {
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual bool isWriteOnly() const = 0;
    };

    template <typename T>
    struct TypedGetSet : PropertyGetSet
    {
        virtual T get(Instance* instance) const = 0;
    };

    struct InstanceRefHolder
    {
        void* vtable;
        std::shared_ptr<Instance> instance;
    };

    struct InstanceRefGetSet : PropertyGetSet
    {
        virtual InstanceRefHolder* get(Instance* instance) const = 0;
    };

    struct MemberDescriptor
    {
        void* vtable;
        const std::string* name;
        uint8_t pad0[0x70 - 0x10];
        const PropertyType* type;
        uint8_t pad1[0x88 - 0x78];
        uintptr_t fieldOffset;
        uint8_t pad2[0xB4 - 0x90];
        uint32_t flags;
        PropertyGetSet* getset;
        InstanceRefGetSet* refGetSet;
    };

    struct MemberEntry
    {
        MemberDescriptor* member;
        int32_t kind;
        int32_t pad;
    };

    struct ClassDescriptor
    {
        void* vtable;
        const std::string* name;
        uint8_t pad0[0x40 - 0x10];
        std::shared_ptr<MemberDescriptor>* properties;
        uint32_t propertyCount;
        uint8_t pad1[0x1B8 - 0x4C];
        ClassDescriptor* base;
        uint16_t classId;
        uint8_t pad2[0x1F0 - 0x1C2];
        uint32_t* memberSlots;
        MemberEntry* memberEntries;
        uint32_t memberIndexMask;
        uint32_t memberHashBits;
    };

    struct Instance
    {
        void* vtable;
        std::weak_ptr<Instance> self;
        ClassDescriptor* classDescriptor;
        uint8_t pad0[0x178 - 0x20];
        uint8_t* networkOwnerData;
    };

    struct LuaFunctionRef
    {
        uint8_t pad0[0x28];
        lua_State* thread;
        uint8_t pad1[0x34 - 0x30];
        int ref;
    };

    struct CallbackHolder
    {
        uint8_t pad0[0x10];
        LuaFunctionRef* function;
    };

    struct CallbackImpl
    {
        uint8_t pad0[0x10];
        CallbackHolder** holder;
    };

    struct CallbackSlot
    {
        CallbackImpl* impl;
        uint8_t pad0[0x18 - 0x08];
        void* callable;
    };

    struct RenderStepCallback
    {
        std::string name;
        uint8_t pad0[0x30 - 0x20];
        LuaFunctionRef* function;
        uint8_t pad1[0x50 - 0x38];
    };

    struct RunService
    {
        uint8_t pad0[0x110];
        std::map<int, std::vector<RenderStepCallback>> renderSteppedEarlyCallbacks;
    };

    struct GlobalStateView
    {
        uint8_t pad0[0x70];
        void* field_0x70;
    };

    struct ExtraSpace
    {
        uint8_t pad0[0x38];
        uint64_t capabilities;
        int32_t identity;
    };

    struct SharedStringData
    {
        uint8_t pad0[0x18];
        std::string value;
    };

    struct SharedString
    {
        SharedStringData* data;
    };

    struct Vector2 { float x, y; };
    struct Vector3 { float x, y, z; };
    struct Vector2int16 { int16_t x, y; };
    struct Vector3int16 { int16_t x, y, z; };
    struct Ray { Vector3 origin; Vector3 direction; };
    struct Rect { Vector2 min; Vector2 max; };
    struct CFrame { float rotation[9]; Vector3 position; };
    struct Color3 { float r, g, b; };
    struct Color3uint8 { uint8_t r, g, b; };
    struct UDim { float scale; int32_t offset; };
    struct UDim2 { UDim x; UDim y; };
    struct Region3 { CFrame cframe; Vector3 size; };
    struct Region3int16 { Vector3int16 min; Vector3int16 max; };
    struct Int32Value { int32_t value; };
    struct TaggedCFrame { uintptr_t bits; };
    struct Content { uint8_t data[40]; };
}

namespace Latte
{
    using RBX::ClassDescriptor;
    using RBX::Instance;
    using RBX::MemberDescriptor;

    constexpr uintptr_t kRva_PushInstance = 0x1ECCD50;
    constexpr uintptr_t kRva_LookupName = 0x2F8D050;
    constexpr uintptr_t kRva_PushEventMember = 0x1EC4540;
    constexpr uintptr_t kRva_GetPhysicalConfigData = 0xD40950;
    constexpr uintptr_t kRva_RobloxAllocate = 0x4C46B60;
    constexpr uintptr_t kRva_RobloxFree = 0x4C465E0;
    constexpr uintptr_t kRva_GetNetworkOwner = 0x4317F50;
    constexpr uintptr_t kRva_0x8291270 = 0x8291270;

    using PushInstanceFn = void (*)(lua_State*, std::shared_ptr<Instance>);
    using LookupNameFn = const std::string* (*)(const char*, size_t);
    using PushEventMemberFn = void (*)(std::weak_ptr<Instance>, MemberDescriptor*, void*, lua_State*);
    using GetPhysicalConfigDataFn = const RBX::SharedString* (*)(Instance*);
    using RobloxAllocateFn = void* (*)(size_t);
    using RobloxFreeFn = void (*)(void*);
    using GetNetworkOwnerFn = void (*)(int*, Instance*);

    static const auto pushInstance = reinterpret_cast<PushInstanceFn>(g_robloxBase + kRva_PushInstance);
    static const auto lookupName = reinterpret_cast<LookupNameFn>(g_robloxBase + kRva_LookupName);
    static const auto pushEventMember = reinterpret_cast<PushEventMemberFn>(g_robloxBase + kRva_PushEventMember);
    static const auto getPhysicalConfigData = reinterpret_cast<GetPhysicalConfigDataFn>(g_robloxBase + kRva_GetPhysicalConfigData);
    static const auto robloxAllocate = reinterpret_cast<RobloxAllocateFn>(g_robloxBase + kRva_RobloxAllocate);
    static const auto robloxFree = reinterpret_cast<RobloxFreeFn>(g_robloxBase + kRva_RobloxFree);
    static const auto getNetworkOwner = reinterpret_cast<GetNetworkOwnerFn>(g_robloxBase + kRva_GetNetworkOwner);
    static const auto networkOwnerLayoutFlag = reinterpret_cast<const uint8_t*>(g_robloxBase + kRva_0x8291270);

    constexpr int kInstanceTag = 25;
    constexpr int kObjectTag = 67;

    constexpr uint16_t kBasePartClassId = 488;
    constexpr uint16_t kTriangleMeshPartClassId = 499;
    constexpr uint16_t kCallbackOffsetAdjustedClassId = 648;
    constexpr uintptr_t kCallbackOffsetAdjustment = 496;

    constexpr uint32_t kPropertyFlagScriptable = 0x10;
    constexpr uint64_t kCapabilityFlag40 = 0x40;
    constexpr int kElevatedIdentity = 8;

    constexpr uint64_t kMemberProbeOrder = 0x4D72EB980136AF5CULL;

    enum MemberKind : int32_t
    {
        kMemberProperty = 0,
        kMemberEvent = 1,
        kMemberCallback = 4,
        kMemberNotFound = 5,
    };

    enum PropertyTypeId : int32_t
    {
        kTypeVoid = 0,
        kTypeBool = 1,
        kTypeInt = 2,
        kTypeInt64 = 3,
        kTypeFloat = 4,
        kTypeDouble = 5,
        kTypeString = 6,
        kTypeSharedString = 7,
        kTypeInstance = 8,
        kTypeRay = 10,
        kTypeVector2 = 11,
        kTypeVector3 = 12,
        kTypeVector2int16 = 13,
        kTypeVector3int16 = 14,
        kTypeRect = 15,
        kTypeCFrame = 16,
        kTypeColor3 = 17,
        kTypeColor3uint8 = 18,
        kTypeUDim = 19,
        kTypeUDim2 = 20,
        kTypeRegion3 = 23,
        kTypeRegion3int16 = 24,
        kTypeInt32Value = 29,
        kTypeStringAlt = 30,
        kTypeIndexOnly = 33,
        kTypeInstanceRef = 51,
        kTypeSharedStringAlt = 63,
        kTypeTaggedCFrame = 71,
        kTypeContent = 92,
    };

    enum UserdataTag : int
    {
        kTagCFrame = 4,
        kTagUDim2 = 7,
        kTagVector2 = 9,
        kTagRect = 11,
        kTagColor3 = 12,
        kTagRegion3int16 = 13,
        kTagVector3int16 = 14,
        kTagRegion3 = 15,
        kTagRay = 20,
        kTagVector2int16 = 29,
        kTagUDim = 30,
        kTagContent = 53,
    };

    struct RuntimeState
    {
        uint8_t pad0[0x90];
        std::unordered_map<Instance*, std::unordered_map<std::string, bool>> scriptableOverrides;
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

    struct MemberLookup
    {
        MemberDescriptor* member;
        int32_t kind;
    };

    static Instance* toInstance(lua_State* L, int idx)
    {
        return static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, idx))->get();
    }

    static bool isBasePartClass(const ClassDescriptor* descriptor)
    {
        for (; descriptor; descriptor = descriptor->base)
        {
            if (descriptor->classId == kBasePartClassId)
                return true;
        }
        return false;
    }

    static bool isTriangleMeshPartClass(const ClassDescriptor* descriptor)
    {
        for (; descriptor; descriptor = descriptor->base)
        {
            if (descriptor->classId == kTriangleMeshPartClassId)
                return true;
        }
        return false;
    }

    static MemberLookup findMember(const ClassDescriptor* descriptor, const std::string* name)
    {
        const uint32_t hash = 0x9E3779B1u * static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name) >> 3);
        const uint32_t bits = descriptor->memberHashBits;
        const uint32_t home = hash >> (32 - bits);
        const uint32_t tag = hash << bits;
        uint32_t group = home & ~0xFu;

        for (;;)
        {
            for (uint32_t probe = 0; probe < 16; ++probe)
            {
                const uint32_t position = (home + static_cast<uint32_t>(kMemberProbeOrder >> (4 * probe))) & 0xF;
                const uint32_t slot = descriptor->memberSlots[group + position];
                if (slot == 0xFFFFFFFF)
                    return { nullptr, kMemberNotFound };

                if (((tag ^ slot) & ~descriptor->memberIndexMask) == 0)
                {
                    const RBX::MemberEntry& entry = descriptor->memberEntries[slot & descriptor->memberIndexMask];
                    if (entry.member->name == name)
                        return { entry.member, entry.kind };
                }
            }
            group = (group + 16) & ((1u << bits) - 1);
        }
    }

    static bool lookupScriptableLocked(RuntimeState* state, Instance* instance, const std::string& name, const MemberDescriptor* property)
    {
        auto overrides = state->scriptableOverrides.find(instance);
        if (overrides != state->scriptableOverrides.end())
        {
            auto entry = overrides->second.find(name);
            if (entry != overrides->second.end())
                return entry->second;
        }
        return (property->flags & kPropertyFlagScriptable) != 0;
    }

    static bool isPropertyScriptable(RuntimeState* state, Instance* instance, const std::string& name, const MemberDescriptor* property)
    {
        std::lock_guard<std::mutex> lock(state->scriptableMutex);
        return lookupScriptableLocked(state, instance, name, property);
    }

    static void setPropertyScriptable(RuntimeState* state, Instance* instance, const std::string& name, bool scriptable)
    {
        std::lock_guard<std::mutex> lock(state->scriptableMutex);
        state->scriptableOverrides[instance][name] = scriptable;
    }

    static int indexInstance(lua_State* L)
    {
        lua_gettable(L, 1);
        return 1;
    }

    template <typename T>
    static T getPropertyValue(const MemberDescriptor* property, Instance* instance)
    {
        return static_cast<RBX::TypedGetSet<T>*>(property->getset)->get(instance);
    }

    template <typename T>
    static void pushTaggedUserdata(lua_State* L, const T& value, size_t size, int tag, const char* typeName)
    {
        *static_cast<T*>(lua_newuserdatatagged(L, size, tag)) = value;
        lua_getfield(L, LUA_REGISTRYINDEX, typeName);
        lua_setmetatable(L, -2);
    }

    static bool pushPropertyValue(lua_State* L, Instance* instance, const MemberDescriptor* property)
    {
        switch (property->type->id)
        {
        case kTypeVoid:
            lua_pushnil(L);
            return true;

        case kTypeBool:
            lua_pushboolean(L, getPropertyValue<bool>(property, instance));
            return true;

        case kTypeInt:
            lua_pushinteger(L, getPropertyValue<int>(property, instance));
            return true;

        case kTypeInt64:
            lua_pushnumber(L, static_cast<double>(getPropertyValue<int64_t>(property, instance)));
            return true;

        case kTypeFloat:
            lua_pushnumber(L, getPropertyValue<float>(property, instance));
            return true;

        case kTypeDouble:
            lua_pushnumber(L, getPropertyValue<double>(property, instance));
            return true;

        case kTypeString:
        case kTypeStringAlt:
        {
            auto* value = static_cast<std::string*>(robloxAllocate(sizeof(std::string)));
            new (value) std::string(getPropertyValue<std::string>(property, instance));
            lua_pushlstring(L, value->c_str(), value->size());
            robloxFree(value);
            return true;
        }

        case kTypeSharedString:
        case kTypeSharedStringAlt:
        {
            RBX::SharedString value = getPropertyValue<RBX::SharedString>(property, instance);
            std::string text = value.data->value;
            lua_pushlstring(L, text.c_str(), text.size());
            return true;
        }

        case kTypeInstance:
        {
            std::shared_ptr<Instance> value = getPropertyValue<std::shared_ptr<Instance>>(property, instance);
            pushInstance(L, value);
            return true;
        }

        case kTypeRay:
            pushTaggedUserdata(L, getPropertyValue<RBX::Ray>(property, instance), sizeof(RBX::Ray), kTagRay, "Ray");
            return true;

        case kTypeVector2:
            pushTaggedUserdata(L, getPropertyValue<RBX::Vector2>(property, instance), sizeof(RBX::Vector2), kTagVector2, "Vector2");
            return true;

        case kTypeVector3:
        {
            RBX::Vector3 value = getPropertyValue<RBX::Vector3>(property, instance);
            lua_pushvector(L, value.x, value.y, value.z);
            return true;
        }

        case kTypeVector2int16:
            pushTaggedUserdata(L, getPropertyValue<RBX::Vector2int16>(property, instance), sizeof(RBX::Vector2int16), kTagVector2int16, "Vector2int16");
            return true;

        case kTypeVector3int16:
            pushTaggedUserdata(L, getPropertyValue<RBX::Vector3int16>(property, instance), sizeof(RBX::Vector3int16), kTagVector3int16, "Vector3int16");
            return true;

        case kTypeRect:
            pushTaggedUserdata(L, getPropertyValue<RBX::Rect>(property, instance), sizeof(RBX::Rect), kTagRect, "Rect");
            return true;

        case kTypeCFrame:
            pushTaggedUserdata(L, getPropertyValue<RBX::CFrame>(property, instance), sizeof(RBX::CFrame), kTagCFrame, "CFrame");
            return true;

        case kTypeColor3:
            pushTaggedUserdata(L, getPropertyValue<RBX::Color3>(property, instance), sizeof(RBX::Color3), kTagColor3, "Color3");
            return true;

        case kTypeColor3uint8:
        {
            RBX::Color3uint8 value = getPropertyValue<RBX::Color3uint8>(property, instance);
            RBX::Color3 color{ value.r / 255.0f, value.g / 255.0f, value.b / 255.0f };
            pushTaggedUserdata(L, color, sizeof(RBX::Color3), kTagColor3, "Color3");
            return true;
        }

        case kTypeUDim:
            pushTaggedUserdata(L, getPropertyValue<RBX::UDim>(property, instance), sizeof(RBX::UDim), kTagUDim, "UDim");
            return true;

        case kTypeUDim2:
            pushTaggedUserdata(L, getPropertyValue<RBX::UDim2>(property, instance), sizeof(RBX::UDim2), kTagUDim2, "UDim2");
            return true;

        case kTypeRegion3:
            pushTaggedUserdata(L, getPropertyValue<RBX::Region3>(property, instance), 16, kTagRegion3, "Region3");
            return true;

        case kTypeRegion3int16:
            pushTaggedUserdata(L, getPropertyValue<RBX::Region3int16>(property, instance), 16, kTagRegion3int16, "Region3int16");
            return true;

        case kTypeInt32Value:
            lua_pushnumber(L, getPropertyValue<RBX::Int32Value>(property, instance).value);
            return true;

        case kTypeTaggedCFrame:
        {
            RBX::TaggedCFrame value = getPropertyValue<RBX::TaggedCFrame>(property, instance);
            const auto* frame = reinterpret_cast<const RBX::CFrame*>(value.bits & ~uintptr_t(3));
            pushTaggedUserdata(L, frame ? *frame : RBX::CFrame{}, sizeof(RBX::CFrame), kTagCFrame, "CFrame");
            return true;
        }

        case kTypeContent:
            pushTaggedUserdata(L, getPropertyValue<RBX::Content>(property, instance), 8, kTagContent, "Content");
            return true;

        default:
            return false;
        }
    }

    static void pushPropertyThroughIndex(lua_State* L, RuntimeState* state, Instance* instance, const std::string& name, bool scriptable)
    {
        Security* security = Security::Get();
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
        int previousIdentity = extraSpace->identity;
        bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
        security->SetIdentity(L, kElevatedIdentity, true, keepFlag);

        setPropertyScriptable(state, instance, name, true);

        lua_pushcfunction(L, indexInstance, nullptr);
        lua_pushvalue(L, 1);
        lua_pushlstring(L, name.c_str(), name.size());
        if (lua_pcall(L, 2, 1, 0) != 0)
        {
            security->SetIdentity(L, previousIdentity, true, keepFlag);
            lua_pop(L, 1);
            lua_pushnil(L);
        }

        setPropertyScriptable(state, instance, name, scriptable);
        security->SetIdentity(L, previousIdentity, true, keepFlag);
    }

    int cloneref(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        lua_getfield(L, LUA_REGISTRYINDEX, "Instance");
        lua_setmetatable(L, 1);

        std::shared_ptr<Instance> instance = *static_cast<std::shared_ptr<Instance>*>(lua_touserdata(L, 1));

        lua_pushlightuserdata(L, reinterpret_cast<void*>(pushInstance));
        lua_rawget(L, LUA_REGISTRYINDEX);
        lua_pushlightuserdata(L, instance.get());
        lua_rawget(L, -2);

        lua_pushlightuserdata(L, instance.get());
        lua_pushnil(L);
        lua_rawset(L, -4);

        pushInstance(L, instance);

        lua_pushlightuserdata(L, instance.get());
        lua_pushvalue(L, -3);
        lua_rawset(L, -5);
        return 1;
    }

    int compareinstances(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");
        if (lua_userdatatag(L, 2) != kInstanceTag)
            luaL_typeerror(L, 2, "Instance");

        Instance* first = toInstance(L, 1);
        Instance* second = toInstance(L, 2);
        lua_pushboolean(L, first == second);
        return 1;
    }

    int getcallbackvalue(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");
        luaL_checktype(L, 2, LUA_TSTRING);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string callbackName(name, length);

        const std::string* key = lookupName(name, length);
        if (!key)
        {
            lua_pushnil(L);
            return 1;
        }

        bool force = false;
        if (!lua_isnoneornil(L, 3))
        {
            luaL_checktype(L, 3, LUA_TBOOLEAN);
            force = lua_toboolean(L, 3);
        }

        ClassDescriptor* classDescriptor = instance->classDescriptor;
        MemberLookup lookup = findMember(classDescriptor, key);
        if (lookup.kind != kMemberCallback)
            luaL_error(L, "pls provide a callback property ");

        uintptr_t adjustment = classDescriptor->classId == kCallbackOffsetAdjustedClassId ? kCallbackOffsetAdjustment : 0;
        auto* slot = reinterpret_cast<RBX::CallbackSlot*>(reinterpret_cast<uint8_t*>(instance) + (lookup.member->fieldOffset - adjustment));

        RBX::LuaFunctionRef* function = nullptr;
        if (slot->callable && slot->impl && slot->impl->holder && *slot->impl->holder && (function = (*slot->impl->holder)->function))
        {
            lua_State* thread = function->thread;
            lua_rawgeti(thread, LUA_REGISTRYINDEX, function->ref);
            if (lua_type(thread, -1) != LUA_TNONE && (force || lua_isfunction(thread, -1)))
            {
                lua_xmove(thread, L, 1);
                return 1;
            }
            lua_pop(thread, 1);
        }

        lua_pushnil(L);
        return 1;
    }

    int geteventmember(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");
        luaL_checktype(L, 2, LUA_TSTRING);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string eventName(name, length);

        const std::string* key = lookupName(name, length);
        if (!key)
        {
            lua_pushnil(L);
            return 1;
        }

        MemberLookup lookup = findMember(instance->classDescriptor, key);
        if (lookup.kind != kMemberEvent)
        {
            lua_pushnil(L);
            return 1;
        }

        pushEventMember(instance->self, lookup.member, nullptr, L);
        return 1;
    }

    int gethiddenproperties(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* instance = toInstance(L, 1);
        ClassDescriptor* classDescriptor = instance->classDescriptor;
        lua_createtable(L, 0, 0);

        std::shared_ptr<MemberDescriptor>* end = classDescriptor->properties + classDescriptor->propertyCount;
        for (std::shared_ptr<MemberDescriptor>* it = classDescriptor->properties; it != end; ++it)
        {
            std::shared_ptr<MemberDescriptor> property = *it;
            RuntimeState* state = RuntimeState::Get();
            std::string name = *property->name;

            bool scriptable = isPropertyScriptable(state, instance, name, property.get());
            if (scriptable)
                continue;

            int typeId = property->type->id;
            lua_pushlstring(L, name.c_str(), name.size());

            if (typeId == kTypeIndexOnly)
            {
                pushPropertyThroughIndex(L, state, instance, name, scriptable);
            }
            else if (typeId == kTypeInstanceRef)
            {
                if (property->refGetSet->isWriteOnly())
                {
                    lua_pop(L, 1);
                    continue;
                }

                if (RBX::InstanceRefHolder* holder = property->refGetSet->get(instance))
                    pushInstance(L, holder->instance);
                else
                    lua_pushnil(L);
            }
            else
            {
                if (property->getset->isWriteOnly())
                {
                    lua_pop(L, 1);
                    continue;
                }

                if (!pushPropertyValue(L, instance, property.get()))
                    pushPropertyThroughIndex(L, state, instance, name, scriptable);
            }

            lua_settable(L, -3);
        }

        return 1;
    }

    int gethiddenproperty(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag && lua_userdatatag(L, 1) != kObjectTag)
            luaL_typeerror(L, 1, "Instance or Object");
        luaL_checktype(L, 2, LUA_TSTRING);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string propertyName(name, length);

        if (const std::string* key = lookupName(name, length))
        {
            MemberLookup lookup = findMember(instance->classDescriptor, key);
            if (lookup.kind == kMemberProperty)
            {
                MemberDescriptor* property = lookup.member;
                RuntimeState* state = RuntimeState::Get();
                bool scriptable = isPropertyScriptable(state, instance, propertyName, property);

                int typeId = property->type->id;
                bool pushed = false;
                if (typeId == kTypeInstanceRef)
                {
                    if (RBX::InstanceRefHolder* holder = property->refGetSet->get(instance))
                        pushInstance(L, holder->instance);
                    else
                        lua_pushnil(L);
                    pushed = true;
                }
                else if (typeId != kTypeIndexOnly)
                {
                    pushed = pushPropertyValue(L, instance, property);
                }

                if (!pushed)
                {
                    Security* security = Security::Get();
                    auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
                    int previousIdentity = extraSpace->identity;
                    bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
                    security->SetIdentity(L, kElevatedIdentity, true, keepFlag);

                    setPropertyScriptable(state, instance, propertyName, true);

                    lua_pushcfunction(L, indexInstance, nullptr);
                    lua_pushvalue(L, 1);
                    lua_pushvalue(L, 2);
                    if (lua_pcall(L, 2, 1, 0) != 0)
                    {
                        security->SetIdentity(L, previousIdentity, true, keepFlag);
                        lua_pop(L, 1);
                        lua_pushnil(L);
                    }

                    setPropertyScriptable(state, instance, propertyName, scriptable);
                    security->SetIdentity(L, previousIdentity, true, keepFlag);
                }

                lua_pushboolean(L, !scriptable);
                return 2;
            }
        }

        luaL_argerror(L, 1, "invalid property");
    }

    int gethui(lua_State* L)
    {
        Yielder* yielder = Yielder::Get();
        lua_State* thread = yielder->ExecutorThread;

        lua_rawgeti(thread, LUA_REGISTRYINDEX, yielder->HiddenGuiRef);
        std::shared_ptr<Instance> hiddenGui = *static_cast<std::shared_ptr<Instance>*>(lua_touserdata(thread, -1));
        lua_pop(thread, 1);

        pushInstance(L, hiddenGui);
        return 1;
    }

    int getidentity(lua_State* L)
    {
        lua_pushinteger(L, static_cast<RBX::ExtraSpace*>(L->userdata)->identity);
        return 1;
    }

    int getinstanceindex(lua_State* L)
    {
        lua_createtable(L, 0, 0);

        int index = 1;
        for (ClassDescriptor* descriptor = toInstance(L, 1)->classDescriptor; descriptor; descriptor = descriptor->base)
        {
            lua_createtable(L, 0, 0);

            lua_pushinteger(L, descriptor->classId);
            lua_setfield(L, -2, "Index");

            lua_pushstring(L, descriptor->name->c_str());
            lua_setfield(L, -2, "Name");

            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getpcd(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* part = toInstance(L, 1);
        if (!isTriangleMeshPartClass(part->classDescriptor))
            luaL_error(L, "TriangleMeshPart only");

        std::string data = getPhysicalConfigData(part)->data->value;
        lua_pushlstring(L, data.c_str(), data.size());
        return 1;
    }

    int getproperties(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* instance = toInstance(L, 1);
        ClassDescriptor* classDescriptor = instance->classDescriptor;
        lua_createtable(L, 0, 0);

        std::shared_ptr<MemberDescriptor>* end = classDescriptor->properties + classDescriptor->propertyCount;
        for (std::shared_ptr<MemberDescriptor>* it = classDescriptor->properties; it != end; ++it)
        {
            std::shared_ptr<MemberDescriptor> property = *it;
            RuntimeState* state = RuntimeState::Get();
            std::string name = *property->name;

            bool scriptable = isPropertyScriptable(state, instance, name, property.get());

            int typeId = property->type->id;
            lua_pushlstring(L, name.c_str(), name.size());

            if (typeId == kTypeIndexOnly)
            {
                pushPropertyThroughIndex(L, state, instance, name, scriptable);
            }
            else if (typeId == kTypeInstanceRef)
            {
                if (property->refGetSet->isWriteOnly())
                {
                    lua_pop(L, 1);
                    continue;
                }

                if (RBX::InstanceRefHolder* holder = property->refGetSet->get(instance))
                    pushInstance(L, holder->instance);
                else
                    lua_pushnil(L);
            }
            else
            {
                if (property->getset->isWriteOnly())
                {
                    lua_pop(L, 1);
                    continue;
                }

                if (!pushPropertyValue(L, instance, property.get()))
                    pushPropertyThroughIndex(L, state, instance, name, scriptable);
            }

            lua_settable(L, -3);
        }

        return 1;
    }

    int getrendersteppedlist(lua_State* L)
    {
        lua_createtable(L, 0, 0);

        lua_getfield(L, LUA_GLOBALSINDEX, "game");
        lua_getfield(L, -1, "GetService");
        if (!lua_isfunction(L, -1))
        {
            lua_pop(L, 2);
            luaL_error(L, "'game:GetService' is not a function");
        }

        lua_pushvalue(L, -2);
        lua_pushstring(L, "RunService");
        if (lua_pcall(L, 2, 1, 0) != 0)
            luaL_error(L, "Failed to call 'game:GetService(\"RunService\")': %s", lua_tostring(L, -1));

        auto* runService = reinterpret_cast<RBX::RunService*>(toInstance(L, -1));
        lua_pop(L, 2);

        auto* callbackMap = &runService->renderSteppedEarlyCallbacks;
        if (!callbackMap)
            luaL_error(L, "cannot find renderSteppedEarlyCallbackMap");

        int index = 1;
        for (auto& [priority, callbacks] : *callbackMap)
        {
            for (RBX::RenderStepCallback& callback : callbacks)
            {
                RBX::LuaFunctionRef* function = callback.function;
                if (!function || !function->thread)
                    continue;

                lua_createtable(L, 0, 0);
                int entry = lua_gettop(L);

                lua_pushstring(L, "Priority");
                lua_pushinteger(L, priority);
                lua_settable(L, entry);

                lua_pushstring(L, "Name");
                lua_pushstring(L, callback.name.c_str());
                lua_settable(L, entry);

                lua_State* thread = function->thread;
                void* callerGlobal = reinterpret_cast<RBX::GlobalStateView*>(L->global)->field_0x70;
                void* threadGlobal = reinterpret_cast<RBX::GlobalStateView*>(thread->global)->field_0x70;
                lua_pushstring(L, "Foreign");
                lua_pushboolean(L, threadGlobal != callerGlobal);
                lua_settable(L, entry);

                lua_pushstring(L, "Thread");
                lua_pushthread(thread);
                lua_xmove(thread, L, 1);
                lua_settable(L, entry);

                lua_pushstring(L, "Function");
                lua_rawgeti(thread, LUA_REGISTRYINDEX, function->ref);
                lua_xmove(thread, L, 1);
                lua_settable(L, entry);

                lua_rawseti(L, 1, index++);
            }
        }

        return 1;
    }

    int isnetworkowner(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag)
            luaL_typeerror(L, 1, "Instance");

        Instance* part = toInstance(L, 1);
        if (!isBasePartClass(part->classDescriptor))
            luaL_error(L, "excepted basepart");

        int owner;
        getNetworkOwner(&owner, part);

        bool isOwner = false;
        if (owner != -1 && owner != 2)
        {
            if (uint8_t* ownerData = part->networkOwnerData)
            {
                size_t offset = *networkOwnerLayoutFlag != 1 ? 0x1DC : 0x258;
                if (owner == *reinterpret_cast<int*>(ownerData + offset))
                    isOwner = true;
            }
        }

        lua_pushboolean(L, isOwner);
        return 1;
    }

    int isscriptable(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag && lua_userdatatag(L, 1) != kObjectTag)
            luaL_typeerror(L, 1, "Instance or Object");
        luaL_checktype(L, 2, LUA_TSTRING);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string propertyName(name, length);

        if (const std::string* key = lookupName(name, length))
        {
            MemberLookup lookup = findMember(instance->classDescriptor, key);
            if (lookup.kind == kMemberProperty)
            {
                bool scriptable = isPropertyScriptable(RuntimeState::Get(), instance, propertyName, lookup.member);
                lua_pushboolean(L, scriptable);
                return 1;
            }
        }

        luaL_argerror(L, 1, "invalid property");
    }

    int printuserdatatag(lua_State* L)
    {
        Console* console = Console::Get();
        console->Info(std::to_string(lua_userdatatag(L, 1)));
        return 0;
    }

    int sethiddenproperty(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag && lua_userdatatag(L, 1) != kObjectTag)
            luaL_typeerror(L, 1, "Instance or Object");
        luaL_checktype(L, 2, LUA_TSTRING);
        luaL_checkany(L, 3);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string propertyName(name, length);

        if (const std::string* key = lookupName(name, length))
        {
            MemberLookup lookup = findMember(instance->classDescriptor, key);
            if (lookup.kind == kMemberProperty)
            {
                RuntimeState* state = RuntimeState::Get();
                bool scriptable = isPropertyScriptable(state, instance, propertyName, lookup.member);

                Security* security = Security::Get();
                auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
                int previousIdentity = extraSpace->identity;
                bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
                security->SetIdentity(L, kElevatedIdentity, true, keepFlag);

                setPropertyScriptable(state, instance, propertyName, true);

                lua_pushcfunction(L, indexInstance, nullptr);
                lua_pushvalue(L, 3);
                lua_setfield(L, 1, name);

                setPropertyScriptable(state, instance, propertyName, scriptable);
                security->SetIdentity(L, previousIdentity, true, keepFlag);

                lua_pushboolean(L, !scriptable);
                return 1;
            }
        }

        luaL_argerror(L, 1, "invalid property");
    }

    int setidentity(lua_State* L)
    {
        int identity = luaL_checkinteger(L, 1);

        Security* security = Security::Get();
        auto* extraSpace = static_cast<RBX::ExtraSpace*>(L->userdata);
        bool keepFlag = extraSpace && (extraSpace->capabilities & kCapabilityFlag40);
        security->SetIdentity(L, identity, true, keepFlag);
        return 0;
    }

    int setscriptable(lua_State* L)
    {
        if (lua_userdatatag(L, 1) != kInstanceTag && lua_userdatatag(L, 1) != kObjectTag)
            luaL_typeerror(L, 1, "Instance or Object");
        luaL_checktype(L, 2, LUA_TSTRING);
        luaL_checktype(L, 3, LUA_TBOOLEAN);

        Instance* instance = toInstance(L, 1);
        size_t length = 0;
        const char* name = lua_tolstring(L, 2, &length);
        std::string propertyName(name, length);
        bool scriptable = lua_toboolean(L, 3);

        if (const std::string* key = lookupName(name, length))
        {
            MemberLookup lookup = findMember(instance->classDescriptor, key);
            if (lookup.kind == kMemberProperty)
            {
                RuntimeState* state = RuntimeState::Get();
                bool wasScriptable;
                {
                    std::lock_guard<std::mutex> lock(state->scriptableMutex);
                    wasScriptable = lookupScriptableLocked(state, instance, propertyName, lookup.member);
                    state->scriptableOverrides[instance][propertyName] = scriptable;
                }

                lua_pushboolean(L, wasScriptable);
                return 1;
            }
        }

        luaL_argerror(L, 1, "invalid property");
    }
}
