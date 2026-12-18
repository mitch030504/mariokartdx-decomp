// ---------------------------------------------------------------------------
// alias_of_CHandle.h - six wrappers that forward to 0x004B75D0 when the
// global at [0x00EC2A34] is alive.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

extern void *g_netGlobalA;              // 0x00EC2A34
extern void *g_netGlobalB;             // 0x00EAEE70

// Shared body of the wrappers: (self, arg) forwarded to 0x004B75D0 when the
// global is non-null.
void ForwardToSub4B75D0(void *arg0, void *arg1);   // 0x004B75D0

void AliasCHandleCallA(void *self, void *arg);      // 0x0076A3F0
class AliasCHandleObject {
public:
    void CallB();                                   // 0x007824C0 (object in ESI)
    u8 pad00[0x64];
    void *entry64;                                  // +0x64
    u8 pad68[0x24];
    u32 field8C;                                    // +0x8C
};
void AliasCHandleCallC();                           // 0x00800BE0
void AliasCHandleCallD();                           // 0x00800C10
void AliasCHandleCallE();                           // 0x00800C40
void AliasCHandleCallF();                           // 0x00800C70

} // namespace mkdx
