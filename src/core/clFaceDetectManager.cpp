// clFaceDetectManager.cpp - see include/mkdx/core/clFaceDetectManager.h.
#include "mkdx/core/clFaceDetectManager.h"
namespace mkdx {
// 0x0042D220 - fills the parameter block: two 0xF string capacities, two
// 0x190 and two 0x64 values, the 0x803803 mode pair, the window 0x50 x 0x15E
// and the 0x1F4 / 0x21 limits. Object in EAX.
// @lift 0042D220
// @this eax
// @class FaceDetectParams
// @branches 0
// @indirect 0
// @extra 0x00 (the first store is `[eax] = ...`, with no explicit +0 offset)
void FaceDetectParams::Init()
{
    field34 = 0xF;             // +0x34
    field38 = 0xF;             // +0x38
    field3C = 0xF;             // +0x3C
    field40 = 0x190;           // +0x40
    field44 = 0x190;           // +0x44
    field48 = 0x64;            // +0x48
    field4C = 0x64;            // +0x4C
    field00 = 4;               // +0x00
    field04 = 0;               // +0x04
    field08 = 0x50;            // +0x08
    field0C = 0x15E;           // +0x0C
    field1C = 0;               // +0x1C
    field20 = 0x21;            // +0x20
    field24 = 0;               // +0x24
    field28 = 0;               // +0x28
    field2C = 0;               // +0x2C
    field30 = 0x1F4;           // +0x30
    field10 = 0x803803;        // +0x10
    field14 = 0x803803;        // +0x14
    field18 = 0;               // +0x18
}
// 0x0042D360 - clears the block: five header dwords, +0x654, then the two
// 0x640-byte arrays at +0x14 and +0x658. Object in EAX.
// @lift 0042D360
// @this eax
// @class FaceDetectParams
// @branches 4
// @indirect 0
// @extra 0x00 (the first store is `[eax] = ...`, with no explicit +0 offset)
void FaceDetectParams::Clear()
{
    field00 = 0;               // +0x00
    field04 = 0;               // +0x04
    field08 = 0;               // +0x08
    field0C = 0;               // +0x0C
    field10 = 0;               // +0x10
    field654 = 0;              // +0x654
    for (u32 *p = (u32 *)((u8 *)this + 0x14);
         p != (u32 *)((u8 *)this + 0x654); p++)
        *p = 0;
    for (u32 *p = (u32 *)((u8 *)this + 0x658);
         p != (u32 *)((u8 *)this + 0xC98); p++)
        *p = 0;
}
// 0x0042FAF0 - releases the owned blocks of the parameter block: the +0x40
// sub-object (cleared by 0x0042FAB0 first), then the three pointer blocks at
// +0x30, +0x20 and +0x10, zeroing each 12-byte triple and finally +0x00..+0x08.
// Object in ESI.
// @lift 0042FAF0
// @this esi
// @class FaceDetectParams
// @branches 4
// @indirect 5
// @extra 0x00 0x40 (0x40 through EDI = ESI + 0x40; +0x00 stored without an explicit offset)
void FaceDetectParams::ReleaseOwned()
{
    void *sub = *(void **)((u8 *)this + 0x40);      // +0x40
    Sub42FAB0((u8 *)this + 0x40);                   // 0x0042FAB0
    --g_liveBlockCount;                            // 0x00EAF02C
    g_free(sub);                                   // 0x00943480

    if (field30 != 0) {
        --g_liveBlockCount;
        g_free((void *)field30);
    }
    field30 = 0;                                   // +0x30
    field34 = 0;                                   // +0x34
    field38 = 0;                                   // +0x38

    if (field20 != 0) {
        --g_liveBlockCount;
        g_free((void *)field20);
    }
    field20 = 0;                                   // +0x20
    field24 = 0;                                   // +0x24
    field28 = 0;                                   // +0x28

    if (field10 != 0) {
        --g_liveBlockCount;
        g_free((void *)field10);
    }
    field10 = 0;                                   // +0x10
    field14 = 0;                                   // +0x14
    field18 = 0;                                   // +0x18

    field00 = 0;                                   // +0x00
    field04 = 0;                                   // +0x04
    field08 = 0;                                   // +0x08
}
// 0x0042D3B0 - constructs the face-detect manager: installs the 0x009A0100
// vtable, clears the parameter block at +0x04 and initialises the one at
// +0xC9C, sets up the lock at +0xCF8 and the four 0x108-byte slots at +0xD3C,
// allocates the 0x488-byte work object and installs it at +0xD38 (releasing
// the previous one). Object arrives on the stack ([ebp+8]); returns it.
// @lift 0042D3B0
// @this edi   (edi = [ebp+8])
// @class clFaceDetectManager
// @branches 6
// @indirect 5
void clFaceDetectManager::Init()
{
    *(void **)this = (void *)0x009A0100;            // +0x00

    ((FaceDetectParams *)((u8 *)this + 4))->Clear();      // 0x0042D360
    FaceDetectParamsInit((FaceDetectParams *)((u8 *)this + 0xC9C));  // 0x0042D220

    fieldCF4 = nullptr;                            // +0xCF4
    LockInit((u8 *)this + 0xCF8);                   // 0x0084BCC0
    fieldD00 = 0;                                  // +0xD00
    fieldD04 = 0;                                  // +0xD04
    fieldD08 = 0;                                  // +0xD08
    fieldD0C = 0;                                  // +0xD0C
    fieldD10 = 0;                                  // +0xD10
    fieldD14 = 0;                                  // +0xD14
    fieldD16 = 0;                                  // +0xD16
    fieldD38 = nullptr;                            // +0xD38
    Memset((u8 *)this + 0xD3C, 0, 0x420);           // 0x008C6F7E

    for (int i = 3; i >= 0; i--) {
        Sub42D290((u8 *)this + 0xD3C + (3 - i) * 0x108);  // 0x0042D290
    }

    u8 *slot = (u8 *)this + 0xD40;
    u32 *count = (u32 *)((u8 *)this + 0xD28);
    for (int i = 4; i != 0; i--) {
        slot[-4] = 0;
        for (u32 *p = (u32 *)slot; p <= (u32 *)(slot + 0x30); p++)
            *p = 0;
        count[-4] = 0;                             // +0xD18
        count[0] = 0;                              // +0xD28
        count++;
        slot += 0x108;
    }

    ++g_liveBlockCount;                            // 0x00EAF02C
    void *work = g_malloc(0x488);                   // 0x00943374
    if (work == nullptr) {
        // allocation-failure path: opaque logging facility through the IAT
        // slots at 0x0094365C, 0x009434CC and 0x00943658
        (*(void (**)(void *, void *))0x0094365C)(nullptr, nullptr);
        (*(void (**)(const void *, const void *, u32, void *))0x009434CC)(
            (const void *)0x00EAB8A0, (const void *)0x00A10178, 0x488,
            (void *)(uintptr_t)g_liveBlockCount);
        (*(void (**)(void *, const void *, u32, const void *))0x00943658)(
            nullptr, (const void *)0x00A10168, 0x51000,
            (const void *)0x00EAB8A0);
    }

    void *created = nullptr;
    if (work != nullptr)
        created = Sub42D5B0(work);                  // 0x0042D5B0

    if (created != fieldD38) {                      // +0xD38
        void *old = fieldD38;
        if (old != nullptr) {
            ((FaceDetectParams *)old)->ReleaseOwned();   // 0x0042FAF0
            --g_liveBlockCount;
            g_free(old);
        }
        fieldD38 = created;                        // +0xD38
    }

    void *installed = fieldD38;                     // +0xD38
    *(float *)((u8 *)installed + 0x50) = 1.0f;
    *(float *)((u8 *)fieldD38 + 0x54) = g_faceDefault128;  // 0x00A17D88
}
}
