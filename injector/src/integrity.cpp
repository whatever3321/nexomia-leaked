#include <cstdint>
#include <cstring>
#include <vector>

#include <windows.h>
#include <bcrypt.h>

namespace Nexomia::Injector
{
    static constexpr uintptr_t kExpectedFileDigestA = 0x140281b50;
    static constexpr uintptr_t kExpectedFileDigestB = 0x140281b70;
    static constexpr uintptr_t kExpectedTextDigestA = 0x140281b90;
    static constexpr uintptr_t kExpectedTextDigestB = 0x140281bb0;

    static void XorHalves(uint8_t out[32], uintptr_t a, uintptr_t b)
    {
        for (int i = 0; i < 32; ++i)
            out[i] = ((const uint8_t*)a)[i] ^ ((const uint8_t*)b)[i];
    }

    static bool Sha256(const uint8_t* data, size_t size, uint8_t digest[32])
    {
        BCRYPT_ALG_HANDLE alg = nullptr;
        if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM,
                                        nullptr, 0) != 0)
            return false;

        DWORD objectLength = 0, copied = 0;
        BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, (PUCHAR)&objectLength,
                          sizeof(objectLength), &copied, 0);

        std::vector<uint8_t> object(objectLength);
        BCRYPT_HASH_HANDLE hash = nullptr;
        BCryptCreateHash(alg, &hash, object.data(), objectLength,
                         nullptr, 0, 0);

        BCryptHashData(hash, (PUCHAR)data, (ULONG)size, 0);
        BCryptFinishHash(hash, digest, 32, 0);

        BCryptDestroyHash(hash);
        BCryptCloseAlgorithmProvider(alg, 0);
        return true;
    }

    void VerifyFileOnDisk()
    {
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)kExpectedFileDigestA, &self);

        wchar_t path[MAX_PATH];
        GetModuleFileNameW(self, path, MAX_PATH);

        HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

        LARGE_INTEGER size{};
        GetFileSizeEx(file, &size);

        std::vector<uint8_t> image((size_t)size.QuadPart);
        DWORD read = 0;
        ReadFile(file, image.data(), (DWORD)size.QuadPart, &read, nullptr);
        CloseHandle(file);

        std::memset(image.data() + 0x280750, 0, 32);

        uint8_t digest[32];
        Sha256(image.data(), image.size(), digest);

        uint8_t expected[32];
        XorHalves(expected, kExpectedFileDigestA, kExpectedFileDigestB);

        void (*next)() = (void(*)())MixDigestIntoTarget(digest, expected);
        next();
    }

    void VerifyTextInMemory()
    {
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)kExpectedTextDigestA, &self);

        const uint8_t* text =  nullptr;
        size_t         textSize =  0;

        uint8_t digest[32];
        Sha256(text, textSize, digest);

        uint8_t expected[32];
        XorHalves(expected, kExpectedTextDigestA, kExpectedTextDigestB);

        void (*next)() = (void(*)())MixDigestIntoTarget(digest, expected);
        next();
    }
}
