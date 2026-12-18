// vfx10_submit_dispatch.cpp - B14-fx continuation 10, group `vfx`.
// 004DACA0: the visible/invisible submit split of one vfx record.
#include "mkdx/fx/vfx10.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004DACA0 vfx_submit_dispatch_004DACA0   [reconstructed]
// ESI is the live-in submit record (out), EAX the owner handed to the sorter,
// and the seven stack arguments are (ret 0):
//   [ebp+8]  render source pushed to both 005CC290 and 005CC400
//   [ebp+0xC] element count
//   [ebp+0x10] record array pushed to 005CC290
//   [ebp+0x14] object whose byte +0x54 selects the tail path
//   [ebp+0x18] this-pointer for 005CC400
//   [ebp+0x1C] sub-object (its +0xF8 flag block decides visibility)
//   [ebp+0x20] object whose +0x2C slot is written before the submit
//
// Visible path (flag byte != 0): clear out->queued_04, stamp out->slot_10 into
// the 0x30-stride records of [arg20+0x2C] when count > 0, then
// 005CC290(arg08, count) and 005CC400(arg18, arg08, owner, count, arg1C, out).
// Invisible path: clear out->queued_04, write out->slot_10 to [arg20+0x2C],
// and call 005CC6E0(out, count, arg18, arg1C); when [arg14+0x54] is nonzero a
// 005CC290(arg08, count) call precedes it.
// @lift 004DACA0
// @this esi   (the submit record; it is a live-in register, not a stack argument)
// @class VfxSubmitRecord
// @branches 4
// @indirect 0
void vfx_submit_dispatch_004DACA0(uint8_t *owner, int32_t arg08,
                                  int32_t count, int32_t arg10,
                                  uint8_t *arg14, int32_t arg18,
                                  VfxDrawSub04 *arg1C, uint8_t *arg20,
                                  VfxSubmitRecord *out)
{
    (void)arg10;  // loaded into EDX before the 005CC290 calls
    VfxFlagBlock *flags = arg1C->flags_F8;                        // +0xF8
    uint8_t *bytes = reinterpret_cast<uint8_t *>(flags);
    if (bytes[flags->offset_8C + flags->offset_9C] != 0) {        // +0x8C +0x9C
        out->queued_04 = 0;                                      // +0x04
        if (count > 0) {
            uint32_t *p = reinterpret_cast<uint32_t *>(arg20 + 0x2C);  // +0x2C
            uint32_t slot = out->slot_10;                         // +0x10
            for (int32_t i = 0; i < count; ++i) {
                *p = slot;
                p += 0x30 / 4;
            }
        }
        // push arg08, push count.
        guest::sort_records_308_005CC290(arg08, count);
        // ECX = arg18; stack (top first): arg08, owner, count, arg1C, out.
        guest::audio__member_005CC400(arg18, arg08, owner, count, arg1C, out);
        return;
    }

    out->queued_04 = 0;
    if (arg14[0x54] != 0) {                                       // +0x54
        uint32_t slot = out->slot_10;
        // push arg08, push count.
        guest::sort_records_308_005CC290(arg08, count);
        *reinterpret_cast<uint32_t *>(arg20 + 0x2C) = slot;
        // ECX = out, stack (top first): count, arg18, arg1C.
        guest::render_list_node_b_005CC6E0(out, count, arg18, arg1C);
        return;
    }
    *reinterpret_cast<uint32_t *>(arg20 + 0x2C) = out->slot_10;
    // ECX = out, stack (top first): count, arg18, arg1C.
    guest::render_list_node_b_005CC6E0(out, count, arg18, arg1C);
}
}
