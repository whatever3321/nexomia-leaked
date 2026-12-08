#include <cstddef>
#include <cstdint>
#include <vector>

namespace Nexomia::Injector
{
    struct Pattern
    {
        const std::uint64_t* bytes;
        const std::uint64_t* mask;
        std::size_t qwords;
    };

    static std::vector<std::uint8_t*> ScanForPattern(const Pattern& pattern,
                                                     std::uint8_t* region,
                                                     std::size_t region_size);

    static void* PatchExternalChecks_lambda2();
}
