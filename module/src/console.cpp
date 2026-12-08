#include <Windows.h>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

#include "lua.h"
#include "lualib.h"

#include "Console.hpp"
#include "Yielder.hpp"

namespace Latte
{
    int rconsoleshow(lua_State* L)
    {
        HWND window = GetConsoleWindow();
        if (window)
            ShowWindow(window, SW_SHOW);

        return 0;
    }

    int rconsolehide(lua_State* L)
    {
        HWND window = GetConsoleWindow();
        if (window)
            ShowWindow(window, SW_HIDE);

        return 0;
    }

    int rconsoletoggle(lua_State* L)
    {
        HWND window = GetConsoleWindow();
        if (window)
            ShowWindow(window, IsWindowVisible(window) ? SW_HIDE : SW_SHOW);

        return 0;
    }

    int rconsolehidden(lua_State* L)
    {
        HWND window = GetConsoleWindow();
        lua_pushboolean(L, window && !IsWindowVisible(window));
        return 1;
    }

    int rconsoletop(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TBOOLEAN);
        bool topmost = lua_toboolean(L, 1);

        HWND window = GetConsoleWindow();
        if (window)
            SetWindowPos(window, topmost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW);

        return 0;
    }

    int rconsoleclear(lua_State* L)
    {
        system("cls");
        return 0;
    }

    int rconsolename(lua_State* L)
    {
        const char* title = luaL_checkstring(L, 1);
        SetConsoleTitleA(title);
        return 1;
    }

    int rconsoleinput(lua_State* L)
    {
        Yielder::Get()->Yield(L, [](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            std::string input;
            std::getline(std::cin, input);

            request->callback = [input](lua_State* L) -> YieldingResult
            {
                lua_pushlstring(L, input.c_str(), input.size());
                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int rconsoleprint(lua_State* L)
    {
        size_t length = 0;
        const char* text = luaL_checklstring(L, 1, &length);
        bool yield = luaL_optboolean(L, 2, true);
        bool escapeNulls = luaL_optboolean(L, 3, true);

        if (yield)
        {
            Yielder::Get()->Yield(L, [text, length, escapeNulls](const std::shared_ptr<ActiveYieldRequest>& request)
            {
                std::string output;
                output.reserve(length);

                for (size_t i = 0; i < length; ++i)
                {
                    if (escapeNulls && text[i] == '\0')
                        output.append("\0");
                    else
                        output.push_back(text[i]);
                }

                Console::Get()->Print(output);

                request->callback = [](lua_State* L) -> YieldingResult
                {
                    return { true, 0 };
                };
                request->completed = true;
            });

            return lua_yield(L, 0);
        }

        std::string output;
        output.reserve(length);

        for (size_t i = 0; i < length; ++i)
        {
            if (escapeNulls && text[i] == '\0')
                output.append("\0");
            else
                output.push_back(text[i]);
        }

        Console::Get()->Print(output);
        return 0;
    }

    int rconsoleinfo(lua_State* L)
    {
        size_t length = 0;
        const char* text = luaL_checklstring(L, 1, &length);
        std::string message(text, length);

        if (!luaL_optboolean(L, 2, true))
        {
            Console::Get()->Info(message);
            return 0;
        }

        Yielder::Get()->Yield(L, [message](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            Console::Get()->Info(message);

            request->callback = [](lua_State* L) -> YieldingResult
            {
                return { true, 0 };
            };
            request->completed = true;
        });

        return lua_yield(L, 0);
    }

    int rconsolewarn(lua_State* L)
    {
        size_t length = 0;
        const char* text = luaL_checklstring(L, 1, &length);
        std::string message(text, length);

        if (!luaL_optboolean(L, 2, true))
        {
            Console::Get()->Warn(message);
            return 0;
        }

        Yielder::Get()->Yield(L, [message](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            Console::Get()->Warn(message);

            request->callback = [](lua_State* L) -> YieldingResult
            {
                return { true, 0 };
            };
            request->completed = true;
        });

        return lua_yield(L, 0);
    }

    int rconsoleerr(lua_State* L)
    {
        size_t length = 0;
        const char* text = luaL_checklstring(L, 1, &length);
        std::string message(text, length);

        if (!luaL_optboolean(L, 2, true))
        {
            Console::Get()->Error(message);
            return 0;
        }

        Yielder::Get()->Yield(L, [message](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            Console::Get()->Error(message);

            request->callback = [](lua_State* L) -> YieldingResult
            {
                return { true, 0 };
            };
            request->completed = true;
        });

        return lua_yield(L, 0);
    }
}
