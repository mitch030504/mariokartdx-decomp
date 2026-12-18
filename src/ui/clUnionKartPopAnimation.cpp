// ---------------------------------------------------------------------------
// clUnionKartPopAnimation.cpp - union-kart pop animation object
// (vtable 0x009DC0B8). The initialiser and the deleting destructor are
// reconstructed; the 0x006C9D30 state machine is recorded as deferred in
// REPORT.md (the symbol map calls it `dtor`, but its switch over +0x94 and
// its repeated 0x94 state writes make it a per-frame update, not a dtor).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clUnionKartPopAnimation.h"
namespace mkdx {
void SharedPtrDecref(void *controlBlock);        // 0x00606C50
void RefcountReleaseObject(void *object);        // 0x0060D900
void BaseObjectDtor(void *object);               // 0x00402CD0
// 0x006C5350 - initialises three sub-objects of the stack argument: the
// shared pointer at +0xC4 (vtable 0x9DC0B8 then 0x9DAB14), the refcounted
// object at +0x84 and the base object at +0xC. No branches.
// @lift 006C5350
// @this none   (the object arrives on the stack, in EDI)
// @class clUnionKartPopAnimation
// @branches 0
// @indirect 0
void ConstructUnionKartPopAnimation(void *object)
{
    uint8_t *bytes = static_cast<uint8_t *>(object);
    void *shared = bytes + 0xC4;        // +0xC4
    *reinterpret_cast<void **>(shared) = reinterpret_cast<void *>(0x009DC0B8);
    SharedPtrDecref(static_cast<uint8_t *>(shared) + 0x8C);  // 0x00606C50, this = +0x8C of the sub-object
    *reinterpret_cast<void **>(shared) = reinterpret_cast<void *>(0x009DAB14);
    RefcountReleaseObject(static_cast<uint8_t *>(shared) + 0x84); // 0x0060D900
    BaseObjectDtor(static_cast<uint8_t *>(shared) + 0x0C);        // 0x00402CD0
    *reinterpret_cast<void **>(bytes) = reinterpret_cast<void *>(0x009DAB14);
    RefcountReleaseObject(bytes + 0x84);                          // 0x0060D900
    BaseObjectDtor(bytes + 0x0C);                                 // 0x00402CD0
}
// 0x006C9B70 - MSVC scalar deleting destructor (slot 0, `ret 4`): tears down
// the +0x8C shared pointer, the +0x84 refcounted object and the +0xC base
// object, then frees when the flag's bit 0 is set.
// @lift 006C9B70
// @this esi   (esi = ecx at entry)
// @class clUnionKartPopAnimation
// @branches 1
// @indirect 1
// @extra 0x0C, 0x84, 0x8C (sub-objects reached with lea)
clUnionKartPopAnimation *clUnionKartPopAnimation::Release(bool deleteThis)
{
    SharedPtrDecref(reinterpret_cast<uint8_t *>(this) + 0x8C);  // 0x00606C50
    RefcountReleaseObject(reinterpret_cast<uint8_t *>(this) + 0x84); // 0x0060D900
    BaseObjectDtor(reinterpret_cast<uint8_t *>(this) + 0x0C);       // 0x00402CD0
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x006C9D00 - slot 2: true when the active byte at +0x80 is set and the
// +0x8C object's vtable slot 1 returns non-zero.
// @lift 006C9D00
// @this ecx
// @class clUnionKartPopAnimation
// @branches 2
// @indirect 1
bool clUnionKartPopAnimation::Slot2()
{
    if (field80 == 0)                  // +0x80
        return false;
    PopAnimationTarget *object = static_cast<PopAnimationTarget *>(field8C); // +0x8C
    return object->TargetSlot1();      // [vtable+0x04]
}
}
