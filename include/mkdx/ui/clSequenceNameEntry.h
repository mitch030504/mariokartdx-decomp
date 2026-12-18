// ---------------------------------------------------------------------------
// clSequenceNameEntry.h - name entry sequence (vtable 0x009F5AB4)
//
// The symbol map labels 0x00766B60 dtor and 0x00766BE0 dtor_delete; the lift
// shows a destructor body and an Init (it allocates the +0x28 object).
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clSequenceBase.h"

namespace mkdx {

class clSequenceNameEntry : public clSequenceBase {
public:
    clSequenceNameEntry();             // ctor outside this chunk (vtable 0x009F5AB4)
    clSequenceNameEntry *Release(bool deleteThis); // 0x00766B60
    void Init();                       // 0x00766BE0
    void Update(float dt) override;    // 0x00766C90 (slot 3)
};

} // namespace mkdx
