// ---------------------------------------------------------------------------
// msg_batch4.cpp - fourth batch of small msg helpers of the B04-std
// continuation (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "msg_misc4.h"
#include "msg_misc2.h"
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Operator-new alias: allocate 0x14 bytes, zero the header fields and store
// the block in the caller's slot; returns the slot.
// @lift 005E3CF0
// @this eax   (the allocated block)
// @class Alloc14
// @extra 0x0   (first word at offset 0 has no displacement in the lift)
// @branches 1
// @indirect 0
void **operator_new_alias(void **slot)
{
    Alloc14 *block = static_cast<Alloc14 *>(operator_new(0x14));   // 0x00830CA0
    if (block) {
        block->_W0 = 0;                    // +0x00
        block->_W4 = 0;                    // +0x04
        block->_W8 = 0;                    // +0x08
        block->_B10 = 0;                   // +0x10
        *slot = block;
    } else {
        *slot = 0;
    }
    return slot;
}
// ---------------------------------------------------------------------------
// Kart size parameter block: zero 0x3B0 bytes, initialise the slots at +0x10,
// then copy the 0x10-byte header from the parameter globals.
// @lift 007254B0
// @this esi
// @class KartParam
// @extra 0x0   (first word at offset 0 has no displacement in the lift)
// @branches 0
// @indirect 0
KartParam *kart_size_init(KartParam *self)
{
    crt_memset(self, 0, 0x3B0);             // 0x008C6F7E
    crt_init_slots(static_cast<char *>(static_cast<void *>(self)) + 0x10, 0x20, 0x1D,
                   reinterpret_cast<void *>(0x00725500),
                   reinterpret_cast<void *>(0x00725520));           // 0x008C6920
    self->_W0 = g_kartParam0;              // +0x00
    self->_W4 = g_kartParam1;              // +0x04
    self->_W8 = g_kartParam2;              // +0x08
    self->_W12 = g_kartParam3;             // +0x0C
    return self;
}
// ---------------------------------------------------------------------------
// Two chained virtual checks on the stored object; true when both pass (or
// when there is no object).
// @lift 007C8AE0
// @this esi
// @class ObjectPtr
// @extra 0x0   (pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 2
bool object_check(ObjectPtr *self)
{
    if (self->_Field0) {
        void *object = *reinterpret_cast<void **>(self->_Field0);
        int (*check20)(void *) = *reinterpret_cast<int (**)(void *)>(
            static_cast<char *>(object) + 0x20);
        if (!check20(object))
            return false;
    }
    if (self->_Field0) {
        void *object = *reinterpret_cast<void **>(self->_Field0);
        int (*check1C)(void *) = *reinterpret_cast<int (**)(void *)>(
            static_cast<char *>(object) + 0x1C);
        if (!check1C(object))
            return false;
    }
    return true;
}
// ---------------------------------------------------------------------------
// Second error report path: run the argument helper, then the guarded three
// dispatches on the global message sub-object.
// @lift 00608A40
// @this esi   (the global sub-object)
// @class MsgSubObject
// @branches 1
// @indirect 0
void msg_error2(void *arg)
{
    void *object = *reinterpret_cast<void **>(arg);
    helper_609510(object);                 // 0x00609510 (argument in edi)
    MsgSubObject *self = static_cast<MsgSubObject *>(g_msgSubOwner);   // 0x00EAEEC0
    if (self->_Flag)                       // +0x78
        return;
    self->_Flag = 1;                       // +0x78
    name_object_assign(reinterpret_cast<void *>(0x009B2A40), self);   // 0x00402F90
    format_dispatch(self->_FieldA0, reinterpret_cast<void *>(0x009BACD8));   // +0xA0; 0x004B8AB0
    msg_output(self->_Field90, reinterpret_cast<void *>(0x009B5754), -1);    // +0x90; 0x004B9EB0
}
// ---------------------------------------------------------------------------
// Search the small index space 0..0x1D for the given value and report it;
// returns 0 when not found.
// @lift 006811C0
// @branches 5
// @indirect 1
void *msg_data(std::uint32_t value)
{
    std::uint32_t index = 0;
    for (;;) {
        bool found = value == index && index >= 1;
        if (!found) {
            // advance
        } else if (index < 0x1E) {
            break;
        }
        ++index;
        if (static_cast<std::int32_t>(index) < 0x1E)
            continue;
        return 0;
    }
    if (index == 0x1F)
        return 0;
    g_msgReporter(reinterpret_cast<void *>(0x00EC5150),
                  reinterpret_cast<void *>(0x009CD298),
                  reinterpret_cast<void *>(0x009CD290), index);   // [0x009434CC]
    return reinterpret_cast<void *>(0x00EC5150);
}
// ---------------------------------------------------------------------------
// Menu helper: dispatch on the state word at +0x14 through the sub-table at
// table+0x58, with one of two global slots.
// @lift 007A6900
// @this ecx
// @class MenuObject
// @extra 0x0   (table pointer at offset 0 has no displacement in the lift)
// @branches 2
// @indirect 2
void menu_helper(MenuObject *self, std::uint32_t arg)
{
    void *table = self->_Table;            // +0x00
    std::uint32_t state = self->_State;    // +0x14
    if (state == 0) {
        void *sub = *reinterpret_cast<void **>(static_cast<char *>(table) + 0x58);
        void (*fn)(void *, std::uint32_t) = *reinterpret_cast<void (**)(void *, std::uint32_t)>(
            static_cast<char *>(sub) + 0x14);
        fn(g_menuSlotA, arg);             // 0x00A9C724
    } else if (state == 1) {
        void *sub = *reinterpret_cast<void **>(static_cast<char *>(table) + 0x58);
        void (*fn)(void *, std::uint32_t) = *reinterpret_cast<void (**)(void *, std::uint32_t)>(
            static_cast<char *>(sub) + 0x14);
        fn(g_menuSlotB, arg);             // 0x00A9C730
    }
}
    }
}
