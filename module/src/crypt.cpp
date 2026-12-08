#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/provider.h>
#include <openssl/rand.h>

#include <lz4.h>
#include <zstd.h>

#include "lua.h"
#include "lualib.h"

namespace Latte
{
    enum class HashAlgorithm
    {
        MD5,
        SHA1,
        SHA224,
        SHA256,
        SHA384,
        SHA512,
        SHA3_224,
        SHA3_256,
        SHA3_384,
        SHA3_512,
    };

    enum class CipherMode
    {
        CBC,
        CFB,
        CTR,
        OFB,
        GCM,
        EAX,
        ECB,
        BF_CBC,
        BF_CFB,
        BF_OFB,
        BF_ECB,
    };

    static const std::unordered_map<std::string, HashAlgorithm> hash_algorithms = {
        { "md5", HashAlgorithm::MD5 },
        { "sha1", HashAlgorithm::SHA1 },
        { "sha-1", HashAlgorithm::SHA1 },
        { "sha_1", HashAlgorithm::SHA1 },
        { "sha224", HashAlgorithm::SHA224 },
        { "sha-224", HashAlgorithm::SHA224 },
        { "sha_224", HashAlgorithm::SHA224 },
        { "sha256", HashAlgorithm::SHA256 },
        { "sha-256", HashAlgorithm::SHA256 },
        { "sha_256", HashAlgorithm::SHA256 },
        { "sha384", HashAlgorithm::SHA384 },
        { "sha-384", HashAlgorithm::SHA384 },
        { "sha_384", HashAlgorithm::SHA384 },
        { "sha512", HashAlgorithm::SHA512 },
        { "sha-512", HashAlgorithm::SHA512 },
        { "sha_512", HashAlgorithm::SHA512 },
        { "sha3-224", HashAlgorithm::SHA3_224 },
        { "sha3_224", HashAlgorithm::SHA3_224 },
        { "sha3-256", HashAlgorithm::SHA3_256 },
        { "sha3_256", HashAlgorithm::SHA3_256 },
        { "sha3-384", HashAlgorithm::SHA3_384 },
        { "sha3_384", HashAlgorithm::SHA3_384 },
        { "sha3-512", HashAlgorithm::SHA3_512 },
        { "sha3_512", HashAlgorithm::SHA3_512 },
    };

    static const std::unordered_map<std::string, CipherMode> cipher_modes = {
        { "cbc", CipherMode::CBC },
        { "cfb", CipherMode::CFB },
        { "ctr", CipherMode::CTR },
        { "ofb", CipherMode::OFB },
        { "gcm", CipherMode::GCM },
        { "eax", CipherMode::EAX },
        { "ecb", CipherMode::ECB },
        { "aes-ecb", CipherMode::ECB },
        { "aes_ecb", CipherMode::ECB },
        { "aes-cbc", CipherMode::CBC },
        { "aes_cbc", CipherMode::CBC },
        { "aes-cfb", CipherMode::CFB },
        { "aes_cfb", CipherMode::CFB },
        { "aes-ctr", CipherMode::CTR },
        { "aes_ctr", CipherMode::CTR },
        { "aes-ofb", CipherMode::OFB },
        { "aes_ofb", CipherMode::OFB },
        { "aes-gcm", CipherMode::GCM },
        { "aes_gcm", CipherMode::GCM },
        { "aes-eax", CipherMode::EAX },
        { "aes_eax", CipherMode::EAX },
        { "blowfish-cbc", CipherMode::BF_CBC },
        { "blowfish_cbc", CipherMode::BF_CBC },
        { "bf-cbc", CipherMode::BF_CBC },
        { "bf_cbc", CipherMode::BF_CBC },
        { "blowfish-ecb", CipherMode::BF_ECB },
        { "blowfish_ecb", CipherMode::BF_ECB },
        { "bf-ecb", CipherMode::BF_ECB },
        { "bf_ecb", CipherMode::BF_ECB },
        { "blowfish-cfb", CipherMode::BF_CFB },
        { "blowfish_cfb", CipherMode::BF_CFB },
        { "bf-cfb", CipherMode::BF_CFB },
        { "bf_cfb", CipherMode::BF_CFB },
        { "blowfish-ofb", CipherMode::BF_OFB },
        { "blowfish_ofb", CipherMode::BF_OFB },
        { "bf-ofb", CipherMode::BF_OFB },
        { "bf_ofb", CipherMode::BF_OFB },
    };

    static const char base64_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    static const uint8_t base64_lookup[256] = {
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 62,   0xFF, 0xFF, 0xFF, 63,
        52,   53,   54,   55,   56,   57,   58,   59,   60,   61,   0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0,    1,    2,    3,    4,    5,    6,    7,    8,    9,    10,   11,   12,   13,   14,
        15,   16,   17,   18,   19,   20,   21,   22,   23,   24,   25,   0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 26,   27,   28,   29,   30,   31,   32,   33,   34,   35,   36,   37,   38,   39,   40,
        41,   42,   43,   44,   45,   46,   47,   48,   49,   50,   51,   0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    };

    static const char hex_digits[] = "0123456789abcdef";

    static std::string to_lower(std::string text)
    {
        std::transform(text.begin(), text.end(), text.begin(), ::tolower);
        return text;
    }

    static inline std::string base64_encode(const unsigned char* data, size_t length)
    {
        if (data == nullptr || length == 0)
            return {};

        std::string encoded(4 * ((length + 2) / 3), '\0');

        size_t in = 0;
        size_t out = 0;
        for (; in + 3 <= length; in += 3, out += 4)
        {
            uint64_t triple = (uint64_t(data[in]) << 16) | (uint64_t(data[in + 1]) << 8) | data[in + 2];
            encoded[out] = base64_alphabet[triple >> 18];
            encoded[out + 1] = base64_alphabet[(triple >> 12) & 0x3F];
            encoded[out + 2] = base64_alphabet[(triple >> 6) & 0x3F];
            encoded[out + 3] = base64_alphabet[triple & 0x3F];
        }

        size_t remaining = length - in;
        if (remaining == 1)
        {
            uint64_t triple = uint64_t(data[in]) << 16;
            encoded[out] = base64_alphabet[triple >> 18];
            encoded[out + 1] = base64_alphabet[(triple >> 12) & 0x3F];
            encoded[out + 2] = '=';
            encoded[out + 3] = '=';
        }
        else if (remaining == 2)
        {
            uint64_t triple = (uint64_t(data[in]) << 16) | (uint64_t(data[in + 1]) << 8);
            encoded[out] = base64_alphabet[triple >> 18];
            encoded[out + 1] = base64_alphabet[(triple >> 12) & 0x3F];
            encoded[out + 2] = base64_alphabet[(triple >> 6) & 0x3F];
            encoded[out + 3] = '=';
        }

        return encoded;
    }

    static inline std::string base64_encode(const std::string& data)
    {
        return base64_encode(reinterpret_cast<const unsigned char*>(data.data()), data.size());
    }

    static inline std::string base64_decode(const std::string& input)
    {
        if (input.empty() || (input.size() & 3) != 0)
            return {};

        size_t padding = input[input.size() - 1] == '=';
        if (input.size() >= 2 && input[input.size() - 2] == '=')
            padding++;

        size_t decoded_length = 3 * (input.size() >> 2) - padding;
        std::string decoded(decoded_length, '\0');

        size_t out = 0;
        for (size_t in = 0; in < input.size(); in += 4)
        {
            unsigned char c0 = input[in];
            unsigned char c1 = input[in + 1];
            unsigned char c2 = input[in + 2];
            unsigned char c3 = input[in + 3];

            if (c0 == '=' || c1 == '=')
                return {};

            uint32_t sextet0 = base64_lookup[c0];
            uint32_t sextet1 = base64_lookup[c1];
            if (sextet0 == 0xFF || sextet1 == 0xFF)
                return {};

            uint32_t sextet2 = 0;
            uint32_t sextet3 = 0;
            if (c2 == '=')
            {
                if (in + 4 != input.size() || c3 != '=')
                    return {};
            }
            else
            {
                sextet2 = base64_lookup[c2];
                if (sextet2 == 0xFF)
                    return {};

                if (c3 != '=')
                {
                    sextet3 = base64_lookup[c3];
                    if (sextet3 == 0xFF)
                        return {};
                }
                else if (in + 4 != input.size())
                {
                    return {};
                }
            }

            uint32_t triple = (((((sextet0 << 6) | sextet1) << 6) | sextet2) << 6) | sextet3;

            if (out < decoded_length)
                decoded[out++] = static_cast<char>(triple >> 16);
            if (c2 != '=' && out < decoded_length)
                decoded[out++] = static_cast<char>(triple >> 8);
            if (c3 != '=' && out < decoded_length)
                decoded[out++] = static_cast<char>(triple);
        }

        return decoded;
    }

    static inline std::string hash_hex(const std::string& data, const EVP_MD* md)
    {
        std::string digest(EVP_MAX_MD_SIZE, '\0');
        unsigned int digest_length = 0;

        if (EVP_Digest(data.data(), data.size(), reinterpret_cast<unsigned char*>(digest.data()), &digest_length, md, nullptr) != 1)
            return {};

        digest.resize(digest_length);

        std::string hex(digest_length * 2, '\0');
        for (size_t i = 0; i < digest_length; i++)
        {
            unsigned char byte = digest[i];
            hex[2 * i] = hex_digits[byte >> 4];
            hex[2 * i + 1] = hex_digits[byte & 0xF];
        }

        return hex;
    }

    static const EVP_CIPHER* get_cipher(CipherMode mode, size_t key_length)
    {
        switch (mode)
        {
        case CipherMode::CBC:
            if (key_length == 16)
                return EVP_aes_128_cbc();
            if (key_length == 24)
                return EVP_aes_192_cbc();
            if (key_length == 32)
                return EVP_aes_256_cbc();
            break;

        case CipherMode::CFB:
            if (key_length == 16)
                return EVP_aes_128_cfb128();
            if (key_length == 24)
                return EVP_aes_192_cfb128();
            if (key_length == 32)
                return EVP_aes_256_cfb128();
            break;

        case CipherMode::CTR:
            if (key_length == 16)
                return EVP_aes_128_ctr();
            if (key_length == 24)
                return EVP_aes_192_ctr();
            if (key_length == 32)
                return EVP_aes_256_ctr();
            break;

        case CipherMode::OFB:
            if (key_length == 16)
                return EVP_aes_128_ofb();
            if (key_length == 24)
                return EVP_aes_192_ofb();
            if (key_length == 32)
                return EVP_aes_256_ofb();
            break;

        case CipherMode::GCM:
            if (key_length == 16)
                return EVP_aes_128_gcm();
            if (key_length == 24)
                return EVP_aes_192_gcm();
            if (key_length == 32)
                return EVP_aes_256_gcm();
            break;

        case CipherMode::ECB:
            if (key_length == 16)
                return EVP_aes_128_ecb();
            if (key_length == 24)
                return EVP_aes_192_ecb();
            if (key_length == 32)
                return EVP_aes_256_ecb();
            break;

        case CipherMode::BF_CBC:
        case CipherMode::BF_CFB:
        case CipherMode::BF_OFB:
        {
            static OSSL_PROVIDER* legacy_provider = OSSL_PROVIDER_load(nullptr, "legacy");
            if (legacy_provider == nullptr)
                break;

            if (mode == CipherMode::BF_CBC)
                return EVP_bf_cbc();
            if (mode == CipherMode::BF_CFB)
                return EVP_bf_cfb64();
            if (mode == CipherMode::BF_ECB)
                return EVP_bf_ecb();
            return EVP_bf_ofb();
        }

        default:
            break;
        }

        return nullptr;
    }

    static size_t get_iv_length(CipherMode mode)
    {
        switch (mode)
        {
        case CipherMode::CBC:
        case CipherMode::CFB:
        case CipherMode::CTR:
        case CipherMode::OFB:
            return 16;

        case CipherMode::GCM:
            return 12;

        case CipherMode::BF_CBC:
        case CipherMode::BF_CFB:
        case CipherMode::BF_OFB:
            return 8;

        default:
            return 0;
        }
    }

    int base64decode(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);

        std::string decoded = base64_decode(std::string(input, length));
        lua_pushlstring(L, decoded.data(), decoded.size());
        return 1;
    }

    int base64encode(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);

        std::string encoded = base64_encode(reinterpret_cast<const unsigned char*>(input), length);
        lua_pushlstring(L, encoded.data(), encoded.size());
        return 1;
    }

    int crypt_decrypt(lua_State* L)
    {
        size_t data_length = 0;
        size_t key_length = 0;
        const char* data_input = luaL_checklstring(L, 1, &data_length);
        const char* key_input = luaL_checklstring(L, 2, &key_length);

        std::string data(data_input, data_length);
        std::string key(key_input, key_length);
        std::string iv;
        std::string mode_name = "aes-cbc";

        if (lua_isstring(L, 3))
        {
            size_t length = 0;
            const char* text = lua_tolstring(L, 3, &length);
            iv.assign(text, length);
        }

        if (lua_isstring(L, 4))
        {
            size_t length = 0;
            const char* text = lua_tolstring(L, 4, &length);
            mode_name.assign(text, length);
        }

        mode_name = to_lower(mode_name);

        if (cipher_modes.find(mode_name) == cipher_modes.end())
            luaL_argerrorL(L, 4, "algorithm doesn't exist");

        CipherMode mode = cipher_modes.at(mode_name);
        if (mode == CipherMode::EAX)
            luaL_errorL(L, "unsupported");

        data = base64_decode(data);
        key = base64_decode(key);
        iv = base64_decode(iv);

        bool is_aes = mode <= CipherMode::GCM || mode == CipherMode::ECB;
        if (is_aes)
        {
            if (key.size() != 16 && key.size() != 24 && key.size() != 32)
                luaL_errorL(L, "invalid key");
        }
        else if (key.size() < 4 || key.size() > 56)
        {
            luaL_errorL(L, "invalid key");
        }

        if (data.size() > INT_MAX)
            luaL_errorL(L, "data is too large");

        const EVP_CIPHER* cipher = get_cipher(mode, key.size());
        if (cipher == nullptr)
            luaL_errorL(L, "cipher is not available");

        size_t iv_length = get_iv_length(mode);
        if (mode == CipherMode::GCM)
        {
            if (iv.empty() || iv.size() > 16)
                luaL_errorL(L, "invalid gcm len");
            if (data.size() < 16)
                luaL_errorL(L, "data too short");
        }
        else if (iv_length != 0 && iv.size() != iv_length)
        {
            luaL_errorL(L, "invalid iv length");
        }

        size_t ciphertext_length = data.size() - (mode == CipherMode::GCM ? 16 : 0);
        std::string plaintext(ciphertext_length + 32, '\0');
        unsigned char* output = reinterpret_cast<unsigned char*>(plaintext.data());

        int update_length = 0;
        int final_length = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        bool success = ctx != nullptr
            && EVP_DecryptInit_ex(ctx, cipher, nullptr, nullptr, nullptr) == 1
            && (mode != CipherMode::GCM || EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv.size()), nullptr) == 1)
            && (is_aes || EVP_CIPHER_CTX_set_key_length(ctx, static_cast<int>(key.size())) == 1)
            && EVP_DecryptInit_ex(ctx, nullptr, nullptr, reinterpret_cast<const unsigned char*>(key.data()), reinterpret_cast<const unsigned char*>(iv.data())) == 1
            && EVP_DecryptUpdate(ctx, output, &update_length, reinterpret_cast<const unsigned char*>(data.data()), static_cast<int>(ciphertext_length)) == 1
            && (mode != CipherMode::GCM || EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, data.data() + ciphertext_length) == 1)
            && EVP_DecryptFinal_ex(ctx, output + update_length, &final_length) == 1;
        EVP_CIPHER_CTX_free(ctx);

        if (!success)
            luaL_errorL(L, "decryption failed");

        plaintext.resize(update_length + final_length);
        lua_pushlstring(L, plaintext.data(), plaintext.size());
        return 1;
    }

    int crypt_encrypt(lua_State* L)
    {
        size_t data_length = 0;
        size_t key_length = 0;
        const char* data_input = luaL_checklstring(L, 1, &data_length);
        const char* key_input = luaL_checklstring(L, 2, &key_length);

        std::string data(data_input, data_length);
        std::string key(key_input, key_length);
        std::string mode_name = "aes-cbc";

        if (lua_isstring(L, 4))
        {
            size_t length = 0;
            const char* text = lua_tolstring(L, 4, &length);
            mode_name.assign(text, length);
        }

        mode_name = to_lower(mode_name);

        if (cipher_modes.find(mode_name) == cipher_modes.end())
            luaL_argerrorL(L, 4, "algorithm doesn't exist");

        CipherMode mode = cipher_modes.at(mode_name);
        if (mode == CipherMode::EAX)
            luaL_errorL(L, "unsopperted");

        key = base64_decode(key);

        bool is_aes = mode <= CipherMode::GCM || mode == CipherMode::ECB;
        if (is_aes)
        {
            if (key.size() != 16 && key.size() != 24 && key.size() != 32)
                luaL_errorL(L, "invalid key");
        }
        else if (key.size() < 4 || key.size() > 56)
        {
            luaL_errorL(L, "invalid key");
        }

        if (data.size() > INT_MAX)
            luaL_errorL(L, "data is too large");

        const EVP_CIPHER* cipher = get_cipher(mode, key.size());
        if (cipher == nullptr)
            luaL_errorL(L, "cipher is not available");

        size_t iv_length = get_iv_length(mode);
        std::string iv;

        if (iv_length != 0)
        {
            if (lua_isstring(L, 3))
            {
                size_t length = 0;
                const char* text = lua_tolstring(L, 3, &length);
                iv.assign(text, length);
                iv = base64_decode(iv);

                bool valid = mode == CipherMode::GCM ? (!iv.empty() && iv.size() <= 16) : iv.size() == iv_length;
                if (!valid)
                    luaL_errorL(L, "invalid iv");
            }
            else
            {
                iv.resize(iv_length);
                if (RAND_bytes(reinterpret_cast<unsigned char*>(iv.data()), static_cast<int>(iv.size())) != 1)
                    luaL_errorL(L, "failed to generate iv");
            }
        }

        size_t tag_length = mode == CipherMode::GCM ? 16 : 0;
        std::string ciphertext(data.size() + tag_length + 32, '\0');
        unsigned char* output = reinterpret_cast<unsigned char*>(ciphertext.data());

        int update_length = 0;
        int final_length = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        bool success = ctx != nullptr
            && EVP_EncryptInit_ex(ctx, cipher, nullptr, nullptr, nullptr) == 1
            && (mode != CipherMode::GCM || EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv.size()), nullptr) == 1)
            && (is_aes || EVP_CIPHER_CTX_set_key_length(ctx, static_cast<int>(key.size())) == 1)
            && EVP_EncryptInit_ex(ctx, nullptr, nullptr, reinterpret_cast<const unsigned char*>(key.data()), reinterpret_cast<const unsigned char*>(iv.data())) == 1
            && EVP_EncryptUpdate(ctx, output, &update_length, reinterpret_cast<const unsigned char*>(data.data()), static_cast<int>(data.size())) == 1
            && EVP_EncryptFinal_ex(ctx, output + update_length, &final_length) == 1
            && (mode != CipherMode::GCM || EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, output + update_length + final_length) == 1);
        EVP_CIPHER_CTX_free(ctx);

        if (!success)
            luaL_errorL(L, "encryption failed");

        ciphertext.resize(update_length + final_length + tag_length);

        std::string encoded_ciphertext = base64_encode(ciphertext);
        std::string encoded_iv = base64_encode(iv);

        lua_pushlstring(L, encoded_ciphertext.data(), encoded_ciphertext.size());
        lua_pushlstring(L, encoded_iv.data(), encoded_iv.size());
        return 2;
    }

    int crypt_generatebytes(lua_State* L)
    {
        int count = luaL_checkinteger(L, 1);
        if (count <= 0)
            luaL_errorL(L, "unexcepted size");

        std::string bytes(count, '\0');
        if (RAND_bytes(reinterpret_cast<unsigned char*>(bytes.data()), count) != 1)
            luaL_errorL(L, "RAND_bytes failed");

        std::string encoded = base64_encode(bytes);
        lua_pushlstring(L, encoded.data(), encoded.size());
        return 1;
    }

    int crypt_generatekey(lua_State* L)
    {
        std::string key(32, '\0');
        if (RAND_bytes(reinterpret_cast<unsigned char*>(key.data()), 32) != 1)
            luaL_errorL(L, "RAND_bytes failed");

        std::string encoded = base64_encode(key);
        lua_pushlstring(L, encoded.data(), encoded.size());
        return 1;
    }

    int crypt_hash(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);

        std::string data(input, length);
        std::string algorithm = "sha384";

        if (lua_isstring(L, 2))
        {
            length = 0;
            const char* text = lua_tolstring(L, 2, &length);
            algorithm.assign(text, length);
        }

        algorithm = to_lower(algorithm);

        if (hash_algorithms.find(algorithm) == hash_algorithms.end())
            luaL_argerrorL(L, 2, "non-existent algorithm");

        std::string result;
        switch (hash_algorithms.at(algorithm))
        {
        case HashAlgorithm::MD5:
            result = hash_hex(data, EVP_md5());
            break;
        case HashAlgorithm::SHA1:
            result = hash_hex(data, EVP_sha1());
            break;
        case HashAlgorithm::SHA224:
            result = hash_hex(data, EVP_sha224());
            break;
        case HashAlgorithm::SHA256:
            result = hash_hex(data, EVP_sha256());
            break;
        case HashAlgorithm::SHA384:
            result = hash_hex(data, EVP_sha384());
            break;
        case HashAlgorithm::SHA512:
            result = hash_hex(data, EVP_sha512());
            break;
        case HashAlgorithm::SHA3_224:
            result = hash_hex(data, EVP_sha3_224());
            break;
        case HashAlgorithm::SHA3_256:
            result = hash_hex(data, EVP_sha3_256());
            break;
        case HashAlgorithm::SHA3_384:
            result = hash_hex(data, EVP_sha3_384());
            break;
        case HashAlgorithm::SHA3_512:
            result = hash_hex(data, EVP_sha3_512());
            break;
        default:
            luaL_errorL(L, "unsupported hash algorithm");
        }

        lua_pushlstring(L, result.data(), result.size());
        return 1;
    }

    int crypt_hmac(lua_State* L)
    {
        size_t key_length = 0;
        size_t data_length = 0;
        const char* key = luaL_checklstring(L, 1, &key_length);
        const char* data = luaL_checklstring(L, 2, &data_length);

        std::string algorithm = "sha384";
        if (lua_isstring(L, 3))
        {
            size_t length = 0;
            const char* text = lua_tolstring(L, 3, &length);
            algorithm.assign(text, length);
        }

        algorithm = to_lower(algorithm);

        auto it = hash_algorithms.find(algorithm);
        if (it == hash_algorithms.end())
            luaL_argerrorL(L, 3, "non-existent algorithm");

        const EVP_MD* md = nullptr;
        switch (it->second)
        {
        case HashAlgorithm::MD5:
            md = EVP_md5();
            break;
        case HashAlgorithm::SHA1:
            md = EVP_sha1();
            break;
        case HashAlgorithm::SHA224:
            md = EVP_sha224();
            break;
        case HashAlgorithm::SHA256:
            md = EVP_sha256();
            break;
        case HashAlgorithm::SHA384:
            md = EVP_sha384();
            break;
        case HashAlgorithm::SHA512:
            md = EVP_sha512();
            break;
        case HashAlgorithm::SHA3_224:
            md = EVP_sha3_224();
            break;
        case HashAlgorithm::SHA3_256:
            md = EVP_sha3_256();
            break;
        case HashAlgorithm::SHA3_384:
            md = EVP_sha3_384();
            break;
        case HashAlgorithm::SHA3_512:
            md = EVP_sha3_512();
            break;
        default:
            break;
        }

        if (md == nullptr)
            luaL_errorL(L, "digest is not available");

        if (key_length > INT_MAX)
            luaL_errorL(L, "key is too large");

        unsigned char digest[EVP_MAX_MD_SIZE];
        unsigned int digest_length = 0;
        if (HMAC(md, key, static_cast<int>(key_length), reinterpret_cast<const unsigned char*>(data), data_length, digest, &digest_length) == nullptr)
            luaL_errorL(L, "hmac failed");

        std::string encoded = base64_encode(digest, digest_length);
        lua_pushlstring(L, encoded.data(), encoded.size());
        return 1;
    }

    int crypt_random(lua_State* L)
    {
        int size = luaL_checkinteger(L, 1);
        if (size <= 0)
            luaL_errorL(L, "unexcepted size");

        int length = 3 * size / 4;
        std::string bytes(length, '\0');
        if (RAND_bytes(reinterpret_cast<unsigned char*>(bytes.data()), length) != 1)
            luaL_errorL(L, "RAND_bytes failed");

        std::string encoded = base64_encode(bytes);
        lua_pushlstring(L, encoded.data(), encoded.size());
        return 1;
    }

    int lz4compress(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);
        std::string data(input, length);

        int bound = LZ4_compressBound(static_cast<int>(length));
        std::vector<char> compressed(bound);

        int compressed_size = LZ4_compress_default(data.data(), compressed.data(), static_cast<int>(length), bound);
        lua_pushlstring(L, compressed.data(), compressed_size);
        return 1;
    }

    int lz4decompress(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);
        std::string data(input, length);

        int original_size = luaL_checkinteger(L, 2);
        if (original_size <= 0)
            luaL_argerrorL(L, 2, "invalid original size");

        std::vector<char> decompressed(original_size);

        int decompressed_size = LZ4_decompress_safe(data.data(), decompressed.data(), static_cast<int>(length), original_size);
        if (decompressed_size <= 0)
            luaL_errorL(L, "failed to decompress");

        lua_pushlstring(L, decompressed.data(), decompressed_size);
        return 1;
    }

    int zstdcompress(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);

        int level = lua_isnoneornil(L, 2) ? ZSTD_CLEVEL_DEFAULT : luaL_checkinteger(L, 2);
        if (level < ZSTD_minCLevel() || level > ZSTD_maxCLevel())
            luaL_argerrorL(L, 2, "invalid compression level");

        std::vector<char> compressed(ZSTD_compressBound(length));

        size_t compressed_size = ZSTD_compress(compressed.data(), compressed.size(), input, length, level);
        if (ZSTD_isError(compressed_size))
            luaL_errorL(L, ZSTD_getErrorName(compressed_size));

        lua_pushlstring(L, compressed.data(), compressed_size);
        return 1;
    }

    int zstddecompress(lua_State* L)
    {
        size_t length = 0;
        const char* input = luaL_checklstring(L, 1, &length);

        size_t expected_size;
        if (lua_isnoneornil(L, 2))
        {
            unsigned long long content_size = ZSTD_getFrameContentSize(input, length);
            expected_size = content_size <= INT_MAX ? content_size : 0;
        }
        else
        {
            int size = luaL_checkinteger(L, 2);
            if (size < 0)
                luaL_argerrorL(L, 2, "invalid size");
            expected_size = size;
        }

        std::unique_ptr<ZSTD_DCtx, decltype(&ZSTD_freeDCtx)> dctx(ZSTD_createDCtx(), ZSTD_freeDCtx);
        if (!dctx)
            luaL_errorL(L, "failed to alloc ctx");

        std::string decompressed;
        decompressed.reserve(expected_size);

        std::vector<char> buffer(ZSTD_DStreamOutSize());

        ZSTD_inBuffer in_buffer = { input, length, 0 };
        ZSTD_outBuffer out_buffer;
        size_t result;

        do
        {
            out_buffer = { buffer.data(), buffer.size(), 0 };

            result = ZSTD_decompressStream(dctx.get(), &out_buffer, &in_buffer);
            if (ZSTD_isError(result))
                luaL_errorL(L, "%s", ZSTD_getErrorName(result));

            decompressed.append(buffer.data(), out_buffer.pos);

            if (decompressed.size() > 0x40000000)
                luaL_errorL(L, "too big");
        } while (in_buffer.pos < in_buffer.size || out_buffer.pos == out_buffer.size);

        if (result != 0)
            luaL_errorL(L, "<slur redacted>");

        lua_pushlstring(L, decompressed.data(), decompressed.size());
        return 1;
    }
}
