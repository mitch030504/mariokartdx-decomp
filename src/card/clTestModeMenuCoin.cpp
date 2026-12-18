// ---------------------------------------------------------------------------
// clTestModeMenuCoin.cpp - see clTestModeMenuCoin.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clTestModeMenuCoin.h"
namespace {

// Signed clamp helper matching the lifted min/max selection.
int32_t Clamp(int32_t v, int32_t lo, int32_t hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

} // namespace
// 0x0082D7E0 - allocate and initialise a coin menu entry.
// @lift 0082D7E0
// @this none  (the new object is returned in EAX)
// @class clTestModeMenuCoin
// @branches 2
// @indirect 0
clTestModeMenuCoin *clTestModeMenuCoin::Create()
{
    clTestModeMenuCoin *obj =
        static_cast<clTestModeMenuCoin *>(guest_new(0x38));
    if (obj != nullptr) {
        ConstructTestModeMenuTask(obj);          // 0x008071F0
        obj->vtable = 0x00A0FDF4;
        obj->anim_timer = 0.0f;
        obj->anim_speed = *reinterpret_cast<float *>(0x00A17800);
        obj->anim_phase = *reinterpret_cast<float *>(0x00A17800);
        if (g_menuRegistrar != nullptr)           // 0x00EAD0C8
            RegisterTestModeMenu(obj);           // 0x00806B50
    }
    return obj;
}
// 0x00810220 - vtable slot 3: copy the menu values into the TestMode record
// (each value clamped), then save the record.
// @lift 00810220
// @this ecx
// @class clTestModeMenuCoin
// @branches 8
// @indirect 0
void clTestModeMenuCoin::Configure()
{
    uint8_t *testmode = *reinterpret_cast<uint8_t **>(g_arcadeSys + 0x190);
    uint32_t *record = *reinterpret_cast<uint32_t **>(testmode + 0x34);

    record[1] = 1;                                   // +0x04
    record[4] = Clamp(static_cast<int32_t>(coin_count_1), 1, 0x13); // +0x10
    record[2] = Clamp(static_cast<int32_t>(coin_count_2), 1, 0x13); // +0x08
    record[3] = Clamp(static_cast<int32_t>(coin_count_3), 1, 0x13); // +0x0C
    record[5] = (coin_flag != 0) ? 1 : 0;             // +0x14

    SaveTestModeRecord(testmode + 0x30);             // 0x00600F20
}
// 0x0080F2C0 - build the coin menu record from the arcade singleton and lay
// the entry out. The symbol map calls this a deleting destructor, but the body
// writes the menu fields and calls the layout helpers.
// @lift 0080F2C0
// @this esi   (esi = ecx at entry)
// @class clTestModeMenuCoin
// @branches 1
// @indirect 0
void clTestModeMenuCoin::BuildMenu()
{
    if (*reinterpret_cast<uint32_t *>(0x00EAEC58) != 0)
        *reinterpret_cast<uint32_t *>(0x00A5C910) = 0xF;

    int32_t counter = *reinterpret_cast<int32_t *>(g_objectEC29C0 + 4);
    TestModeMenuInit(reinterpret_cast<void *>(list_head)); // 0x00807100, ECX = +4

    // Signed counter/26 via the 0x4EC4EC4F magic, then the lift's halving with
    // its sign fixup.
    int32_t scaled = static_cast<int32_t>(
        (static_cast<int64_t>(counter) * 0x4EC4EC4F) >> 32) >> 3;
    *reinterpret_cast<int32_t *>(list_head + 4) = scaled / 2;

    TestModeMenuLayout(this, 0x44); // 0x00807290, object in EAX

    uint8_t *arcade = g_arcadeSys;
    max_entries = 6;
    entry_index = 4;
    coin_count_2 = 2;
    coin_count_3 = 2;
    coin_count_1 = 3;
    coin_flag = 0;
    coin_count_1 = *reinterpret_cast<uint32_t *>(arcade + 0x10);
    coin_count_2 = *reinterpret_cast<uint32_t *>(arcade + 0x08);
    coin_count_3 = *reinterpret_cast<uint32_t *>(arcade + 0x0C);
    uint8_t *flagSource = *reinterpret_cast<uint8_t **>(arcade + 0x04);
    coin_flag = (flagSource[0] != 0) ? 1 : 0;
    enabled = (flagSource[0] == 0) ? 1 : 0;
}
