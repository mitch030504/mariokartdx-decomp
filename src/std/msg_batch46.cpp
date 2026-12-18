// ---------------------------------------------------------------------------
// msg_batch46.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch46.h"
namespace mkdx {
    namespace stdx {
// @lift 006F7880
// @this esi   (this arrives in eax and is copied to esi)
// @class MsgInitGuard
// @branches 10
// @indirect 1
// @extra 0x38   (the four-slot array is walked through ebx = this + 0x38)
bool init_guard_006F7880(MsgInitGuard *self)
{
    // 006F7891: edx = 0, eax = 1, div [esi+0x60]
    std::uint32_t quotient = 1 / self->_Count60;
    std::uint32_t remainder = 1 % self->_Count60;
    std::uint32_t mask = 1u << remainder;                   // 006F789F: shl ebx, cl

    if ((self->_Bits5C[quotient] & mask) == 0) {            // 006F78A1: test [edi+eax*4], ebx
        bool flag = false;                                 // [ebp-1] = 0
        for (int i = 0; i < 4; ++i) {                       // 006F78CD: jne back to 006F78B8
            void *slot = self->_Slots38[i];                 // [ebx]
            if (kart_obj_helper_0068D240(slot) != 0)        // 0x0068D240 (slot in edi)
                flag = true;                               // 006F78C3
        }

        bool skip = false;
        if (g_wordEB8FA8 >= 3 || g_wordEB8F8C == 2) {       // 006F78D6, 006F78DF
            GuardOwner *owner = self->_Owner80;            // [esi+0x80]
            if (owner->_Field0->_Value130 < 0)              // 006F78F0: jge skips
                flag = true;
            if (owner->_Field4->_Value130 < 0)              // 006F7900: jge skips
                flag = true;
            if (owner->_Field8->_Value130 < 0)              // 006F7910: jl to the end
                skip = true;                               //   (does not set the flag)
        }

        if (!skip && !flag) {                               // 006F7916: cmp [ebp-1], 0
            clJugemu__reset_006F7BB0(self);                 // 0x006F7BB0 (edi = this)

            // 006F791F: manager = [this+0x38]; node = [manager+0x108];
            Manager38 *manager = reinterpret_cast<Manager38 *>(self->_Slots38[0]);
            Node108 *node = manager->_Node108;

            std::int32_t value;
            if (node->_Ptr0 != nullptr) {                   // 006F792C: je
                VtblHost *object = node->_Ptr0;
                void **vtable = object->_Vtbl0;             // 006F792E: edx = [ecx]
                std::int32_t (*slot5C)(VtblHost *, const char *) =
                    reinterpret_cast<std::int32_t (*)(VtblHost *, const char *)>(
                        vtable[0x5C / 4]);                  // 006F7930: eax = [edx+0x5C]
                value = slot5C(object, g_text9BE494);       // 006F7938: call eax
            } else {
                value = -1;                                // 006F793C: or eax, -1
            }
            self->_Word6C = value;                          // 006F793F

            std::uint32_t q = 1 / self->_Count60;           // 006F7949: div [esi+0x60]
            std::uint32_t r = 1 % self->_Count60;
            self->_Bits5C[q] |= 1u << r;                    // 006F795B: or [eax], edi
        }
    }

    // 006F7964: the bit test is redone on the (possibly updated) set.
    std::uint32_t q = 1 / self->_Count60;
    std::uint32_t r = 1 % self->_Count60;
    return (self->_Bits5C[q] & (1u << r)) != 0;             // 006F7978: setne al
}
    }
}
