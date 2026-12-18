// clHitObjectBase.cpp - see include/mkdx/core/clHitObjectBase.h.
#include "mkdx/core/clHitObjectBase.h"
namespace mkdx {
// 0x0064B2E0 - resets every float member to 0.0f and runs the sub-init.
// @lift 0064B2E0
// @this esi
// @class clHitObjectBase
// @branches 0
// @indirect 0
// @extra 0x04,0x08,0x0C,0x10,0x14,0x18,0x1C,0x20,0x24,0x34,0x38,0x3C,0x40,0x44,0x48,0x4C,0x50,0x54,0x58,0x5C,0x60,0x64,0x68,0x6C,0x70,0x74,0x78,0x7C,0x80,0x84,0x88,0x8C,0x90,0x94 (float stores; the checker counts integer accesses only)
clHitObjectBase *clHitObjectBase::Reset()
{
    v04 = 0.0f;  v08 = 0.0f;  v0C = 0.0f;
    v10 = 0.0f;  v14 = 0.0f;  v18 = 0.0f;
    v1C = 0.0f;  v20 = 0.0f;  v24 = 0.0f;
    v34 = 0.0f;  v38 = 0.0f;  v3C = 0.0f;
    v40 = 0.0f;  v44 = 0.0f;  v48 = 0.0f;
    v4C = 0.0f;  v50 = 0.0f;  v54 = 0.0f;
    v58 = 0.0f;  v5C = 0.0f;  v60 = 0.0f;
    v64 = 0.0f;  v68 = 0.0f;  v6C = 0.0f;
    v70 = 0.0f;  v74 = 0.0f;  v78 = 0.0f;
    v7C = 0.0f;  v80 = 0.0f;  v84 = 0.0f;
    v88 = 0.0f;  v8C = 0.0f;  v90 = 0.0f;
    v94 = 0.0f;
    HitObjectInit();                    // 0x0064B430
    return this;
}
// 0x00859250 - vtable install (this in ECX).
// @lift 00859250
// @this ecx
// @class clHitObjectBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`)
void clHitObjectBaseSetVtable(clHitObjectBase *self)
{
    self->vtable = (void *)0x00A11930;
}
// 0x00859260 - forwards to the reset helper; ret 0xC.
// @lift 00859260
// @this none   (the object is [ebp+8])
// @class clHitObjectBase
// @branches 0
// @indirect 0
clHitObjectBase *clHitObjectBaseSubInit(clHitObjectBase *self)
{
    self->Reset();                      // 0x0064B2E0
    return self;
}
// 0x00859280 - forwards to the reset helper; ret 0x10.
// @lift 00859280
// @this none   (the object is [ebp+8])
// @class clHitObjectBase
// @branches 0
// @indirect 0
clHitObjectBase *clHitObjectBaseSubInit2(clHitObjectBase *self)
{
    self->Reset();                      // 0x0064B2E0
    return self;
}
// 0x008592A0 - MSVC scalar deleting destructor.
// @lift 008592A0
// @this esi   (esi = ecx at entry)
// @class clHitObjectBase
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable store is `[esi] = ...`)
void *clHitObjectBase::Release(bool deleteThis)
{
    this->~clHitObjectBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
}
