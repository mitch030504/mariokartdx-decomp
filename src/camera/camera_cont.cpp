// ---------------------------------------------------------------------------
// camera_cont.cpp - continuation pass of the `camera` grab-bag group: OKAO
// entry points, list helpers, vector math and the projection builders.
// ---------------------------------------------------------------------------
#include "mkdx/camera/Common.h"
#include "mkdx/camera/clCamera.h"
#include "mkdx/camera/externals_cont.h"
namespace mkdx {
// 0x0042E830 - camera subsystem entry: initialise the CSV object through
// 0x0042D750; on failure report 1 to 0x00830E90 (object 0x0099FEB8) and run
// the face-detection driver 0x0042DBE0, on success run the retry worker
// 0x0042E880. Always returns 0.
// @lift 0042E830
// @branches 1
// @indirect 0
int CameraSubsystemEntry(void *self)
{
    if (Sub_0042D750(self)) {              // 0x0042D750
        Sub_0042E880(self);               // 0x0042E880
    } else {
        Sub_00830E90((void *)0x0099FEB8); // 0x00830E90 (EAX = 1 at the call)
        Sub_0042DBE0(self);               // 0x0042DBE0
    }
    return 0;
}
// 0x007F1170 - release a singly-linked list recursively: for every node whose
// +0x51 byte is zero, release the child list at +0x08, count the block down
// and free the node; the +0x51 byte stops the walk.
// @lift 007F1170
// @branches 2
// @indirect 1
void ReleaseListNode(void *node)
{
    while (*(u8 *)((char *)node + 0x51) == 0) {      // +0x51
        ReleaseListNode(*(void **)((char *)node + 0x08)); // +0x08
        void *next = *(void **)node;
        --g_liveBlockCount;                   // 0x00EAF02C
        g_free(node);                         // 0x00943480
        node = next;
    }
}
// 0x007F0540 - 2D transform (ret 8): out = ((src - sub) / div) * mul + add,
// componentwise. out is the stack argument at [ebp+8]; sub/div/mul/add arrive
// in EDI/ESI/ECX/EDX (custom register convention).
// @lift 007F0540
// @branches 0
// @indirect 0
void Vec2Transform2D(Vec2 *out, const Vec2 *src, const Vec2 *sub,
                     const Vec2 *div, const Vec2 *mul, const Vec2 *add)
{
    out->x = src->x;                      // +0x00
    out->y = src->y;                      // +0x04
    out->x -= sub->x;                     // edi +0x00
    out->y -= sub->y;                     // edi +0x04
    out->x /= div->x;                     // esi +0x00
    out->y /= div->y;                     // esi +0x04
    out->x *= mul->x;                     // ecx +0x00
    out->y *= mul->y;                     // ecx +0x04
    out->x += add->x;                     // edx +0x00
    out->y += add->y;                     // edx +0x04
}
// 0x00832170 - rebuild one view: refresh the node, select the projection
// builder by 0x00EAF47C, compose view (node+0x34) with projection (node+0xB4)
// into a local matrix, copy it to node+0xF4 and rebuild the frustum planes.
// @lift 00832170
// @branches 1
// @indirect 0
void UpdateViewProjection(CameraViewNode *node)
{
    Sub_00831860(node);                   // 0x00831860
    if (g_projectionMode == 0)             // 0x00EAF47C
        Sub_00831F80();                   // 0x00831F80 (symmetric)
    else
        Sub_00832030();                   // 0x00832030 (off-centre)
    Mat4 viewProjection;
    Sub_004188E0(&viewProjection, node->projection, node->view); // 0x004188E0
    for (int i = 0; i < 16; ++i)
        node->viewProjection[i] = viewProjection.m[i]; // +0xF4 from +0xB4 x +0x34
    Sub_008321E0();                       // 0x008321E0
}
// 0x008385E0 - off-centre projection builder, written into the matrix passed
// in EAX: m[0] = 2*zn/(r-l), m[4] = 2*zn/(t-b), m[8] = (r+l)/(r-l),
// m[9] = (t+b)/(t-b), m[10] = (zn+zf)/(zf-zn), m[11] = 1,
// m[14] = -zf*zn/(zf-zn); all other entries are zero.
// NOTE: the m[10] numerator is (zn+zf) in both the lift and the disassembly;
// the standard D3D formula has zf alone, so the argument roles of
// [ebp+0x18]/[ebp+0x1C] are LIKELY near/far but not proven.
// @lift 008385E0
// @branches 0
// @indirect 0
void BuildProjectionOffCentre(f32 *m, f32 l, f32 r, f32 b, f32 t, f32 zn, f32 zf)
{
    m[0x3C / 4] = 0.0f;
    m[0x34 / 4] = 0.0f;
    m[0x30 / 4] = 0.0f;
    m[0x1C / 4] = 0.0f;
    m[0x18 / 4] = 0.0f;
    m[0x10 / 4] = 0.0f;
    m[0x0C / 4] = 0.0f;
    m[0x08 / 4] = 0.0f;
    m[0x04 / 4] = 0.0f;
    f32 k = (f32)*(const f64 *)0x00A17E20 * zn;   // constant at 0x00A17E20 (2.0)
    m[0x00 / 4] = k / (r - l);
    m[0x14 / 4] = k / (t - b);
    m[0x20 / 4] = (r + l) / (r - l);
    m[0x24 / 4] = (t + b) / (t - b);
    m[0x28 / 4] = (zn + zf) / (zf - zn);
    m[0x2C / 4] = 1.0f;
    m[0x38 / 4] = -((zf * zn) / (zf - zn));
}
// 0x00872150 - compare two 0x10-byte media-type records: first as four
// dwords, then bytewise. Returns true only when all 16 bytes are equal.
// @lift 00872150
// @branches 5
// @indirect 0
bool MediaTypeRecordEquals(const void *a, const void *b)
{
    const u8 *pa = (const u8 *)a;
    const u8 *pb = (const u8 *)b;
    u32 remaining = 0x10;
    do {
        if (*(const u32 *)pa != *(const u32 *)pb)
            goto mismatch;
        remaining -= 4;
        pa += 4;
        pb += 4;
    } while (remaining >= 4);
    return true;                          // all four dwords matched
mismatch:
    if (pa[0] != pb[0])
        return false;
    if (pa[1] != pb[1])
        return false;
    if (pa[2] != pb[2])
        return false;
    if (pa[3] != pb[3])
        return false;
    // The guest turns the final byte difference into (diff >> 31) | 1 and
    // returns sete of it, which is always 0 on this path.
    return false;
}
}
