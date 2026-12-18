#pragma once
// ---------------------------------------------------------------------------
// msg_vtable_register.h - the vtable-registration family of the B04-std msg
// slice (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// The object the family is called on (thiscall, `this` moved to esi).
class MsgState {
public:
    char reserved_0[0xC04];
    void *target;                                  // +0xC04
};
// [MsgState+0xC04]: the name owner and the interface owner.
struct MsgTarget {
    char reserved_0[0x44];
    void *sinkOwner;                               // +0x44
    void *nameOwner;                               // +0x4C
};
struct MsgNameOwner {
    char reserved_0[0x40];
    char *nameBuffer;                              // +0x40
};
struct MsgSinkOwner {
    char reserved_0[0x58];
    void *sinkVptr;                                // +0x58  vtable pointer of the embedded interface
};
// The interface whose vtable slot 5 (byte +0x14) takes one registration.
class RegisterSink {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void register_entry(unsigned hash, int enable);
};
// 0x004032E0 - appends the formatted record to the source pointer.
void record20_rgba_append(void *destination, const void *source);
extern void *g_msgNameBuffer_9FA928;               // 0x009FA928
void msg_register_entries_007FC5C0(MsgState *self);
void msg_register_entries_007FDB50(MsgState *self);
void msg_register_entries_007FDC50(MsgState *self);
void msg_register_entries_007FDCF0(MsgState *self);
void msg_register_entries_007FE020(MsgState *self);
void msg_register_entries_007FE190(MsgState *self);
void msg_register_entries_007FE230(MsgState *self);
void msg_register_entries_007FE9B0(MsgState *self);
void msg_register_entries_007FEB50(MsgState *self);
void msg_register_entries_007FD300(MsgState *self);
void msg_register_entries_007FDD90(MsgState *self);
void msg_register_entries_007FDF30(MsgState *self);
void msg_register_entries_007FE400(MsgState *self);
    }
}
