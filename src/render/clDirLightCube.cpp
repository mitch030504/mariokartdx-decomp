// ---------------------------------------------------------------------------
// clDirLightCube.cpp - light-state copy, gather and per-frame blend.
//
// Global slots (all read from the lift of these three bodies):
//   0x00A8F5F8  g_lightSlotOwner[4]   owner pointer per slot
//   0x00EAD0B0  g_lightRecordTable    pointer to 0x68-byte records
//   0x00EB8468  g_lightSnapshot[4]    0x54-byte previous state
//   0x00EB85B8  g_lightState[4]       0x54-byte blended state
//   0x00EAEE84  g_managerEAEE84      object tested before mirroring the matrix
// ---------------------------------------------------------------------------
#include "mkdx/render/clDirLightCube.h"
namespace render {
using mkdx::g_liveBlockCount;
LightState g_lightSnapshot[4];               // 0x00EB8468
LightState g_lightState[4];                  // 0x00EB85B8
clDirLightCube *g_lightSlotOwner[4];          // 0x00A8F5F8
LightRecord *g_lightRecordTable;             // 0x00EAD0B0 (pointer)
void *g_managerEAEE84;                       // 0x00EAEE84 (identity not established)
// Math helpers of the math family (declared, not reconstructed here).
mkdx::Vec3 ScaleVector3(const mkdx::Vec3 *v, float s);    // 0x0040F960
mkdx::Vec3 BlendVector3(const mkdx::Vec3 &a, const mkdx::Vec3 &b); // 0x0040F9C0
// 0x0068F670 - copy one 0x54-byte light state. The lift copies 21 dwords and
// the four float tail members through x87; the result is a byte-identical POD
// copy. Original ABI: dst in EAX, src in ECX.
// @lift 0068F670
// @this eax   (dst; src arrives in ecx)
// @class LightState
// @branches 0
// @indirect 0
// @delegated 0x04..0x50 (POD assignment covers every field)
// @extra 0x0 (the first dword is accessed as [eax] without a displacement)
void CopyLightState(LightState *dst, const LightState *src)
{
    *dst = *src;
}
// 0x0068F6F0 - gather the four light states from the record table. For each
// of the 4 slots, the record at g_lightRecordTable[slotIndex] (stride 0x68)
// is repacked into g_lightState[slotIndex]. The last dword read (+0x6C) is
// 4 bytes past the 0x68 stride; preserved as read (see REPORT.md).
// Original ABI: this in ECX.
// @lift 0068F6F0
// @this ecx
// @class clDirLightCube
// @branches 1
// @indirect 0
// @delegated 0x18..0x6C (record fields read after ecx is repurposed as rec+0xC)
// @delegatedGlobals 0xEAD0B0,0xEB85B8
void clDirLightCube::GatherLightStates()
{
    for (int i = 4; i != 0; --i) {
        int index = cornerIndex;                // +0x60
        LightRecord *rec = reinterpret_cast<LightRecord *>(
            reinterpret_cast<u8 *>(g_lightRecordTable) + index * 0x68);
        LightState dst_copy;                // uninitialised on purpose
        LightState *dst = &dst_copy;

        dst->vecA[0] = rec->matrix10[0];
        dst->vecA[1] = rec->matrix10[1];
        dst->vecA[2] = rec->matrix10[2];
        dst->vecB[0] = rec->matrix10[4];
        dst->vecB[1] = rec->matrix10[5];
        dst->vecB[2] = rec->matrix10[6];
        dst->vecC[0] = rec->vec0C[0];
        dst->vecC[1] = rec->vec0C[1];
        dst->vecC[2] = rec->vec0C[2];
        dst->vecD[0] = rec->matrix10[8];
        dst->vecD[1] = rec->matrix10[9];
        dst->vecD[2] = rec->matrix10[10];
        dst->vecE[0] = rec->vec50[0];
        dst->vecE[1] = rec->vec50[1];
        dst->vecE[2] = rec->vec50[2];
        dst->vecF[0] = rec->vec60[0];
        dst->vecF[1] = rec->vec60[1];
        dst->vecF[2] = rec->vec60[2];
        dst->vecF[3] = rec->vec60[3];
        // +0x4C / +0x50 stay uninitialised, exactly like the original.
        CopyLightState(&g_lightState[index], &dst_copy); // 0x0068F670
    }
}
// 0x0068F800 - per-frame update. Re-snapshots the state when the slot owner
// changed, blends the light parameters into the slot state, then rebuilds the
// record matrix used for lighting. Original ABI: this in ECX, blend on the
// stack (`ret 4`).
// @lift 0068F800
// @this edi   (edi = ecx at entry)
// @class clDirLightCube
// @branches 4
// @indirect 0
// @delegated 0x04 and 0x10..0x5C (corner-row and slot-state subfields reached through the members)
// @delegatedGlobals 0xA8F5F8,0xEAD0B0,0xEB8468,0xEB85B8,0xEAEE84
void clDirLightCube::Update(float blend)
{
    int slot = cornerIndex;                  // +0x60
    if (g_lightSlotOwner[slot] != reinterpret_cast<clDirLightCube *>(id)) { // +0x04
        CopyLightState(&g_lightSnapshot[slot], &g_lightState[slot]); // 0x0068F670
        g_lightSlotOwner[slot] = reinterpret_cast<clDirLightCube *>(id);
    }

    float t = blend;
    float invT = 1.0f - t;

    LightState *snap = &g_lightSnapshot[slot];
    LightState *state = &g_lightState[slot];

    // Nine blended components: this+0x0C..+0x2C with snapshot+0x00..+0x20.
    state->vecA[0] = cornerData.raw[0x0] * t + snap->vecA[0] * invT;
    state->vecA[1] = cornerData.raw[0x1] * t + snap->vecA[1] * invT;
    state->vecA[2] = cornerData.raw[0x2] * t + snap->vecA[2] * invT;
    state->vecB[0] = cornerData.raw[0x3] * t + snap->vecB[0] * invT;
    state->vecB[1] = cornerData.raw[0x4] * t + snap->vecB[1] * invT;
    state->vecB[2] = cornerData.raw[0x5] * t + snap->vecB[2] * invT;
    state->vecC[0] = cornerData.raw[0x6] * t + snap->vecC[0] * invT;
    state->vecC[1] = cornerData.raw[0x7] * t + snap->vecC[1] * invT;
    state->vecC[2] = cornerData.raw[0x8] * t + snap->vecC[2] * invT;

    // Seven more: this+0x3C..+0x54 with snapshot+0x30..+0x48.
    state->vecE[0] = cornerData.raw[0xC] * t + snap->vecE[0] * invT;
    state->vecE[1] = cornerData.raw[0xD] * t + snap->vecE[1] * invT;
    state->vecE[2] = cornerData.raw[0xE] * t + snap->vecE[2] * invT;
    state->vecF[0] = cornerData.raw[0xF] * t + snap->vecF[0] * invT;
    state->vecF[1] = cornerData.raw[0x10] * t + snap->vecF[1] * invT;
    state->vecF[2] = cornerData.raw[0x11] * t + snap->vecF[2] * invT;
    state->vecF[3] = cornerData.raw[0x12] * t + snap->vecF[3] * invT;

    // Orientation part: scale both sides by the blend factors and combine.
    mkdx::Vec3 scaledSnap = ScaleVector3(
        reinterpret_cast<const mkdx::Vec3 *>(&snap->vecD), invT);  // 0x0040F960
    mkdx::Vec3 scaledThis = ScaleVector3(
        reinterpret_cast<const mkdx::Vec3 *>(&cornerData.raw[9]), t);        // 0x0040F960
    mkdx::Vec3 combined = BlendVector3(scaledThis, scaledSnap);    // 0x0040F9C0
    state->vecD[0] = combined.x;              // 0x00EB85DC
    state->vecD[1] = combined.y;              // 0x00EB85E0
    state->vecD[2] = combined.z;              // 0x00EB85E4

    // Rebuild the record: 3 matrix rows with w = 1, then the cached vectors.
    LightRecord *rec = reinterpret_cast<LightRecord *>(
        reinterpret_cast<u8 *>(g_lightRecordTable) + slot * 0x68);
    f32 *m = rec->matrix10;                   // record +0x10
    m[0] = state->vecA[0];
    m[1] = state->vecA[1];
    m[2] = state->vecA[2];
    m[3] = 1.0f;
    m[4] = state->vecB[0];
    m[5] = state->vecB[1];
    m[6] = state->vecB[2];
    m[7] = 1.0f;
    m[8] = state->vecC[0];
    m[9] = state->vecC[1];
    m[10] = state->vecC[2];
    m[11] = 1.0f;
    rec->vec50[0] = state->vecE[0];
    rec->vec50[1] = state->vecE[1];
    rec->vec50[2] = state->vecE[2];
    rec->one5C = 1.0f;                        // record +0x5C
    rec->vec60[0] = state->vecF[0];           // record +0x60
    rec->vec60[1] = state->vecF[1];           // record +0x64
    rec->vec60[2] = state->vecF[2];           // record +0x68
    rec->vec60[3] = state->vecF[3];           // record +0x6C (past the 0x68 stride)

    // Flags derivable from the owner object.
    u8 flagA = (cornerData.raw[0x13] == 1);   // +0x58
    u8 flagB = (cornerData.raw[0x14] == 1);   // +0x5C
    rec->flag70 = flagA;                     // record +0x70
    rec->flag71 = flagB;                     // record +0x71

    // Mirror correction while the camera object reports an active mode.
    if (g_managerEAEE84 != nullptr) {
        void *camera = *reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(g_managerEAEE84) + 0x38);
        if (camera != nullptr &&
            *reinterpret_cast<u8 *>(reinterpret_cast<u8 *>(camera) + 0x2541) != 0) {
            rec->matrix10[12] = -rec->matrix10[12]; // record +0x40 (eax+0x34)
        }
    }
}
}
