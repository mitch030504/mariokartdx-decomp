// ---------------------------------------------------------------------------
// clRecordRankManager.h - record/rank manager (vtable 0x009F4278).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clRecordRankManager {
public:
    void *Release(bool deleteThis);     // 0x0074BA20

    void *vtable;                       // +0x00
    u8 records[0x10 * 0xA];             // +0x04  10 elements, destroyed by 0x00625D90
};

void RecordElementDtor(void *element);                                      // 0x00625D90

} // namespace mkdx
