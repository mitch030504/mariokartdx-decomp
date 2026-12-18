// ---------------------------------------------------------------------------
// clAbnmlScreenCumber.cpp - ctor, deleting dtor, slot update and table bits.
//
// NOTE: this "group" mixes two objects of the same subsystem: the 0x9BE27C
// class constructed at 0x00648190 and the screen-cumber task that owns the
// bitset at +0x40/+0x44 (0x00721780/0x00721820). The class below keeps the
// union of the fields; the per-function notes say which offsets are really
// this-relative.
// ---------------------------------------------------------------------------
#include "mkdx/render/clAbnmlScreenCumber.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::OperatorNew;
void *g_raceScratch;                          // 0x00EAEE68
void *g_managerEAEE80;                        // 0x00EAEE80
void clAbnmlBaseDtor(void *object);             // 0x006416E0
void clAbnmlBaseInit(void *object, void *scene); // 0x00641D90
void ScreenEffectRemove(void *element);         // 0x00690B40
void *ConstructSubobject(void *owner, void *vtbl, void *arg); // 0x00847830
// 0x00648190 - constructor. Original ABI: this in EAX, owner argument in ECX.
// @lift 00648190
// @this eax
// @class clAbnmlScreenCumber
// @branches 0
// @indirect 0
clAbnmlScreenCumber::clAbnmlScreenCumber(void *owner)
{
    owner04 = owner;                      // +0x04
    field08 = 0;                          // +0x08
    field0C = 0.0f;                       // +0x0C
    field10 = 0.0f;                       // +0x10
    field14 = 0.0f;                       // +0x14
    field18 = 0;                          // +0x18
    field1C = 0.0f;                       // +0x1C
    field28 = 0;                          // +0x28
    field2C = 0;                          // +0x2C
    field30 = 0;                          // +0x30
    field34 = 0;                          // +0x34
    field38 = nullptr;                    // +0x38
    field20 = -1;                         // +0x20
    field24 = -1;                         // +0x24
    field3C = 0x16;                       // +0x3C
    field40 = 9;                          // +0x40
}
// 0x006481E0 - MSVC scalar deleting destructor (slot 0).
// @lift 006481E0
// @this esi   (esi = ecx at entry)
// @class clAbnmlScreenCumber
// @branches 1
// @indirect 1
void *clAbnmlScreenCumber::Release(bool deleteThis)
{
    clAbnmlBaseDtor(this);                // 0x006416E0
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                     // [0x00943480]
    }
    return this;
}
// 0x00648480 - keep the slot indices in sync with the scene object: when the
// scene reports +0x348, force index 9 and drop the old screen-effect element,
// and when the current id is not 0x16 remove its element too.
// Original ABI: this in ECX, scene on the stack.
// @lift 00648480
// @this edi   (edi = ecx at entry)
// @class clAbnmlScreenCumber
// @branches 4
// @indirect 0
// @delegatedGlobals 0xEAEE80,0xEAEE68
void clAbnmlScreenCumber::UpdateSlot(void *scene)
{
    clAbnmlBaseInit(scene, this);          // 0x00641D90
    if (*reinterpret_cast<u8 *>(static_cast<u8 *>(scene) + 0x348) == 0)
        return;
    if (field40 != 9) {                   // +0x40
        void *manager = g_managerEAEE80;  // 0x00EAEE80
        void *object = *reinterpret_cast<void **>(
            static_cast<u8 *>(manager) + 0x94);
        if (object != nullptr)
            ReleaseTableBits();           // 0x00721820
        field40 = 9;
    }
    s32 index = field3C;                  // +0x3C
    if (index == 0x16)
        return;
    void *scratch = g_raceScratch;         // 0x00EAEE68
    void *app = *reinterpret_cast<void **>(scratch);
    void *effect = *reinterpret_cast<void **>(static_cast<u8 *>(app) + 0xC28);
    void *element = *reinterpret_cast<void **>(static_cast<u8 *>(effect) + 0x7C);
    ScreenEffectRemove(static_cast<u8 *>(element) + index * 4); // 0x00690B40
}
// 0x00721780 - register one table index. The +0x38 subobject is built
// lazily; an already-set bit returns immediately; otherwise the table bits are
// released first, the bit is set and the +0x3C interface is notified with the
// two table pointers. Original ABI: this in ECX, index in EAX.
// @lift 00721780
// @this esi   (esi = ecx at entry)
// @class clAbnmlScreenCumber
// @branches 3
// @indirect 2
// @delegated 0x40,0x44 (bitset words and divisor)
void clAbnmlScreenCumber::RegisterAt(u32 index)
{
    if (field38 == nullptr) {             // +0x38
        void *created = OperatorNew(0x1C); // 0x00830CA0
        if (created != nullptr)
            created = ConstructSubobject(this, reinterpret_cast<void *>(0x007219B0), nullptr); // 0x00847830
        else
            created = nullptr;
        field38 = created;
    }

    u32 divisor = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(this) + 0x44);
    u32 word = index / divisor;
    u32 bitIndex = index % divisor;
    u32 *bitset = *reinterpret_cast<u32 **>(reinterpret_cast<u8 *>(this) + 0x40);
    if ((bitset[word] & (1u << bitIndex)) != 0)
        return;                           // already registered

    ReleaseTableBits();                   // 0x00721820
    divisor = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(this) + 0x44);
    word = index / divisor;
    bitIndex = index % divisor;
    bitset = *reinterpret_cast<u32 **>(reinterpret_cast<u8 *>(this) + 0x40);
    bitset[word] |= 1u << bitIndex;

    u8 *table = reinterpret_cast<u8 *>(0x00A9BAF8) + (index << 4);
    void *iface = reinterpret_cast<void *>(field3C); // +0x3C
    void **vtbl = *reinterpret_cast<void ***>(static_cast<u8 *>(iface) + 0x58);
    reinterpret_cast<void (*)(void *, void *)>(vtbl[5])(
        static_cast<u8 *>(iface) + 0x58, *reinterpret_cast<void **>(table + 8));
    void *iface2 = reinterpret_cast<void *>(field3C);
    void **vtbl2 = *reinterpret_cast<void ***>(static_cast<u8 *>(iface2) + 0x58);
    reinterpret_cast<void (*)(void *, void *, void *)>(vtbl2[5])(
        static_cast<u8 *>(iface2) + 0x58, *reinterpret_cast<void **>(table),
        *reinterpret_cast<void **>(table + 4));
}
// 0x00721820 - walk the 0xA9BB04 table; for every bit set in the +0x40
// bitset, clear it and notify the +0x3C interface with the table entry.
// @lift 00721820
// @this esi
// @class clAbnmlScreenCumber
// @branches 2
// @indirect 1
// @delegated 0x40,0x44 (bitset words and divisor)
void clAbnmlScreenCumber::ReleaseTableBits()
{
    u8 *table = reinterpret_cast<u8 *>(0x00A9BB04);
    for (u32 index = 0; table < reinterpret_cast<u8 *>(0x00A9BB84);
         table += 0x10, ++index) {
        u32 divisor = *reinterpret_cast<u32 *>(
            reinterpret_cast<u8 *>(this) + 0x44);
        u32 word = index / divisor;
        u32 bit = index % divisor;
        u32 *bitset = *reinterpret_cast<u32 **>(
            reinterpret_cast<u8 *>(this) + 0x40);
        if ((bitset[word] & (1u << bit)) == 0)
            continue;
        void *iface = reinterpret_cast<void *>(field3C); // +0x3C
        void **vtbl = *reinterpret_cast<void ***>(
            static_cast<u8 *>(iface) + 0x58);
        void *arg0 = *reinterpret_cast<void **>(table);
        void *arg1 = *reinterpret_cast<void **>(table - 4);
        reinterpret_cast<void (*)(void *, void *, void *)>(vtbl[5])(
            static_cast<u8 *>(iface) + 0x58, arg0, arg1);
        bitset[word] &= ~(1u << bit);
    }
}
}
