// ---------------------------------------------------------------------------
// item.cpp - item selection core (group `item`) (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/item.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// Guest helpers (declared here because only this group calls them)
// ---------------------------------------------------------------------------
// 0x008F1BDC - thunk around MSVCR100 _CIatan2: (y = st0, x = st1) -> angle.
float Atan2(float y, float x);
// 0x00838050 - builds a 4x3 rotation matrix from one angle and returns it.
float *BuildRotationMatrix(float angle);
// 0x005E3EB0 - mat4 x vec4 (matrix in ECX, vector on the stack).
void Mat4MulVec4(float *matrix, float *vector);
// 0x008379F0 - vec3 -> homogeneous vec4 (vector in ECX, matrix on the stack).
void Vec3ToHomogeneous(float *vector, float *matrix);
// @lift 006CFD10
// @this -  (free function; ECX = row index, EDX = selection object)
// @branches 13
// @indirect 0  (the jump table is expressed as a switch, not a dispatch site)
//
// Selects the weight block for a mode/rank value, caches the row pointer and
// fills six selection slots (one per item category) from the six columns of
// the 17 rows. Each slot keeps up to ten non-zero weights, their count and
// sum, and optionally a value normalised by the sum.
// The PE byte table at 0x006CFE54 maps modeRank -> case index and the jump
// table at 0x006CFE3C holds the six case targets read here.
void SelectProbabilityRow(int rowIndex, ItemSelectionOut *out, int modeRank)
{
    if (out->row[rowIndex] != nullptr)
        return;

    // Mode is the low byte of the first dword.
    const uint32_t mode = (*reinterpret_cast<const uint8_t *>(&out->mode)) ? 1 : 0;

    // modeRank -> block case; values above 10 take the default block.
    const uint8_t *modeToCase = reinterpret_cast<const uint8_t *>(0x006CFE54);
    unsigned caseIndex = 4; // default target
    if (static_cast<unsigned>(modeRank) <= 0xAu)
        caseIndex = modeToCase[modeRank];

    int32_t *block;
    switch (caseIndex) {
    case 0: block = g_itemProbBlock1; break;
    case 1: block = g_itemProbBlock2; break;
    case 2: block = g_itemProbBlock3; break;
    case 3: block = g_itemProbBlock4; break;
    default: block = g_itemProbBlock0; break;
    }

    // 32-byte rows, 17 rows per mode half.
    int32_t *row = block + ((17 * mode + static_cast<uint32_t>(rowIndex)) << 3);
    out->row[rowIndex] = row;

    int rowOffset = 0;
    for (int slotIndex = 0; slotIndex < 6; ++slotIndex) {
        ItemSelectionSlot *slot = &out->slots[slotIndex];
        int sum = 0;
        int count = 0;
        for (int i = 0; i < 17; ++i) {
            // Column slotIndex of row i (rows are 8 dwords).
            int32_t weight = *reinterpret_cast<int32_t *>(
                reinterpret_cast<char *>(row) + rowOffset + i * 0x20);
            if (weight == 0)
                continue;
            if (count >= 10)
                break;
            slot->weights[count] = weight;
            sum += weight;
            ++count;
        }
        slot->sum = sum;
        slot->count = count;

        // +0x40 is row[15] of the cached pointer array; when it is non-null
        // the weight at the current row offset scales the normalised value.
        int32_t *normalizeRow = reinterpret_cast<int32_t *>(out->row[15]);
        if (normalizeRow != nullptr) {
            int32_t value = *reinterpret_cast<int32_t *>(
                reinterpret_cast<char *>(normalizeRow) + rowOffset);
            if (static_cast<float>(value) > 0.0f)
                slot->normalized = static_cast<float>(value) /
                                   static_cast<float>(sum);
        }
        rowOffset += 4;
    }
}
// @lift 006CFF50
// @this -  (free function; EDX = slot index, ECX = slot, ESI = selection)
// @branches 3
// @indirect 0
//
// Copies sum/count/normalised from the selection object into the slot, then
// rebuilds the slot's weights as running sums: cumulative[i] =
// cumulative[i-1] + selection->weights[slotIndex * 13 + 0x14 + i].
void BuildCumulativeWeights(int slotIndex, ItemSelectionSlot *slot,
                            ItemSelectionOut *out)
{
    char *outBytes = reinterpret_cast<char *>(out);
    const int base = slotIndex * 0x34;

    slot->count = *reinterpret_cast<int32_t *>(outBytes + base + 0x4C);
    slot->sum = *reinterpret_cast<int32_t *>(outBytes + base + 0x48);
    slot->normalized = *reinterpret_cast<float *>(outBytes + base + 0x78);

    if (slot->count <= 0)
        return;

    const int destIndex = slotIndex * 0xD + 0x14;
    for (int i = 0; i < slot->count; ++i) {
        int32_t previous = 0;
        if (i != 0)
            previous = slot->weights[i - 1];
        int32_t weight = *reinterpret_cast<int32_t *>(
            outBytes + (destIndex + i) * 4);
        slot->weights[i] = weight + previous;
    }
}
// @lift 006CFFA0
// @this -  (free function; EAX = two-float source, ECX = vec3,
//           stack: item, float a, float b)
// @branches 0
// @indirect 0
//
// Builds an identity 4x4 matrix, replaces it with a rotation matrix built from
// atan2(source[2], source[0]), multiplies the rotation by the identity into a
// vec4, converts the vec3 argument to homogeneous coordinates in it, then
// calls the item effect transform with (item, a, b, 0, matrix).
void RollSelection(const float *source, float *vec3, void *item, float a,
                   float b)
{
    float matrix[16];
    matrix[0] = 1.0f;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    matrix[4] = 0.0f;
    matrix[5] = 1.0f;
    matrix[6] = 0.0f;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = 0.0f;
    matrix[10] = 1.0f;
    matrix[11] = 0.0f;
    matrix[12] = 0.0f;
    matrix[13] = 0.0f;
    matrix[14] = 0.0f;
    matrix[15] = 1.0f;

    float angle = Atan2(source[2], source[0]); // 0x008F1BDC
    float *rotation = BuildRotationMatrix(angle); // 0x00838050
    Mat4MulVec4(rotation, matrix); // 0x005E3EB0
    Vec3ToHomogeneous(vec3, matrix); // 0x008379F0
    SpawnEffectTransform(item, a, b, 0, matrix); // 0x006D0120
}
}
