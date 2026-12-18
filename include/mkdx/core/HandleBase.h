// ---------------------------------------------------------------------------
// HandleBase.h - handle base with an embedded name string.
// Vtables: 0x00A16914 (HandleBase), 0x00A169A0 / 0x00A169AC (variants).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

struct GuestString {
    union Storage {
        char sso[0x10];
        char *heap;
    } data;                             // +0x00
    u32 size;                           // +0x10
    u32 capacity;                       // +0x14
};

class HandleBase {
public:
    HandleBase(const char *name);        // 0x005EA270 (this in [ebp+8], name in EDI)
    void *Release(bool deleteThis);      // 0x008A54F0
    HandleBase(const char *name, int);    // 0x005F4C80
    void *ReleaseAlt(bool deleteThis);   // 0x008A7100
    void *ReleaseVariant(bool deleteThis); // 0x008A7140
    void InitVtableA();                 // 0x008A5520
    void InitVtableB();                 // 0x008A7130

    void *vtable;                       // +0x00
    void *field04;                      // +0x04
    void *field08;                      // +0x08
    void *field0C;                      // +0x0C
    u8 flag14;                          // +0x14
    u8 pad15[3];
    void *field18;                      // +0x18
    void *field1C;                      // +0x1C
    void *field20;                      // +0x20
    void *field24;                      // +0x24
    void *field2C;                      // +0x2C
    GuestString name30;                 // +0x30
    void *field4C;                      // +0x4C
    u8 pad50[0x124];
    void *field174;                     // +0x174
    GuestString name178;                // +0x178
    GuestString name194;                // +0x194
    u32 field1A4;                       // +0x1A4
    u32 field1A8;                       // +0x1A8
};

} // namespace mkdx
