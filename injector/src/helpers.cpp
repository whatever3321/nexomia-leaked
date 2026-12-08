#include <cstddef>
#include <cstdint>

namespace Nexomia::Injector
{
    template <class Fn>
    static Fn PoolCall(std::size_t pool_index, std::uint64_t k)
    {
        extern const std::uint64_t g_pool[];
        return reinterpret_cast<Fn>(g_pool[pool_index] + k);
    }

    static void Deallocate(void* block, std::size_t size);
}
