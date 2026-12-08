#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "lua.h"
#include "lualib.h"
#include "lstate.h"
#include "lobject.h"
#include "ldo.h"

#include "Compiler.hpp"
#include "NativeObject.hpp"
#include "Roblox.hpp"
#include "RuntimeState.hpp"
#include "ScriptManager.hpp"
#include "Security.hpp"
#include "Yielder.hpp"
#include "Objects/LuaStateProxy.hpp"

namespace Latte
{
    static lua_State* DecodeThread(RBX::ScriptVm* vm)
    {
        const uint32_t* slot = vm->field_1D8;
        uint32_t key = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot));
        return reinterpret_cast<lua_State*>((static_cast<uint64_t>(slot[1] - key) << 32) | static_cast<uint32_t>(slot[0] - key));
    }

    int get_current_actor(lua_State* L)
    {
        std::shared_ptr<RBX::ScriptVmHandle> handle = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18;

        for (const auto& [actor, vm] : handle->field_28->field_1A0)
        {
            if (vm == handle->field_20 || actor->field_60 != nullptr)
            {
                pushInstance(L, reinterpret_cast<const std::shared_ptr<RBX::Instance>&>(actor->self));
                return 1;
            }
        }

        lua_pushnil(L);
        return 1;
    }

    int getactorfromstate(lua_State* L)
    {
        luaL_checkany(L, 1);

        lua_State* thread = nullptr;
        if (lua_type(L, 1) == LUA_TTHREAD)
        {
            thread = lua_tothread(L, 1);
        }
        else
        {
            if (lua_userdatatag(L, 1) != 127)
                luaL_error(L, "provide a valid thread type");

            NativeObject* object = static_cast<std::shared_ptr<NativeObject>*>(lua_touserdata(L, 1))->get();
            if (object->type != ObjectType::LuaStateProxy)
                luaL_error(L, "provide a valid thread type");

            thread = static_cast<Objects::LuaStateProxy*>(object)->thread;
        }

        if (!thread)
            luaL_error(L, "provide a valid thread type");

        std::shared_ptr<RBX::ScriptVmHandle> handle = static_cast<RBX::ExtraSpace*>(thread->userdata)->field_18;

        for (const auto& [actor, vm] : handle->field_28->field_1A0)
        {
            if (vm != handle->field_20)
                continue;

            if (!actor || !actor->field_60)
                lua_pushnil(L);
            else
                pushInstance(L, reinterpret_cast<const std::shared_ptr<RBX::Instance>&>(actor->self));

            return 1;
        }

        lua_pushnil(L);
        return 1;
    }

    int getactors(lua_State* L)
    {
        lua_newtable(L);
        int index = 1;

        std::unordered_map<RBX::Instance*, RBX::ScriptVm*> actors = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18->field_28->field_1A0;

        for (const auto& [actor, vm] : actors)
        {
            if (!actor->field_60)
                continue;

            pushInstance(L, reinterpret_cast<const std::shared_ptr<RBX::Instance>&>(actor->self));
            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getactorstates(lua_State* L)
    {
        lua_newtable(L);
        int index = 1;

        RBX::ScriptVmGroup* group = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18->field_28;

        for (RBX::ScriptVm* vm : group->field_188)
        {
            PushLuaStateProxy(L, DecodeThread(vm));
            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getdeletedactors(lua_State* L)
    {
        lua_newtable(L);
        int index = 1;

        RBX::ScriptVmGroup* group = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18->field_28;

        for (const auto& [actor, vm] : group->field_1A0)
        {
            if (actor->field_60)
                continue;

            PushLuaStateProxy(L, DecodeThread(vm));
            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int getgamestate(lua_State* L)
    {
        PushLuaStateProxy(L, Yielder::Get()->field_3F8);
        return 1;
    }

    int getluastate(lua_State* L)
    {
        lua_State* thread = L;

        if (lua_userdatatag(L, 1) == kInstanceTag)
        {
            RBX::Instance* instance = static_cast<std::shared_ptr<RBX::Instance>*>(lua_touserdata(L, 1))->get();

            ScriptManager* scriptManager = ScriptManager::Get();
            thread = nullptr;

            switch (instance->classDescriptor->classId)
            {
            case 0x1B3:
                thread = scriptManager->GetScriptThread(L, 0, instance);
                break;
            case 0x1B4:
                thread = scriptManager->GetScriptThread(L, 1, instance);
                break;
            case 0x1B1:
                thread = scriptManager->GetScriptThread(L, 2, instance);
                break;
            case 0x1B2:
                if (instance->field_118 == 2)
                    thread = scriptManager->GetScriptThread(L, 3, instance);
                break;
            case 0x1FE:
            {
                auto& actors = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18->field_28->field_1A0;
                auto it = actors.find(instance);
                if (it != actors.end())
                    thread = DecodeThread(it->second);
                break;
            }
            }
        }

        if (thread)
        {
            PushLuaStateProxy(L, thread);
            return 1;
        }

        lua_pushnil(L);
        return 1;
    }

    int isparallel(lua_State* L)
    {
        RBX::ScriptVmParallelState* parallel = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18->field_28->field_100;

        lua_pushboolean(L, parallel && parallel->field_55D);
        return 1;
    }

    int runonactor(lua_State* L)
    {
        luaL_checkany(L, 1);

        lua_State* target = nullptr;

        if (lua_type(L, 1) == LUA_TTHREAD)
        {
            target = lua_tothread(L, 1);
        }
        else if (lua_userdatatag(L, 1) == 127 &&
                 static_cast<std::shared_ptr<NativeObject>*>(lua_touserdata(L, 1))->get()->type == ObjectType::LuaStateProxy)
        {
            target = static_cast<std::shared_ptr<Objects::LuaStateProxy>*>(lua_touserdata(L, 1))->get()->thread;
        }
        else
        {
            if (lua_userdatatag(L, 1) != kInstanceTag)
                luaL_error(L, "the actor / provided argument aint have a thread");

            RBX::Instance* actor = static_cast<std::shared_ptr<RBX::Instance>*>(lua_touserdata(L, 1))->get();
            if (actor->classDescriptor->classId != 0x1FE)
                luaL_error(L, "the actor / provided argument aint have a thread");

            RBX::ScriptVmHandle* handle = static_cast<RBX::ExtraSpace*>(L->userdata)->field_18.get();
            auto& actors = handle->field_28->field_1A0;
            auto it = actors.find(actor);

            if (it != actors.end())
                target = DecodeThread(it->second);

            if (!target)
            {
                RBX::ScriptVmStartInfo startInfo{ 2 };

                lua_getfield(L, LUA_GLOBALSINDEX, "Instance");
                lua_getfield(L, -1, "new");
                lua_pushlstring(L, "LocalScript", 11);
                luaD_call(L, L->top - 2, 1);

                std::shared_ptr<RBX::Instance> script = *static_cast<std::shared_ptr<RBX::Instance>*>(lua_touserdata(L, -1));
                lua_pop(L, 2);

                script->field_60 = actor;
                target = qword_18099CF08(handle->field_28, &startInfo, &script);
            }
        }

        if (!target)
            luaL_error(L, "the actor / provided argument aint have a thread");

        luaL_checktype(L, 2, LUA_TSTRING);
        size_t length = 0;
        const char* source = lua_tolstring(L, 2, &length);

        int nargs = lua_gettop(L) - 2;

        lua_State* thread = lua_newthread(target);
        lua_ref(target, -1);
        lua_pop(target, 1);

        luaL_sandboxthread(thread);

        lua_newtable(thread);
        lua_setfield(thread, LUA_GLOBALSINDEX, "_G");
        lua_newtable(thread);
        lua_setfield(thread, LUA_GLOBALSINDEX, "shared");

        if (!qword_18099F348)
            qword_18099F348 = operator new(1);

        RBX::ExtraSpace* extraSpace = static_cast<RBX::ExtraSpace*>(thread->userdata);
        extraSpace->identity = 8;
        extraSpace->capabilities = 0x203FFFFFFFFFFF7F;

        RBX::IdentityContext* identityContext = qword_18099F098(*qword_18099F080);
        if (identityContext)
        {
            identityContext->identity = 8;
            identityContext->capabilities = 0x203FFFFFFFFFFF7F;
        }

        if (!qword_180999C40)
            qword_180999C40 = thread->global->field_698;
        thread->global->field_698 = sub_1803B6C00;

        RuntimeState::Get();
        sub_180329C90(thread);
        sub_180331920(thread);
        sub_180376A40(thread);
        sub_180358130(thread);
        sub_180365200(thread);
        sub_180382710(thread);
        sub_18037B7A0(thread);
        sub_180341420(thread);
        sub_180318670(thread);
        sub_180325A20(thread);
        sub_1803807D0(thread);
        sub_180381D00(thread);
        sub_180382A70(thread);
        sub_18036FDB0(thread);
        sub_18036E630(thread);
        sub_180322820(thread);
        sub_180386E60(thread);
        sub_1803B5C90(thread);

        memset(reinterpret_cast<uint8_t*>(thread->global) + 0x930, 0, 0x2490);
        memset(reinterpret_cast<uint8_t*>(thread->global) + 0x5068, 0, 0x410);

        RegisterObjectMetatables(thread);

        std::string bytecode = Compiler::Get()->Compile(std::string(source, length));

        if (luau_load(thread, "@", bytecode.c_str(), bytecode.size(), 0) != 0)
        {
            const char* error = lua_tostring(thread, -1);
            lua_settop(thread, -2);
            luaL_error(L, "%s", error);
        }

        Closure* closure = clvalue(thread->top - 1);
        if (closure->l.p)
            Security::Get()->ElevateProto(closure->l.p);

        for (int i = 1; i <= nargs; i++)
        {
            int index = i + 2;

            if (lua_isnil(L, index))
            {
                lua_pushnil(thread);
                continue;
            }

            lua_rawcheckstack(thread, 1);

            if (sub_18039DF00(L, index))
            {
                lua_rawcheckstack(L, 1);
                lua_pushvalue(L, index);
                lua_xmove(L, thread, 1);
            }
            else
            {
                RBX::Reflection::Variant value{};
                qword_18099CEE0(L, index, &value, true, 0);
                qword_18099CFD8(&value, thread);
            }
        }

        qword_18099CFD0(thread);
        lua_pop(thread, 1);

        return 0;
    }
}
