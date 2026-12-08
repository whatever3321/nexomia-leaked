#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "lua.h"
#include "lualib.h"

#include "imgui.h"

#include "DrawingManager.hpp"
#include "Objects/Drawing.hpp"

namespace Latte
{
    int Drawing_new(lua_State* L)
    {
        size_t length = 0;
        const char* name = luaL_checklstring(L, 1, &length);
        std::string type(name, length);

        if (type != "Line" && type != "Circle" && type != "Shader" && type != "Square" &&
            type != "Quad" && type != "Triangle" && type != "Text" && type != "Image")
            luaL_argerror(L, 1, "Invalid drawing type");

        std::shared_ptr<Objects::Drawing> drawing = std::make_shared<Objects::Drawing>();
        drawing->Visible = false;
        drawing->Transparency = 1.0f;
        drawing->Color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        drawing->ZIndex = 1;

        if (type == "Line")
        {
            drawing->Type = Objects::DrawingType::Line;
            drawing->Line.Thickness = 1.0f;
        }
        else if (type == "Circle")
        {
            drawing->Type = Objects::DrawingType::Circle;
            drawing->Circle.NumSides = 12;
            drawing->Circle.Radius = 5.0f;
            drawing->Circle.Position = ImVec2(500.0f, 500.0f);
            drawing->Circle.Thickness = 1.0f;
            drawing->Circle.Filled = false;
        }
        else if (type == "Shader")
        {
            drawing->Type = Objects::DrawingType::Shader;
            drawing->Shader.Position = ImVec2(0.0f, 0.0f);
            drawing->Shader.Size = ImVec2(0.0f, 0.0f);
            drawing->Shader.field_1F0 = 0;
            drawing->Shader.field_288 = 0;
            drawing->Shader.field_290 = 0;
        }
        else if (type == "Square")
        {
            drawing->Type = Objects::DrawingType::Square;
            drawing->Square.Position = ImVec2(500.0f, 500.0f);
            drawing->Square.Size = ImVec2(1.0f, 1.0f);
            drawing->Square.Thickness = 1.0f;
            drawing->Square.Filled = false;
        }
        else if (type == "Quad")
        {
            drawing->Type = Objects::DrawingType::Quad;
            drawing->Quad.PointA = ImVec2(0.0f, 0.0f);
            drawing->Quad.PointB = ImVec2(0.0f, 0.0f);
            drawing->Quad.PointC = ImVec2(0.0f, 0.0f);
            drawing->Quad.PointD = ImVec2(0.0f, 0.0f);
            drawing->Quad.Thickness = 1.0f;
            drawing->Quad.Filled = false;
        }
        else if (type == "Triangle")
        {
            drawing->Type = Objects::DrawingType::Triangle;
            drawing->Triangle.PointA = ImVec2(0.0f, 0.0f);
            drawing->Triangle.PointB = ImVec2(0.0f, 0.0f);
            drawing->Triangle.PointC = ImVec2(0.0f, 0.0f);
            drawing->Triangle.Thickness = 1.0f;
            drawing->Triangle.Filled = false;
        }
        else if (type == "Text")
        {
            drawing->Type = Objects::DrawingType::Text;
            drawing->Text.Font = 0;
            drawing->Text.Text = "Hello World";
            drawing->Text.Position = ImVec2(500.0f, 500.0f);
            drawing->Text.Size = 5.0f;
            drawing->Text.Centered = false;
            drawing->Text.Outlined = false;
            drawing->Text.OutlineColor = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
            drawing->Text.OutlineTransparency = 1.0f;
        }
        else if (type == "Image")
        {
            drawing->Type = Objects::DrawingType::Image;
            drawing->Image.Position = ImVec2(500.0f, 500.0f);
            drawing->Image.Loaded = false;
            drawing->Image.field_14D = false;
        }

        DrawingManager* manager = DrawingManager::Get();
        {
            std::lock_guard<std::mutex> lock(manager->mutex);
            manager->objects.push_back(drawing);
        }

        new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<Objects::Drawing>), 127)) std::shared_ptr<Objects::Drawing>(drawing);
        lua_getfield(L, LUA_REGISTRYINDEX, drawing->GetMetatableName());
        lua_setmetatable(L, -2);

        return 1;
    }

    int getalldrawobjects(lua_State* L)
    {
        DrawingManager* manager = DrawingManager::Get();
        int index = 1;

        lua_newtable(L);

        for (const std::shared_ptr<Objects::Drawing>& drawing : manager->objects)
        {
            new (lua_newuserdatatagged(L, sizeof(std::shared_ptr<Objects::Drawing>), 127)) std::shared_ptr<Objects::Drawing>(drawing);
            lua_getfield(L, LUA_REGISTRYINDEX, drawing->GetMetatableName());
            lua_setmetatable(L, -2);
            lua_rawseti(L, -2, index++);
        }

        return 1;
    }

    int cleardrawcache(lua_State* L)
    {
        DrawingManager::Get()->Clear();
        return 0;
    }

    int getrenderproperty(lua_State* L)
    {
        CheckNativeObject(L, 1, ObjectType::Drawing);

        lua_pushvalue(L, 1);
        lua_getfield(L, -1, luaL_checkstring(L, 2));

        return 1;
    }

    int setrenderproperty(lua_State* L)
    {
        CheckNativeObject(L, 1, ObjectType::Drawing);
        luaL_checkany(L, 3);

        lua_pushvalue(L, 1);
        lua_pushvalue(L, 3);
        lua_setfield(L, -2, luaL_checkstring(L, 2));

        return 0;
    }

    int isrenderobj(lua_State* L)
    {
        bool result = false;

        if (lua_userdatatag(L, 1) == 127)
        {
            const std::shared_ptr<NativeObject>& object = *static_cast<std::shared_ptr<NativeObject>*>(lua_touserdata(L, 1));
            if (object->type == ObjectType::Drawing)
                result = true;
        }

        lua_pushboolean(L, result);
        return 1;
    }

    int setfpscap(lua_State* L)
    {
        double fps = luaL_checknumber(L, 1);

        if (!std::isfinite(fps) || fps < 0.0)
            luaL_argerror(L, 1, "invalid fps");

        SetFrameDelay(fps != 0.0 ? 1.0 / fps : 0.0);
        qword_18099C6C8(true);

        return 0;
    }

    int getfpscap(lua_State* L)
    {
        double frameDelay = 0.0;
        GetFrameDelay(&frameDelay);

        lua_pushnumber(L, frameDelay != 0.0 ? 1.0 / frameDelay : 0.0);
        return 1;
    }
}
