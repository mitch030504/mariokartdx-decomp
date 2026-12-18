// clItemWanwan - the "Wanwan" item object.
#include "mkdx/net/clItemWanwan.h"
namespace mkdx {
    namespace net {
void clItemTeresa__effect_update();                    // externals: 0x006D6AA0
void CHandle__vtable_init_0076A420(void *handle, int a0, int a1);  // externals: 0x0076A420
void table_dispatch_006D6F10();                        // externals: 0x006D6F10
void clItemFireBall__state_update(float value);        // externals: 0x006D6F80
bool item_effect_slot_poll();                          // externals: 0x0068C750
void gameeffect__00690940(uint32_t a0, void *a1, uint32_t a2);  // externals: 0x00690940
void race_state_player_record_004911D0(uint32_t a0);   // externals: 0x004911D0
uint32_t *car_world_matrix_or_identity(void *car);     // externals: 0x00658EB0
void alias_0076A420_006D7AD0(void *self, void *a0, void *a1);  // externals: 0x006D7AD0
// @lift 006F3080
// @this esi
// @class clItemWanwan
// @branches 0
// @indirect 0
// @extra 0x148 (embedded handle base is a lea)
//
// vtable slot 17. Runs the base constructor clItemTeresa__effect_update and
// constructs the embedded handle at +0x148 with CHandle__vtable_init_0076A420
// (receiver = handle, arguments 0x3AF and -1).
void clItemWanwan::Vslot17()
{
    clItemTeresa__effect_update();
    CHandle__vtable_init_0076A420(sub_148, 0x3AF, -1);
}
// @lift 006F30C0
// @this esi
// @class clItemWanwan
// @branches 0
// @indirect 1
// @extra 0x148 (embedded handle base is a lea)
//
// vtable slot 43. Runs the base table_dispatch_006D6F10, calls virtual slot
// at vtable+0x124 with argument 6 (receiver this), then re-initialises the
// embedded handle at +0x148 with 0xB4 and -1.
void clItemWanwan::Vslot43()
{
    table_dispatch_006D6F10();
    void *vt = *reinterpret_cast<void **>(this);
    using Slot = void (*)(void *, int);
    Slot fn = *reinterpret_cast<Slot *>(static_cast<uint8_t *>(vt) + 0x124);
    fn(this, 6);
    CHandle__vtable_init_0076A420(sub_148, 0xB4, -1);
}
// @lift 006F30F0
// @this edi
// @class clItemWanwan
// @branches 2
// @indirect 1
//
// vtable slot 44, one float stack argument (`ret 4`). Forwards the float to
// clItemFireBall__state_update. Then, for the handle at +0x7C, takes its inner
// pointer at +0x4: when inner+0x14 is 1 and item_effect_slot_poll() is true,
// calls virtual slot at vtable+0x88 with arguments (2, 1).
void clItemWanwan::Vslot44(float value)
{
    clItemFireBall__state_update(value);
    void *handle = field_07C;
    uint32_t *inner = *reinterpret_cast<uint32_t **>(static_cast<uint8_t *>(handle) + 4);
    if (inner[5] == 1 && item_effect_slot_poll()) {
        void *vt = *reinterpret_cast<void **>(this);
        using Slot = void (*)(void *, int, int);
        Slot fn = *reinterpret_cast<Slot *>(static_cast<uint8_t *>(vt) + 0x88);
        fn(this, 2, 1);
    }
}
// @lift 006F3130
// @this ecx
// @class clItemWanwan
// @branches 0
// @indirect 0
//
// vtable slot 108. Calls gameeffect__00690940 with the object 0x100 in EAX,
// handle+0x48 on the stack and a zero second stack argument.
void clItemWanwan::Vslot108()
{
    gameeffect__00690940(0x100, static_cast<uint8_t *>(field_07C) + 0x48, 0);
}
// @lift 006F3150
// @this esi
// @class clItemWanwan
// @branches 4
// @indirect 2
//
// vtable slot 61, `ret 8`. When field_60 or field_70 is zero the countdown
// field_208 is decremented. While field_208 > 0 it calls virtual slot
// vtable+0xF8 with (a0, a1). Otherwise it calls virtual slot vtable+0xFC with
// (a0, a1, ediIn), then when g_raceState (0xEC2A3C) is non-null calls
// race_state_player_record_004911D0(field_068).
// The third argument of the 0xFC slot is whatever the caller left in EDI; it
// is modelled as an explicit parameter so nothing is invented.
void clItemWanwan::Vslot61(int a0, int a1, uint32_t ediIn)
{
    if (field_060 == 0 || field_070 == 0)
        --field_208;
    if (static_cast<int32_t>(field_208) > 0) {
        void *vt = *reinterpret_cast<void **>(this);
        using Slot = void (*)(void *, int, int);
        Slot fn = *reinterpret_cast<Slot *>(static_cast<uint8_t *>(vt) + 0xF8);
        fn(this, a0, a1);
        return;
    }
    void *vt = *reinterpret_cast<void **>(this);
    using Slot3 = void (*)(void *, int, int, uint32_t);
    Slot3 fn = *reinterpret_cast<Slot3 *>(static_cast<uint8_t *>(vt) + 0xFC);
    fn(this, a0, a1, ediIn);
    if (g_raceState != nullptr)
        race_state_player_record_004911D0(field_068);
}
// @lift 006F31C0
// @this esi
// @class clItemWanwan
// @branches 1
// @indirect 0
// @extra 0x148 (embedded handle base is a lea)
//
// vtable slot 91, `ret 8`. Clears field_60, the byte at +0xDF and field_70,
// re-initialises the embedded handle at +0x148 (0x3B4, -1), then when the
// byte at +0xE0 is zero copies three dwords (indices 8..10) of the matrix
// returned by car_world_matrix_or_identity(arg1) into field_A0..field_A8.
void clItemWanwan::Vslot91(int arg0, uint32_t arg1)
{
    (void)arg0;
    field_060 = 0;
    field_0DF = 0;
    field_070 = 0;
    CHandle__vtable_init_0076A420(sub_148, 0x3B4, -1);
    if (field_0E0 == 0) {
        uint32_t *m = car_world_matrix_or_identity(reinterpret_cast<void *>(arg1));
        field_0A0 = m[8];
        field_0A4 = m[9];
        field_0A8 = m[10];
    }
}
// @lift 006F3230
// @this esi
// @class clItemWanwan
// @branches 2
// @indirect 1
//
// vtable slot 92, `ret 8`. Calls alias_0076A420_006D7AD0(this, a0, a1). When
// a0+0x30 equals 0x15 or the bit 0x100 is set in a1+0x9E4, it calls virtual
// slot vtable+0x12C with argument 6. Otherwise it clears field_60, the byte at
// +0xDF and field_70 and copies matrix dwords 8..10 of
// car_world_matrix_or_identity(a1) into field_A0..field_A8.
void clItemWanwan::Vslot92(void *a0, void *a1)
{
    alias_0076A420_006D7AD0(this, a0, a1);
    uint32_t a0_30 = *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(a0) + 0x30);
    uint32_t a1_9E4 = *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(a1) + 0x9E4);
    if (a0_30 == 0x15 || (a1_9E4 & 0x100) != 0) {
        void *vt = *reinterpret_cast<void **>(this);
        using Slot = void (*)(void *, int);
        Slot fn = *reinterpret_cast<Slot *>(static_cast<uint8_t *>(vt) + 0x12C);
        fn(this, 6);
        return;
    }
    field_060 = 0;
    field_0DF = 0;
    field_070 = 0;
    uint32_t *m = car_world_matrix_or_identity(a1);
    field_0A0 = m[8];
    field_0A4 = m[9];
    field_0A8 = m[10];
}
    }
}
