#pragma once
#include <evo/core/types.h>

namespace core {
    struct ArenaAllocation {
        void* data;
        usize size;
        usize offset;
    };
} // namespace core
