// clVfxManager.h - fx batch B14-fx continuation (cont-particles), group `clVfxManager`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the words at +0x14/+0x18: 0x005E3760 walks them as a
// begin/end pointer pair. The corpus names them task_flags/task_state_flags
// and recorded no reader; that name is kept in the base, this view adds the
// proven use.
struct clVfxManagerTaskList : clVfxManager {
    void **begin_14;  // +0x14
    void **end_18;    // +0x18
};

// LIKELY view of the arrays at +0x3A0..+0x3B4 walked by 0x005E4FD0. They are
// beyond the corpus layout's recorded end (+0x40), so only the offsets the
// lift proves are modelled.
struct clVfxManagerStateArrays : clVfxManager {
    uint8_t _reserved_040[0x360];  // +0x40..0x3A0
    void **begin_3A0;             // +0x3A0
    void **end_3A4;               // +0x3A4
    uint8_t _reserved_3A8[0x8];    // +0x3A8..0x3B0
    void **begin_3B0;             // +0x3B0
    void **end_3B4;               // +0x3B4
};

bool clVfxManager__find_element_type_1(clVfxManagerTaskList *self);         // 005E3760
bool clVfxManager__update_state_arrays(clVfxManagerStateArrays *self);      // 005E4FD0
clVfxManager *clVfxManager__setup_string_task(clVfxManager *self, const char *arg);  // 008060B0

} // namespace mkdx::fx
