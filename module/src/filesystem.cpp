#include <Windows.h>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>

#include "lua.h"
#include "lualib.h"
#include "lobject.h"
#include "lapi.h"
#include "luacode.h"

#include "Compiler.hpp"
#include "FileSystem.hpp"
#include "Security.hpp"
#include "Yielder.hpp"

namespace Latte
{
    int readfile(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!std::filesystem::exists(path) || !std::filesystem::is_regular_file(path))
            luaL_error(L, "file does not exist");

        std::string content = fileSystem->ReadFile(L, path);
        lua_pushlstring(L, content.c_str(), content.size());

        return 1;
    }

    int readfileasync(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!std::filesystem::exists(path) || !std::filesystem::is_regular_file(path))
            luaL_error(L, "file does not exist");

        Yielder::Get()->Yield(L, [L, fileSystem, path = std::move(path)](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            std::string content = fileSystem->ReadFile(L, path);

            request->callback = [content = std::move(content)](lua_State* L) -> YieldingResult
            {
                lua_pushlstring(L, content.c_str(), content.size());
                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int writefile(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TSTRING);

        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!FileSystem::IsExtensionAllowed(path))
            luaL_error(L, "blacklisted extension");

        if (!std::filesystem::exists(path.parent_path()))
            std::filesystem::create_directories(path.parent_path());

        size_t size = 0;
        const char* content = luaL_checklstring(L, 2, &size);

        if (!fileSystem->WriteFile(L, path, content, size, false))
            luaL_error(L, "failed to create file");

        return 0;
    }

    int writefileasync(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TSTRING);

        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!FileSystem::IsExtensionAllowed(path))
            luaL_error(L, "blacklisted extension");

        size_t size = 0;
        const char* data = luaL_checklstring(L, 2, &size);
        std::string content(data, size);

        Yielder::Get()->Yield(L, [L, fileSystem, path = std::move(path), content = std::move(content)](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            if (!std::filesystem::exists(path.parent_path()))
                std::filesystem::create_directories(path.parent_path());

            fileSystem->WriteFile(L, path, content.c_str(), content.size(), false);

            request->callback = [](lua_State* L) -> YieldingResult
            {
                return { true, 0 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int appendfile(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TSTRING);

        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!FileSystem::IsExtensionAllowed(path))
            luaL_error(L, "blacklisted extension");

        if (!std::filesystem::exists(path.parent_path()))
            std::filesystem::create_directories(path.parent_path());

        size_t size = 0;
        const char* content = luaL_checklstring(L, 2, &size);

        fileSystem->WriteFile(L, path, content, size, true);

        return 0;
    }

    int appendfileasync(lua_State* L)
    {
        luaL_checktype(L, 2, LUA_TSTRING);

        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!FileSystem::IsExtensionAllowed(path))
            luaL_error(L, "blacklisted extension");

        size_t size = 0;
        const char* data = luaL_checklstring(L, 2, &size);
        std::string content(data, size);

        Yielder::Get()->Yield(L, [L, fileSystem, path = std::move(path), content = std::move(content)](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            if (!std::filesystem::exists(path.parent_path()))
                std::filesystem::create_directories(path.parent_path());

            fileSystem->WriteFile(L, path, content.c_str(), content.size(), true);

            request->callback = [](lua_State* L) -> YieldingResult
            {
                return { true, 0 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int loadfile(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!std::filesystem::exists(path) || !std::filesystem::is_regular_file(path))
            luaL_error(L, "file does not exist");

        std::string source = fileSystem->ReadFile(L, path);
        std::string bytecode = Compiler::Get()->Compile(source);

        std::string defaultChunkName = "@" + path.filename().string();
        const char* chunkName = luaL_optstring(L, 2, defaultChunkName.c_str());

        if (luau_load(L, chunkName, bytecode.c_str(), bytecode.size(), 0) != 0)
        {
            size_t length = 0;
            const char* error = lua_tolstring(L, -1, &length);
            lua_pop(L, 1);
            lua_pushnil(L);
            lua_pushlstring(L, error, length);
            return 2;
        }

        Closure* closure = clvalue(luaA_toobject(L, -1));
        if (closure->l.p)
            Security::Get()->ElevateProto(closure->l.p);

        return 1;
    }

    int loadfileasync(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        std::string defaultChunkName = "@" + path.filename().string();
        const char* chunkName = luaL_optstring(L, 2, defaultChunkName.c_str());

        Yielder::Get()->Yield(L, [L, fileSystem, path = std::move(path), chunkName](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            std::string source = fileSystem->ReadFile(L, path);
            std::string bytecode = Compiler::Get()->Compile(source);

            request->callback = [bytecode = std::move(bytecode), chunkName](lua_State* L) -> YieldingResult
            {
                if (luau_load(L, chunkName, bytecode.c_str(), bytecode.size(), 0) != 0)
                {
                    size_t length = 0;
                    const char* message = lua_tolstring(L, -1, &length);
                    std::string error = message ? std::string(message, length) : std::string("unknown error");

                    lua_pop(L, 1);
                    lua_pushnil(L);
                    lua_pushlstring(L, error.c_str(), error.size());
                    return { true, 2 };
                }

                Closure* closure = clvalue(luaA_toobject(L, -1));
                if (closure->l.p)
                    Security::Get()->ElevateProto(closure->l.p);

                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, LUA_MULTRET);
    }

    int dofile(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        if (!std::filesystem::exists(path) || !std::filesystem::is_regular_file(path))
            luaL_error(L, "file does not exist");

        std::string source = fileSystem->ReadFile(L, path);
        lua_remove(L, 1);

        std::string bytecode = Compiler::Get()->Compile(source);

        std::string defaultChunkName = "@" + path.filename().string();
        const char* chunkName = luaL_optstring(L, 2, defaultChunkName.c_str());

        if (lua_isstring(L, 2))
            lua_remove(L, 2);

        if (luau_load(L, chunkName, bytecode.c_str(), bytecode.size(), 0) != 0)
            lua_error(L);

        Closure* closure = clvalue(luaA_toobject(L, -1));
        if (closure->l.p)
            Security::Get()->ElevateProto(closure->l.p);

        lua_call(L, 0, LUA_MULTRET);
        return lua_gettop(L);
    }

    int dofileasync(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        lua_remove(L, 1);

        std::filesystem::path path = fileSystem->GetPath(L);

        std::string defaultChunkName = "@" + path.filename().string();
        const char* chunkName = luaL_optstring(L, 2, defaultChunkName.c_str());

        if (lua_isstring(L, 2))
            lua_remove(L, 2);

        Yielder::Get()->Yield(L, [L, fileSystem, path = std::move(path), chunkName](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            std::string source = fileSystem->ReadFile(L, path);
            std::string bytecode = Compiler::Get()->Compile(source);

            request->callback = [bytecode = std::move(bytecode), chunkName](lua_State* L) -> YieldingResult
            {
                if (luau_load(L, chunkName, bytecode.c_str(), bytecode.size(), 0) != 0)
                {
                    size_t length = 0;
                    const char* message = lua_tolstring(L, -1, &length);
                    std::string error = message ? std::string(message, length) : std::string("unknown error");

                    lua_pop(L, 1);
                    return { false, 0, error };
                }

                Closure* closure = clvalue(luaA_toobject(L, -1));
                if (closure->l.p)
                    Security::Get()->ElevateProto(closure->l.p);

                lua_call(L, 0, LUA_MULTRET);
                return { true, lua_gettop(L) };
            };
            request->completed = true;
        });

        return lua_yield(L, LUA_MULTRET);
    }

    int listfiles(lua_State* L)
    {
        FileSystem* fileSystem = FileSystem::Get();
        std::filesystem::path path = fileSystem->GetPath(L);

        lua_newtable(L);

        if (std::filesystem::is_directory(path))
        {
            int index = 1;

            for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(path))
            {
                std::filesystem::path relative = entry.path().lexically_relative(fileSystem->workspace);

                if (relative.string().rfind("..", 0) == 0)
                    continue;

                std::string name = relative.generic_string();
                lua_pushlstring(L, name.c_str(), name.size());
                lua_rawseti(L, -2, index++);
            }
        }

        return 1;
    }

    int isfile(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);
        lua_pushboolean(L, std::filesystem::is_regular_file(path));
        return 1;
    }

    int isfolder(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);
        lua_pushboolean(L, std::filesystem::is_directory(path));
        return 1;
    }

    int makefolder(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);
        lua_pushboolean(L, std::filesystem::create_directories(path));
        return 1;
    }

    int delfolder(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);

        if (!std::filesystem::is_directory(path))
            luaL_error(L, "cant delete a file");

        std::filesystem::remove_all(path);
        return 0;
    }

    int delfile(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);

        if (std::filesystem::is_directory(path))
            luaL_error(L, "cant delete a directiory");

        std::filesystem::remove(path);
        return 0;
    }

    int getcustomasset(lua_State* L)
    {
        std::filesystem::path path = FileSystem::Get()->GetPath(L);
        std::string fileName = path.filename().string();

        static std::filesystem::path texturesDirectory = std::filesystem::current_path() / "content" / "textures";

        std::filesystem::path assetPath = texturesDirectory / fileName;
        std::filesystem::create_directories(assetPath.parent_path());

        if (!std::filesystem::is_regular_file(assetPath))
            std::filesystem::copy(path, assetPath);

        lua_pushfstring(L, "rbxasset://textures/%s", fileName.c_str());
        return 1;
    }
}
