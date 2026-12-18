// ---------------------------------------------------------------------------
// clSequenceKartSelect.cpp - kart-select sequence (vtable 0x009F56C4).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceKartSelect.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// Out-of-chunk globals touched by the teardown/init (declared locally so the
// self-check universe stays per-group).
extern void *g_menuStateEC29EC;       // 0x00EC29EC
extern void *g_menuStateEC29F0;       // 0x00EC29F0
extern void *g_sceneStateEC3730;      // 0x00EC3730
extern void *g_kartValueA;            // 0x00EB8F9C
extern void *g_kartValueB;            // 0x00EB8FDC
extern uint32_t g_securityCookie;     // 0x00A57ABC
void *ConstructKartSelectObject(void *memory);  // 0x007E4DF0
void Call00871E60(void *object);                 // 0x00871E60
// 0x00763BD0 - deleting destructor (slot 0).
// @lift 00763BD0
// @this esi   (esi = ecx at entry)
// @class clSequenceKartSelect
// @branches 1
// @indirect 1
clSequenceKartSelect *clSequenceKartSelect::Release(bool deleteThis)
{
    this->~clSequenceKartSelect();                 // 0x00763C00
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x00763C00 - destructor body: releases +0x30, +0x2C (menu-net helper) and
// +0x28 (clearing the [0xEAEE74] singleton), then restores the base vtable.
// @lift 00763C00
// @this esi   (esi = ecx at entry)
// @class clSequenceKartSelect
// @branches 3
// @indirect 2
clSequenceKartSelect::~clSequenceKartSelect()
{
    if (field30 != nullptr) {                      // +0x30
        void *object = field30;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        field30 = nullptr;
    }
    if (field2C != nullptr) {                      // +0x2C
        ReleaseSequenceNetSlots(field2C);          // 0x00765BA0
        field2C = nullptr;
    }
    if (field28 != nullptr) {                      // +0x28
        --g_liveBlockCount;                        // 0x00EAF02C
        g_sequenceNetState = nullptr;               // 0x00EAEE74
        ::operator delete(field28);                // [0x00943480]
        field28 = nullptr;
    }
}
// 0x00763CA0 - Init: allocates the 0x908-byte object at +0x30 and tears the
// scene/menu state down (release 0xCFC handle, mark 0xD15, then the menu scene
// flags).
// @lift 00763CA0
// @this esi   (esi = ecx at entry)
// @class clSequenceKartSelect
// @branches 5
// @indirect 2
void clSequenceKartSelect::Init()
{
    void *memory = AllocGuestBlock(0x908);          // 0x00830CA0
    field30 = memory != nullptr                    // +0x30
        ? ConstructKartSelectObject(memory)        // 0x007E4DF0
        : nullptr;
    if (g_menuStateEC29EC != nullptr) {             // 0x00EC29EC
        void *object = *static_cast<void **>(g_menuStateEC29EC);
        if (object != nullptr)
            Call00871E60(object);                  // 0x00871E60
    }
    if (g_menuStateEC29F0 != nullptr) {             // 0x00EC29F0
        uint8_t *state = static_cast<uint8_t *>(g_menuStateEC29F0);
        ReleaseCFCHandle(state + 0xCFC,
                         *reinterpret_cast<int32_t *>(state + 0xCFC)); // [0x009431C0]
        state[0xD15] = 1;
        CallIat00943180(*reinterpret_cast<void **>(state + 0xCFC));
        uint8_t *menu = static_cast<uint8_t *>(g_menuRoot);   // 0x00EC2A08
        uint8_t *holder = *reinterpret_cast<uint8_t **>(menu + 0x190);
        uint8_t *entry = *reinterpret_cast<uint8_t **>(holder + 0x34);
        if (entry[0x1C] != 0)
            *reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(g_sceneStateEC3730) + 0xDBC) = 1;
    }
}
// 0x00763D70 - vtable slot 2: copies two kart values into the player object,
// releases the 0xCFC handle and the +0x30 object.
// @lift 00763D70
// @this esi   (the object is re-loaded into esi from [ebp-4] at 0x00763E10)
// @class clSequenceKartSelect
// @branches 5
// @indirect 5
// @delegated 0x2D (written on the object at [0xEC29EC]; esi is reused)
void clSequenceKartSelect::Leave()
{
    uint8_t *player = static_cast<uint8_t *>(g_player); // 0x00EAEE5C
    *reinterpret_cast<void **>(player + 0xA4) = g_kartValueA;
    *reinterpret_cast<void **>(player + 0xA8) = g_kartValueB;
    if (g_menuStateEC29F0 != nullptr) {             // 0x00EC29F0
        uint8_t *state = static_cast<uint8_t *>(g_menuStateEC29F0);
        void *handle = *reinterpret_cast<void **>(state + 0xCFC);
        ReleaseCFCHandle(state + 0xCFC,
                         *reinterpret_cast<int32_t *>(state + 0xCFC)); // [0x009431C0]
        state[0xD15] = 0;
        CallIat00943180(handle);
        uint8_t *menu = static_cast<uint8_t *>(g_menuRoot);   // 0x00EC2A08
        uint8_t *holder = *reinterpret_cast<uint8_t **>(menu + 0x190);
        uint8_t *entry = *reinterpret_cast<uint8_t **>(holder + 0x34);
        if (entry[0x1C] != 0)
            *reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(g_sceneStateEC3730) + 0xDBC) = 0;
    }
    if (g_menuStateEC29EC != nullptr) {             // 0x00EC29EC
        uint8_t *state = static_cast<uint8_t *>(g_menuStateEC29EC);
        if (state[4] != 0) {
            uint8_t *object = *reinterpret_cast<uint8_t **>(state);
            if (object != nullptr) {
                uint8_t *sub = object + 4;
                CallIat00943170(sub);
                *reinterpret_cast<uint16_t *>(object + 0x2D) = 0;
                CallIat0094316C(sub);
            }
        }
    }
    if (field30 != nullptr) {                      // +0x30
        void *object = field30;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        field30 = nullptr;
    }
}
}
