// ---------------------------------------------------------------------------
// clNamCamSelectScene.cpp - pool accessors and small helpers of the NamCam
// select scene. These are the short members of the class; the large scene
// slots are not reconstructed yet.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clNamCamSelectScene.h"
namespace mkdx {
// 0x007EA090 - the string-pool accessor shared by the scene classes: if the
// string is empty initialise it from the descriptor at 0xA08A80; then return
// the heap pointer when the capacity is at least 0x10, else the SSO buffer.
// @lift 007EA090
// @this edi
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
// @extra 0xD0 (the buffer is reached through a lea into eax, never as [edi+0xD0])
void *clNamCamSelectScene::GetPoolString()
{
    if (string_size == 0)                 // +0xE0
        Sub_00833670(&string_buffer, (void *)0x00A08A80); // 0x00833670
    if (string_capacity >= 0x10)           // +0xE4
        return *(void **)&string_buffer;   // +0xD0
    return &string_buffer;                // +0xD0
}
// 0x007EE140 - vtable slot 14: getter for +0x17C.
// @lift 007EE140
// @this ecx
// @class clNamCamSelectScene
// @branches 0
// @indirect 0
u32 clNamCamSelectScene::GetField17C()
{
    return field_17c;                     // +0x17C
}
// 0x007EE150 - vtable slot 15: forward to the embedded animation at +0xEC.
// @lift 007EE150
// @this ecx
// @class clNamCamSelectScene
// @branches 0
// @indirect 0
// @extra 0xEC (passed by address with lea, never dereferenced as a field)
void clNamCamSelectScene::UpdateAnimationA()
{
    Sub_007A9260(&field_ec);              // 0x007A9260
}
// 0x007EE160 - vtable slot 16: forward to the embedded animation at +0xEC.
// @lift 007EE160
// @this ecx
// @class clNamCamSelectScene
// @branches 0
// @indirect 0
// @extra 0xEC (passed by address with lea, never dereferenced as a field)
void clNamCamSelectScene::UpdateAnimationB()
{
    Sub_007A9350(&field_ec);              // 0x007A9350
}
// 0x00607A10 - 2D vector difference. self in ECX, argument at [ebp+8],
// result written through EAX; ret 4.
// @lift 00607A10
// @this ecx
// @class Vec2
// @branches 0
// @indirect 0
// @extra 0x00 (the x component is a bare [ecx] access with no offset)
void Vec2Subtract(Vec2 *out, Vec2 *self, Vec2 *arg)
{
    out->x = arg->x - self->x;             // +0x00
    out->y = arg->y - self->y;             // +0x04
}
// 0x007F17B0 - 2D vector sum. self in ECX, argument at [ebp+8], result
// written through EAX; ret 4.
// @lift 007F17B0
// @this ecx
// @class Vec2
// @branches 0
// @indirect 0
// @extra 0x00 (the x component is a bare [ecx] access with no offset)
void Vec2Add(Vec2 *out, Vec2 *self, Vec2 *arg)
{
    out->x = self->x + arg->x;             // +0x00
    out->y = self->y + arg->y;             // +0x04
}
// 0x0084BFE0 - close the camera stream behind the slot: take the stream at
// *slot, and if it exists clear its 16-bit field at +0x2D under the lock at
// +0x04. (The draw path calls this when leaving the photo booth.)
// @lift 0084BFE0
// @branches 1
// @indirect 2
void CloseCameraStream(CameraStream **slot)
{
    CameraStream *stream = *slot;
    if (!stream)
        return;
    g_enterCriticalSection(&stream->lock_04); // 0x00943170, +0x04
    stream->field_2d = 0;                 // +0x2D
    g_leaveCriticalSection(&stream->lock_04); // 0x0094316C, +0x04
}
// 0x0042F8F0 - return the first element of the list behind +0xD38, or null
// when begin == end.
// @lift 0042F8F0
// @this eax
// @class clNamCamSelectScene
// @branches 1
// @indirect 0
// @delegated 0x20 0x24 (eax is reloaded with the list pointer; these are the list's begin/end, not scene fields)
void *clNamCamSelectScene::GetFieldD38()
{
    struct List {
        u8 pad[0x20];                     // +0x00
        void *begin;                     // +0x20
        void *end;                       // +0x24
    };
    List *list = (List *)field_d38;        // +0xD38
    if (list->begin == list->end)          // +0x20, +0x24
        return 0;
    return list->begin;
}
// 0x007EE110 - vtable slot 12: animation readiness - both embedded animation
// objects (+0xEC and +0x1BC) must report ready.
// @lift 007EE110
// @this esi
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
// @extra 0xEC 0x1BC (both sub-objects are passed by address with lea)
bool clNamCamSelectScene::IsAnimationReady()
{
    if (!Sub_007A8FD0(&field_ec))          // 0x007A8FD0, +0xEC
        return false;
    if (!Sub_007A82E0(&field_1bc))         // 0x007A82E0, +0x1BC
        return false;
    return true;
}
// 0x005E1F50 - atomic intrusive refcount increment: CAS the counter at
// +0x04 from its current value to value+1 until it succeeds; returns false
// when the counter is zero (object already dead).
// @lift 005E1F50
// @this edx
// @class RefCounted
// @branches 3
// @indirect 0
bool AtomicRefInc(RefCounted *obj)
{
    u32 old = obj->refcount;              // +0x04
    while (old) {
        u32 expected = old;
        if (__atomic_compare_exchange_n(&obj->refcount, &expected, old + 1,
                                       false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
            return true;
        old = obj->refcount;             // +0x04
    }
    return false;
}
// 0x007EC2D0 - MSVC scalar deleting destructor (slot 0): run the dtor body
// and release the block when the delete flag is 1.
// @lift 007EC2D0
// @this esi
// @class clNamCamSelectScene
// @branches 1
// @indirect 1
void *clNamCamSelectScene::Release(bool deleteThis)
{
    Sub_007EC350(this);                   // 0x007EC350 (dtor body)
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
// 0x008B02B0 - release the QR camera handles: lazily create the handle at
// +0x108, release it through the QR slot (with -1), clear +0x100 and the
// 16-bit +0x104, then release the second handle slot at 0x00943180.
// @lift 008B02B0
// @this esi
// @class clNamCamSelectScene
// @branches 1
// @indirect 3
void clNamCamSelectScene::ReleaseCameraHandles()
{
    if (!field_108) {                     // +0x108
        field_108 = g_createQrHandle(0, 0, 0); // 0x00943184
    }
    g_releaseQrHandleA(-1, field_108);     // 0x009431C0
    field_100 = 0;                        // +0x100
    field_104 = 0;                        // +0x104
    ((void (*)(void *))*(void **)0x00943180)(field_108); // 0x00943180
}
// 0x006E1B00 - one-shot slot: if not yet started, mark +0xE0, then either
// notify the pending sub-object at +0xE4 (setting its +0x17C to the call
// result ORed with 0xFF) or call vtable slot 0x124/4 with argument 1.
// @lift 006E1B00
// @this esi
// @class clNamCamSelectScene
// @branches 3
// @indirect 2
void clNamCamSelectScene::UpdateSlot()
{
    if (flag_e0)                          // +0xE0
        return;
    bool hasPending = ptr_e4 != 0;         // +0xE4
    void **vtable = *(void ***)this;
    flag_e0 = 1;                          // +0xE0
    if (hasPending) {
        int result = ((int (*)(void *))vtable[0x148 / 4])(this); // [vtable+0x148]
        struct PendingSub {
            u8 pad[0x17C];
            u32 field_17c;               // +0x17C
        };
        PendingSub *sub = (PendingSub *)ptr_e4; // +0xE4
        if (!sub)
            return;
        sub->field_17c = (u32)(result | 0xFF);                   // +0x17C
        return;
    }
    ((void (*)(void *, int))vtable[0x124 / 4])(this, 0);         // [vtable+0x124]
}
// 0x008B0530 - store the mask byte at +0x00 and release each camera-handle
// block selected by it (bit 0: block at +4, clearing +0x110; bit 1: block at
// +0x114, setting +0x220).
// @lift 008B0530
// @this edi
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
// @extra 0x00 (the mask store is a bare [edi] access with no offset)
void clNamCamSelectScene::ReleaseHandlesByMask(u8 mask)
{
    *(u8 *)this = mask;                   // +0x00
    if (mask & 1) {
        ReleaseCameraHandles();          // 0x008B02B0 on the block at +4
        field_110 = 0;                   // +0x110
    }
    if (mask & 2) {
        ReleaseCameraHandles();          // 0x008B02B0 on the block at +0x114
        field_220 = 1;                   // +0x220
    }
}
// 0x005DA6F0 - compute the blend parameters of camera slot 0 into `out`:
// out[2] = count0 * scale0, out[1] = out[3] = 0,
// t = (1 / div0) * scale0 + bias, out[4] = t,
// out[0] = (scale0 >= div0) ? 0 : 1 - t  (LIKELY: the fsubp operand order).
// @lift 005DA6F0
// @this edx
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
void clNamCamSelectScene::BlendSlot0(f32 *out)
{
    if (gate0)                           // +0x68
        return;
    BlendOut *o = (BlendOut *)out;
    o->field_08 = count0 * scale0;        // +0x80, +0x74
    o->field_04 = 0.0f;
    o->field_0c = 0.0f;
    f32 t = (1.0f / (f32)div0) * (f32)scale0 + g_slotBlendBias; // +0x78, +0x74, 0xA17A70
    o->field_10 = t;
    o->field_00 = (scale0 >= div0) ? 0.0f : (1.0f - t); // +0x74, +0x78
}
// 0x005DA760 - same as 0x005DA6F0 for camera slot 1 (record at +0x80).
// @lift 005DA760
// @this edx
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
void clNamCamSelectScene::BlendSlot1(f32 *out)
{
    if (count0)                          // +0x80 (gate of slot 1)
        return;
    BlendOut *o = (BlendOut *)out;
    o->field_08 = count1 * scale1;        // +0x98, +0x8C
    o->field_04 = 0.0f;
    o->field_0c = 0.0f;
    f32 t = (1.0f / (f32)div1) * (f32)scale1 + g_slotBlendBias; // +0x90, +0x8C
    o->field_10 = t;
    o->field_00 = (scale1 >= div1) ? 0.0f : (1.0f - t); // +0x8C, +0x90
}
// 0x005DA7E0 - same as 0x005DA6F0 for camera slot 2 (record at +0x98).
// @lift 005DA7E0
// @this edx
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
void clNamCamSelectScene::BlendSlot2(f32 *out)
{
    if (count1)                          // +0x98 (gate of slot 2)
        return;
    BlendOut *o = (BlendOut *)out;
    o->field_08 = count2 * scale2;        // +0xB0, +0xA4
    o->field_04 = 0.0f;
    o->field_0c = 0.0f;
    f32 t = (1.0f / (f32)div2) * (f32)scale2 + g_slotBlendBias; // +0xA8, +0xA4
    o->field_10 = t;
    o->field_00 = (scale2 >= div2) ? 0.0f : (1.0f - t); // +0xA4, +0xA8
}
// 0x005DA860 - same as 0x005DA6F0 for camera slot 3 (record at +0xE8).
// @lift 005DA860
// @this edx
// @class clNamCamSelectScene
// @branches 2
// @indirect 0
void clNamCamSelectScene::BlendSlot3(f32 *out)
{
    if (gate3)                           // +0xE8
        return;
    BlendOut *o = (BlendOut *)out;
    o->field_08 = field_100 * scale3;     // +0x100, +0xF4
    o->field_04 = 0.0f;
    o->field_0c = 0.0f;
    f32 t = (1.0f / (f32)div3) * (f32)scale3 + g_slotBlendBias; // +0xF8, +0xF4
    o->field_10 = t;
    o->field_00 = (scale3 >= div3) ? 0.0f : (1.0f - t); // +0xF4, +0xF8
}
}
