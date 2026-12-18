// ---------------------------------------------------------------------------
// clResultConquestClearBackAnimation.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clResultConquestClearBackAnimation.h"
namespace mkdx {
// 0x006BF6C0 - deleting destructor: runs the destructor body on this and,
// when bit 0 of the argument is set, decrements [0x00EAF02C] and frees the
// object. Returns the object pointer.
// @lift 006BF6C0
// @this esi
// @class clResultConquestClearBackAnimation
// @branches 1
// @indirect 1
void clResultConquestClearBackAnimation::Release(bool deleting)
{
    this->~clResultConquestClearBackAnimation();  // 0x006BF6F0
    if (deleting) {
        --g_eaf02c;                  // 0x00EAF02C
        FreeMemory(this);            // [0x00943480] (operator delete)
    }
}
// 0x006BF6F0 - destructor body (object in [ebp+8], kept in EBX):
// installs vtable 0x009DB4D0, stops the +0x84 helper's +0x74 object, then
// installs the base vtable 0x009DAB14 and releases the +0x88 weak record
// (which in turn releases the +0x84 strong pointer). The SEH chain and the
// inline release order follow the lift.
// @lift 006BF6F0
// @this ebx
// @class clResultConquestClearBackAnimation
// @branches 7
// @indirect 3
clResultConquestClearBackAnimation::~clResultConquestClearBackAnimation()
{
    ScopedSehFrame seh(0x00A57ABC);   // SEH cookie, handler 0x009151B5

    vtable = reinterpret_cast<void *>(0x009DB4D0);  // +0x0

    if (sub84 != nullptr && sub84->b74 != 0) {       // +0x84, helper +0x74
        fn_00403270();               // 0x00403270
        sub84->obj58.Call14(static_cast<int>(g_a9b438), 1);  // +0x58, vtable +0x14
        fn_00885CC0(sub84->sub08, 0); // 0x00885CC0, helper +0x08, ecx = 0
    }

    vtable = reinterpret_cast<void *>(0x009DAB14);  // +0x0 (base vtable)

    if (p88 != nullptr) {            // +0x88
        if (--p88->strong == 0) {    // [eax]
            AnimHelper *strong = sub84;  // +0x84
            if (strong != nullptr) {
                fn_00402CD0(strong); // 0x00402CD0
                --g_eaf02c;          // 0x00EAF02C
                FreeMemory(strong);  // [0x00943480]
            }
            RefCounted *weak = p88;  // +0x88
            sub84 = nullptr;         // +0x84
            if (weak->strong == 0 && weak->weak == 0) {
                --g_eaf02c;          // 0x00EAF02C
                FreeMemory(weak);    // [0x00943480]
            }
            p88 = nullptr;           // +0x88
        }
    }

    fn_00402CD0(static_cast<uint8_t *>(static_cast<void *>(this)) + 0x0C);  // +0xC
}
}
