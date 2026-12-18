// calls_only_clVfx.h - fx batch B14-fx, group `calls_only_clVfx`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY: node of the intrusive circular list at clVfxPool+0x3C0. The list
// links at +0/+4 and the owned payload at +8 are proven by 0x005E49C0.
struct VfxPoolListNode {
    VfxPoolListNode *next;   // +0x00
    VfxPoolListNode *prev;   // +0x04
    void *payload;           // +0x08  clVfx instance, destroyed then freed
};
void clVfx__prepare_draw_node(clVfxInstance *self);  // 004C4160
void clVfxPool__destroy_instances(clVfxPool *self);  // 005E49C0

} // namespace mkdx::fx
