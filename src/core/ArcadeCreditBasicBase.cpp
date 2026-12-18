// ArcadeCreditBasicBase.cpp - see include/mkdx/core/ArcadeCreditBasicBase.h.
#include "mkdx/core/ArcadeCreditBasicBase.h"
namespace mkdx {
// 0x00600310 - constructor: allocates and initialises the credit block.
// @lift 00600310
// @this esi
// @class ArcadeCreditBasicBase
// @branches 2
// @indirect 0
ArcadeCreditBasicBase::ArcadeCreditBasicBase()
{
    credits = nullptr;                      // +0x04
    ArcadeCreditData *data = (ArcadeCreditData *)OperatorNew(0x34); // 0x00830CA0
    if (data != nullptr) {
        data->flag00 = 0;
        data->field04 = 0;
        data->field08 = 0;
        data->field0C = 0;
        data->field10 = 1;
        data->flag14 = 0;
    } else {
        data = nullptr;
    }
    credits = data;
    InitCreditData((u32 *)&data->field1C);   // 0x00600AB0 (object in EDX)
    credits->flag14 = 0;                     // +0x14
    credits->flag00 = 0;                     // +0x00
    credits->field0C = 1;                    // +0x0C
    credits->field10 = 1;                    // +0x10
    credits->field04 = 0xFF;                 // +0x04
    // clamp +0x1C to at most 0xFF
    u32 clamp = 0xFF;
    if (credits->field1C <= 0xFF)
        clamp = credits->field1C;
    credits->field1C = clamp;
    credits->field08 = 0xFF;                 // +0x08
}
// 0x006003A0 - deleting destructor: frees the credit block, then the object.
// @lift 006003A0
// @this esi
// @class ArcadeCreditBasicBase
// @branches 1
// @indirect 2
// @extra 0x00 (the vtable stores are `[esi] = ...`)
// @extra 0x00 (the vtable stores are `[esi] = ...`, with no explicit +0 offset)
void *ArcadeCreditBasicBase::Release(bool deleteThis)
{
    --g_liveBlockCount;                     // 0x00EAF02C (as in the lift, before the free)
    g_free(credits);                        // [0x00943480], +0x04
    vtable = (void *)0x009B5488;
    vtable = (void *)0x009B546C;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00600AB0 - zeroes the fields +0x04..+0x1B of the 0x34-byte block and sets
// +0x00 to 1. The original zeroes one sub-range per loop; preserved.
// @lift 00600AB0
// @this edx   (the object is addressed through EDX, not ECX)
// @class ArcadeCreditData
// @branches 12
// @indirect 0
void InitCreditData(u32 *object)
{
    object[0] = 1;
    for (u32 *p = object + 3; p != object + 4; ++p)      // +0x0C..0x10
        *p = 0;
    for (u32 *p = object + 2; p != object + 3; ++p)      // +0x08..0x0C
        *p = 0;
    for (u32 *p = object + 1; p != object + 2; ++p)      // +0x04..0x08
        *p = 0;
    for (u32 *p = object + 4; p != object + 5; ++p)      // +0x10..0x14
        *p = 0;
    for (u32 *p = object + 5; p != object + 6; ++p)      // +0x14..0x18
        *p = 0;
    for (u32 *p = object + 6; p != object + 7; ++p)      // +0x18..0x1C
        *p = 0;
    for (u32 *p = object + 7; p != object + 8; ++p)      // +0x1C..0x20
        *p = 0;
}
}
