// CHandleVtableInits.cpp - the four resistant CHandle functions of group
// CHandle, reconstructed structure-first from their lifted bodies.
// See include/mkdx/core/CHandle.h for the corpus provenance.
//
// Every function carries a `// @lift VA` annotation for tools/selfcheck.py;
// names are role names where the evidence stops (the symbol map only says
// "CHandle" for this group).  The x87 blocks are annotated with the exact
// comparison each `fcom`/`fcomp` makes; the compact lift does not model the
// x87 stack, so the notes spell the stack state out instead.
#include "mkdx/core/CHandle.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// Guest globals used by this file (definitions live in the runtime).
// ---------------------------------------------------------------------------
u32 g_crc32Table[256];
int (*g_snprintfFn)(char *, u32, const char *, ...);
void (*IatWaitHandle)(void *handle, s32 timeout);
void (*IatReleaseHandle)(void *handle);
s32 g_modeRemap98F030[0x26];
void *g_eaeeb4;
u32 g_eb8f88;
u32 g_eb8f90;
u32 g_eb8fa4;
u32 g_eb8fac;
void *g_ec372c;
// ---------------------------------------------------------------------------
// 0x0078A480 - refresh the Select5 panel switch table.
//
// this in EBX (stdcall, ret 4).  It first notifies the Select5 animation
// (0x00789A50 decide with 1, 0x00789F30 arrows with 0), then - while the
// animation state (+0x8C) is still 0 - walks panels 1..14 and updates three
// hash-keyed parameters of the ParameterProducer embedded at
// [m_param_map+0x58] (interface vtable 0x0099C824, 17 slots):
//
//   "SELECT5_PANEL%02d_SWTBL_PANEL_TYPE"       value += 1   (always)
//   "SELECT5_PANEL%02d_SETBL_AVAILABLE_PANEL"  value += 1   (when even)
//   "SELECT5_PANEL%02d_SETBL_AVAILABLE"        value -= 1   (when odd)
//
// value = producer->slot6(hash), written back with producer->slot5(hash,
// value).  Each formatted name is hashed with the CRC-32 loop over the
// 256-entry table at 0x00A5C3B0; the compiler inlined that same loop four
// times (the second hash of the middle name is a re-hash of the same buffer).
//
// Finally it services the handle table: when [0x00EC2A34] exists and the
// service slot [0x00EAEE70]+0x90 passes 0x004B69C0, a stack CHandle is built
// and [0x00EC2A34]+0x40 is acquired into it, bound, and the temporary is
// released through the inline dtor protocol; when the slot check fails the
// acquire notifies the neighbouring handle at +0x54 instead.
//
// @lift 0078A480
// @this ebx
// @class clCourseSelectAnimation
// @extra 0x00
// @branches 21
// @indirect 8
// ---------------------------------------------------------------------------
void RefreshPanelSwitches(clCourseSelectAnimation *self)
{
    Select5Decide(1);                                    // 0x00789A50
    Select5Arrows(0);                                    // 0x00789F30

    if (self->m_state == 0) {                             // +0x8C
        // CRC-32 of a NUL-terminated string: crc = 0xFFFFFFFF; for each
        // byte crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFF]; return ~crc.
        auto hashCString = [](const char *text) -> u32 {
            u32 hash = 0xFFFFFFFFu;
            for (const char *p = text; *p != 0; ++p)
                hash = (hash >> 8) ^ g_crc32Table[(hash ^ (u8)*p) & 0xFF];
            return ~hash;
        };

        for (int panel = 1; panel <= 0xE; ++panel) {
            char name[0x40];
            // The producer sub-object lives at m_param_map+0x58.
            ParameterProducer *producer =
                (ParameterProducer *)((u8 *)self->m_param_map + 0x58); // +0x84
            ParameterProducerVtable *producerVtbl =
                (ParameterProducerVtable *)producer->vtbl;

            if (self->m_panel_index == (u32)(panel - 1)) {    // +0x90
                g_snprintfFn(name, 0x40,
                             "SELECT5_PANEL%02d_SWTBL_PANEL_TYPE", panel); // 0x009F9744
                u32 hash = hashCString(name);
                s32 value = producerVtbl->slot6(producer, hash); // +0x18
                producerVtbl->slot5(producer, hash, value + 1);  // +0x14
            } else {
                g_snprintfFn(name, 0x40,
                             "SELECT5_PANEL%02d_SETBL_AVAILABLE_PANEL", panel); // 0x009F9768
                u32 hash = hashCString(name);
                s32 value = producerVtbl->slot6(producer, hash); // +0x18
                if (value % 2 == 0) {
                    // The lift re-runs the CRC on the same buffer here.
                    producerVtbl->slot5(producer, hashCString(name), value + 1); // +0x14
                }

                g_snprintfFn(name, 0x40,
                             "SELECT5_PANEL%02d_SETBL_AVAILABLE", panel); // 0x009F9720
                u32 hash3 = hashCString(name);
                s32 value3 = producerVtbl->slot6(producer, hash3); // +0x18
                if (value3 % 2 == 1)
                    producerVtbl->slot5(producer, hash3, value3 - 1); // +0x14
            }
        }
    }

    if (g_netGlobalA != nullptr) {                        // 0x00EC2A34
        void *serviceSlot =
            (void *)(uintptr_t)((NetService *)g_netService)->field90; // 0x00EAEE70 +0x90
        if (CHandleSlotCheck(0, serviceSlot)) {           // 0x004B69C0 ECX=0 EBX=slot
            CHandle temp;
            temp.vtable = (void *)kCHandleVtableBase;     // 0x009B3700
            temp.target = nullptr;
            temp.target_type = 0;
            temp.magic = kCHandleMagic;                  // 0x00876500
            temp.valid = 0;
            temp.vtable = (void *)kCHandleVtableLive;     // 0x009B3708

            CHandleAcquire((CHandle *)((u8 *)g_netGlobalA + 0x40), &temp,
                           serviceSlot);                 // 0x008F0790
            CHandleSlotBind(g_netGlobalA, &temp);          // 0x004B7890

            // Inline CHandle release (the dtor protocol; no call in the lift).
            temp.vtable = (void *)kCHandleVtableBase;
            void *target = temp.target;
            if (target != nullptr && g_soundEnabled &&  // 0x00EAF507
                temp.target_type == g_chandleTypeId) {  // 0x00EAFA0C
                CHandleTarget *ref = (CHandleTarget *)target;
                if (ref->refCount != 0)                   // +0x1C
                    --ref->refCount;
            }
            temp.target = nullptr;
            temp.valid = 0;
        } else {
            // No free slot: acquire and notify the handle at +0x54.
            CHandleAcquire((CHandle *)((u8 *)g_netGlobalA + 0x40),
                           (void *)((u8 *)g_netGlobalA + 0x54),
                           serviceSlot);                 // 0x008F0790
        }
    }

    StackCookieCheck();                                  // 0x008C68A1
}
// ---------------------------------------------------------------------------
// 0x00753310 - pick CHandle slot 2 and gate it on the level ladder.
//
// this in ESI (the caller keeps the object in ESI; no stack arguments).
// [self+8] is an owned-pointer slot: its first word is the provider object.
// provider->slot8() (vtable byte +0x20) returns the object that owns a
// one-bit-per-slot flag array (+0xEC, 32 bits per word at +0xF0).  Slot 2 is
// free when bit (2 % count) of word (2 / count) is clear; a busy slot returns
// immediately.
//
// When the slot is free a level is computed from the provider's raw value
// (+0x1C): 0 stays 0, anything else is divided by 1000.  An x87 ladder then
// compares that level with 10, 9, 8, 7, 6, 5, 4, 3, 2 and 1 and takes the
// CHandle when the constant does not exceed the previously stored level
// (+0x1C of self, read as float).  Taking acquires [0x00EC2A34]+0x28C with
// size 0x18, binds the temporary and destroys it.  Finally the stored level
// is refreshed from the provider's raw value.
//
// @lift 00753310
// @this esi
// @class CHandleSlotPicker
// @extra 0x1C
// @branches 23
// @indirect 1
// ---------------------------------------------------------------------------
void CHandleVtableInit_00753310(CHandleSlotPicker *self)
{
    const float k10 = 10.0f;  // 0x00A8CFE4
    const float k9 = 9.0f;    // 0x00990F8C
    const float k8 = 8.0f;    // 0x0098C118
    const float k7 = 7.0f;    // 0x00A17E60 (double in the lift)
    const float k6 = 6.0f;    // 0x00992264
    const float k5 = 5.0f;    // 0x0098BE38
    const float k4 = 4.0f;    // 0x009926E4
    const float k3 = 3.0f;    // 0x0094677C
    const float k2 = 2.0f;    // 0x00946780
    const float k1 = 1.0f;    // fld1

    SlotProvider *provider = *self->providerRef;                // +0x08
    FlagArrayOwner *owner = provider->vtbl->slot8(provider);    // +0x20

    const u32 wordIndex = 2 / owner->flagWordBits;               // +0xF0
    const u32 bitIndex = 2 % owner->flagWordBits;

    s32 raw;    // provider level in thousandths
    float f;    // raw scaled to a level
    float prev; // previously stored level

    if ((owner->flagArray[wordIndex] & (1u << (bitIndex & 31))) != 0) // +0xEC
        goto done;                                              // slot busy

    raw = provider->levelRaw;                                   // +0x1C
    f = (raw == 0) ? 0.0f : (float)raw / 1000.0f;                // 0x00A179B0
    prev = self->pickedLevel;                                    // +0x1C

    // x87 ladder.  The lift keeps f in st(1) and pushes one constant per
    // block; each block compares the constant with f, and on f below the
    // constant it compares the constant (block 10: f itself, block 7: prev)
    // with prev.  `!(x < y)` spells the NaN-taking jne/jp branches exactly.
    if (!(f < k10))
        goto test9;
    if (f <= prev)
        goto takeSlot;
    goto test8;

test9:
    if (!(f < k9))
        goto test8;
    if (k9 <= prev)
        goto takeSlot;
    goto test7;

test8:
    if (!(f < k8))
        goto test7;
    if (k8 <= prev)
        goto takeSlot;
    goto test6;

test7:
    if (!(f < k7))
        goto test6;
    if (prev >= k7)
        goto takeSlot;
    goto test6;

test6:
    if (!(f < k6))
        goto test5;
    if (k6 <= prev)
        goto takeSlot;
    goto test5;

test5:
    if (!(f < k5))
        goto test4;
    if (k5 <= prev)
        goto takeSlot;
    goto test4;

test4:
    if (!(f < k4))
        goto test3;
    if (k4 <= prev)
        goto takeSlot;
    goto test3;

test3:
    if (!(f < k3))
        goto test2;
    if (k3 <= prev)
        goto takeSlot;
    goto test2;

test2:
    if (!(f < k2))
        goto test1;
    if (k2 <= prev)
        goto takeSlot;
    goto test1;

test1:
    if (!(f < k1))
        goto updateLevel;
    if (k1 <= prev)
        goto takeSlot;
    goto updateLevel;

takeSlot:
    {
        CHandle temp;
        temp.vtable = (void *)kCHandleVtableBase;    // 0x009B3700
        temp.target = nullptr;
        temp.target_type = 0;
        temp.magic = kCHandleMagic;                 // 0x00876500
        temp.valid = 0;
        temp.vtable = (void *)kCHandleVtableLive;    // 0x009B3708

        CHandleAcquire((CHandle *)((u8 *)g_netGlobalA + 0x28C), &temp,
                       (void *)0x18);                // 0x008F0790
        CHandleSlotBind(g_netGlobalA, &temp);         // 0x004B7890
        CHandleDtor(&temp);                          // 0x00486450
    }

updateLevel:
    {
        SlotProvider *p = *self->providerRef;
        const s32 value = p->levelRaw;
        self->pickedLevel =
            (value == 0) ? 0.0f : (float)value / 1000.0f; // 0x00A179B0
    }

done:
    StackCookieCheck();                              // 0x008C68A1
}
// ---------------------------------------------------------------------------
// 0x00753CA0 - level step driven by a float argument.
//
// this in EBX ([ebp+8]); the float arrives at [ebp+0xC] (stdcall, ret 8).
// The argument is converted from seconds to milliseconds (x87: fld float,
// fdiv 60.0, fmul 1000.0), truncated with __ftol2 and clamped into
// [+0x14, +0x18] before it is subtracted from the timer at +0x10.  The timer
// is then published to the animation state ([+0x08]+0x3C) as level/1000.
//
// While the timer is zero the function also acquires and binds a CHandle,
// updates two menu tables and drives the fade object; the 3/2/1 ladder at the
// end fires when the level crosses a threshold downwards (3.0, 2.0, 1.0 with
// prev > threshold, prev being the value saved at +0x20).
//
// @lift 00753CA0
// @this ebx
// @class CHandleVtableInit2
// @extra 0x20
// @branches 38
// @indirect 0
// ---------------------------------------------------------------------------
void CHandleVtableInit_00753CA0(CHandleVtableInit2 *self, float value)
{
    // value is in seconds; the guest scales it to milliseconds first.
    const s32 ms = Ftol2((double)value / 60.0 * 1000.0);   // 0x00A17738, 0x00A179B0

    s32 timer = self->timer10 - ms;                       // +0x10
    if (timer > self->timerMax18)                         // +0x18
        timer = self->timerMax18;
    else if (timer < self->timerMin14)                    // +0x14
        timer = self->timerMin14;
    self->timer10 = timer;
    self->started1C = 1;                                 // +0x1C

    RenderMenuSlot *menuSlot =                           // [0x00EC2A08]+0x190+0x40
        (RenderMenuSlot *)((u8 *)((RenderGlobal *)g_renderGlobal)->slot190 + 0x40);

    // Acquire [0x00EC2A34]+0x40 into a stack CHandle, bind it, destroy the
    // temporary.  The [ebp-4] stores in the lift are SEH state markers.
    auto acquireAndBind = [&](void *arg) {
        CHandle temp;
        temp.vtable = (void *)kCHandleVtableBase;        // 0x009B3700
        temp.target = nullptr;
        temp.target_type = 0;
        temp.magic = kCHandleMagic;                     // 0x00876500
        temp.valid = 0;
        temp.vtable = (void *)kCHandleVtableLive;        // 0x009B3708
        CHandleAcquire((CHandle *)((u8 *)g_netGlobalA + 0x40), &temp, arg); // 0x008F0790
        CHandleSlotBind(g_netGlobalA, &temp);             // 0x004B7890
        CHandleDtor(&temp);                              // 0x00486450
    };

    if (self->timer10 == 0) {
        *((u32 *)self->field04 + 0xF) = 6;                // [[+0x04]+0x3C] = 6
        acquireAndBind((void *)0x8C);

        if (g_sequenceManager == nullptr ||              // 0x00EAEE58
            ((SequenceManager *)g_sequenceManager)->selector40 == 0x28) { // +0x3C
            void *tableOwner = g_netGlobalA;              // 0x00EC2A34
            if (tableOwner != nullptr) {
                Sub4B7D00(tableOwner, 0);                // 0x004B7D00
                tableOwner = g_netGlobalA;
            }

            // Two menu-table updates; each reads the display mode and maps it
            // through 0x00A79B60/0x00A79B68 (stride 0x10) and 0x00A79CA0.
            u32 mode = g_eb8f88;                         // 0x00EB8F88
            u32 index;
            if (mode != 4 && mode != 6 && mode != 3 && mode != 8)
                index = Sub69E4F0(g_eb8fac, g_eb8f90 != 0); // 0x0069E4F0
            else
                index = g_eb8fa4;                        // 0x00EB8FA4
            index *= 4;
            u32 paramA = g_menuParamTableA[index];        // 0x00A79B60
            u32 paramC = g_menuCommonTable[index / 4];    // 0x00A79CA0
            if (tableOwner != nullptr) {
                Sub4B7AC0(tableOwner, paramA, paramC);   // 0x004B7AC0
                tableOwner = nullptr;
            }

            mode = g_eb8f88;
            if (mode != 4 && mode != 6 && mode != 3 && mode != 8)
                index = Sub69E4F0(g_eb8fac, g_eb8f90 != 0);
            else
                index = g_eb8fa4;
            index *= 4;
            u32 paramB = g_menuParamTableB[index];        // 0x00A79B68
            paramC = g_menuCommonTable[index / 4];
            if (tableOwner != nullptr)                   // dead in the lift: edi
                Sub4B7AC0(tableOwner, paramB, paramC);   // was zeroed above
        }

        Select5AnimState *anim = self->field08;           // +0x08
        FadeObjectUpdate((FadeObject *)anim->field40, 0); // 0x006F7C40
        u32 code = 4;
        if (g_eaeeb4 == nullptr ||                       // 0x00EAEEB4
            ((MenuState *)g_eaeeb4)->field20 != 2 ||
            ((MenuState *)g_eaeeb4)->field24 != 2)
            menuSlot->menuIndex = code;                  // +0x08 of the slot
        if (!((g_eaeeb4 != nullptr && ((MenuState *)g_eaeeb4)->field20 == 2) ||
              ((Subsystem372C *)g_ec372c)->field08 == code)) // 0x00EC372C +0x08
            menuSlot->menuMode = code;                   // +0x0C of the slot
    }

    // Publish the timer as a level: 0 stays 0, else timer/1000.
    Select5AnimState *anim = self->field08;               // +0x08
    const float oldLevel = anim->field3C;                 // +0x3C  saved at +0x20
    self->prevLevel20 = oldLevel;                         // +0x20
    const s32 levelValue = self->timer10;                 // +0x10
    const float newLevel =
        (levelValue == 0) ? 0.0f : (float)levelValue / 1000.0f; // 0x00A179B0
    anim->field3C = newLevel;                             // +0x3C

    // Crossing ladder: 3/2/1 compare the constant with the new level and then
    // with the old level; the action fires when new < constant < old.
    auto crossBelow = [&](float threshold, u32 fadeIndex, u32 code) {
        // jne on the first fcom: new < threshold; jp on the second: skip when
        // threshold > old (or unordered), so the action needs old >= threshold.
        if (!(newLevel < threshold) || !(oldLevel >= threshold))
            return;
        acquireAndBind((void *)0x8B);
        FadeObjectUpdate((FadeObject *)anim->field40, fadeIndex); // 0x006F7C40
        if (g_eaeeb4 != nullptr && ((MenuState *)g_eaeeb4)->field20 == 2)
            return;
        if (((Subsystem372C *)g_ec372c)->field08 == 4)
            return;
        menuSlot->menuMode = code;
    };
    crossBelow(3.0f, 3, 1);                               // 0x0094677C
    crossBelow(2.0f, 2, 2);                               // 0x00946780
    crossBelow(1.0f, 1, 3);                               // fld1

    StackCookieCheck();                                  // 0x008C68A1
}
// ---------------------------------------------------------------------------
// 0x0075D4E0 - race-scene CHandle step (thiscall, this in ECX, no stack
// arguments).
//
// It waits on (then releases) the handle at [scene+0xC4] and reads the race
// state code at [scene+0x1C].  In state 6 it rebuilds four playdata index
// tables from the 0x1880/0x1890/0x18A0/0x18B0 vectors, drives the scene mode
// and the menu table (mode slots [0x00A62154] / [0x00A6219C]), and services
// the global CHandle at [0x00EC2A34]+0x1E8.  Other states only run the gate
// at 0x00483E50 and, when it passes, enter scene mode 0x17.
//
// @lift 0075D4E0
// @this ecx
// @class CHandleStep
// @delegated 0x14 0x1880 0x1884 0x1890 0x1894 0x18A0 0x18A4 0x18B0 0x18B4
// @extra 0x34 0xC4
// @branches 68
// @indirect 9
// ---------------------------------------------------------------------------
void CHandleVtableInit_0075D4E0(CHandleStep *self)
{
    // this is kept at [ebp-0x2C]; the register is then reloaded with other
    // objects, which is why the ECX offsets above are @delegated.
    RaceManager *raceManager =
        (RaceManager *)((RaceSettings *)g_raceSettings)->manager0C; // 0x00EC2A28 +0x0C
    SceneState *scene = raceManager->state1C;                        // +0x1C
    Playdata *playdata = (Playdata *)g_playdata;                     // 0x00EAEE5C

    IatWaitHandle(scene->fieldC4, -1);                               // 0x009431C0 +0xC4
    const u32 stateCode = (u32)(uintptr_t)scene->field1C;            // +0x1C
    IatReleaseHandle(scene->fieldC4);                                // 0x00943180

    if (stateCode == 6) {
        // ---- rebuild the playdata tables from the four vectors -----------
        for (const RaceVectorElem *e = (const RaceVectorElem *)scene->vectorA_begin; // +0x1880
             e != (const RaceVectorElem *)scene->vectorA_end; ++e) {                 // +0x1884
            const u32 target = e->field04 + e->field00 * 4;
            playdata->table25AC[target] = e->field08;            // +0x25AC
        }
        for (const RaceVectorElem *e = (const RaceVectorElem *)scene->vectorB_begin; // +0x1890
             e != (const RaceVectorElem *)scene->vectorB_end; ++e) {                 // +0x1894
            playdata->table2278[e->field00] = e->field0C;        // +0x2278
            playdata->table22CC[e->field00] = e->field10;        // +0x22CC
        }
        for (const RacePairElem *e = (const RacePairElem *)scene->vectorC_begin; // +0x18A0
             e != (const RacePairElem *)scene->vectorC_end; ++e) {              // +0x18A4
            playdata->table2534[e->field00] = e->field04;        // +0x2534
        }
        for (const RacePairElem *e = (const RacePairElem *)scene->vectorD_begin; // +0x18B0
             e != (const RacePairElem *)scene->vectorD_end; ++e) {              // +0x18B4
            playdata->table231C[e->field00] = e->field04;        // +0x231C
        }

        // ---- sequence-mode bookkeeping (only when not in event mode) -----
        if (g_eventMode == 0) {                                      // 0x00EAD0D0
            SequenceManager *seq = (SequenceManager *)g_sequenceManager; // 0x00EAEE58
            const u32 seqMode = (seq != nullptr) ? seq->selector40 : (u32)-1;

            if (scene->mode10A0 != -1 && seqMode != 0x30) {           // +0x10A0
                // keep the current value
            } else if (scene->fieldEB4 != (u32)-1) {                 // +0xEB4
                scene->field470 = scene->fieldEB4;                   // +0x470
                scene->fieldEB4 = (u32)-1;
            } else if (seqMode == 0x13) {
                scene->field470 = Sub7FB200();                       // 0x007FB200
            } else if (seqMode == 4 || seqMode == 6 || seqMode == 5 ||
                       seqMode == 0x39 || seqMode == 3) {
                // accepted mode: nothing to store
            } else {
                scene->field470 = (u32)Sub7B6520();                  // 0x007B6520
            }

            // 0x450 service notification.
            void *service = scene->field450;                         // +0x450
            void (*notify)(void *, u32, u32) =
                *(void (**)(void *, u32, u32))((u8 *)service + 0x14);
            if (scene->flag482 != 0) {                               // +0x482
                notify((u8 *)scene + 0x450, 0xDE519B6, 1);
                scene->flag483 = 1;                                  // +0x483
            } else {
                notify((u8 *)scene + 0x450, 0x7EAE8651, 1);
            }
            scene->flag482 = 1;
        }

        // ---- scene mode entry -------------------------------------------
        SceneState *menu = (SceneState *)((SceneManager *)g_sceneManager)->sub14; // 0x00EAEE6C +0x14
        menu->mode10A0 = 5;                                          // +0x10A0
        menu->flagEC0 = 1;                                           // +0xEC0
        g_modeSlotA62154();                                          // 0x00A62154 ECX = menu
        menu->state1098 = 1;                                         // +0x1098
        menu->state1088 = 0;                                         // +0x1088
        menu->state1090 = 0;                                         // +0x1090
        self->stateC4 = 0xA;                                         // +0xC4
        self->counter34 = 0;                                         // +0x34

        if (g_eventMode == 0) {
            SceneState *sceneB =
                (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            sceneB->flagEC2 = 1;                                     // +0xEC2

            SequenceManager *seq = (SequenceManager *)g_sequenceManager;
            const u32 seqMode = (seq != nullptr) ? seq->selector40 : (u32)-1;
            const bool knownMode =
                seqMode == 6 || seqMode == 5 || seqMode == 4 || seqMode == 0x39;
            if (!knownMode && sceneB->mode10A0 != -1 &&
                sceneB->mode10A0 < 0x26 &&
                g_modeRemap98F030[sceneB->mode10A0] == -1) {
                sceneB->field470 = 0xA;                               // +0x470
            } else {
                // L_0075D859: refresh +0x470 from the sequence mode.
                if (sceneB->mode10A0 != -1 && seqMode != 0x30) {
                    sceneB->field470 = (u32)Sub7B65C0();              // 0x007B65C0
                } else if (sceneB->fieldEB4 != (u32)-1) {             // +0xEB4
                    sceneB->field470 = sceneB->fieldEB4;
                    sceneB->fieldEB4 = (u32)-1;
                } else if (seqMode == 0x13) {
                    sceneB->field470 = Sub7FB200();                   // 0x007FB200
                } else if (!(seqMode == 4 || seqMode == 6 || seqMode == 5 ||
                             seqMode == 0x39 || seqMode == 3)) {
                    sceneB->field470 = (u32)Sub7B6520();              // 0x007B6520
                }

                // Sub-object at +0x3F8.
                SceneSub3F8 *sub = (SceneSub3F8 *)((u8 *)sceneB + 0x3F8);
                Sub786DF0(sub, 1);                                   // 0x00786DF0
                sceneB->flagEC2 = 1;                                 // +0xEC2
                sceneB->fieldEBD = 1;                                // +0xEBD
                if (sub->field89 != 0) {                             // +0x89
                    sub->field89 = 0;
                } else {
                    sub->field88 = 1;                               // +0x88
                    sub->field84 = 0.0f;                            // fldz/fstp +0x84
                }
            }
        }

        // ---- service the global CHandle at [0x00EC2A34]+0x1E8 ------------
        // (L_0075D924: reached both when event mode is off and by the jump
        // from the event-mode test, so it always runs in state 6.)
        if (g_netGlobalA != nullptr) {                               // 0x00EC2A34
            CHandle temp;
            temp.vtable = (void *)kCHandleVtableBase;            // 0x009B3700
            temp.target = nullptr;
            temp.target_type = 0;
            temp.magic = kCHandleMagic;                         // 0x00876500
            temp.valid = 0;
            temp.vtable = (void *)kCHandleVtableLive;            // 0x009B3708

            CHandle *globalHandle = (CHandle *)((u8 *)g_netGlobalA + 0x1E8);
            void *acquired = nullptr;
            if (globalHandle->magic == kCHandleMagic &&          // +0x0C
                g_soundEnabled &&                                // 0x00EAF507
                globalHandle->target_type == g_chandleTypeId &&   // +0x08 0x00EAFA0C
                globalHandle->valid == 0 &&                       // +0x10
                globalHandle->target != nullptr) {                // +0x04
                CHandleTarget *target = (CHandleTarget *)globalHandle->target;
                CHandleTargetVtable *targetVtbl =
                    (CHandleTargetVtable *)target->targetVtable;
                if (!targetVtbl->isLive(target)) {                // slot 2
                    if (targetVtbl->acquire(target, 0x616, &acquired) == 0) { // slot 37
                        if (g_chandleTypeId != 0)
                            temp.target_type = g_chandleTypeId;
                        temp.target = acquired;
                        ((CHandleTarget *)acquired)->refCount++; // +0x1C
                        temp.valid = 0;
                    }
                }
            }

            CHandleSlotBind(g_netGlobalA, &temp);                 // 0x004B7890
            temp.vtable = (void *)kCHandleVtableBase;
            if (acquired != nullptr && g_soundEnabled &&
                temp.target_type == g_chandleTypeId) {
                CHandleTarget *ref = (CHandleTarget *)acquired;
                if (ref->refCount != 0)                              // +0x1C
                    --ref->refCount;
            }
        temp.target = nullptr;
        temp.valid = 0;
        }

        ((SceneManager *)g_sceneManager)->flag7D = 0;                // 0x00EAEE6C +0x7D
    } else {
        // ---- other race states ------------------------------------------
        if (Sub483E50(scene)) {                                      // 0x00483E50
            if (g_eventMode == 0)                                    // 0x00EAD0D0
                Sub7FB330(2);                                        // 0x007FB330 ECX = scene mgr

            self->stateC4 = 0xB;                                     // +0xC4
            SceneManager *manager = (SceneManager *)g_sceneManager;
            SceneState *s = (SceneState *)manager->sub14;            // +0x14
            if (s->mode10A0 != -1) {                                  // +0x10A0
                g_modeTable[s->mode10A0]((void *)s);                 // 0x00A621D8
                s->state1098 = 3;                                    // +0x1098
                s->state1088 = 3;                                    // +0x1088
            }

            s = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            s->mode10A0 = 0x17;
            s->flagEC0 = 1;                                          // +0xEC0
            g_modeSlotA6219C();                                      // 0x00A6219C ECX = s
            s->state1098 = 1;
            s->state1088 = 0;
            s->state1090 = 0;
            self->counter34 = 0;                                     // +0x34

            if (g_eventMode == 0) {
                s->flagEC2 = 1;                                      // +0xEC2
                NotifySubsystem();                                   // 0x007FC410
            }
        }
    }

    StackCookieCheck();                                              // 0x008C68A1
}
}
