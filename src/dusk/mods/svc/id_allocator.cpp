#include "id_allocator.hpp"

namespace dusk::mods::svc {

void id_allocator_exhausted() {
    CRASH("ID 分配器已耗尽！");
}

}  // namespace dusk::mods::svc