// ---------------------------------------------------------------------------
// clNamCamSelectScene.h - the NamCam photo-booth scene (sel=20).
//
// RTTI clNamCamSelectScene, vtable 0x00A09374, 23 slots (docs/plans/re/
// camera-namcam.md). The class is very large: it embeds the live camera
// preview, OKAO face data, the namcam animation sub-object at +0xEC and a
// 0x2D0-style string pool. Only the fields touched by the reconstructed
// functions are declared here; the offsets are absolute.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
namespace mkdx {
class clNamCamSelectScene {
public:
    void *GetPoolString();                // 0x007EA090 (pool accessor)
    u32 GetField17C();                    // 0x007EE140
    void UpdateAnimationA();              // 0x007EE150
    void UpdateAnimationB();              // 0x007EE160
    void *GetFieldD38();                  // 0x0042F8F0
    bool IsAnimationReady();              // 0x007EE110
    void *Release(bool deleteThis);       // slot 0 (0x007EC2D0)
    void ReleaseCameraHandles();          // 0x008B02B0
    void UpdateSlot();                    // 0x006E1B00
    void ReleaseHandlesByMask(u8 mask);   // 0x008B0530
    void BlendSlot0(f32 *out);            // 0x005DA6F0
    void BlendSlot1(f32 *out);            // 0x005DA760
    void BlendSlot2(f32 *out);            // 0x005DA7E0
    void BlendSlot3(f32 *out);            // 0x005DA860
    void ConfigureSlotParams();          // 0x0077CB40
    void UpdateSlotOnce(int arg);        // 0x006D59E0
    void SetRectFromTable(int id);       // 0x0042A6F0
    void UpdateEntryState();             // 0x0077CBE0
    bool IsReadyToAdvance();             // 0x007EE090

    // Per-camera-slot blend records (0x18-byte stride from +0x68; the count
    // of one slot is the gate of the next).
    u32 gate0;                           // +0x0068
    s32 scale0;                          // +0x0074
    s32 div0;                            // +0x0078
    u32 count0;                          // +0x0080 (also the gate of slot 1)
    s32 scale1;                          // +0x008C
    s32 div1;                            // +0x0090
    u32 count1;                          // +0x0098 (also the gate of slot 2)
    s32 scale2;                          // +0x00A4
    s32 div2;                            // +0x00A8
    u32 count2;                          // +0x00B0 (also the gate of slot 3)
    u32 gate3;                           // +0x00E8
    s32 scale3;                          // +0x00F4
    s32 div3;                            // +0x00F8

    char string_buffer;                   // +0x00D0 MSVC std::string SSO buffer (0x10 bytes)
    u32 string_size;                      // +0x00E0
    u32 string_capacity;                  // +0x00E4
    u8 field_ec;                          // +0x00EC embedded clNamCamSelectAnimation (address taken only)
    u32 field_17c;                        // +0x017C
    u8 field_1bc;                         // +0x01BC second embedded animation (address taken only)
    u8 flag_e0;                           // +0x00E0 byte view of the string size slot
    void *ptr_e4;                         // +0x00E4 pointer view of the capacity slot
    u32 field_100;                        // +0x0100
    u16 field_104;                        // +0x0104
    void *field_108;                      // +0x0108
    u8 field_110;                         // +0x0110
    u8 field_220;                         // +0x0220
    GuestPtr field_d38;                   // +0x0D38 pointer to a large sub-object
    GuestPtr field_18;                    // +0x0018
    GuestPtr field_1c;                    // +0x001C
    f32 field_04;                         // +0x0004
    GuestPtr field_64;                    // +0x0064 parameter-map pointer
    u32 field_8c;                         // +0x008C
    GuestPtr field_2b0;                   // +0x02B0
    u8 field_2bc;                         // +0x02BC
    GuestPtr field_c0;                    // +0x00C0
};
// 0x007EC350 - clNamCamSelectScene destructor body (in-batch, not reconstructed).
void Sub_007EC350(void *self);             // 0x007EC350
// QR camera handle slot (0x00943184): create the handle used at +0x108.
extern void *(*g_createQrHandle)(int, int, int); // 0x00943184
// 0x00833670 - MSVC std::string reset/temporary ctor (string in ECX, source
// descriptor pushed); role LIKELY from call shape.
void Sub_00833670(void *string, void *source); // 0x00833670
// 0x007A9260 / 0x007A9350 - embedded animation sub-object methods (called with
// this+0xEC); in-batch VAs, not reconstructed.
void Sub_007A9260(void *animation);        // 0x007A9260
void Sub_007A9350(void *animation);        // 0x007A9350
// 0x007A8FD0 / 0x007A82E0 - embedded animation methods (in-batch VAs, not
// reconstructed); both return a readiness byte in AL.
bool Sub_007A8FD0(void *animation);        // 0x007A8FD0
bool Sub_007A82E0(void *animation);        // 0x007A82E0
// 0x00607A10 - 2D vector difference: out = arg - self (self in ECX, out in EAX).
void Vec2Subtract(Vec2 *out, Vec2 *self, Vec2 *arg);
// 0x007F17B0 - 2D vector sum: out = self + arg (self in ECX, out in EAX).
void Vec2Add(Vec2 *out, Vec2 *self, Vec2 *arg);
// The blend output record written by the 0x005DA6F0 family (out pointer in EAX).
struct BlendOut {
    f32 field_00;                        // +0x00
    f32 field_04;                        // +0x04
    s32 field_08;                        // +0x08
    f32 field_0c;                        // +0x0C
    f32 field_10;                        // +0x10
};
// Slot blend bias (double constant added after the scale/divisor ratio).
extern const f64 g_slotBlendBias;         // 0x00A17A70
// 0x005E1F50 - atomic intrusive refcount increment (lock cmpxchg loop).
struct RefCounted {
    u32 pad_00;                          // +0x00
    u32 refcount;                        // +0x04
};
bool AtomicRefInc(RefCounted *obj);       // 0x005E1F50
// 0x0084BFE0 - close/stop the camera stream behind the pointer slot: clears
// the 16-bit field at +0x2D under the stream lock at +0x04.
struct CameraStream {
    u8 pad_00[0x04];                      // +0x00
    u32 lock_04;                         // +0x04 (critical section)
    u8 pad_08[0x25];                      // +0x08..0x2D
    u16 field_2d;                        // +0x2D
};
void CloseCameraStream(CameraStream **slot); // 0x0084BFE0
}
