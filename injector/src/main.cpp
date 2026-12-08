#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include <windows.h>
#include <tlhelp32.h>

namespace Nexomia::Injector
{
    static void SetProcessThreadsSuspended(DWORD pid, BOOL suspend)
    {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
            return;

        THREADENTRY32 entry{};
        entry.dwSize = sizeof(entry);

        for (BOOL more = Thread32First(snapshot, &entry);
             more;
             more = Thread32Next(snapshot, &entry))
        {
            if (entry.th32OwnerProcessID != pid)
                continue;

            HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME, FALSE,
                                       entry.th32ThreadID);
            if (!thread)
                continue;

            if (suspend)
                SuspendThread(thread);
            else
                ResumeThread(thread);

            CloseHandle(thread);
        }

        CloseHandle(snapshot);
    }

    static void ReportFatalError(const std::string& message)
    {
        PWSTR roaming = nullptr;
        SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &roaming);

        std::filesystem::path logFile =
            std::filesystem::path(roaming) / L"win.nexomia" / L"Logs" / L"Error.txt";

        sub_1402581a4(logFile, message);
        CoTaskMemFree(roaming);

        _beginthreadex(nullptr, 0, sub_140104020,  nullptr, 0, nullptr);
    }

    static void RequireKeysFromUi()
    {
    }

    int main(int , char** )
    {
        HMODULE bcrypt = LoadLibraryW(L"bcrypt.dll");
        std::memset( nullptr, 0, 0x208);

        VerifyFileOnDisk();

        RequireKeysFromUi();

        SetCurrentDirectoryW( nullptr);

        VerifyTextInMemory();

        std::wstring modulePath = DecryptModuleToDisk();

        for (const ProcessRecord& candidate : EnumerateCandidateProcesses())
        {
            HANDLE target = OpenProcess(0x1ffffe, FALSE, candidate.pid);
            if (!target)
                continue;

            if (IsAlreadyInjected(target))
            {
                CloseHandle(target);
                continue;
            }

            if (!IsSupportedRobloxVersion(target, (void*)0x140312df0))
            {
                ReportFatalError(
                    std::string("Unsupported Roblox version, make sure to download "
                                "the supported version of Roblox "
                                "(https://rdd.whatexpsare.online/"
                                "?channel=LIVE&binaryType=WindowsPlayer&version=")
                    +  ""
                    + ") | Client: "
                    + std::to_string(candidate.pid));
            }

            WaitForTargetWindow(target);

            void* hyperionBase = nullptr;
            GetRemoteModuleBase(&hyperionBase, candidate.pid, "RobloxPlayerBeta.dll");
            if (!hyperionBase)
            {
                SetProcessThreadsSuspended(candidate.pid, FALSE);
                CloseHandle(target);
                ReportFatalError("Failed to get Hyperion base, please reinstall "
                                 "Roblox | Client: " + std::to_string(candidate.pid));
            }

            ReadProcessMemory(target, hyperionBase,  nullptr,
                               0,  nullptr);

            MakeHyperionWritable(target, hyperionBase);

            InjectLoaderStub(target, candidate.pid, modulePath);

            FindCompletionHandle(target, candidate.pid);
        }

        return 0;
    }
}
