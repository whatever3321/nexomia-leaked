#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include <windows.h>
#include <tlhelp32.h>

namespace Nexomia::Injector
{
    static constexpr uintptr_t kModuleXorKey = 0x140293f60;

    static void DecryptInPlace(uint8_t* buf, size_t size)
    {
        const uint8_t* key = (const uint8_t*)kModuleXorKey;
        for (size_t i = 0; i < size; ++i)
            buf[i] ^= key[i & 0xFF];
    }

    std::wstring DecryptModuleToDisk()
    {
        DWORD attributes = GetFileAttributesW( nullptr);

        if (attributes == INVALID_FILE_ATTRIBUTES)
            ReportFatalError("Module not found, try redownloading all components");

        if (attributes & FILE_ATTRIBUTE_DIRECTORY)
            ReportFatalError("Path is a directory, not a file");

        HANDLE file = CreateFileW( nullptr, GENERIC_READ,
                                  FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                  FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            ReportFatalError("Failed to open the Module");

        DWORD size = GetFileSize(file, nullptr);

        uint8_t* buffer = (uint8_t*)VirtualAlloc(nullptr, size,
                                                 MEM_COMMIT | MEM_RESERVE,
                                                 PAGE_READWRITE);

        DWORD read = 0;
        ReadFile(file, buffer, size, &read, nullptr);
        CloseHandle(file);

        DecryptInPlace(buffer, size);

        if (size == 0 || size == (DWORD)-1 ||
            *(const uint16_t*)buffer != 0x5a4d )
        {
            ReportFatalError("Module is corrupted, try redownloading all components");
        }

        wchar_t tempDir[MAX_PATH]  = {};
        wchar_t outPath[MAX_PATH]  = {};

        if (GetTempPathW(MAX_PATH, tempDir) == 0)
            ReportFatalError("Failed to get the temp path");

        wcsncpy_s(outPath, MAX_PATH, tempDir, _TRUNCATE);
        wcscat_s(outPath, MAX_PATH, L"Nexomia.dll");
        GetFileAttributesW(outPath);

        HANDLE out = CreateFileW(outPath, GENERIC_WRITE, 0, nullptr,
                                 CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (out == INVALID_HANDLE_VALUE)
        {
            PWSTR roaming = nullptr;
            if (SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr,
                                     &roaming) != S_OK)
            {
                ReportFatalError("Unable to create the decrypted file and the "
                                 "fallback location was not found, make sure "
                                 "%TEMP% is accessible without UAC");
            }

            std::filesystem::path fallback =
                std::filesystem::path(roaming) / L"win.nexomia" / L"Cache" / L"Nexomia.dll";

            wcsncpy_s(outPath, MAX_PATH, fallback.c_str(), _TRUNCATE);
            out = CreateFileW(outPath, GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

            if (out == INVALID_HANDLE_VALUE)
            {
                ReportFatalError("Unable to create the decrypted file using "
                                 "either the primary or fallback location, "
                                 "please disable all Anti-Viruses");
            }

            CoTaskMemFree(roaming);
        }

        DWORD written = 0;
        WriteFile(out, buffer, size, &written, nullptr);
        VirtualFree(buffer, 0, MEM_RELEASE);
        CloseHandle(out);

        return outPath;
    }

    std::vector<ProcessRecord> EnumerateCandidateProcesses();

    bool IsAlreadyInjected(HANDLE process);

    bool IsSupportedRobloxVersion(HANDLE process, void* expectedVersion);

    void GetRemoteModuleBase(void** out, DWORD pid, const char* moduleName);

    void WaitForTargetWindow(HANDLE process);

    void MakeHyperionWritable(HANDLE process, void* hyperionBase);

    struct LoaderParams
    {
        DWORD   lastError;
        wchar_t path[0x104];
        void*   pfnLoadLibraryW;
        void*   pfnGetLastError;
        DWORD   status;
    };

    void InjectLoaderStub(HANDLE process, DWORD pid, const std::wstring& modulePath)
    {
        SetProcessThreadsSuspended(pid, FALSE);

        std::vector<uint8_t> stub = *(std::vector<uint8_t>*)0x140312e30;

        void* remoteParams = VirtualAllocEx(process, nullptr, 0x228,
                                            MEM_COMMIT | MEM_RESERVE,
                                            PAGE_READWRITE);

        *(void**)(stub.data() + 6) = remoteParams;

        void* remoteStub = VirtualAllocEx(process, nullptr, stub.size(),
                                          MEM_COMMIT | MEM_RESERVE,
                                          PAGE_EXECUTE_READWRITE);
        if (!remoteStub)
        {
            VirtualFreeEx(process, remoteParams, 0, MEM_RELEASE);
            CloseHandle(process);
            ReportFatalError("Failed to allocate ShellcodeBase, try reinstalling "
                             "Roblox and reboot your PC | Client: "
                             + std::to_string(pid));
        }

        LoaderParams params{};
        wcsncpy_s(params.path, 0x104, modulePath.c_str(), _TRUNCATE);

        WriteProcessMemory(process, remoteParams, &params, 0x228, nullptr);
        WriteProcessMemory(process, remoteStub, stub.data(), stub.size(),
                           nullptr);
    }

    void FindCompletionHandle(HANDLE process, DWORD pid)
    {
        HMODULE ntdll = LoadLibraryW(L"ntdll.dll");
        auto NtQueryInformationProcess = GetProcAddress(ntdll, "NtQueryInformationProcess");

        ULONG returnLength = 0;
        auto info = (PROCESS_HANDLE_SNAPSHOT_INFORMATION*) nullptr;
        NTSTATUS status = NtQueryInformationProcess(process, 0x33, info,
                                                    0x4000, &returnLength);

        if (!NT_SUCCESS(status))
        {
            ReportFatalError("NtQueryInformationProcess failed, try reinstalling "
                             "Roblox and reboot your PC and disable all "
                             "Anti-Viruses | Client: " + std::to_string(pid));
        }

        if (info->NumberOfHandles == 0)
        {
            ReportFatalError("No valid handles found, try reinstalling Roblox "
                             "and reboot your PC | Client: "
                             + std::to_string(pid));
        }

        auto typeBuffer = (uint8_t*)operator new(0x4000);
        std::memset(typeBuffer, 0, 0x4000);

        HANDLE self = GetCurrentProcess();

        for (size_t i = 0; i < info->NumberOfHandles; ++i)
        {
            HANDLE remote = info->Handles[i].HandleValue;

            HANDLE dup = nullptr;
            if (!DuplicateHandle(process, remote, self, &dup, 0, FALSE,
                                 DUPLICATE_SAME_ACCESS))
            {
                continue;
            }

            std::memset(typeBuffer, 0, 0x4000);

            auto NtQueryObject = GetProcAddress(LoadLibraryW(L"ntdll.dll"),
                                                "NtQueryObject");
            if (NtQueryObject(dup, 2, typeBuffer, 0x4000, nullptr) < 0)
            {
                CloseHandle(dup);
                continue;
            }

            auto typeInfo = (OBJECT_TYPE_INFORMATION*)typeBuffer;
            if (!typeInfo->TypeName.Buffer)
            {
                CloseHandle(dup);
                continue;
            }

            if (wcscmp(L"IoCompletion", typeInfo->TypeName.Buffer) == 0)
            {
                break;
            }

            CloseHandle(dup);
        }

        ReportFatalError("Failed to find CompletionHandle, try reinstalling "
                         "Roblox and reboot your PC and disable all "
                         "Anti-Viruses | Client: " + std::to_string(pid));
    }
}
