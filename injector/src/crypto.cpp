#include <cstdint>

#include <windows.h>
#include <bcrypt.h>

namespace Nexomia::Injector
{
    struct Sha256Context
    {
        BCRYPT_ALG_HANDLE algorithm;
        BCRYPT_HASH_HANDLE hash;
        std::uint8_t* object;
        std::uint32_t object_length;
    };

    static bool Sha256Begin(Sha256Context& ctx)
    {
        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(
                &ctx.algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0)))
            return false;

        std::uint32_t got = 0;
        if (!BCRYPT_SUCCESS(BCryptGetProperty(
                ctx.algorithm, BCRYPT_OBJECT_LENGTH,
                reinterpret_cast<PUCHAR>(&ctx.object_length),
                sizeof(ctx.object_length), reinterpret_cast<ULONG*>(&got), 0)))
            return false;

        ctx.object = static_cast<std::uint8_t*>(
            sub_140036f90_alloc(ctx.object_length));
        return BCRYPT_SUCCESS(BCryptCreateHash(
            ctx.algorithm, &ctx.hash, ctx.object, ctx.object_length, nullptr, 0, 0));
    }

    static void Sha256Update(Sha256Context& ctx, const void* data, std::uint32_t size)
    {
        BCryptHashData(ctx.hash, static_cast<PUCHAR>(const_cast<void*>(data)), size, 0);
    }

    static void Sha256Finish(Sha256Context& ctx, std::uint8_t digest[32])
    {
        BCryptFinishHash(ctx.hash, digest, 32, 0);
        BCryptDestroyHash(ctx.hash);
        BCryptCloseAlgorithmProvider(ctx.algorithm, 0);
    }

    static const std::uint8_t kAesKey[32] = {
        0xa3, 0x7f, 0x2c, 0xb1, 0x58, 0xe4, 0x91, 0x0d,
        0xf6, 0x43, 0xba, 0x27, 0x6e, 0xd9, 0x15, 0x8c,
        0x72, 0x3a, 0xc5, 0x89, 0x1f, 0xe7, 0x4b, 0x06,
        0xd3, 0x9e, 0x61, 0xac, 0x34, 0x78, 0xf2, 0xb0,
    };

    static bool AesGcmOpen(BCRYPT_ALG_HANDLE& alg, std::uint32_t& object_length)
    {
        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(
                &alg, BCRYPT_AES_ALGORITHM, nullptr, 0)))
            return false;

        if (!BCRYPT_SUCCESS(BCryptSetProperty(
                alg, BCRYPT_CHAINING_MODE,
                reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_GCM)),
                sizeof(BCRYPT_CHAIN_MODE_GCM), 0)))
            return false;

        std::uint32_t got = 0;
        return BCRYPT_SUCCESS(BCryptGetProperty(
            alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&object_length),
            sizeof(object_length), reinterpret_cast<ULONG*>(&got), 0));
    }

    static void AesGcmTransform(BCRYPT_KEY_HANDLE key,
                                BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO& info,
                                const std::uint8_t* input, std::uint32_t input_size,
                                std::uint8_t* output, std::uint32_t output_size,
                                std::uint32_t* produced)
    {
        BCRYPT_INIT_AUTH_MODE_INFO(info);

        BCryptDecrypt(key, const_cast<PUCHAR>(input), input_size, &info,
                      nullptr, 0, output, output_size,
                      reinterpret_cast<ULONG*>(produced), 0);
    }

    static bool UnwrapKeysFromUi(const std::uint8_t* blob, std::uint32_t blob_size,
                                 std::uint8_t* out, std::uint32_t out_size)
    {
        BCRYPT_ALG_HANDLE alg = nullptr;
        std::uint32_t object_length = 0;
        if (!AesGcmOpen(alg, object_length))
            return false;

        auto* key_object = static_cast<std::uint8_t*>(
            sub_140036f90_alloc(object_length));
        BCRYPT_KEY_HANDLE key = nullptr;

        if (!BCRYPT_SUCCESS(BCryptGenerateSymmetricKey(
                alg, &key, key_object, object_length,
                const_cast<PUCHAR>(kAesKey), sizeof(kAesKey), 0)))
            return false;

        BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO info{};
        std::uint32_t produced = 0;
        AesGcmTransform(key, info, blob, blob_size, out, out_size, &produced);

        BCryptDestroyKey(key);
        BCryptCloseAlgorithmProvider(alg, 0);
        return produced != 0;
    }
}
