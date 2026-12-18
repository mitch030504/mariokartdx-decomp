// ---------------------------------------------------------------------------
// clCamera.cpp - short members of the camera object group.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clCamera.h"
namespace mkdx {
// 0x008F1BF4 - import thunk: tail-jump through the function pointer at
// 0x00943420 (no frame, no arguments of its own).
// @lift 008F1BF4
// @branches 0
// @indirect 0
void Thunk_008F1BF4()
{
    g_citanThunk();                       // [0x00943420]
}
// 0x00849300 - copy 14 dwords (0x38 bytes) from ECX to EAX; both pointers are
// plain registers, so no field annotation applies.
// @lift 00849300
// @branches 0
// @indirect 0
void CopyRecord38(void *dst, const void *src)
{
    u32 *d = (u32 *)dst;
    const u32 *s = (const u32 *)src;
    for (int i = 0; i < 0x0E; ++i)
        d[i] = s[i];
}
// 0x008696C0 - for the current camera-list index, when the entry exists and
// its +0x50/+0x68 floats match this object's, mark the entry at +0x240 and
// hand it to 0x00410580 (tail call).
// @lift 008696C0
// @this ecx
// @class clCamera
// @branches 5
// @indirect 0
void clCamera::UpdateList()
{
    s32 index = *(s32 *)0x00A5C818;        // camera list index (not declared)
    void *listRoot = *(void **)0x00EAF4C0; // camera list singleton (not declared)
    if (index < 0)
        return;
    s32 count = (*(s32 *)((char *)listRoot + 0x104) - *(s32 *)((char *)listRoot + 0x100)) >> 2;
    if (index >= count)
        return;
    void **entry = *(void ***)((char *)listRoot + 0x100) + index;
    if (!*entry)
        return;
    void *object = *entry;
    if ((*(f32 *)((char *)object + 0x50) == field_50) &&       // +0x0050
        (*(f32 *)((char *)object + 0x68) == field_68)) {       // +0x0068
        *(u8 *)((char *)object + 0x240) = 1;
    }
    Sub_00410580(object);                 // 0x00410580 (tail call)
}
// 0x00871900 - resolve a media type: probe the four 0x14-byte entries of the
// table at 0xA9FA78 through 0x00872150; on a hit store the matched id at
// +0x194 and return 0, otherwise store 0 and return 0xC00D36B4.
// @lift 00871900
// @this eax
// @class MediaTypeObject
// @branches 2
// @indirect 0
u32 ResolveMediaType(MediaTypeObject *object, u32 id)
{
    object->field_194 = 0;                // +0x194
    u32 offset = 0;
    for (int i = 0; i < 4; ++i) {          // 0x50 / 0x14
        u32 hit = Sub_00872150((const void *)(0x00A9FA78 + offset), id); // 0x00872150
        if (hit) {
            object->field_194 = *(u32 *)(0x00A9FA88 + i * 0x14); // +0x194
            return 0;
        }
        offset += 0x14;
    }
    return 0xC00D36B4;                    // "no media type" HRESULT
}
// 0x007C2000 - classify a 16-bit media id: 1 for the table at 0x98D4D8..594,
// 2 for the 0x14-entry table at 0x98D1C8, 3 for 0x98CF48..0x98D1C4, 4 when
// 0x007C1FE0 accepts it, else 0 (id non-zero) or -1 (id zero).
// @lift 007C2000
// @branches 8
// @indirect 0
int MediaTypeIndex(u16 id)
{
    for (const u16 *p = (const u16 *)0x0098D4D8; p < (const u16 *)0x0098D594; ++p)
        if (*p == id)
            return 1;
    for (int i = 0; i < 0x14; ++i)
        if (*(const u16 *)(0x0098D1C8 + i * 2) == id)
            return 2;
    const u16 *p = (const u16 *)0x0098CF48;
    for (; p < (const u16 *)0x0098D1C4; ++p)
        if (*p == id)
            return 3;
    if (Sub_007C1FE0((void *)p))          // 0x007C1FE0
        return 4;
    return id ? 0 : -1;
}
}
