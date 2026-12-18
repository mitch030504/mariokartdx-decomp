// ---------------------------------------------------------------------------
// clSequencePlayDemo.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequencePlayDemo.h"
#include "mkdx/ui/clSequenceManager.h"
#include "mkdx/ui/clAreaSelectAnimation.h"
namespace mkdx {
namespace {
struct VirtualObject {
    virtual void Release(int mode);
};
} // namespace
// 0x00766FB0 - constructor (this on the stack): runs the menu-net base
// constructor with name literal 0x009F5B64, installs vtable 0x009F5B7C,
// clears +0x30..+0x4C, copies two floats from [0x00EC2A34], allocates the
// +0x30 wrapper (4 bytes around a 0x82C block built by 0x00749A90) and the
// +0x34 0xA4-byte object (0x007E89D0, vtable 0x009F55FC), hashes [0x00A9F294]
// into +0x38, flags the scene manager and requests selector 2.
// @lift 00766FB0
// @this esi
// @class clSequencePlayDemo
// @branches 3
// @indirect 0
clSequencePlayDemo::clSequencePlayDemo()
    : clSequenceMenuNetBase(reinterpret_cast<const char *>(0x009F5B64))
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x00918D74

    // 0x00765A20 clSequenceMenuNetBase(className) runs in the init list
    // vtable = 0x009F5B7C (implicit)
    p30 = nullptr;                  // +0x30
    p34 = nullptr;                  // +0x34
    hash38 = 0;                     // +0x38
    b3C = 0;                        // +0x3C
    i40 = -1;                       // +0x40
    b4C = 0;                        // +0x4C
    void *scene = g_ec2a34;         // 0x00EC2A34
    f44 = *reinterpret_cast<float *>(static_cast<uint8_t *>(scene) + 0x10);  // +0x44
    f48 = *reinterpret_cast<float *>(static_cast<uint8_t *>(scene) + 0x14);  // +0x48

    uint32_t *holder = static_cast<uint32_t *>(AllocGuestBlock(4));  // 0x00830CA0
    if (holder != nullptr) {
        *holder = 0;
        void *block = AllocGuestBlock(0x82C);   // 0x00830CA0
        if (block != nullptr)
            *holder = reinterpret_cast<uint32_t>(BuildRaceBlock(block));  // 0x00749A90
        else
            *holder = 0;
    }
    p30 = holder;                   // +0x30
    hash38 = g_a9f294 ^ 0x75BCD15;   // +0x38, 0x00A9F294

    void *object = AllocGuestBlock(0xA4);   // 0x00830CA0
    if (object != nullptr) {
        ConstructCCSelectPanel(object, 1);      // 0x007E89D0
        *reinterpret_cast<void **>(object) = reinterpret_cast<void *>(0x009F55FC);
        p34 = object;               // +0x34
    } else {
        p34 = nullptr;              // +0x34
    }
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(static_cast<void *>(g_sceneManager)) + 0x2C) = 1;  // 0x00EAEE6C +0x2C
    fn_0071D340(2);                 // 0x0071D340
}
// 0x007670D0 - deleting destructor wrapper: runs the destructor and, when bit
// 0 of the argument is set, decrements [0x00EAF02C] and frees.
// @lift 007670D0
// @this esi
// @class clSequencePlayDemo
// @branches 1
// @indirect 1
void clSequencePlayDemo::Release(bool deleting)
{
    this->~clSequencePlayDemo();    // 0x00767100
    if (deleting) {
        --g_liveBlockCount;         // 0x00EAF02C
        FreeMemory(this);           // [0x00943480]
    }
}
// 0x00767100 - destructor body (this in ECX, kept in EBX): vtable 0x009F5B7C,
// releases +0x34 and +0x30, tears down the 0x00EC3748 object, flushes the
// +0x44/+0x48 floats when +0x4C is set, then (vtable 0x009F5948) releases the
// menu-net slots and the +0x28 helper, ending on the base vtable 0x009F4D2C.
// @lift 00767100
// @this ebx
// @class clSequencePlayDemo
// @branches 5
// @indirect 2
clSequencePlayDemo::~clSequencePlayDemo()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F80A3

    // vtable = 0x009F5B7C (implicit)
    if (p34 != nullptr) {            // +0x34
        static_cast<VirtualObject *>(p34)->Release(1);
        p34 = nullptr;
    }
    if (p30 != nullptr) {            // +0x30
        fn_007673A0();              // 0x007673A0
        p30 = nullptr;
    }
    fn_0060B390(g_ec3748);          // 0x0060B390, 0x00EC3748
    if (b4C != 0) {                 // +0x4C
        fn_004B7DD0(g_ec2a34, f44);       // 0x004B7DD0, +0x44, 0x00EC2A34
        fn_004B8000(g_ec2a34, f48);       // 0x004B8000, +0x48, 0x00EC2A34
        b4C = 0;
    }
    // vtable = 0x009F5948 (menu-net base, implicit)
    if (subObject2C != nullptr) {    // +0x2C
        ReleaseSequenceNetSlots(subObject2C);  // 0x00765BA0
        subObject2C = nullptr;
    }
    if (field28 != nullptr) {        // +0x28
        --g_liveBlockCount;         // 0x00EAF02C
        g_sequenceNetState = nullptr;  // 0x00EAEE74
        FreeMemory(field28);        // [0x00943480]
        field28 = nullptr;
    }
    // vtable = 0x009F4D2C (base, implicit)
}
// 0x00767200 - vtable slot 2: when [0x00EC2A0C] exists and its +0xDB8 byte is
// set, calls 0x0071C130 and clears the byte; then destroys the +0x44
// sub-object (0x00769740), flags [0x00EAD0AC]+6, tears down [0x00EC2A08] via
// 0x005F96E0 and [0x00EC2A04] via 0x006085D0, and releases the [0x00EAEE80]
// object (0x00749430 after clearing +0x44, 0x0078BD10 on the scene manager
// path).
// @lift 00767200
// @this esi
// @class clSequencePlayDemo
// @branches 4
// @indirect 0
// @extra 0x44
void clSequencePlayDemo::Teardown()
{
    void *g = g_cloneLoadOwner;      // 0x00EC2A0C
    if (g != nullptr && *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g) + 0xDB8) != 0) {
        fn_0071C130();              // 0x0071C130
        g = g_cloneLoadOwner;
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g) + 0xDB8) = 0;
    }
    fn_00769740(reinterpret_cast<uint8_t *>(this) + 0x44, 1);  // 0x00769740, +0x44
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_ead0ac) + 6) = 1;  // 0x00EAD0AC +6
    fn_005F96E0(g_ec2a08);           // 0x005F96E0, 0x00EC2A08
    fn_006085D0(*reinterpret_cast<void **>(0x00EC2A04));  // 0x006085D0, 0x00EC2A04
    if (g_eaee80 != nullptr) {       // 0x00EAEE80
        g_eaee80->f44 = 0;          // +0x44
        fn_00749430();              // 0x00749430
    }
    if (g_sceneManager != nullptr) { // 0x00EAEE6C
        fn_0078BD10();              // 0x0078BD10
        void *scene = *reinterpret_cast<void **>(0x00EC2A08);
        void *sub = *reinterpret_cast<void **>(static_cast<uint8_t *>(scene) + 4);
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(sub) + 0x14) = 0;
    }
}
// 0x00767290 - vtable slot 2 sibling: clears [0x00EC2A08]+0x1AC, posts
// 0x009B5068 through 0x00464670, calls 0x0076A380, optionally releases
// [0x00EC2A34], clears [0x00EAD0AC]+6, derives the four [0x00A9F2xx] hash
// globals from +0x38 and tail-calls 0x00768AC0.
// @lift 00767290
// @this esi
// @class clSequencePlayDemo
// @branches 2
// @indirect 0
void clSequencePlayDemo::InitGlobals()
{
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(static_cast<void *>(g_ec2a08)) + 0x1AC) = 0;  // 0x00EC2A08
    fn_00464670(reinterpret_cast<void *>(0x009B5068));  // 0x00464670
    if (fn_0076A380() != 0) {        // 0x0076A380
        if (g_ec2a34 != nullptr)     // 0x00EC2A34
            fn_004B7D00(0);         // 0x004B7D00
    }
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_ead0ac) + 6) = 0;  // 0x00EAD0AC +6

    uint32_t h = hash38;             // +0x38
    g_a9f29c = h ^ 0x1F123BB5;       // 0x00A9F29C
    g_a9f294 = h ^ 0x075BCD15;       // 0x00A9F294
    g_a9f298 = h ^ 0x159A55E5;       // 0x00A9F298
    g_a9f2a0 = h ^ 0x05491333;       // 0x00A9F2A0
    g_eaf480 = 0;                   // 0x00EAF480
    fn_00768AC0();                  // 0x00768AC0 (tail)
}
// 0x00767320 - vtable slot 3: when +0x4 is set, requests selector 5 if
// [0x00EAF4BC]+0x1A is set and returns; otherwise polls the +0x30 object,
// dispatches vtable slot 6 and either advances the attract manager
// (0x007496E0) or requests selector 0x39 when 0x00749600 reports true; every
// path ends in the menu-net phase advance 0x00765B50.
// @lift 00767320
// @this esi
// @class clSequencePlayDemo
// @branches 7
// @indirect 1
void clSequencePlayDemo::Slot3()
{
    if (flag_04 != 0) {              // +0x04
        void *ctx = g_eaf4bc;       // 0x00EAF4BC
        if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(ctx) + 0x1A) != 0)
            g_sequenceManager->field40 = reinterpret_cast<void *>(5);  // 0x00EAEE58 +0x40
        if (flag_04 != 0)            // re-check, as in the lift
            return;
    }
    fn_00749D20(*reinterpret_cast<void **>(p30));  // +0x30, 0x00749D20
    uint8_t *vtbl = *reinterpret_cast<uint8_t **>(this);
    bool (*slot6)(void *) = *reinterpret_cast<bool (**)(void *)>(vtbl + 0x18);  // vtable +0x18
    bool done = slot6(this);
    if (done) {
        if (g_eaee80 != nullptr) {  // 0x00EAEE80
            AttractPlayDemoTick();  // 0x007496E0
            fn_00765B50();          // 0x00765B50 (tail)
        }
    } else {
        if (g_eaee80 != nullptr && fn_00749600() != 0)  // 0x00749600
            g_sequenceManager->field40 = reinterpret_cast<void *>(0x39);  // +0x40
    }
    fn_00765B50();                  // 0x00765B50 (tail)
}
// 0x007496E0 - attract-mode helper: advances [0x00EC374C]'s object (vtable
// +0x1C), notifies [0x00EAEE68] through 0x00690830, then sets bit 0 of the
// first word of the [0x00EAEE80] bitset (the modulo of 0).
// @lift 007496E0
// @this none
// @branches 2
// @indirect 1
void AttractPlayDemoTick()
{
    void *object = *reinterpret_cast<void **>(g_ec374c);  // 0x00EC374C
    object = *reinterpret_cast<void **>(object);
    ManagerEAEE80 *manager = g_eaee80;  // 0x00EAEE80
    if (object != nullptr) {
        void *vtbl = *reinterpret_cast<void **>(object);
        void (*method)(void *) = *reinterpret_cast<void (**)(void *)>(
            static_cast<uint8_t *>(vtbl) + 0x1C);
        method(object);
    }
    void *task = g_eaee68;           // 0x00EAEE68
    if (task != nullptr)
        fn_00690830(*reinterpret_cast<void **>(task));  // 0x00690830

    uint32_t bit = 0;               // div 0 by the count: index 0, bit 0
    uint32_t *word = manager->bits58 + bit / manager->count5C;  // +0x58, +0x5C
    *word |= 1u << (bit % manager->count5C);
}
}
