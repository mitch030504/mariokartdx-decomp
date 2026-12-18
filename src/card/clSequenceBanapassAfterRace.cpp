// ---------------------------------------------------------------------------
// clSequenceBanapassAfterRace.cpp - see clSequenceBanapassAfterRace.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSequenceBanapassAfterRace.h"
// 0x00755E30 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00755E30
// @this esi   (esi = ecx at entry)
// @class clSequenceBanapassAfterRace
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable stores are `[esi] = ...`, no explicit +0 offset)
void *clSequenceBanapassAfterRace::Release(bool deleteThis)
{
    vtable = 0x009F4AA0;
    if (child_sequence_38 != 0) {
        void **childVtable = *reinterpret_cast<void ***>(child_sequence_38);
        ((void (*)(void *, int)) childVtable[0])(
            reinterpret_cast<void *>(child_sequence_38), 1);
        child_sequence_38 = 0;
    }
    vtable = 0x009F4D2C;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00756040 - clear the cabinet card state, then dump the bookkeeping body.
// @lift 00756040
// @this none
// @branches 1
// @indirect 0
void clSequenceBanapassAfterRace::SaveCardState()
{
    g_arcadeSys[0x165] = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x16C) = 0;
    *reinterpret_cast<uint32_t *>(g_arcadeSys + 0x168) = 0;

    if (*reinterpret_cast<int32_t *>(g_cardTaskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(g_cardTaskManager + 0xF0) = 0xA;

    uint8_t *testmode = *reinterpret_cast<uint8_t **>(g_arcadeSys + 0x190);
    SaveBookkeeping(testmode + 0x38);        // 0x005FD3A0
}
// 0x0075E490 - build two button captions and add them as menu text items.
// @lift 0075E490
// @this ecx   (the sequence object; its class-name buffer at +5 is formatted)
// @class clSequenceBanapassAfterRace
// @branches 0
// @indirect 2
void clSequenceBanapassAfterRace::PushButtonMessage()
{
    char text[0x40];

    // 0x009434C4 is the sprintf-family helper; the arguments are
    // (buffer, size, format, value).
    g_stringFormat(text, 0x40, reinterpret_cast<const char *>(0x009F4D00),
                   reinterpret_cast<char *>(this) + 5);
    // 0x00849910 takes two extra arguments in ECX/EDX (0x12C/0x12C here) and
    // four floats on the stack.
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);

    g_stringFormat(text, 0x40, reinterpret_cast<const char *>(0x009F4D18));
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);   // ECX/EDX = 0x15C/0x12C
}
// 0x00756090 - vtable slot 3: while the child sequence reports active, add the
// two caption lines for the current state and advance the tick counter.
// @lift 00756090
// @this edi   (edi = ecx at entry)
// @class clSequenceBanapassAfterRace
// @branches 1
// @indirect 2
void clSequenceBanapassAfterRace::UpdateMenu()
{
    if (!((bool (*)(void *)) (*reinterpret_cast<void ***>(child_sequence_38))[0x2C / 4])(
            reinterpret_cast<void *>(child_sequence_38)))
        return;

    char text[0x104];

    // Dead load kept from the lift (0x00EAF4A4, role not established).
    uint32_t unused = *reinterpret_cast<uint32_t *>(0x00EAF4A4);
    (void) unused;

    FormatString(text, reinterpret_cast<const char *>(0x009B0F98),
                 reinterpret_cast<const char *>(0x009F496C));
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);   // ECX/EDX = 0x64/0x14

    g_afterRaceHandlerTable[current_state_44](this);

    FormatString(text, g_stepFormat, current_state_44);
    AddMenuText(text, 0, 1.0f, 1.0f, 1.0f, 1.0f);   // ECX/EDX = 0x1F4/0x14
    ++tick_40;
}
// 0x00755EB0 - sequence enter path: reset the cabinet card state, create the
// 0xC8-byte child scene at +0x38, and configure the menu/card task from the
// current card flags. The symbol map labels this VA
// `dtor_delete_009F4AA0`, but nothing is destroyed or freed - it allocates the
// child scene and stores it - so it is reconstructed as the enter path.
// @lift 00755EB0
// @this edx   (the object arrives in ECX, is saved to [ebp-0x10] and reloaded into EDX)
// @class clSequenceBanapassAfterRace
// @branches 8
// @indirect 0
void clSequenceBanapassAfterRace::Enter()
{
    uint8_t *arcade = g_arcadeSys;

    *reinterpret_cast<uint8_t *>(*reinterpret_cast<uint32_t *>(arcade + 4) + 0x14) = 0;
    SceneObjectCommand(
        *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(g_sceneManager) + 0x1C), 1);
    *reinterpret_cast<uint32_t *>(arcade + 0x16C) = 1;
    *reinterpret_cast<uint32_t *>(arcade + 0x168) = 1;

    void *child = guest_new(0xC8);
    if (child != nullptr)
        child = ConstructCardScene(child);
    else
        child = nullptr;
    child_sequence_38 = reinterpret_cast<uint32_t>(child);

    if (*reinterpret_cast<int32_t *>(g_cardTaskManager + 0xFC) < 2)
        *reinterpret_cast<uint32_t *>(g_cardTaskManager + 0xF0) = 0xA;

    uint8_t *card = *reinterpret_cast<uint8_t **>(arcade + 0x190);
    uint8_t *cfg = *reinterpret_cast<uint8_t **>(card + 0x34);
    if (cfg[0x19] == 0)
        goto check_second_flag;
    if (cfg[0x1A] == 0)
        goto select_menu;
    if (arcade[0x1A8] != 0)
        goto check_second_flag;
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
    CopyFixedString(
        reinterpret_cast<void *>(
            *reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(g_sceneManager) + 0x14) + 0x1046),
        reinterpret_cast<const void *>(0x00A09EAC));
    return;

check_second_flag:
    if (cfg[0x1A] != 0)
        return;
select_menu:
    {
        uint8_t *selector = g_objectEAEE5C;
        int32_t value = *reinterpret_cast<int32_t *>(selector + 0x276C);
        if (value >= 0 && value <= 6) {
            RaiseSelector(0x9D9F70, 2);
            return;
        }
        *reinterpret_cast<uint32_t *>(selector + 0x276C) = 0xE;
    }
}
