#include <cstdint>
#include <cstring>

#include <windows.h>
#include <winternl.h>

namespace Nexomia::Injector
{
    static constexpr std::uint32_t kFnvPrime = 0x01000193u;

    static std::uint32_t HashExportName(const char* name, std::uint32_t seed)
    {
        std::uint32_t h = seed;
        for (const char* p = name; *p; ++p)
            h = (h ^ static_cast<std::uint8_t>(*p)) * kFnvPrime;
        return h;
    }

    static void* ResolveByHash(std::uint32_t wanted, std::uint32_t seed)
    {
        auto* peb = reinterpret_cast<PEB*>(__readgsqword(0x60));
        auto* entry = reinterpret_cast<LDR_DATA_TABLE_ENTRY*>(
            peb->Ldr->InLoadOrderModuleList.Flink);

        for (;; entry = reinterpret_cast<LDR_DATA_TABLE_ENTRY*>(entry->Reserved1[0]))
        {
            auto* base = static_cast<std::uint8_t*>(entry->DllBase);
            if (!base)
                continue;

            const auto e_lfanew = *reinterpret_cast<std::int32_t*>(base + 0x3c);
            const auto export_rva =
                *reinterpret_cast<std::uint32_t*>(base + e_lfanew + 0x88);
            if (!export_rva)
                continue;

            auto* dir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base + export_rva);
            auto* names = reinterpret_cast<std::uint32_t*>(base + dir->AddressOfNames);

            for (std::uint32_t i = dir->NumberOfNames; i-- > 0;)
            {
                const char* name = reinterpret_cast<const char*>(base + names[i]);
                if (HashExportName(name, seed) != wanted)
                    continue;

                auto* ordinals =
                    reinterpret_cast<std::uint16_t*>(base + dir->AddressOfNameOrdinals);
                auto* functions =
                    reinterpret_cast<std::uint32_t*>(base + dir->AddressOfFunctions);
                return base + functions[ordinals[i]];
            }
        }
    }

    template <class Fn>
    static Fn CachedResolve(Fn* slot, std::uint32_t wanted, std::uint32_t seed)
    {
        if (*slot)
            return *slot;
        *slot = reinterpret_cast<Fn>(ResolveByHash(wanted, seed));
        return *slot;
    }

    static decltype(&LoadLibraryW) g_LoadLibraryW;
    static decltype(&GetProcAddress) g_GetProcAddress;
    static decltype(&GetModuleHandleExW) g_GetModuleHandleExW;
    static decltype(&GetModuleFileNameW) g_GetModuleFileNameW;

    using RtlInitUnicodeString_t = void(NTAPI*)(PUNICODE_STRING, PCWSTR);
    static RtlInitUnicodeString_t g_RtlInitUnicodeString;

    static void BootstrapLoaderPrimitives()
    {
        g_LoadLibraryW = CachedResolve(&g_LoadLibraryW, 0x96a02491, 0x4869dbcd);
        g_GetModuleHandleExW =
            CachedResolve(&g_GetModuleHandleExW, 0x30f6adf6, 0xecc6f04e);
        g_GetProcAddress = CachedResolve(&g_GetProcAddress, 0x9323511b, 0xf598178f);
        g_RtlInitUnicodeString =
            CachedResolve(&g_RtlInitUnicodeString, 0xb91e5429, 0x298fb703);
    }

    static void* ResolveFromModule(const wchar_t* module_name, const char* proc_name)
    {
        HMODULE h = g_LoadLibraryW(module_name);
        if (!h)
            return nullptr;
        return reinterpret_cast<void*>(g_GetProcAddress(h, proc_name));
    }
}
