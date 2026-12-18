// ---------------------------------------------------------------------------
// msg_vtable_register.cpp - one template, 4 more instantiations (7 registrations): register four
// hashed entries with an embedded interface after appending a name record
// (MK_AGP3_FINAL.exe v1.18.16).
//
// Shape (verified identical across all 9 by normalized lift diff; the only
// per-member operand is the name-buffer offset):
//   target = this->fC04;
//   record20_rgba_append(&g_9FA928, target->f4C->f40 + OFFSET);
//   sink = (RegisterSink *)(target->f44 + 0x58);
//   sink->slot5(0x87058538, 1); sink->slot5(0x4E81DD6D, 0);
//   sink->slot5(0x55434B18, 1); sink->slot5(0x1AF1BA9D, 1);
//
// The four constants are hashed keys; their preimages are not established.
// ---------------------------------------------------------------------------
#include "msg_vtable_register.h"
namespace mkdx {
    namespace stdx {
// Name-buffer offset 0x8C; 7 registrations.
// @lift 007FD300
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 7
void msg_register_entries_007FD300(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x8C); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x4339F01Bu, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0xAB2F97A5u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x3CF36FA3u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x55434B18u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x1AF1BA9Du, 1);                          // slot 5, vtable byte +0x14
}
// Name-buffer offset 0x154; 7 registrations.
// @lift 007FDD90
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 7
void msg_register_entries_007FDD90(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x154); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x4339F01Bu, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0xAB2F97A5u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x3CF36FA3u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0xA2367105u, 3);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x1AF1BA9Du, 0);                          // slot 5, vtable byte +0x14
}
// Name-buffer offset 0x17C; 7 registrations.
// @lift 007FDF30
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 7
void msg_register_entries_007FDF30(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x17C); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x4339F01Bu, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0xAB2F97A5u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x3CF36FA3u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x55434B18u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x1AF1BA9Du, 1);                          // slot 5, vtable byte +0x14
}
// Name-buffer offset 0x208; 7 registrations.
// @lift 007FE400
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 7
void msg_register_entries_007FE400(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x208); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x4339F01Bu, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0xAB2F97A5u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x3CF36FA3u, 0);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x55434B18u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x1AF1BA9Du, 1);                          // slot 5, vtable byte +0x14
}
    }
}
