// ---------------------------------------------------------------------------
// costume.cpp - group costume (2 functions: 006F3BA0, 006F3C10)
// ---------------------------------------------------------------------------
#include "costume.h"
namespace mkdx {
// 0x007865E0 - maps a costume id to a table row index.
int32_t CostumeRowIndex(int index);   // 0x007865E0
// The four sub-objects answer one readiness query each through slot 1.
static bool SubReady(void *object)   // [object->vtable[1]](object) != 0
{
    void **vtable = *static_cast<void ***>(object);
    typedef int (*Fn)(void *);
    return reinterpret_cast<Fn>(vtable[1])(object) != 0;
}
// 0x006F3BA0 - returns a 0x14-byte table record for a costume id, or 0 when
// the table is not ready. ABI: this in ESI, index on the stack (ret 4).
// @lift 006F3BA0
// @this esi
// @class CostumeParamTable
// @branches 5
// @indirect 4
int32_t CostumeParamTable::Lookup(int index) const
{
    if (readyFlag == 0)                       // +0x20
        return 0;
    if (!SubReady(sub00) || !SubReady(sub08) || !SubReady(sub10) || !SubReady(sub18))
        return 0;
    int32_t row = CostumeRowIndex(index);     // 0x007865E0
    int32_t base = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(sub00) + 0x40);
    return base + row * 0x14;                 // lea eax, [eax + edx*4], edx = row*5
}
// 0x006F3C10 - same checks, but the table comes from sub08 and the row index
// is the argument itself (no mapping call). ABI: this in ESI, index in EDI.
// @lift 006F3C10
// @this esi
// @class CostumeParamTable
// @branches 5
// @indirect 4
int32_t CostumeParamTable::LookupAt(int index) const
{
    if (readyFlag == 0)                       // +0x20
        return 0;
    if (!SubReady(sub00) || !SubReady(sub08) || !SubReady(sub10) || !SubReady(sub18))
        return 0;
    int32_t base = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(sub08) + 0x40);
    return base + index * 0x14;
}
}
