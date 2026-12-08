#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <new>
#include <string>
#include <unordered_map>

#include <Windows.h>
#include <process.h>
#include <d3d11.h>
#include <dxgi.h>

#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

#include "lua.h"
#include "lualib.h"
#include "lstate.h"

#include "Roblox.hpp"
#include "RuntimeState.hpp"

extern const uintptr_t g_robloxBase;

namespace RBX
{
    constexpr uintptr_t kFastVariableRegistry = 0x86780e8;
    constexpr uintptr_t kRenderRoot           = 0x831c798;

    struct RenderJob;

    struct ScriptContextHolder
    {
        void**      vtable;
        uint8_t     pad0[0x20 - 0x08];
        void*       field20;
        uint8_t     pad1[0x28 - 0x28];
        void*       field28;
        uint8_t     pad2[0x38 - 0x30];
        void*       graphics;
        uint8_t     pad3[0x40 - 0x40];
        void*       refCount;
    };

    struct GraphicsHolder
    {
        uint8_t     pad0[0x28 - 0x00];
        void*       deviceOwner;
        void*       refCount;
    };

    struct FastVariableRegistry;
}

namespace Latte
{
    struct DrawingManager
    {
        std::vector<std::shared_ptr<void>> drawings;
        std::mutex                         lock;
        uint8_t  pad0[0x68 - 0x40];
        void*    atlasOwner;
        void**   renderer;
        void*    device;
        void*    context;
        void*    renderTarget;
        void*    origPresentSlot;
        void*    origResizeSlot;
        WNDPROC  origWndProc;

        void*    surface;
        void*    rendererData[3];
        struct { HWND hwnd; } windowInfo;
        ImFontAtlas* atlas;
    };

    template <typename... Args> uint32_t CallSlot(void* self, size_t offset, Args... args);
    ImFontAtlas* ContextFontAtlas(ImGuiContext* ctx);
    uint32_t&    AtlasFlags(ImFontAtlas* atlas);
    void         ClearAtlasTexture(ImFontAtlas* atlas);
    void         SetContextField(ImGuiContext* ctx, size_t offset, auto value);
    void*        AddFontWithRanges(ImFontAtlas*, const void* ranges, ImFontConfig*);
    void*        AddFontDefault(ImFontAtlas*, ImFontConfig*);
    void*        AddFontFromFileTTF(ImFontAtlas*, const char* path);
    void*        FindFastVariableByPrefix(const std::string& name, const std::string& value);
    void         StoreFastVariable(void* fvar, const std::string& value);
    void         BuildAppDataPaths(void* paths);
    DrawingManager* DrawingManager_Get();
    void*        StartWebSocketServer(void* storage);
    void         ReleaseRefCount(int32_t* rc);
    void         SettingsPollThread();
    void         ThreadTrampoline(void* entry);
    LRESULT CALLBACK OverlayWndProc(HWND, UINT, WPARAM, LPARAM);
    int64_t Present_Hook(void* self);
    int64_t Resize_Hook(void* self, uint32_t width, uint32_t height);
    void    OverlayRendererCreateWindow(void*);
    void    OverlayRendererDestroyWindow(void*);

    RBX::FastVariableRegistry** g_fastVariables = nullptr;
    void*                       g_renderRoot    = nullptr;

    void* g_origScriptContextSlot2 = nullptr;
    void* g_origStateSlot1         = nullptr;
    void* g_origStateSlot7         = nullptr;

    void** g_patchedHolderVtable = nullptr;
    void** g_patchedStateVtable  = nullptr;

    ImGuiContext* g_imgui          = nullptr;
    WNDPROC       g_origWndProc    = nullptr;
    void*         g_origPresent    = nullptr;
    void*         g_origResize     = nullptr;

    struct FlagOverrideNode
    {
        void*       unused;
        const char* text;
        FlagOverrideNode* next;
    };
    FlagOverrideNode* g_flagOverrides = nullptr;

    static uint64_t HashFlagName(const std::string& name)
    {
        uint64_t h = 0xcbf29ce484222325ull;
        for (unsigned char c : name)
            h = (h ^ c) * 0x100000001b3ull;
        return h;
    }

    static void* FindFastVariable(const std::string& name)
    {
        auto* map = *g_fastVariables;
        if (map == nullptr)
            return nullptr;

        const uint64_t hash = HashFlagName(name);

        auto* self    = reinterpret_cast<void**>(map);
        auto* buckets = reinterpret_cast<void***>(self[3]);
        const uint64_t index = reinterpret_cast<uint64_t>(self[6]) & hash;

        void** node = reinterpret_cast<void**>(buckets[2 * index + 1]);
        void** last = reinterpret_cast<void**>(buckets[2 * index]);
        void** end  = reinterpret_cast<void**>(self[1]);

        for (; node != end; node = reinterpret_cast<void**>(node[1]))
        {
            const char* key = reinterpret_cast<const char*>(&node[2]);
            const size_t keyLength   = reinterpret_cast<size_t>(node[4]);
            const size_t keyCapacity = reinterpret_cast<size_t>(node[5]);
            if (keyCapacity > 15)
                key = reinterpret_cast<const char*>(node[2]);

            if (keyLength == name.size() &&
                (keyLength == 0 || std::memcmp(key, name.data(), keyLength) == 0))
                return node;

            if (node == last)
                break;
        }
        return nullptr;
    }

    static void ApplyFlagOverrides()
    {
        for (FlagOverrideNode* node = g_flagOverrides; node != nullptr; node = node->next)
        {
            if (node->text == nullptr)
                continue;

            const std::string entry(node->text);
            const size_t split = entry.find('=');
            if (split == std::string::npos)
                continue;

            const std::string name  = entry.substr(0, split);
            const std::string value = entry.substr(split + 1);

            void* fvar = FindFastVariable(name);
            if (fvar == nullptr)
                fvar = FindFastVariableByPrefix(name, value);
            if (fvar == nullptr)
                continue;

            StoreFastVariable(fvar, value);
        }
    }

    static int64_t ScriptContextSlot2_Hook(void* self, RBX::ScriptContextHolder** holder);

    static void InstallHolderHook(RBX::ScriptContextHolder* holder)
    {
        if (g_patchedHolderVtable == nullptr)
        {
            auto** copy = static_cast<void**>(::operator new(0x98));
            std::memcpy(copy, holder->vtable, 0x98);

            g_origScriptContextSlot2 = copy[2];
            copy[2] = reinterpret_cast<void*>(&ScriptContextSlot2_Hook);

            g_patchedHolderVtable = copy;
        }
        holder->vtable = g_patchedHolderVtable;
    }

    static int64_t StateSlot1_Hook(void** self, int64_t arg);
    static int64_t StateSlot7_Hook(void** self, int64_t arg);

    static void InstallStateHook(void** stateObject)
    {
        if (stateObject == nullptr || *stateObject == nullptr)
            return;

        if (g_patchedStateVtable == nullptr)
        {
            auto** copy = static_cast<void**>(::operator new(0x50));
            std::memcpy(copy, *stateObject, 0x50);

            g_origStateSlot1 = copy[1];
            copy[1] = reinterpret_cast<void*>(&StateSlot1_Hook);

            g_origStateSlot7 = copy[7];
            copy[7] = reinterpret_cast<void*>(&StateSlot7_Hook);

            g_patchedStateVtable = copy;
        }
        *stateObject = g_patchedStateVtable;
    }

    static int64_t ScriptContextSlot2_Hook(void* self, RBX::ScriptContextHolder** holder)
    {
        auto** chain = reinterpret_cast<void***>(*holder);
        if (chain[0x1f8 / 8] != nullptr &&
            reinterpret_cast<void**>(chain[0x1f8 / 8])[0x1a0 / 8] != nullptr)
        {
            auto** stateObject =
                reinterpret_cast<void**>(reinterpret_cast<void**>(chain[0x28 / 8])[0x140 / 8]);
            if (stateObject != nullptr)
                InstallStateHook(stateObject);
        }

        using Original = int64_t (*)(void*);
        return reinterpret_cast<Original>(g_origScriptContextSlot2)(self);
    }

    static void InitOverlay(DrawingManager* ov)
    {
        ImGuiContext* previous = g_imgui;

        g_imgui = ImGui::CreateContext();
        if (g_imgui != nullptr)
            ImGui::SetCurrentContext(g_imgui);
        ImGui::StyleColorsDark();
        if (previous != nullptr)
            g_imgui = previous;
        ImGui::GetIO();

        ImFontAtlas* atlas = ContextFontAtlas(g_imgui);
        ov->atlas = atlas;

        ImFontConfig config{};
        config.PixelSnapH         = true;
        config.OversampleH        = 3;
        config.OversampleV        = 3;
        config.GlyphMaxAdvanceX   = FLT_MAX;
        config.RasterizerMultiply = 1.0f;
        config.RasterizerDensity  = 1.0f;
        config.GlyphExtraAdvanceX = 1.0f;

        g_rangeA = AddFontWithRanges(atlas, kBlob_1808b4c70, &config);
        g_rangeB = AddFontDefault(atlas, &config);
        g_rangeC = AddFontWithRanges(atlas, kBlob_1808a4fb0, &config);
        g_rangeD = AddFontWithRanges(atlas, kBlob_1808f6380, &config);
        ClearAtlasTexture(atlas);
        AtlasFlags(atlas) |= 0x28;

        g_fontConsolas     = AddFontFromFileTTF(atlas, "C:\\Windows\\Fonts\\consola.ttf");
        g_fontCascadiaMono = AddFontFromFileTTF(atlas, "C:\\Windows\\Fonts\\CascadiaMono.ttf");
        g_fontCascadiaCode = AddFontFromFileTTF(atlas, "C:\\Windows\\Fonts\\CascadiaCode.ttf");
        g_fontLucida       = AddFontFromFileTTF(atlas, "C:\\Windows\\Fonts\\lucon.ttf");

        auto* root   = reinterpret_cast<uint8_t**>(g_renderRoot)[1];
        auto* holder = reinterpret_cast<void**>(root + 0x578);
        void* owner  = holder[0x28 / 8];
        auto* rc     = static_cast<int32_t*>(holder[0x30 / 8]);
        if (rc != nullptr)
            _InterlockedIncrement(rc + 2);

        void** renderer = reinterpret_cast<void***>(owner)[0x10 / 8];
        renderer = reinterpret_cast<void**>(reinterpret_cast<void**>(renderer)[0x80 / 8]);
        ov->renderer = renderer;

        CallSlot(renderer,    0x38, kBlob_180919330, &ov->device);
        CallSlot(ov->device,  0x140,                 &ov->context);
        CallSlot(renderer,    0x60,                  &ov->windowInfo);
        CallSlot(renderer,    0x48, 0, kBlob_1809193e0, &ov->surface);
        CallSlot(ov->device,  0x48, ov->surface, kSurfaceDesc, &ov->renderTarget);
        CallSlot(ov->surface, 0x10);

        ImGui_ImplWin32_Init(ov->windowInfo.hwnd);

        ImGui::GetIO().BackendRendererName  = "imgui_impl_dx11";
        ImGui::GetIO().BackendFlags        |= 0x18;
        SetContextField(g_imgui, 0x0c38, 0x4000);
        SetContextField(g_imgui, 0x0c3c, 0x4000);
        SetContextField(g_imgui, 0x0c48, nullptr);
        SetContextField(g_imgui, 0x0c50, &OverlayRendererCreateWindow);
        SetContextField(g_imgui, 0x0c58, &OverlayRendererDestroyWindow);

        void* qiA = nullptr;
        void* qiB = nullptr;
        void* qiC = nullptr;
        if (CallSlot(ov->device, 0x00, kBlob_180902588, &qiA) == 0 &&
            CallSlot(qiA,        0x30, kBlob_180902598, &qiB) == 0 &&
            CallSlot(qiB,        0x30, kBlob_1809025a8, &qiC) == 0)
        {
            ov->rendererData[0] = ov->device;
            ov->rendererData[1] = ov->renderTarget;
            ov->rendererData[2] = qiC;
        }
        if (qiA != nullptr) CallSlot(qiA, 0x10);
        if (qiB != nullptr) CallSlot(qiB, 0x10);

        CallSlot(ov->rendererData[0], 0x08);
        CallSlot(ov->rendererData[1], 0x08);

        g_origWndProc = reinterpret_cast<WNDPROC>(
            SetWindowLongPtrA(ov->windowInfo.hwnd, GWLP_WNDPROC,
                              reinterpret_cast<LONG_PTR>(&OverlayWndProc)));

        void** original = *reinterpret_cast<void***>(renderer);
        auto** copy = static_cast<void**>(::operator new(0x1000));
        std::memcpy(copy, original, 512);

        g_origPresent = original[0x40 / 8];
        copy[0x40 / 8] = reinterpret_cast<void*>(&Present_Hook);

        g_origResize = original[0x68 / 8];
        copy[0x68 / 8] = reinterpret_cast<void*>(&Resize_Hook);

        *reinterpret_cast<void***>(renderer) = copy;

        if (rc != nullptr)
            ReleaseRefCount(rc);
    }

    void ModuleInit()
    {
        ApplyFlagOverrides();

        BuildAppDataPaths(g_paths);

        auto* entry = new void*(reinterpret_cast<void*>(&SettingsPollThread));
        std::thread(ThreadTrampoline, entry).detach();

        InitOverlay(DrawingManager_Get());

        if (g_webSocketServer == nullptr)
            g_webSocketServer = StartWebSocketServer(
                ::operator new(0x440, std::align_val_t{0x40}));

        auto* holder = reinterpret_cast<RBX::ScriptContextHolder*>(
            reinterpret_cast<uint8_t**>(g_renderRoot)[1] + 0x578);

        InstallHolderHook(holder);

        auto** chain = reinterpret_cast<void***>(holder);
        if (chain[0x1f8 / 8] != nullptr &&
            reinterpret_cast<void**>(chain[0x1f8 / 8])[0x1a0 / 8] != nullptr)
        {
            auto** stateObject =
                reinterpret_cast<void**>(reinterpret_cast<void**>(chain[0x28 / 8])[0x140 / 8]);
            if (stateObject != nullptr)
                InstallStateHook(stateObject);
        }
    }
}
