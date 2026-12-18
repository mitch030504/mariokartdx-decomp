// ---------------------------------------------------------------------------
// clHudNamcamBalloonByeBye_cont.cpp - continuation of the ByeBye balloon.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonByeBye.h"
namespace mkdx {
// 0x006ABCD0 - transform dispatch (ret 0xC): from the host at +0x14 reach the
// node at +0x08 and its +0x7C object; write `a` to +0x14 and the value
// b - K1 - (1 - c) * K2 to +0x18 (K1/K2 are the doubles at 0x00A178D0 /
// 0x00A17A40); the same object's second target gets c at +0x04 and +0x10.
// @lift 006ABCD0
// @this ecx
// @class clHudNamcamBalloonByeBye
// @branches 0
// @indirect 0
// @delegated 0x08 (ecx is reloaded with the host object stored at +0x14; +0x08 is the host's field)
void clHudNamcamBalloonByeBye::UpdateTransformPair(f32 a, f32 b, f32 c)
{
    struct TransformTarget {
        u8 pad_00[0x04];
        f32 field_04;                     // +0x04
        u8 pad_08[0x08];
        f32 field_10;                     // +0x10
        f32 field_14;                     // +0x14
        f32 field_18;                     // +0x18
        u8 pad_1C[0x21];
        u8 field_3d;                      // +0x3D
    };
    GuestPtr host = field_14;             // +0x14
    u32 node = *(u32 *)(uintptr_t)(host + 0x08); // host +0x08 (delegated)
    u32 target = *(u32 *)(uintptr_t)(node + 0x7C); // node +0x7C
    TransformTarget *first = *(TransformTarget **)(uintptr_t)target;
    f32 second = b - (f32)*(const f64 *)0x00A178D0;
    first->field_3d = 0;                  // +0x3D
    second -= (1.0f - c) * (f32)*(const f64 *)0x00A17A40;
    first->field_14 = a;                  // +0x14
    first->field_18 = second;             // +0x18
    u32 node2 = *(u32 *)(uintptr_t)(field_14 + 0x08); // +0x14 host again
    u32 target2 = *(u32 *)(uintptr_t)(node2 + 0x7C);
    TransformTarget *second2 = *(TransformTarget **)(uintptr_t)target2;
    second2->field_04 = c;                // +0x04
    second2->field_3d = 0;                // +0x3D
    second2->field_10 = c;                // +0x10
}
}
