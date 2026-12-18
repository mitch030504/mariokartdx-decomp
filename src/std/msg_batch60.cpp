// ---------------------------------------------------------------------------
// msg_batch60.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch60.h"
namespace mkdx {
    namespace stdx {
// @lift 007A67F0
// @this edx   (the object is an argument, not a thiscall this; selector in eax)
// @class SelectorObject
// @extra 0x00   (owner pointer read with no displacement)
// @branches 9
// @indirect 10
void selector_slot_dispatch_007A67F0(std::uint32_t selector,
                                     SelectorObject *object)
{
    DispatchOwner58 *owner =
        static_cast<DispatchOwner58 *>(object->_Field0);   // 007A67F3: ecx = [edx]

    switch (selector) {                                    // 007A67F0: sub eax, 0 / dec chain
    case 0:
        if (object->_Field14 != 0) {                        // 007A68C4
            if (object->_Field14 != 1)                     // 007A68DD
                return;
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C738), 1); // 007A68F7
        } else {
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C734), 1); // 007A68DA
        }
        return;                                            // 007A68DC / 007A68F9
    case 1:
        if (object->_Field14 != 0) {                        // 007A6864
            if (object->_Field14 != 1)                     // 007A6892
                return;
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C738), 2); // 007A68AB
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C718), 1); // 007A68BD
        } else {
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C734), 2); // 007A687C
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C714), 1); // 007A688E
        }
        return;                                            // 007A6891 / 007A68C0
    case 2:
        if (object->_Field14 != 0) {                        // 007A6805
            if (object->_Field14 != 1)                     // 007A6832
                return;
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C738), 0); // 007A684B
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C740), 1); // 007A685D
        } else {
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C734), 0); // 007A681C
            owner->_Target58->_Slot14(&owner->_Target58, reinterpret_cast<std::uintptr_t>(g_ptrA9C73C), 1); // 007A682E
        }
        return;                                            // 007A6831 / 007A6860
    default:
        return;                                            // 007A6830
    }
}
    }
}
