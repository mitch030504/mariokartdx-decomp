// chunk4d_network_b - 00737D80 (map-object update) and 00758E00 (scene state
// machine). Both are standalone thiscall functions with ECX on entry.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// --- small vtable helpers (indirect sites) --------------------------------
static void call_vtbl4(void *self, float value, uint32_t extra)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(void *, float, uint32_t))vt[4])(self, value, extra); // +0x10
}
static void call_vtbl10(void *self, float value)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(void *, float))vt[10])(self, value);                 // +0x28
}
static uint32_t call_vtbl8(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t))vt[8])(self);                   // +0x20
}
static uint32_t call_vtbl38(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t))vt[14])(self);                  // +0x38
}
static void call_vtbl14(uint32_t self, uint32_t a, uint32_t b)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t, uint32_t, uint32_t))vt[5])(self, a, b);    // +0x14
}
// Appends one 0x11C-byte trace entry when the ring has room and the two
// counters at g_EC29C0 are at least 0x14 / limit. Called twice in 00758E00.
static void append_trace(AuthScene08 *sys, const char *text, uint32_t limit,
                         CounterPair *counter)
{
    uint32_t index = sys->count_11C04;
    if (index >= 0x100)
        return;
    if (counter->field_04 < 0x14)
        return;
    if (counter->field_08 < limit)
        return;
    TraceEntry *entry = &sys->entries_11C08[index];
    entry->field_00 = 0;
    entry->field_04 = 0x14;
    entry->field_08 = limit;
    memcpy(entry->text_0C, text, 0x100);
    entry->field_10C = ((uint32_t *)g_colorB_0)[0];
    entry->field_110 = ((uint32_t *)g_colorB_0)[1];
    entry->field_114 = ((uint32_t *)g_colorB_0)[2];
    entry->field_118 = ((uint32_t *)g_colorB_0)[3];
    ++sys->count_11C04;
}
// ---------------------------------------------------------------------------
// @lift 00737D80
// @branches 28
// @indirect 4
// ---------------------------------------------------------------------------
// network__member_00737D80: per-frame update of a map object (ECX = self,
// ebp+8 = float delta, ebp+0xC = byte gate; ret 8).
// The two slots at self+0x488 (0xE4 bytes apart) are walked first, each with
// up to three sub-objects and its own hash container; the same bit-set pass
// then runs on self, and the 0x10C gate drives the CHandle at self+0xE4.
void network__member_00737D80(MapObj *self, float delta, uint8_t active)
{
    clMapObj_Dossun__update(self, delta, 1);       // 0x737D96 (this, float, 1)
    map_object_event_dispatch(self);              // 0x737D9C
    clMapObj__state_dispatch(self);                // 0x737DA3
    clVfxManager__update_world_matrices(*(uint32_t *)((uint8_t *)self + 0xC0)); // 0x737DAE

    if (active != 0) {                            // 0x737DB3
        uint32_t *slotBase = (uint32_t *)((uint8_t *)self + 0x488); // 0x737DBE
        for (int n = 2; n != 0; --n) {             // [ebp-8] = 2
            MapSlot *entry = *(MapSlot **)((uint8_t *)slotBase - 0xE4); // 0x737DD3
            if (entry->flag_19 != 0 && entry->object_08 != 0) { // 0x737DD9
                call_vtbl4((void *)entry->object_08, delta, 0); // 0x737DF6
            }
            if (entry->object_00 != 0)            // 0x737DFC
                call_vtbl10((void *)entry->object_00, delta); // 0x737E0A
            if (entry->object_04 != 0)            // 0x737E10
                call_vtbl10((void *)entry->object_04, delta); // 0x737E21
            clVfxManager__update_world_matrices(*slotBase); // 0x737E25
            bitset_scan_and_apply(self, *(HashContainer **)slotBase); // 0x737E2F..F4D
            ++slotBase;                          // 0x737EAC
        }
        bitset_scan_and_apply(self, self->list_C0); // 0x737EBE..F4D
    }

    if (self->flag_10C != 0 && g_EAEE90 != 0) {   // 0x737F50
        uint32_t obj = call_vtbl8(g_EAEE90);      // 0x737F6C
        if (obj != 0) {                          // 0x737F6E
            uint32_t value = *(uint32_t *)(obj + 0x328) - 0x7B2; // 0x737F78
            uint32_t handle = (uint32_t)((uint8_t *)self + 0xE4); // 0x737F7D
            if (value <= 0x27F) {                // 0x737F83
                if (*(int32_t *)(handle + 0x4C) == -1) { // 0x737F8A
                    *(uint32_t *)(handle + 0x4C) =
                        CHandle__vtable_init_0076A420(handle,
                            *(uint32_t *)(handle + 0x44),
                            *(uint32_t *)(handle + 0x48)); // 0x737F9A
                }
                nuobjectwrapper__004B6600(handle); // 0x737FA9
                return;
            }
            if (*(int32_t *)(handle + 0x4C) >= 0 && g_EC2A34 != 0) { // 0x737FBC
                if (nus3_sound_object_004B7D70()) { // 0x737FC8
                    clCarActDamageSlip__state_check(*(uint32_t *)(handle + 0x4C), 0); // 0x737FD6
                    *(uint32_t *)(handle + 0x4C) = 0xFFFFFFFFu; // 0x737FDE
                }
            }
            return;
        }
    }
}
// ---------------------------------------------------------------------------
// @lift 00758E00
// @branches 44
// @indirect 9
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_00758E00: scene transition/state tick (ECX = self).
// 0x758E00..0x758F07 handles the two "wake" states 0 and 1; the rest is the
// transition bookkeeping, the debug trace ring at g_EC2A08+0x11C04 and the
// screen-label overlay that formats two lines per slot.
void network__member_00758E00(SceneNode *self)
{
    AuthScene08 *sys = (AuthScene08 *)g_EC2A08;   // 0x758E1B (edi)
    uint32_t ec3734 = g_EC3734;                   // 0x758E13
    uint8_t savedByte = 0;                        // [ebp-0x121]
    uint32_t savedWindow = 0;                     // [ebp-0x144]
    uint32_t savedNode = 0;                       // [ebp-0x13C] = self
    sys->byte_165 = 1;                            // 0x758E23
    savedNode = (uint32_t)self;                   // 0x758E31
    uint32_t old28 = self->field_28;              // 0x758E2E

    if (self->state_30 == 0) {                    // 0x758E2A
        uint32_t obj = self->field_34;            // 0x758E45
        uint32_t value = call_vtbl38(obj);        // 0x758E4D
        self->field_28 = value;                  // 0x758E4F
        if (old28 != value && g_EC2A34 != 0) {    // 0x758E52
            CHandle__vtable_init_004B75D0(g_EC2A34,
                *(uint32_t *)(g_EAEE70 + 0x8C)); // 0x758E71
        }
    }
    if (self->state_30 == 1) {                    // 0x758E76
        sys->byte_165 = 1;                       // 0x758E80
        if (g_EAEE6C->byte_6B != 0) {             // 0x758E8C
            uint32_t scene = g_EAEE6C->field_14;  // 0x758E92
            call_vtbl14(scene + 0x580, 0x16EF4ED9, 1); // 0x758EAC
            notify_state_begin(scene + 0x51C);    // 0x758EB4
            if (g_EC2A34 != 0)                   // 0x758EB9
                CHandle__vtable_init_004B75D0(g_EC2A34,
                    *(uint32_t *)(g_EAEE70 + 0x90)); // 0x758ED4
            self->state_30 = 0;                  // 0x758ED9
            sys->byte_165 = 0;                   // 0x758EDD
            menu_draw_helper_007D5970();          // 0x758EE4
            self->field_2C = 0;                  // 0x758EE9
            self->field_3C = 0x12;               // 0x758EF0
            return;
        }
    }

    // ---- transition gate (0x758F08 .. 0x758F78) ---------------------------
    {
        uint32_t source = *(uint32_t *)(sys->field_04 + 0x14); // 0x758F12
        savedByte = *(uint8_t *)(source + 0x14); // 0x758F0B
        *(uint8_t *)(source + 0x14) = 0;         // 0x758F0E
        savedWindow = *(uint32_t *)(sys->field_04 + 0x2C); // 0x758F15
        uint32_t scene = g_EAEE6C->field_14;     // 0x758F24
        uint32_t transition = scene_transition_seconds(); // 0x758F2D
        bool proceed;
        if (transition == 0xFFFFFFFFu) {         // 0x758F32
            proceed = true;                     // 0x758F66
        } else {
            uint32_t s = *(uint32_t *)(scene + 0x10A0); // 0x758F37
            if (s == 2 || s == 3 || s == 4)       // 0x758F3D..4A
                proceed = (*(uint32_t *)(scene + 0x1088) == 3); // 0x758F58
            else
                proceed = ((int32_t)clScene__elapsed_frames() <= 0); // 0x758F4C/53
        }
        if (proceed) {
            if (self->state_30 != 0)            // 0x758F66
                goto tail;
        } else {
            if (savedByte == 0)                // 0x758F6C
                goto tail;
        }
    }

    // ---- main path (0x758F79 .. 0x759118) ---------------------------------
    if (g_EC2A34 != 0)                            // 0x758F79
        CHandle__vtable_init_004B75D0(g_EC2A34,
            *(uint32_t *)(g_EAEE70 + 0x90));      // 0x758F96
    if (self->field_28 != 0 && savedByte == 0) {  // 0x758F9B
        sys->byte_165 = 0;                       // 0x758FA9
        state_id_restore_007D5930();              // 0x758FB0
        self->field_3C = 0x0F;                    // 0x758FB5
        self->field_2C = 0;                      // 0x758FBC
        goto tail;
    }
    if (g_EAD0D1 != 1) {                          // 0x758FC4
        uint32_t amount = *(uint32_t *)(sys->field_04 + 0x10); // 0x758FCD
        uint32_t *pending = (uint32_t *)(sys->field_04 + 0x1C); // 0x758FD0
        if (*pending >= amount) {                // 0x758FD6
            *pending -= amount;                  // 0x758FD8
            uint32_t *window = (uint32_t *)(sys->field_04 + 0x2C); // 0x758FDE
            uint32_t left = *window;             // 0x758FDE
            if (left == 0) {                     // 0x758FE3
                call_vtbl14(sys->field_00, 0x14, 0); // 0x759001
            } else if (amount >= left) {          // 0x758FE7
                *window = 0;                     // 0x758FE9
                call_vtbl14(sys->field_00, 0x14, 0); // 0x758FF3
            } else {
                *window = left - amount;         // 0x758FF7
                call_vtbl14(sys->field_00, 0x14, 0); // 0x759001
            }
        }
    } else if (*(uint8_t *)(sys->field_04) == 0) { // 0x759008
        goto label_59119;
    }
    {
        uint32_t *state = (uint32_t *)(ec3734 + 4); // 0x759011
        uint32_t value = *state;                 // 0x759017
        bool flagCl = false;
        if (value == 3) flagCl = true;            // 0x75901C
        if (value == 6) {                        // 0x759023
            *state = 3;                          // 0x759028
            *(uint8_t *)(ec3734 + 0x11A) = 0;     // 0x75902F
        } else if (!flagCl) {                    // 0x759038
            goto label_59119;
        }
    }
    {   // 0x759040: leave the transition
        memset((void *)(g_EC3738 + 0x20), 0, 0xD0); // 0x759050
        state_id_restore_007D5930();              // 0x759058
        if (self->state_30 != 0)                  // 0x75905D
            menu_draw_helper_007D5970();          // 0x759063
        { uint32_t scene = g_EAEE6C->field_14; (void)scene; scene_transition_flag_set(); } // 0x759070
        sys->byte_165 = 0;                       // 0x759075
        self->field_3C = 2;                      // 0x75907C
        self->field_2C = 0;                      // 0x759083
        {   // 0x75908A: notify the scene's 0xC04 object
            uint32_t scene = g_EAEE6C->field_14;
            uint32_t obj = *(uint32_t *)(scene + 0xC04);
            obj = *(uint32_t *)(obj + 0x44);
            call_vtbl14(obj + 0x58, 0x27B5C307, 0); // 0x7590AD
        }
        if (*(uint8_t *)(sys->field_04) != 0)     // 0x7590B2
            goto tail;
        {   // 0x7590C1: forward the pending window into the renderer
            uint32_t pending = *(uint32_t *)(sys->field_04 + 0x2C);
            uint32_t amount = 0;
            if (pending < savedWindow) {         // 0x7590CE
                amount = savedWindow - pending;
                get_field_0x190_005F9CC0(amount, amount); // 0x7590D6
            }
            uint32_t base = *(uint32_t *)(sys->field_04 + 0x2C);
            uint32_t obj = *(uint32_t *)(g_EC2A08 + 0x190);
            uint32_t obj2 = *(uint32_t *)(obj + 0x34);
            uint32_t left = *(uint32_t *)(obj2 + 0x10) - amount; // 0x7590E7
            get_field_0x190_005F9C70(obj, left); // 0x7590E9
            uint32_t render = *(uint32_t *)(g_EC2A08 + 0x190);
            render = *(uint32_t *)(render + 0x3C);
            *(uint32_t *)(render + 0x79C) = base - pending; // 0x759102
            *(uint32_t *)(render + 0x7A0) = base; // 0x759111
        }
        goto tail;
    }

label_59119:                                      // 0x759119
    if (savedByte != 0) {                          // 0x759119
        anim_tick_advance_00786F30(g_EAEE6C->field_14 + 0x3F8, 1, 0x14); // 0x759134
        goto tail;
    }
    if (self->state_30 != 0)                       // 0x75913B
        goto tail;
    notify_state_end(g_EAEE6C->field_14 + 0x51C);  // 0x75914F
    if (*(uint32_t *)(g_EAEE6C->field_14 + 0x10A4) == 0xFFFFFFFFu) { // 0x75915D
        *(uint8_t *)(g_EAEE6C->field_14 + 0xEC0) = 1; // 0x759166
        msg_popup_atrco_window_swtex_007FFCE0();   // 0x75916D
        *(uint32_t *)(g_EAEE6C->field_14 + 0x10A4) = 0x0C; // 0x759172
        clWholeScene__member_007FC220();           // 0x75917C
    }
    self->state_30 = 1;                           // 0x759181

tail:                                             // 0x759185
    if ((int32_t)clScene__elapsed_frames() > 0)    // 0x75918D/94
        goto drawDebug;
    {
        uint32_t scene = g_EAEE6C->field_14;       // 0x7591B6
        uint32_t state = *(uint32_t *)(scene + 0x10A0);
        if (state != 0xFFFFFFFFu) {                // 0x7591C4
            uint32_t fn = g_stateTable_A621D8[state]; // 0x7591C9
            ((void (*)(uint32_t))fn)(scene);       // 0x7591D2 call edx
            *(uint32_t *)(scene + 0x1098) = 3;     // 0x7591D9
            *(uint32_t *)(scene + 0x1088) = 3;     // 0x7591DF
        }
    }

drawDebug:                                        // 0x7591FE
    {
        char text[0x100];                         // [ebp-0x104]
        crt_vsprintf_s_256_00607A30(text, (const char *)0x9F4990); // 0x75920F
        screen_label_append(g_EAF4A4, 0xAA, 0x64, text, 1.0f, 1.0f, 1.0f, 1.0f, 0); // 0x759269
        uint32_t index = 0;                       // [ebp-0x128]
        for (uint32_t x = 0xC8; x < 0xF0; x += 0x14) { // 0x759286 loop (2 iterations)
            crt_vsprintf_s_256_00607A30(text, (const char *)0x9B0F98,
                                        g_slotNameTable[index]); // 0x759299
            if (index == *(uint32_t *)(savedNode + 0x28)) // 0x7592AA
                screen_label_append(g_EAF4A4, x, 0x64, text,
                    g_colorA_0[0], g_colorA_0[1], g_colorA_0[2], g_colorA_0[3], 0); // 0x7592F1
            else
                screen_label_append(g_EAF4A4, x, 0x64, text,
                    g_colorB_0[0], g_colorB_0[1], g_colorB_0[2], g_colorB_0[3], 0); // 0x7592F1
            ++index;                              // 0x75930A
        }

        append_trace(sys, (const char *)0x9F49B8, 0x190, g_EC29C0); // 0x759349..3F2

        MsvcString temp;                          // [ebp-0x120]
        single_call_ios_base_vtable_init_0_00758920(&temp, g_EC2A08); // 0x759404
        append_trace(sys, temp.c_str(), 0x1A4, g_EC29C0);    // 0x75944F..4EB
        if (temp.capacity_14 >= 0x10) {            // 0x7594F1
            --g_liveBlockCount;                   // 0x759500
            free(temp.buffer_00);                 // 0x759507
        }
    }
    __security_check_cookie(g_securityCookie);    // 0x759518
}
    }
}
