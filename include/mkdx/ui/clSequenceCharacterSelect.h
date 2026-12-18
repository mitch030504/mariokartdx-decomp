// ---------------------------------------------------------------------------
// clSequenceCharacterSelect.h - character select sequence
// (group clSequenceCharacterSelect)
//
// clSequenceBase subclass, RTTI vtable 0x009F4E50. This header covers the
// three bodies of this chunk that do not depend on the still-unnamed
// 0xB48-byte UI object (the comparator, the deleting destructor and the
// destructor body); the other three are recorded in REPORT.md.
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"
#include "seh_model.h"

namespace mkdx {

int CompareGuestStrings(void *a, void *b);  // 0x00607600 (EAX = a, EDX = b)

class clSequenceCharacterSelect : public clSequenceMenuNetBase {
public:
    void Release(bool deleting);       // 0x0075EE70 (slot 0)
    ~clSequenceCharacterSelect();      // 0x0075EEA0

    void *field30;                     // +0x30
};
int fn_00429D30(const char *a, const char *b, uint32_t length);  // 0x00429D30
void FreeMemory(void *block);          // [0x00943480]

} // namespace mkdx
