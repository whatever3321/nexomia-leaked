#include <cstdint>

namespace Nexomia::Injector
{
    static void DecryptRepeatingXor(const std::uint8_t* src, std::size_t size,
                                    const std::uint8_t* key, std::uint32_t key_length,
                                    std::uint8_t* dst)
    {
        for (std::size_t i = 0; i < size; ++i)
            dst[i] = static_cast<std::uint8_t>(src[i] ^ key[i % key_length]);
    }

    struct DecryptRequest
    {
        std::uint8_t* destination;
        const std::uint8_t* key;
        std::uint32_t selector;
    };

    static void DecryptStringTable(const DecryptRequest& request)
    {
    }
}
