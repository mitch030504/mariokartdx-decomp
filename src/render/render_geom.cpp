// B12-render continuation 3: geometry helpers and one interior-label fragment.
#include <cstddef>
#include <cstdint>
#include "mkdx/render/VfxCurve.h"
namespace render {
using u32 = uint32_t;
// Out-of-batch edges (tools/externals.tsv).
void vec3_scaled_accumulate(Vec3* dst, const Vec3* src, float scale); // 0x004BE460
void vfx_particle_alpha_clamp(void* record);              // 0x004BE560
void mid_entry_of_004F7DC0_004FC14C();                    // 0x004FC14C
// @lift 004BF4A0
// @this ecx
// @class render::Vec3
// @extra 0x0   (offset 0 is read without a displacement)
// @branches 0
// @indirect 0
// @cc custom 0 (this ECX = origin, arg1 EDX = point, arg2 EAX = direction; ret)
//
// Squared distance from `point` to the line through `origin` with direction
// `dir`: |v|^2 - (v.dir)^2 / |dir|^2 with v = point - origin. Every stack store
// in the lift is a float rounding point: v, the dot product, |v|^2 and |dir|^2
// are each rounded to float; dot^2/|dir|^2 is computed on the x87 stack.
float PointLineDistanceSq(const Vec3* origin, const Vec3* point, const Vec3* dir)
{
    float dx = point->x - origin->x;          // 0x004BF4A9-AD, rounded [ebp-0x10]
    float dy = point->y - origin->y;          // 0x004BF4B0-B6, rounded [ebp-0xC]
    float dz = point->z - origin->z;          // 0x004BF4B9-BF, rounded [ebp-8]
    // Exact x87 grouping: (dirx*dx + diry*dy) + dirz*dz, rounded at the store.
    float dot = (dir->x * dx + dir->y * dy) + dir->z * dz;   // 0x004BF4C2-E1
    // Same grouping for |v|^2, rounded at the store.
    float len2 = (dx * dx + dy * dy) + dz * dz;               // 0x004BF4EF-505
    double dotSq = dot * dot;                 // 0x004BF50B-0D (stays on the stack)
    // |dir|^2 in the same grouping, rounded at the store.
    float dirLen2 = (dir->x * dir->x + dir->y * dir->y) + dir->z * dir->z; // 0x004BF50F-25
    double offset = dotSq / dirLen2;          // 0x004BF52B
    return static_cast<float>(len2 - offset); // 0x004BF52D-2F
}
// @lift 004C22B0
// @branches 3
// @indirect 0
// @cc custom 2 (first EAX, last ECX, key at [ebp+8]; ret)
//
// lower_bound-shaped binary search over a sorted float array. The x87 compare
// of key against array[half] sends key > array[half] right (first = mid + 1,
// count -= half + 1) and equal / less / unordered left (count = half).
const float* LowerBoundFloat(const float* first, const float* last, const float* key)
{
    ptrdiff_t count = last - first;           // 0x004C22BD-BF
    while (count > 0) {                       // 0x004C22C2-C4
        ptrdiff_t half = count / 2;           // 0x004C22C6-D1 (cdq/sar)
        const float* mid = first + half;      // 0x004C22CF
        if (*mid < *key) {                   // 0x004C22D2-DB, C0|C3 clear
            first = mid + 1;                 // 0x004C22E2
            count -= half + 1;               // 0x004C22DD-E6
        } else {
            count = half;                    // 0x004C22EA
        }
    }
    return first;                            // 0x004C22F0
}
// @lift 004F8300
// @branches 0
// @indirect 0
// @cc custom (interior label; the wrapper signature is a reconstruction)
//
// Interior label of the matrix batch kernel at 004F7DC0, not a function: it
// has no prologue and shares the parent frame. EBX is the parent object, ECX
// the source vec3 left by the parent, and [ebp+0x18] the parent's fourth
// argument. It loads a float from that argument, accumulates it into the
// parent's +0x28 vec3, clamps the particle alpha of the same record and
// tail-jumps into the next interior label 004FC14C.
void MidEntry004F8300(void* parent, const Vec3* source, void* arg4)
{
    float scale = *reinterpret_cast<float*>(
        static_cast<uint8_t*>(arg4) + 0x18);  // 0x004F8303
    Vec3* record = reinterpret_cast<Vec3*>(
        static_cast<uint8_t*>(parent) + 0x28); // 0x004F8306
    // dst in EAX, src in ECX, scale on the stack (custom call, not cdecl).
    vec3_scaled_accumulate(record, source, scale);     // 0x004F830C
    vfx_particle_alpha_clamp(record);                  // 0x004F8314
    mid_entry_of_004F7DC0_004FC14C();                  // 0x004F8319 tail jump
}
}
