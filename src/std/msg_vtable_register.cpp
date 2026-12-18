// ---------------------------------------------------------------------------
// msg_vtable_register.cpp - one template, 9 instantiations: register four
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
// Name-buffer offset 0x14.
// @lift 007FC5C0
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FC5C0(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x14); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x104.
// @lift 007FDB50
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FDB50(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x104); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x12C.
// @lift 007FDC50
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FDC50(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x12C); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x140.
// @lift 007FDCF0
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FDCF0(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x140); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x1A4.
// @lift 007FE020
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FE020(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x1A4); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x1CC.
// @lift 007FE190
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FE190(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x1CC); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x1E0.
// @lift 007FE230
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FE230(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x1E0); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x2BC.
// @lift 007FE9B0
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FE9B0(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x2BC); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
// Name-buffer offset 0x2D0.
// @lift 007FEB50
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 4
void msg_register_entries_007FEB50(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->target);       // [self+0xC04]
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->nameOwner); // [target+0x4C]
    record20_rgba_append(&g_msgNameBuffer_9FA928, nameOwner->nameBuffer + 0x2D0); // 0x004032E0

    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->sinkOwner) + 0x58);           // [target+0x44] holds the vtable pointer at +0x58
    sink->register_entry(0x87058538u, 1);                          // slot 5, vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
    sink->register_entry(0x55434B18u, 1);
    sink->register_entry(0x1AF1BA9Du, 1);
}
    }
}
