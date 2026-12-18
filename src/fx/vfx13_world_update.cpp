// vfx13_world_update.cpp - B14-fx continuation 13, group `vfx`.
// 00612C00 vfx_world_update: refreshes the world matrices of the owner's
// sub-objects, gated by the flag word at +0x2C0.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 00612C00 vfx_world_update_00612C00   [reconstructed]
// [ebp+8] = owner (EBX); ret 4.
//
// if (owner->flags_2C0 == 0) return;
// for each flag bit set, copy one (or two) 16-dword matrices into the owner:
//   source  = owner field, index = owner field, dest = owner matrix,
//   then 005E3AE0(the sub-object at dest+0x40) is called.
// The matrix comes from the type object looked up in the table at
// sub_38->[4]->[0xC] + 0x894 indexed by `index`; when its +0x108 block and the
// block's first pointer are non-null, the virtual slot 0x6C is called with the
// source value and its returned pointer is the matrix.
// Blocks: 0x01 -> (0x40/0x44/0x48/0x88) and (0x90/0x94/0x98/0xD8),
// 0x0E -> (0x130/0x134/0x138/0x178) and (0x180/0x184/0x188/0x1C8),
// 0x70 -> (0xE0/0xE4/0xE8/0x128), 0x80 -> (0x1D0/0x1D4/0x1D8/0x218),
// 0x100 -> (0x220/0x224/0x228/0x268) and (0x270/0x274/0x278/0x2B8).
// @lift 00612C00
// @this ebx   (ebx = [ebp+8], the owner; there is no incoming ecx)
// @class VfxWorldUpdateOwner
// @branches 38
// @indirect 8
void vfx_world_update_00612C00(VfxWorldUpdateOwner *owner)
{
    if (owner->flags_2C0 == 0)                                      // +0x2C0
        return;

    // One matrix refresh: the six blocks differ only in their offsets.
    auto update_matrix = [owner](uint32_t &index_slot, uint32_t &arg_slot,
                                 uint32_t *matrix, uint32_t &call_slot) {
        uint32_t *sub = reinterpret_cast<uint32_t *>(owner->sub_38); // +0x38
        uint32_t base = 0;
        if (sub[0x04 / 4] != 0)
            base = *reinterpret_cast<uint32_t *>(sub[0x04 / 4] + 0xC);
        uint32_t entry = *reinterpret_cast<uint32_t *>(
            base + index_slot * 4 + 0x894);
        uint32_t result = 0;
        if (entry != 0) {
            uint32_t inner = *reinterpret_cast<uint32_t *>(entry + 0x108);
            if (inner != 0 && *reinterpret_cast<uint32_t *>(inner) != 0) {
                uint32_t object = *reinterpret_cast<uint32_t *>(inner);
                void **vtable = *reinterpret_cast<void ***>(object);
                using Slot = uint32_t (*)(void *, uint32_t);
                result = reinterpret_cast<Slot>(vtable[0x6C / 4])(
                    reinterpret_cast<void *>(object), arg_slot);
            }
        }
        // rep movsd, 16 dwords from the returned pointer.
        std::memcpy(matrix, reinterpret_cast<void *>(result), 0x40);
        guest::clVfxManager__update_world_matrices(call_slot);
    };

    if (owner->flags_2C0 & 0x1) {                                   // +0x2C0
        update_matrix(owner->index_44, owner->source_40, owner->matrix_48,
                      owner->slot_88);                             // +0x44 +0x40 +0x48 +0x88
        update_matrix(owner->index_94, owner->source_90, owner->matrix_98,
                      owner->slot_D8);                             // +0x94 +0x90 +0x98 +0xD8
    }
    if (owner->flags_2C0 & 0xE) {
        update_matrix(owner->index_134, owner->source_130, owner->matrix_138,
                      owner->slot_178);                            // +0x134 +0x130 +0x138 +0x178
        update_matrix(owner->index_184, owner->source_180, owner->matrix_188,
                      owner->slot_1C8);                            // +0x184 +0x180 +0x188 +0x1C8
    }
    if (owner->flags_2C0 & 0x70)
        update_matrix(owner->index_E4, owner->source_E0, owner->matrix_E8,
                      owner->slot_128);                            // +0xE4 +0xE0 +0xE8 +0x128
    if (owner->flags_2C0 & 0x80)
        update_matrix(owner->index_1D4, owner->source_1D0, owner->matrix_1D8,
                      owner->slot_218);                            // +0x1D4 +0x1D0 +0x1D8 +0x218
    if (owner->flags_2C0 & 0x100) {
        update_matrix(owner->index_224, owner->source_220, owner->matrix_228,
                      owner->slot_268);                            // +0x224 +0x220 +0x228 +0x268
        update_matrix(owner->index_274, owner->source_270, owner->matrix_278,
                      owner->slot_2B8);                            // +0x274 +0x270 +0x278 +0x2B8
    }
}
}
