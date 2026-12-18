// ---------------------------------------------------------------------------
// clCamera.h - the camera object (vtable 0x0099C8FC family) and the import
// thunk at 0x008F1BF4.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
namespace mkdx {
// The target of the thunk at 0x008F1BF4 (import slot 0x00943420). Its
// identity is NOT established; only the tail jump is.
extern void (*g_citanThunk)();             // 0x00943420
// 0x008F1BF4 - import thunk: tail-jump through 0x00943420.
void Thunk_008F1BF4();
// 0x00849300 - copy the 0x38-byte record from src to dst (14 dwords).
void CopyRecord38(void *dst, const void *src);
// 0x00410580 - camera entry handler (in-batch, not reconstructed).
void Sub_00410580(void *entry);
// The object touched at +0x194 by 0x00871900 (identity not established).
struct MediaTypeObject {
    u8 pad_000[0x194];                    // +0x000
    u32 field_194;                        // +0x194 selected media type id
};
// 0x00872150 - media-type table probe (in-batch, not reconstructed).
u32 Sub_00872150(const void *entry, u32 id);
// 0x007C1FE0 - media-type predicate (in-batch, not reconstructed).
int Sub_007C1FE0(void *cursor);
class clCamera {
public:
    void UpdateList();                    // 0x008696C0

    f32 field_50;                         // +0x0050
    f32 field_68;                         // +0x0068
    GuestPtr field_04;                    // +0x0004 entry array
    u32 field_08;                         // +0x0008 capacity
    GuestPtr field_0c;                    // +0x000C index array
    u32 field_10;                         // +0x0010 count
};
// Projection-mode switch at 0x00EAF47C: 0 selects the symmetric builder
// (0x00831F80), non-zero the off-centre builder (0x00832030).
extern u32 g_projectionMode;              // 0x00EAF47C
// One per-view node of the node array at [0x00EAF4B0]+0xEE8 (stride 0x1A8).
// Offsets are the ones proven in docs/plans/re/rendering-camera.md.
struct CameraViewNode {
    u8 pad_00[0x24];                      // +0x000
    f32 fovY;                             // +0x024 radians
    f32 aspect;                           // +0x028
    f32 nearZ;                            // +0x02C
    f32 farZ;                             // +0x030
    f32 view[16];                         // +0x034
    f32 world[16];                        // +0x074
    f32 projection[16];                   // +0x0B4
    f32 viewProjection[16];               // +0x0F4
    u32 ortho;                            // +0x194
};
// 0x00832170 - rebuild one view node (free helper: the node is a stack
// argument, no object in a this register).
void UpdateViewProjection(CameraViewNode *node); // 0x00832170
// 0x008385E0 - off-centre projection builder (matrix pointer in EAX).
void BuildProjectionOffCentre(f32 *m, f32 l, f32 r, f32 b, f32 t, f32 zn, f32 zf); // 0x008385E0
// 0x00831860 - refresh one view node (in-batch, not reconstructed).
void Sub_00831860(CameraViewNode *node);  // 0x00831860
// 0x00831F80 / 0x00832030 - the two projection builders.
void Sub_00831F80();                      // 0x00831F80 (symmetric)
void Sub_00832030();                      // 0x00832030 (off-centre)
// 0x008321E0 - derive the frustum planes from the view-projection.
void Sub_008321E0();                      // 0x008321E0
// 0x004188E0 - matrix helper: arguments in EAX (destination), ECX (left) and
// one stack slot (right); identity of the operation is not established.
void Sub_004188E0(void *dst, const void *left, const void *right); // 0x004188E0
}
