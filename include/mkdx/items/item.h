// ---------------------------------------------------------------------------
// item.h - item selection core (group `item`) (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/plans/re/items.md sections 2.1-2.2 describe this path: the
//          weight tables expanded from ItemSelectProbPrm1/2, the per-row
//          selector and the cumulative-weight builder used by the roll.
//
// The functions use the guest's non-standard register ABI (arguments in
// ECX/EDX/ESI, not the MSVC thiscall default); each declaration says where.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// Weight tables expanded from ItemSelectProbPrm1/2 (items.md section 2.2):
// 17 rows x 8 dwords each, one 32-byte row per record half.
extern int32_t g_itemProbBlock0[]; // 0x00A8CFE8
extern int32_t g_itemProbBlock1[]; // 0x00A8D428
extern int32_t g_itemProbBlock2[]; // 0x00A8D868
extern int32_t g_itemProbBlock3[]; // 0x00A8DCA8
extern int32_t g_itemProbBlock4[]; // 0x00A8E0E8

// One selection slot: 0x34 bytes.
struct ItemSelectionSlot {
    int32_t sum; // +0x00
    int32_t count; // +0x04
    int32_t weights[10]; // +0x08..+0x30
    float normalized; // +0x30
    uint8_t _reserved_34[0x0]; // (0x30 + 4 = 0x34)
};

// The selection object: a mode byte, 17 cached row pointers and six slots.
struct ItemSelectionOut {
    uint32_t mode; // +0x00  (read as a byte)
    void *row[17]; // +0x04..+0x48  cached row pointers
    ItemSelectionSlot slots[6]; // +0x48
};

// 0x006CFD10 - fills the six selection slots for one row.
// ABI: ECX = row index (0..16), EDX = ItemSelectionOut, [esp+4] = mode/rank.
void SelectProbabilityRow(int rowIndex, ItemSelectionOut *out, int modeRank);

// 0x006CFF50 - turns one slot's raw weights into cumulative weights.
// ABI: EDX = slot index, ECX = slot output, ESI = the selection object.
void BuildCumulativeWeights(int slotIndex, ItemSelectionSlot *slot,
                            ItemSelectionOut *out);

// 0x006CFFA0 - builds the selection matrix and hands it to the item effect
// transform. ABI: ECX = item, [esp+4] = a, [esp+8] = b, [esp+0xC] = c.
void RollSelection(const float *source, float *vec3, void *item, float a, float b);

// Matrix transform entry point called by RollSelection.
// 0x006D0120 (group item).
void SpawnEffectTransform(void *item, int a, int b, int c, const float *matrix);

} // namespace mkdx
