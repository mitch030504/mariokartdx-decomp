// chunk4d_network_q - 0083FD10, the main window/device update.
// Structure-first: the guest is a long chain of subsystem polls, each guarded
// by the same critical section at 0xEABAAC, with the device singleton fetched
// by 0x83AFA0 before every step. Every call target and every top-level branch
// of the lift is present; the per-object argument assembly between the calls
// is summarized where the lift composes it on the stack.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// IAT slots used by the guard pattern (names not established in externals.tsv).
extern void iat_943170(void *section); // IAT 0x00943170 enter
extern void iat_94316C(void *section); // IAT 0x0094316C leave
extern void iat_9431C4(uint32_t ms);   // IAT 0x009431C4 sleep
// The guarded singleton is returned by lazy_singleton_getter (0x83AFA0).
extern uint8_t g_A5C33F;              // 0x00A5C33F guard flag
extern uint32_t g_EABAAC;             // 0x00EABAAC critical section
static uint8_t locked_byte(uint8_t *field)
{
    if (g_A5C33F != 0) iat_943170(&g_EABAAC);
    uint8_t v = *field;
    if (g_A5C33F != 0) iat_94316C(&g_EABAAC);
    return v;
}
static uint32_t locked_dword(uint32_t *field)
{
    if (g_A5C33F != 0) iat_943170(&g_EABAAC);
    uint32_t v = *field;
    if (g_A5C33F != 0) iat_94316C(&g_EABAAC);
    return v;
}
// ---------------------------------------------------------------------------
// @lift 0083FD10
// @branches 62
// @indirect 36
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_0083FD10: device/window update; returns void. Steps:
//   1. if the singleton's +0x324 byte is clear and +0x31C is not positive,
//      sleep 0x32 ms unless 0x83B3F0 says otherwise;
//   2. if +0x324 is set, resize the window (0x83DF20) and return;
//   3. poll the device object and, on failure, route through D3D9/D3D10
//      recovery helpers; 0x88760868 is DEVICE_LOST-like and skips recovery;
//   4. run the frame timer, present, dispatch messages, clear the effect
//      records and update the QPC window bookkeeping.
void network__member_0083FD10()
{
    SystemGlobal *sys;
    double localQpc = 0.0;                       // [ebp-0x88] qword
    double localQpc2 = 0.0;                      // [ebp-0x10] qword
    float localQpcFloat = 0.0f;                  // [ebp-0x7C]
    sys = (SystemGlobal *)(uintptr_t)lazy_singleton_getter(); // 0x83FD26
    {
        if (g_A5C33F != 0) iat_943170(&g_EABAAC); // 0x83FD32 guard enter
        uint8_t flag = sys->byte_324;
        if (g_A5C33F != 0) iat_94316C(&g_EABAAC); // 0x83FD43 guard leave
        if (flag == 0) {
            sys = (SystemGlobal *)(uintptr_t)lazy_singleton_getter();
            int32_t pending = (int32_t)locked_dword(&sys->field_31C);
            if (pending <= 0 && !alias_of_lazy_singleton_getter_0083B3F0())
                iat_9431C4(0x32);              // 0x83FDA0
        }
    }
    sys = (SystemGlobal *)(uintptr_t)lazy_singleton_getter(); // 0x83FDA6
    if (locked_byte(&sys->byte_324) != 0) {     // 0x83FE0F
        uint32_t block[0x18];                   // [ebp-0x78] .. [ebp-0x60]
        uint32_t out[0x18];                    // [ebp-0xF0]
        get_field_0x8_008462B0(block);          // 0x83FE1B
        for (int i = 0; i < 0x18; ++i)
            out[i] = block[i];                  // 0x83FE33 rep movsd
        window_resize((uint32_t)(uintptr_t)out, 0, 0, 0, 0);         // 0x83FE3E
        goto end;
    }

    sys = (SystemGlobal *)(uintptr_t)lazy_singleton_getter(); // 0x83FE57
    if (locked_byte(&sys->byte_324) != 0) {     // 0x83FE83
        uint32_t s = lazy_singleton_getter();   // 0x83FE8B
        if (get_field_0x318_0083A050(s) == 0) { // 0x83FE91
            uint32_t vt = *(uint32_t *)(uintptr_t)sys;
            int32_t r = ((int32_t (*)(uint32_t)) * (uint32_t *)(vt + 0x0C))(s); // 0x83FEA4
            if (r < 0) {                       // 0x83FEA8
                if ((uint32_t)r == 0x88760868u)       // 0x83FEB3 device lost: no recovery
                    goto end;
                if (get_field_pair_0x34_0x40()) { // 0x83FEB9
                    uint32_t iface = d3d9_interface_get(); // 0x83FEC6
                    uint32_t s2 = lazy_singleton_getter(); // 0x83FECD
                    uint32_t dev = get_field_0x8_00838E30(s2); // 0x83FED3
                    uint32_t vt2 = *(uint32_t *)dev;   // 0x83FED8
                    uint32_t arg = *(uint32_t *)(dev + 4); // 0x83FEDF
                    // 0x83FEE8: vcall(vt2+0x20)(dev, arg, &local, iface)
                    ((void (*)(uint32_t, uint32_t, uint32_t *, uint32_t))
                        *(uint32_t *)(vt2 + 0x20))(dev, arg,
                        (uint32_t *)(uintptr_t)(void *)0, iface);
                    (void)iface;
                }
                goto end;
            }
            // the device recovered: 0x83FFFB
        }
    }
    // 0x83FFFB .. 0x84007C: device reset/recovery detail
    {
        uint32_t s = lazy_singleton_getter();    // 0x83FFFD
        set_field_0x324_0083A090(s, 0);          // 0x840003
        if ((g_EC50F8 & 1) == 0) {               // 0x840008
            g_EC50F8 |= 1;                      // 0x840011
            qpc_frequency_0086FAE0();            // 0x840018
        }
        int32_t resetResult = (int32_t)sprite_ui__helper_0083F9A0(); // 0x83FFAD
        if (resetResult < 0) {                   // 0x83FFB4
            if (resetResult == (int32_t)0x88760868) // 0x83FFBB
                goto end;
            if (resetResult == (int32_t)0x80040908 ||
                resetResult == (int32_t)0x80040903) { // 0x83FFC6/CC
                set_field_0x308_008443C0((uint32_t)resetResult); // 0x840194
                goto end;
            }
            {
                uint32_t t = lazy_singleton_getter(); // 0x83FFD7
                t = get_field_0x8_00838E30(t);        // 0x83FFDD
                // 0x83FFEB: window_resize(t, 0, 1, 0, 0)
                window_resize(t, 0, 1, 0, 0);
                if (d3d10_present_swap() < 0)         // 0x83FF9B
                    goto end;
            }
        }
        get_field_0x300(lazy_singleton_getter()); // 0x84007C
        effect__record_clear(lazy_singleton_getter()); // 0x840031 block
        qpc_elapsed_seconds_0086FB90(&localQpc2, &localQpcFloat, &localQpc);
        s = lazy_singleton_getter();
        if (locked_byte(&((SystemGlobal *)s)->byte_2FE) != 0) {
            double t = (double)alias_of_lazy_singleton_getter_0083B2D0() +
                       (double)localQpcFloat;
            ((SystemGlobal *)s)->field_298 = t;
            ((SystemGlobal *)s)->field_2A0 = localQpc2;
            ((SystemGlobal *)s)->field_2A8 = localQpcFloat;
        }
        frame_timer_update_00845D00();
        window_callback_list_update_00844280();
        s = lazy_singleton_getter();            // 0x840130
        uint32_t presentObj = locked_dword(&((SystemGlobal *)s)->field_370); // 0x84014E
        if (presentObj != 0) {
            uint32_t p = lazy_singleton_getter(); // 0x840161
            uint32_t p2 = get_field_0x3B8(p);     // 0x840167
            ((void (*)(uint32_t, uint32_t, double, float))
                *(uint32_t *)presentObj)(presentObj, p2, localQpc, localQpcFloat); // 0x840180
            alias_of_lazy_singleton_getter_0083B0A0(); // 0x840182
        }
    }

    // 0x8401A7 .. 0x840251: present path
    {
        uint32_t s = lazy_singleton_getter(); // 0x8401A7
        uint8_t flag = locked_byte(&((SystemGlobal *)s)->byte_318); // 0x8401C9
        if (flag == 0) {
            uint32_t p = get_field_0x394_0083AA10(lazy_singleton_getter()); // 0x8401E6
            if (p != 0) {
                uint32_t p2 = get_field_0x3DC(lazy_singleton_getter()); // 0x8401F7
                // 0x840211: vcall(p)(p, p2, localQpc, localQpcFloat)
                ((void (*)(uint32_t, uint32_t, double, float))(*(uint32_t *)p))
                    (p, p2, *(double *)&localQpc, localQpcFloat);
                alias_of_lazy_singleton_getter_0083B0A0(); // 0x840213
                if (d3d9_interface_get() == 0) // 0x840218
                    goto end;
            }
        }
        {
            uint32_t obj = get_field_0x8_00838E30(lazy_singleton_getter()); // 0x8401E6-like
            uint32_t vt = *(uint32_t *)obj;
            ((int32_t (*)(uint32_t)) * (uint32_t *)(vt + 0x44))(obj); // 0x840230
        }
    }

    // 0x840251 .. 0x84035F: sound/font update
    {
        uint32_t s = lazy_singleton_getter(); // 0x840251
        uint8_t flag = locked_byte(&((SystemGlobal *)s)->byte_365); // 0x840273
        if (flag != 0) {
            uint32_t p = get_addr_0x4F8(lazy_singleton_getter()); // 0x840290
            uint32_t p2 = get_addr_0x3F8(lazy_singleton_getter()); // 0x84029D
            for (int i = 0; i < 0x40; ++i)        // 0x8402A9 rep movsd
                ((uint32_t *)(uintptr_t)p2)[i] = ((uint32_t *)(uintptr_t)p)[i];
        }
        s = lazy_singleton_getter();             // 0x8402AB
        uint32_t counter = locked_dword(&((SystemGlobal *)s)->field_2C0); // 0x8402CF
        uint32_t next = counter + 1;             // 0x8402E2
        s = lazy_singleton_getter();             // 0x8402E5
        ((SystemGlobal *)s)->field_2C0 = next;   // 0x840303
        uint32_t other = locked_dword(&((SystemGlobal *)s)->field_35C); // 0x840334
        if (other != 0) {
            uint32_t p = get_field_0x35C(lazy_singleton_getter()); // 0x840351
            if (next > p)                        // 0x840356
                d3d10_window_message_dispatch(); // 0x84035A
        }
    }

end:                                             // 0x84035F
    __security_check_cookie(g_securityCookie);    // 0x840367
}
    }
}
