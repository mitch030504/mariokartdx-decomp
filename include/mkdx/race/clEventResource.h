// ---------------------------------------------------------------------------
// clEventResource.h - event resource object (vtable 0x009D9564).
// cont-ai fragment: constructor and deleting destructor reconstructed.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

class clEventResource {
public:
    void Init();                                // 0x0069C730 (this in EAX)
    clEventResource *Destroy(bool deleteThis);  // 0x0069C760 (this in ECX, ret 4)

    void *vtable;                               // +0x0000
    void *field_04;                             // +0x0004
    void *field_08;                             // +0x0008
    void *field_0C;                             // +0x000C
    uint8_t pad_0010[0x4];                       // +0x0010
    uint8_t field_14;                           // +0x0014
    uint8_t pad_0015[0x3];                       // +0x0015
    void *field_18;                             // +0x0018
    void *field_1C;                             // +0x001C
    void *field_20;                             // +0x0020
    void *field_24;                             // +0x0024
    uint8_t pad_0028[0x4];                       // +0x0028
    void *field_2C;                             // +0x002C
    void *field_30;                             // +0x0030
    void *field_34;                             // +0x0034
    uint8_t field_38;                           // +0x0038
};

} // namespace mkdx
