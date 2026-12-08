#include <Windows.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <string>

#include "lua.h"
#include "lualib.h"

#include "Yielder.hpp"

namespace Latte
{
    int lockwindow(lua_State* L)
    {
        return 0;
    }

    int unlockwindow(lua_State* L)
    {
        return 0;
    }

    int setwindowtitle(lua_State* L)
    {
        return 0;
    }

    int setwindowicon(lua_State* L)
    {
        return 0;
    }

    int setmousestate(lua_State* L)
    {
        return 0;
    }

    int setnonreplicatedproperty(lua_State* L)
    {
        return 0;
    }

    int toast_notification(lua_State* L)
    {
        return 0;
    }

    int ipc_send(lua_State* L)
    {
        return 0;
    }

    int createuitab(lua_State* L)
    {
        return 0;
    }

    int iskeydown(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        int key = (int)lua_tonumber(L, 1);

        if (FindWindowA(nullptr, "Roblox") != GetForegroundWindow())
        {
            lua_pushboolean(L, false);
            return 1;
        }

        lua_pushboolean(L, (GetAsyncKeyState(key) & 0x8000) != 0);
        return 1;
    }

    int iskeytoggled(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        int key = (int)lua_tonumber(L, 1);

        if (FindWindowA(nullptr, "Roblox") != GetForegroundWindow())
        {
            lua_pushboolean(L, false);
            return 1;
        }

        lua_pushboolean(L, GetKeyState(key) & 1);
        return 1;
    }

    int isrbxactive(lua_State* L)
    {
        lua_pushboolean(L, GetForegroundWindow() == FindWindowA(nullptr, "Roblox"));
        return 1;
    }

    int keypress(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        UINT key = (UINT)(int64_t)lua_tonumber(L, 1);

        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
            keybd_event(0, (BYTE)MapVirtualKeyA(key, MAPVK_VK_TO_VSC), KEYEVENTF_SCANCODE, 0);

        return 0;
    }

    int keyrelease(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        UINT key = (UINT)(int64_t)lua_tonumber(L, 1);

        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
            keybd_event(0, (BYTE)MapVirtualKeyA(key, MAPVK_VK_TO_VSC), KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP, 0);

        return 0;
    }

    int keytap(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        UINT key = (UINT)(int64_t)lua_tonumber(L, 1);

        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            keybd_event(0, (BYTE)MapVirtualKeyA(key, MAPVK_VK_TO_VSC), KEYEVENTF_SCANCODE, 0);
            keybd_event(0, (BYTE)MapVirtualKeyA(key, MAPVK_VK_TO_VSC), KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP, 0);
        }

        return 0;
    }

    int messagebox(lua_State* L)
    {
        const char* text = luaL_checkstring(L, 1);
        const char* caption = luaL_checkstring(L, 2);
        int type = luaL_optinteger(L, 3, 0);

        Yielder::Get()->Yield(L, [text, caption, type](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            int result = MessageBoxA(nullptr, text, caption, type);

            request->callback = [result](lua_State* L) -> YieldingResult
            {
                lua_pushinteger(L, result);
                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int mouse1click(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
        }

        return 0;
    }

    int mouse1press(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            double x = luaL_optnumber(L, 1, 0.0);
            double y = luaL_optnumber(L, 2, 0.0);
            mouse_event(MOUSEEVENTF_LEFTDOWN, (int)x, (int)y, 0, 0);
        }

        return 0;
    }

    int mouse1release(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            double x = luaL_optnumber(L, 1, 0.0);
            double y = luaL_optnumber(L, 2, 0.0);
            mouse_event(MOUSEEVENTF_LEFTUP, (int)x, (int)y, 0, 0);
        }

        return 0;
    }

    int mouse2click(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
        }

        return 0;
    }

    int mouse2press(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            double x = luaL_optnumber(L, 1, 0.0);
            double y = luaL_optnumber(L, 2, 0.0);
            mouse_event(MOUSEEVENTF_RIGHTDOWN, (int)x, (int)y, 0, 0);
        }

        return 0;
    }

    int mouse2release(lua_State* L)
    {
        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
        {
            double x = luaL_optnumber(L, 1, 0.0);
            double y = luaL_optnumber(L, 2, 0.0);
            mouse_event(MOUSEEVENTF_RIGHTUP, (int)x, (int)y, 0, 0);
        }

        return 0;
    }

    int mousemoveabs(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checktype(L, 2, LUA_TNUMBER);

        float x = (float)lua_tonumber(L, 1);
        float y = (float)lua_tonumber(L, 2);

        if (FindWindowA(nullptr, "Roblox") != GetForegroundWindow())
            return 0;

        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        if (screenWidth <= 1 || screenHeight <= 1)
            return 0;

        INPUT input{};
        input.type = INPUT_MOUSE;
        input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
        input.mi.dx = (LONG)(x * 65535.0f / (float)(screenWidth - 1));
        input.mi.dy = (LONG)(y * 65535.0f / (float)(screenHeight - 1));
        SendInput(1, &input, sizeof(INPUT));

        return 0;
    }

    int mousemoverel(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TNUMBER);
        luaL_checktype(L, 2, LUA_TNUMBER);

        int dx = (int)lua_tonumber(L, 1);
        int dy = (int)lua_tonumber(L, 2);

        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
            mouse_event(MOUSEEVENTF_MOVE, dx, dy, 0, 0);

        return 0;
    }

    int mousescroll(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TBOOLEAN);
        bool up = lua_toboolean(L, 1);
        double x = luaL_checknumber(L, 1);
        double y = luaL_optnumber(L, 2, 0.0);

        if (FindWindowA(nullptr, "Roblox") == GetForegroundWindow())
            mouse_event(MOUSEEVENTF_WHEEL, (int)x, (int)y, up ? WHEEL_DELTA : -WHEEL_DELTA, 0);

        return 0;
    }

    int setclipboard(lua_State* L)
    {
        std::string content;

        int count = lua_gettop(L);
        lua_getglobal(L, "tostring");

        for (int i = 1; i <= count; ++i)
        {
            if (i > 1)
                content += ' ';

            lua_pushvalue(L, -1);
            lua_pushvalue(L, i);
            lua_call(L, 1, 1);

            const char* text = lua_tostring(L, -1);
            content += text ? text : "nil";

            if (i > 1)
                fputs("\t", stdout);

            lua_pop(L, 1);
        }

        lua_pop(L, 1);

        if (!OpenClipboard(nullptr))
            luaL_error(L, "Failed to open clipboard");

        EmptyClipboard();

        HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, content.size() + 1);
        if (!memory)
        {
            CloseClipboard();
            luaL_error(L, "Failed to allocate clipboard memory");
        }

        void* buffer = GlobalLock(memory);
        if (!buffer)
        {
            CloseClipboard();
            GlobalFree(memory);
            luaL_error(L, "Failed to lock clipboard memory");
        }

        memcpy(buffer, content.c_str(), content.size() + 1);
        GlobalUnlock(memory);
        SetClipboardData(CF_TEXT, memory);
        CloseClipboard();
        GlobalFree(memory);

        return 0;
    }
}
