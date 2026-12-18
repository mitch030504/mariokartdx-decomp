// ---------------------------------------------------------------------------
// clSequenceBanapassBuy.cpp - see clSequenceBanapassBuy.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSequenceBanapassBuy.h"
// 0x00758980 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00758980
// @this esi   (esi = ecx at entry)
// @class clSequenceBanapassBuy
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable stores are `[esi] = ...`, no explicit +0 offset)
void *clSequenceBanapassBuy::Release(bool deleteThis)
{
    vtable = 0x009F4AF4;
    if (check_scene_34 != 0) {
        void **sceneVtable = *reinterpret_cast<void ***>(check_scene_34);
        ((void (*)(void *, int)) sceneVtable[0])(
            reinterpret_cast<void *>(check_scene_34), 1);
        check_scene_34 = 0;
    }
    vtable = 0x009F4D2C;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00758B10 - clear the cabinet card state, then dump the bookkeeping body.
// @lift 00758B10
// @this none
// @branches 1
// @indirect 0
void clSequenceBanapassBuy::SaveCardState()
{
    g_arcadeSys[0x165] = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x16C) = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x168) = 0;

    if (*reinterpret_cast<int32_t *>(g_cardTaskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(g_cardTaskManager + 0xF0) = 0xA;

    uint8_t *testmode = *reinterpret_cast<uint8_t **>(g_arcadeSys + 0x190);
    SaveBookkeeping(testmode + 0x38);        // 0x005FD3A0
}
// 0x00758B60 - vtable slot 3: while the check scene reports active, add the
// two caption lines for the current state and advance the frame counter.
// @lift 00758B60
// @this edi   (edi = ecx at entry)
// @class clSequenceBanapassBuy
// @branches 1
// @indirect 2
void clSequenceBanapassBuy::UpdateMenu()
{
    if (!((bool (*)(void *)) (*reinterpret_cast<void ***>(check_scene_34))[0x2C / 4])(
            reinterpret_cast<void *>(check_scene_34)))
        return;

    char text[0x104];

    // Dead load kept from the lift (0x00EAF4A4, role not established).
    uint32_t unused = *reinterpret_cast<uint32_t *>(0x00EAF4A4);
    (void) unused;

    FormatString(text, reinterpret_cast<const char *>(0x009B0F98),
                 reinterpret_cast<const char *>(0x009F4AD8));
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);   // ECX/EDX = 0x64/0x14

    g_buyHandlerTable[state_id_3c](this);

    FormatString(text, g_stepFormat, state_id_3c);
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);   // ECX/EDX = 0x1F4/0x14
    ++frame_counter_38;
}
// 0x00758A00 - sequence enter path: reset the cabinet card state, create the
// 0xC8-byte check scene at +0x34, then configure the menu task from the card
// state. The symbol map labels this VA `dtor_delete_009F4AF4`, but nothing is
// destroyed or freed - it allocates the child scene and stores it - so it is
// reconstructed as the enter path.
// @lift 00758A00
// @this edi   (edi = ecx at entry)
// @class clSequenceBanapassBuy
// @branches 6
// @indirect 0
void clSequenceBanapassBuy::Enter()
{
    uint8_t *arcade = g_arcadeSys;
    uint8_t *card = *reinterpret_cast<uint8_t **>(arcade + 0x190);

    void *child = guest_new(0xC8);
    if (child != nullptr)
        child = ConstructCardScene(child);
    else
        child = nullptr;
    check_scene_34 = reinterpret_cast<uint32_t>(child);

    *reinterpret_cast<uint8_t *>(*reinterpret_cast<uint32_t *>(arcade + 4) + 0x14) = 0;
    *reinterpret_cast<uint32_t *>(arcade + 0x16C) = 1;
    *reinterpret_cast<uint32_t *>(arcade + 0x168) = 1;

    if (QueryNetworkSyncState() >= 2)
        goto done;
    if (*reinterpret_cast<uint8_t *>(*reinterpret_cast<uint32_t *>(card + 0x34) + 0x1A) == 0)
        goto send_command;
    if (*reinterpret_cast<uint8_t *>(arcade + 0x1A8) != 0)
        goto check_card_flags;
    {
        uint8_t *task = g_cardMenuTask;
        *reinterpret_cast<uint32_t *>(task + 4) = 6;
        task[0x108] = 0;
        task[0x110] = 0;
        *reinterpret_cast<uint16_t *>(task + 0x115) = 0;
        *reinterpret_cast<uint32_t *>(task + 0x117) = 0;
        *reinterpret_cast<uint16_t *>(task + 0x11B) = 0;
        *reinterpret_cast<uint32_t *>(task + 0x120) = 0;
    }
    goto done;

check_card_flags:
    if (*reinterpret_cast<uint8_t *>(*reinterpret_cast<uint32_t *>(card + 0x34) + 0x1A) != 0)
        goto done;
send_command:
    CheckMenuSelector(0xE);
done:
    if (*reinterpret_cast<int32_t *>(g_cardTaskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(g_cardTaskManager + 0xF0) = 0xA;
}
