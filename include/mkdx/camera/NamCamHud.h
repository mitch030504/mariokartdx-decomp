// ---------------------------------------------------------------------------
// NamCamHud.h - the HUD host object the namcam effects talk to.
//
// Every namcam action keeps a pointer to the HUD host at +0x10 and drives its
// sub-object at +0x58 through a small virtual interface (parameter writes at
// slot 5, status polls at slot 8). The host object itself is only partially
// modelled: the two members this family dereferences are the flag byte at
// +0x74 and the sub-object at +0x58.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class NamCamHudSub58 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void SetParameter(u32 key, s32 value);   // slot 5 (vtable +0x14)
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetStatus(u32 key);                   // slot 8 (vtable +0x20)
};

// Out-of-batch draw helpers used by the namcam HUD objects. Roles LIKELY:
// append one draw record for an object; the vtable id is an opaque key.
void SubmitHudEffect(int mode, void *node);             // 0x00885CC0
void AppendDrawRecordA(void *vtableId);                 // 0x00403340
void AppendDrawRecordB(void *vtableId, void *object);   // 0x004032E0
void AppendDrawRecordC(void *object, void *vtableId);   // 0x00886730

struct NamCamHudHost {
    u8 pad00[0x58];                         // +0x00..0x58
    NamCamHudSub58 sub58;                   // +0x58
    u8 pad5C[0x18];                         // +0x5C..0x74
    u8 flag74;                              // +0x74 (activation gate)
};

} // namespace mkdx
