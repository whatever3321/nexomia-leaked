#include <algorithm>
#include <cctype>
#include <expected>
#include <format>
#include <iterator>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "lua.h"
#include "lualib.h"

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

#include "Yielder.hpp"
#include "Objects/SynSignal.hpp"
#include "Objects/WebSocket.hpp"

namespace Latte
{
    extern std::string g_hwid;

    std::mutex g_webSocketsMutex;
    std::vector<std::weak_ptr<Objects::WebSocket>> g_webSockets;

    static const std::string allowedMethods[] = { "get", "post", "put", "patch", "delete", "head", "options" };

    std::string GetJobId(lua_State* L);
    std::string GetPlaceId(lua_State* L);
    std::string StatusCodeToString(long statusCode);

    int Objects::WebSocket::WebSocketConnect(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TSTRING);

        size_t length = 0;
        const char* data = lua_tolstring(L, 1, &length);
        std::string url(data, length);

        if ((!url.starts_with("ws://") && !url.starts_with("wss://")) || url == "ws://" || url == "wss://")
            luaL_argerror(L, 1, "Invalid URL");

        Yielder::Get()->Yield(L, [url = std::move(url)](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            std::shared_ptr<WebSocketConnectResult> result = std::make_shared<WebSocketConnectResult>();
            std::shared_ptr<WebSocket> socket = std::make_shared<WebSocket>();
            socket->url = url;

            std::expected<void, std::string> connected = socket->Connect(socket);
            if (!connected)
                result->error = connected.error();
            else
                result->socket = socket;

            request->callback = [result = std::move(result), request](lua_State* L) -> YieldingResult
            {
                std::shared_ptr<WebSocketConnectResult> connectResult = result;
                if (!connectResult)
                    return { false, 0, "Internal error" };

                if (!connectResult->socket)
                    return { false, 0, connectResult->error.empty() ? std::string("Failed to connect") : connectResult->error };

                std::shared_ptr<WebSocket> socket = connectResult->socket;

                std::shared_ptr<SynSignal> onMessage = std::make_shared<SynSignal>();
                onMessage->self = onMessage;
                socket->OnMessage = onMessage;

                std::shared_ptr<SynSignal> onClose = std::make_shared<SynSignal>();
                onClose->self = onClose;
                socket->OnClose = onClose;

                new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<WebSocket>), 127)) std::shared_ptr<WebSocket>(socket);
                lua_getfield(L, LUA_REGISTRYINDEX, socket->GetMetatableName());
                lua_setmetatable(L, -2);

                {
                    std::lock_guard<std::mutex> lock(g_webSocketsMutex);
                    g_webSockets.push_back(socket);
                }

                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }

    int queueonteleport(lua_State* L)
    {
        size_t length = 0;
        const char* data = luaL_checklstring(L, 1, &length);
        std::string script(data, length);

        Yielder::Get()->teleportQueue.push_back(script);

        return 0;
    }

    int request(lua_State* L)
    {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_getfield(L, 1, "Url");
        if (lua_isnil(L, -1))
            luaL_argerror(L, 1, std::format("Options must have a {}", "Url").c_str());
        if (!lua_isstring(L, -1))
            luaL_argerror(L, 1, std::format("{} must be a string", "Url").c_str());

        size_t urlLength = 0;
        const char* urlData = lua_tolstring(L, -1, &urlLength);
        lua_pop(L, 1);
        std::string url(urlData, urlLength);

        if (!url.starts_with("http://") && !url.starts_with("https://"))
            luaL_argerror(L, 1, "Url needs to start with http:// or https://");

        std::string defaultMethod = "GET";
        std::string method;

        lua_getfield(L, 1, "Method");
        if (lua_isnil(L, -1))
        {
            lua_pop(L, 1);
            method = defaultMethod;
        }
        else if (lua_isstring(L, -1))
        {
            size_t methodLength = 0;
            const char* methodData = lua_tolstring(L, -1, &methodLength);
            lua_pop(L, 1);
            method = std::string(methodData, methodLength);
        }
        else
        {
            luaL_argerror(L, 1, std::format("{} must be a string", "Method").c_str());
        }

        std::transform(method.begin(), method.end(), method.begin(), tolower);

        if (std::find(std::begin(allowedMethods), std::end(allowedMethods), method) == std::end(allowedMethods))
            luaL_argerror(L, 1, "Method must be one of these 'GET', 'POST', 'PUT', 'PATCH', 'DELETE', 'HEAD', 'OPTIONS'");

        std::string jobId = GetJobId(L);
        std::string placeId = GetPlaceId(L);

        nlohmann::json sessionInfo;
        sessionInfo["GameId"] = jobId;
        sessionInfo["PlaceId"] = placeId;

        cpr::Header headers;
        headers.insert({ "User-Agent", "Nexomia.win" });
        headers.insert({ "Roblox-Session-Id", sessionInfo.dump() });
        headers.insert({ "Roblox-Place-Id", placeId });
        headers.insert({ "Roblox-Game-Id", jobId });

        lua_getfield(L, 1, "Headers");
        if (!lua_isnil(L, -1))
        {
            if (!lua_istable(L, -1))
                luaL_argerror(L, 1, "Headers must be a table");

            lua_pushnil(L);
            while (lua_next(L, -2))
            {
                if (!lua_isstring(L, -2) || !lua_isstring(L, -1))
                    luaL_argerror(L, 1, "Header key and value must be strings");

                headers[lua_tostring(L, -2)] = lua_tostring(L, -1);
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        headers["Nexomia-Fingerprint"] = g_hwid;
        headers["Nexomia-User-Identifier"] = g_hwid;

        cpr::Cookies cookies;

        lua_getfield(L, 1, "Cookies");
        if (!lua_isnil(L, -1))
        {
            if (!lua_istable(L, -1))
                luaL_argerror(L, 1, "Cookies must be a table");

            lua_pushnil(L);
            while (lua_next(L, -2))
            {
                if (!lua_isstring(L, -2) || !lua_isstring(L, -1))
                    luaL_argerror(L, 1, "Cookie key and value must be strings");

                cookies.push_back(cpr::Cookie(lua_tostring(L, -2), lua_tostring(L, -1)));
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);

        std::string body;

        lua_getfield(L, 1, "Body");
        if (!lua_isnil(L, -1))
        {
            if (!lua_isstring(L, -1))
                luaL_argerror(L, 1, "Body must be a string");

            size_t bodyLength = 0;
            const char* bodyData = lua_tolstring(L, -1, &bodyLength);
            body.assign(bodyData, bodyLength);
        }
        lua_pop(L, 1);

        Yielder::Get()->Yield(L, [url, method, headers, body, cookies](const std::shared_ptr<ActiveYieldRequest>& request)
        {
            cpr::Session session;
            session.SetUrl(cpr::Url{ url });
            session.SetHeader(headers);
            session.SetCookies(cookies);
            session.SetBody(cpr::Body{ body });

            cpr::Response response;
            if (method == "get")
                response = session.Get();
            else if (method == "post")
                response = session.Post();
            else if (method == "put")
                response = session.Put();
            else if (method == "patch")
                response = session.Patch();
            else if (method == "delete")
                response = session.Delete();
            else if (method == "head")
                response = session.Head();
            else if (method == "options")
                response = session.Options();

            request->callback = [response](lua_State* L) -> YieldingResult
            {
                lua_newtable(L);

                lua_pushboolean(L, response.status_code >= 200 && response.status_code < 300);
                lua_setfield(L, -2, "Success");

                lua_pushinteger(L, response.status_code);
                lua_setfield(L, -2, "StatusCode");

                lua_pushlstring(L, response.text.c_str(), response.text.size());
                lua_setfield(L, -2, "Body");

                std::string statusMessage = StatusCodeToString(response.status_code);
                lua_pushlstring(L, statusMessage.c_str(), statusMessage.size());
                lua_setfield(L, -2, "StatusMessage");

                lua_newtable(L);
                for (const auto& [name, value] : response.header)
                {
                    lua_pushstring(L, value.c_str());
                    lua_setfield(L, -2, name.c_str());
                }
                lua_setfield(L, -2, "Headers");

                return { true, 1 };
            };
            request->completed = true;
        });

        return lua_yield(L, 1);
    }
}
