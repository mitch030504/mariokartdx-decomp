// vfx13_ground_build.cpp - B14-fx continuation 13, group `vfx`.
// 004CF280 vfx_particle_ground_build: walks the 0x30-stride ground records of
// the pool and pushes each live one into the parallel 0x80-stride arrays.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
namespace {

// The 0x30-stride record walked by 004CF280. The cursor in the asm points at
// record+4, so [cursor+0x20] is record+0x24 etc.
struct VfxGroundRecord {
    uint32_t field_00;          // +0x00
    void *element_04;          // +0x04 the 0x90-matrix element
    uint8_t _reserved_08[0x1C];  // +0x08..0x24
    uint32_t field_24;          // +0x24
    uint32_t field_28;          // +0x28
    uint8_t flag_2C;           // +0x2C cleared after the push
    uint8_t word_2D;           // +0x2D (cleared as a word with +0x2E)
    uint8_t flag_2E;           // +0x2E live flag
    uint8_t _reserved_2F[0x1];   // +0x2F
};

// The element at record+0x04: a 16-dword matrix at +0x90 and four dwords at
// +0xD0..+0xDC which are copied into the ground slot.
struct VfxGroundElement {
    uint8_t _reserved_00[0x90];  // +0x00
    uint32_t matrix_90[16];      // +0x90
    uint32_t field_D0;          // +0xD0
    uint32_t field_D4;          // +0xD4
    uint32_t field_D8;          // +0xD8
    uint32_t field_DC;          // +0xDC
};

// One 0x50-byte ground slot in the block at owner+0xDC: the matrix at +0x00
// and four dwords at +0x40.
struct VfxGroundSlot {
    uint32_t matrix_00[16];     // +0x00
    uint32_t field_40;         // +0x40
    uint32_t field_44;         // +0x44
    uint32_t field_48;         // +0x48
    uint32_t field_4C;         // +0x4C
};

// The 0x80-stride cell array at owner+0xB4: each cell stores two dwords.
struct VfxGroundCell {
    uint32_t field_00;          // +0x00 path A: slot
    uint32_t field_04;          // +0x04 path A: slot+0x40
    uint32_t field_08;          // +0x08 path B: slot
    uint32_t field_0C;          // +0x0C path B: slot+0x40
};

} // namespace
// ---------------------------------------------------------------------------
// 004CF280 vfx_particle_ground_build   [reconstructed]
// EBX = owner ([ebp+8]); ret 4. The [ebp+8] stack slot is reused as the record
// cursor by the original, so the cursor is a local in the source.
//
// 1. guard: owner->limit_BC > 0;
// 2. vtable slot 0x1C(this, owner->field_08): a non-zero byte ends it;
// 3. vtable slot 0x20(this, owner->field_08) selects path A (non-zero) or B;
// 4. path A: for every 0x30-stride record from records_C0 to
//    records_C0 + 0x30*count_D4:
//    - push the record into the 0x80 array (004D6270, record in EAX, owner on
//      the stack);
//    - when the record's +0x2E flag is set: copy the element's +0x90 matrix
//      into a slot at block_DC + index*0x50, copy [element+0xD0..0xDC] to the
//      slot's +0x40..0x4C, call slot 0x24(this, slot, owner->field_08) and
//      store {slot, &slot->field_40} in the 0x80 cells between
//      (indexA<<7)+array_B4 and (indexB<<7)+array_B4; then clear +0x2E/+0x2C;
//      else clear +0x2C only;
// 5. path B: the same walk, but the slot data is stored at +0x08/+0x0C of the
//    cells and +0x2D..0x2E is cleared as a word;
// 6. finally 004DA700(array_B4, block_DC + count_CC*0x50, count_B8, limit_BC).
// @lift 004CF280
// @this ebx   (ebx = [ebp+8], the pool owner; there is no incoming ecx)
// @class VfxGroundOwner
// @branches 13
// @indirect 4
void vfx_particle_ground_build_004CF280(VfxGroundOwner *owner)
{
    if (owner->limit_BC <= 0)                                      // +0xBC
        return;

    VfxGroundRecord *records =
        reinterpret_cast<VfxGroundRecord *>(owner->records_C0);   // +0xC0
    VfxGroundRecord *end = reinterpret_cast<VfxGroundRecord *>(
        reinterpret_cast<uint8_t *>(records) + owner->count_D4 * 0x30); // +0xD4

    uintptr_t *vtable = reinterpret_cast<uintptr_t *>(owner->vtable_00); // +0x00
    if (reinterpret_cast<uint8_t (*)(void *, void *)>(
            vtable[0x1C / 4])(owner, owner->field_08) != 0)        // +0x08
        return;

    if (reinterpret_cast<uint8_t (*)(void *, void *)>(
            vtable[0x20 / 4])(owner, owner->field_08) != 0) {
        // ---- path A -------------------------------------------------------
        if (records == end)
            return;
        for (VfxGroundRecord *record = records; record != end; ++record) {
            guest::parallel_array_push_0x80_004D6270(record, owner);

            if (record->flag_2E != 0) {                            // +0x2E
                VfxGroundElement *element =
                    reinterpret_cast<VfxGroundElement *>(record->element_04);
                VfxGroundSlot *slot =
                    reinterpret_cast<VfxGroundSlot *>(owner->block_DC) // +0xDC
                    + reinterpret_cast<uint32_t *>(record)[0x20 / 4]; // +0x20
                // 004CF326/004CF332: rep movsd 16 dwords, there and back.
                uint32_t matrix[16];
                std::memcpy(matrix, element->matrix_90, sizeof(matrix)); // +0x90
                std::memcpy(slot->matrix_00, matrix, sizeof(matrix));

                // 004CF34E: the four dwords at +0xD0..+0xDC.
                slot->field_40 = element->field_D0;                // +0xD0
                slot->field_44 = element->field_D4;                // +0xD4
                slot->field_48 = element->field_D8;                // +0xD8
                slot->field_4C = element->field_DC;                // +0xDC

                // 004CF36B: slot 0x24(this, slot, owner->field_08).
                reinterpret_cast<void (*)(void *, void *, void *)>(
                    vtable[0x24 / 4])(owner, slot, owner->field_08);

                // 004CF37A: fill the 0x80 cells between the two indices.
                VfxGroundCell *first = reinterpret_cast<VfxGroundCell *>(
                    reinterpret_cast<uint8_t *>(owner->cells_B4)       // +0xB4
                    + reinterpret_cast<uint32_t *>(record)[0x24 / 4] * 0x80);
                VfxGroundCell *last = reinterpret_cast<VfxGroundCell *>(
                    reinterpret_cast<uint8_t *>(owner->cells_B4)
                    + reinterpret_cast<uint32_t *>(record)[0x28 / 4] * 0x80);
                for (VfxGroundCell *cell = first; cell != last;
                     cell = reinterpret_cast<VfxGroundCell *>(
                         reinterpret_cast<uint8_t *>(cell) + 0x80)) {
                    cell->field_00 = reinterpret_cast<uint32_t>(
                        static_cast<void *>(slot));
                    cell->field_04 = reinterpret_cast<uint32_t>(
                        static_cast<void *>(&slot->field_40));
                }

                record->flag_2E = 0;                              // +0x2E
                record->flag_2C = 0;                              // +0x2C
            } else {
                guest::parallel_array_push_0x80_004D6270(record, owner);
                record->flag_2C = 0;                              // +0x2C
            }
        }
        return;
    }

    // ---- path B -----------------------------------------------------------
    if (records != end) {
    for (VfxGroundRecord *record = records; record != end; ++record) {
        if (record->flag_2E != 0) {                                // +0x2E
            guest::parallel_array_push_0x80_004D6330(record, owner);
            VfxGroundElement *element =
                reinterpret_cast<VfxGroundElement *>(record->element_04);
            VfxGroundSlot *slot =
                reinterpret_cast<VfxGroundSlot *>(owner->block_DC)  // +0xDC
                + reinterpret_cast<uint32_t *>(record)[0x20 / 4]; // +0x20
            uint32_t matrix[16];
            std::memcpy(matrix, element->matrix_90, sizeof(matrix)); // +0x90
            std::memcpy(slot->matrix_00, matrix, sizeof(matrix));

            slot->field_40 = element->field_D0;                    // +0xD0
            slot->field_44 = element->field_D4;                    // +0xD4
            slot->field_48 = element->field_D8;                    // +0xD8
            slot->field_4C = element->field_DC;                    // +0xDC

            reinterpret_cast<void (*)(void *, void *, void *)>(
                vtable[0x24 / 4])(owner, slot, owner->field_08);

            VfxGroundCell *first = reinterpret_cast<VfxGroundCell *>(
                reinterpret_cast<uint8_t *>(owner->cells_B4)        // +0xB4
                + reinterpret_cast<uint32_t *>(record)[0x24 / 4] * 0x80);
            VfxGroundCell *last = reinterpret_cast<VfxGroundCell *>(
                reinterpret_cast<uint8_t *>(owner->cells_B4)
                + reinterpret_cast<uint32_t *>(record)[0x28 / 4] * 0x80);
            for (VfxGroundCell *cell = first; cell != last;
                 cell = reinterpret_cast<VfxGroundCell *>(
                     reinterpret_cast<uint8_t *>(cell) + 0x80)) {
                cell->field_08 = reinterpret_cast<uint32_t>(
                    static_cast<void *>(slot));
                cell->field_0C = reinterpret_cast<uint32_t>(
                    static_cast<void *>(&slot->field_40));
            }

            record->word_2D = 0;                                 // +0x2D..0x2E
        } else {
            guest::parallel_array_push_0x80_004D6330(record, owner);
            record->flag_2C = 0;                                  // +0x2C
        }
    }
    }

    // 004CF4CA: only path B reaches this (path A returns at 004CF3D1).
    guest::matrix_record_init_array_004DA700(
        reinterpret_cast<VfxGroundSlot *>(owner->block_DC) + owner->count_CC, // +0xDC +0xCC
        owner->limit_BC, owner->count_B8);                        // +0xBC +0xB8
}
}
