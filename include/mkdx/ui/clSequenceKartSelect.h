// ---------------------------------------------------------------------------
// clSequenceKartSelect.h - kart-select sequence (vtable 0x009F56C4)
//
// The symbol map labels 0x00763BD0 dtor, 0x00763C00 vtable_init,
// 0x00763CA0 dtor_delete and 0x00763D70 vslot2. The lift shows a deleting
// destructor, its body, an Init (it allocates 0x908 bytes into +0x30) and a
// slot-2 teardown.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clSequenceBase.h"

namespace mkdx {

class clSequenceKartSelect : public clSequenceBase {
public:
    clSequenceKartSelect();            // ctor outside this chunk (vtable 0x009F56C4)
    clSequenceKartSelect *Release(bool deleteThis); // 0x00763BD0 (slot 0)
    ~clSequenceKartSelect();           // 0x00763C00 (destructor body)
    void Init();                       // 0x00763CA0
    void Leave();                      // 0x00763D70 (slot 2)

    void *field2C;                     // +0x2C
    void *field30;                     // +0x30
};

// Out-of-chunk helpers.
void *ConstructKartSelectObject(void *memory);   // 0x007E4DF0
void Call00871E60(void *object);                  // 0x00871E60
void ReleaseSequenceNetSlots(void *slots);        // 0x00765BA0

// Imported dispatchers (IAT addresses).
void ReleaseCFCHandle(void *handle, int32_t value); // [0x009431C0]
void CallIat00943180(void *arg);
void CallIat00943170(void *arg);
void CallIat0094316C(void *arg);

} // namespace mkdx
