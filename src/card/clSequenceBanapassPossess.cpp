// ---------------------------------------------------------------------------
// clSequenceBanapassPossess.cpp - see clSequenceBanapassPossess.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSequenceBanapassPossess.h"
#include <string.h>
// 0x0075A830 - constructor: init the sequence base with its vtable, clear the
// state fields and install the derived vtable. The object arrives in EAX.
// @lift 0075A830
// @this esi   (esi = eax at entry: the object is passed in EAX)
// @class clSequenceBanapassPossess
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
clSequenceBanapassPossess::clSequenceBanapassPossess()
{
    ConstructSequenceBase(this, 0x009F4B14); // 0x00765A20, vtable in EAX
    field_34 = 0;
    field_38 = 0;
    field_3C = 0;
    field_40 = 0;
    field_44 = 0;
    field_C0 = 0;
    field_C4 = 0;
    vtable = 0x009F4CE0;
    field_30 = 1;
}
// 0x0075A870 - MSVC scalar deleting destructor: destroy, then free when the
// low bit of the argument is set.
// @lift 0075A870
// @this esi   (esi = ecx at entry)
// @class clSequenceBanapassPossess
// @branches 1
// @indirect 1
void *clSequenceBanapassPossess::Release(bool deleteThis)
{
    this->~clSequenceBanapassPossess(); // 0x0075A8A0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x0075ABE0 - vtable slot 2: clear the cabinet flags, reset the card task
// manager block and save the bookkeeping record.
// @lift 0075ABE0
// @this none
// @class clSequenceBanapassPossess
// @branches 1
// @indirect 0
void clSequenceBanapassPossess::ResetState()
{
    uint8_t *taskManager = g_cardTaskManager;

    g_arcadeSys[0x165] = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x16C) = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x168) = 0;

    if (*reinterpret_cast<int32_t *>(taskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(taskManager + 0xF0) = 0xA;

    memset(taskManager + 0x20, 0, 0xD0); // 0x008C6F7E

    uint8_t *bookkeeping = *reinterpret_cast<uint8_t **>(g_arcadeSys + 0x190);
    SaveBookkeeping(bookkeeping + 0x38); // 0x005FD3A0
}
// 0x0075AC40 - vtable slot 3: when the animation reports done, append the card
// message, dispatch the per-state handler and append the step label.
// @lift 0075AC40
// @this esi   (esi = ecx at entry)
// @class clSequenceBanapassPossess
// @branches 1
// @indirect 2
void clSequenceBanapassPossess::AppendLabels()
{
    uint32_t anim = field_C0;
    void **animVtable = *reinterpret_cast<void ***>(anim);
    if (((bool (*)(uint32_t)) animVtable[0x2C / 4])(anim)) {
        ScreenLabelAppend(0x14, 0x64, g_cardMessage);          // 0x00854E70
        g_handlerTable[field_C4](this);                         // 0x00A7A388
        ScreenLabelAppend(0x14, 0x1F4, g_stepFormat, field_C4); // 0x00854E70
    }
}
// 0x0075A8A0 - destructor body: release the animation object, reset the card
// task manager block, release the menu-net list and the owned heap block,
// then run the sequence-base destructor vtables.
// @lift 0075A8A0
// @this esi   (esi = ecx at entry)
// @class clSequenceBanapassPossess
// @branches 4
// @indirect 2   (the animation slot-0 call and the free-function pointer)
// @extra 0x00 (the vtable stores are `[esi] = ...`, no explicit +0 offset)
clSequenceBanapassPossess::~clSequenceBanapassPossess()
{
    vtable = 0x009F4CE0;

    if (field_C0 != 0) {
        void **animVtable = *reinterpret_cast<void ***>(field_C0);
        ((void (*)(uint32_t, int)) animVtable[0])(field_C0, 1);
        field_C0 = 0;
    }

    uint8_t *taskManager = g_cardTaskManager;
    if (*reinterpret_cast<int32_t *>(taskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(taskManager + 0xF0) = 0xA;
    memset(taskManager + 0x20, 0, 0xD0); // 0x008C6F7E

    vtable = 0x009F5948;
    if (menu_net_state != 0) {
        DestroyMenuList(reinterpret_cast<void *>(menu_net_state)); // 0x00765BA0
        menu_net_state = 0;
    }
    if (net_state_flags != 0) {
        --g_liveBlockCount;
        g_ownedObject = 0;
        g_free(reinterpret_cast<void *>(net_state_flags));
        net_state_flags = 0;
    }
    vtable = 0x009F4D2C;
}
