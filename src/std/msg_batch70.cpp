// ---------------------------------------------------------------------------
// msg_batch70.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch70.h"
namespace mkdx {
    namespace stdx {
// @lift 00804CD0
// @this esi   (the host arrives in ecx and is copied to esi; index at [ebp+8])
// @class Host48
// @extra 0x10C, 0x138, 0x6B0   (reached by arithmetic / lea, not by a direct offset)
// @branches 5
// @indirect 4
bool namcamtexsmall_setup_00804CD0(Host48 *self, std::int32_t index)
{
    if (index < 0 || index > 3)                             // 00804CEE..00804CF5
        index = 0;                                         // 00804CF7

    char local18[0x18];                                    // [ebp-0x18]
    g_fn9434CC(local18, g_strA0DFD4, index);                // 0x009434CC at 00804D0B

    OwnerEABAA8 *owner = g_ptrEABAA8;                       // 00804D11
    char *record = reinterpret_cast<char *>(self) + 0x700 + index * 0x144; // 00804D22

    bool ok;
    if (owner == nullptr) {                                 // 00804D2B
        ok = false;                                        // 00804D2D
    } else {
        void *recordVtable = *reinterpret_cast<void **>(record); // 00804D34
        void (*slot4)(void *) =
            *reinterpret_cast<void (**)(void *)>(
                static_cast<char *>(recordVtable) + 4);     // 00804D36
        slot4(record);                                     // 00804D3B: call eax

        struct Desc44 {
            std::uint32_t _Field00;  // 0x3A
            std::uint32_t _Field04;  // 0x48
            std::uint32_t _Field08;  // 1
            std::uint32_t _Field0C;  // 1
            std::uint32_t _Field10;  // 0x1C
            std::uint32_t _Field14;  // 1
            std::uint32_t _Field18;  // 0
            std::uint32_t _Field1C;  // 2
            std::uint32_t _Field20;  // 8
            std::uint32_t _Field24;  // 0x10000
            std::uint32_t _Field28;  // 0
        } desc44;
        desc44._Field00 = 0x3A;                             // 00804D68
        desc44._Field04 = 0x48;                             // 00804D6F
        desc44._Field08 = 1;                               // 00804D44
        desc44._Field0C = 1;                               // 00804D47
        desc44._Field10 = 0x1C;                             // 00804D76
        desc44._Field14 = 1;                               // 00804D4A
        desc44._Field18 = 0;                               // 00804D5B
        desc44._Field1C = 2;                               // 00804D7D
        desc44._Field20 = 8;                               // 00804D84
        desc44._Field24 = 0x10000;                          // 00804D8B
        desc44._Field28 = 0;                               // 00804D5E

        void *vtable = static_cast<OwnerEABAA8 *>(owner)->_Field0; // 00804D3D
        int first = static_cast<Vtable124 *>(vtable)->_Slot124(
            vtable, owner, &desc44, 0, &self->_Field138);   // 00804D92
        if (first < 0) {                                   // 00804D96: jns
            ok = false;                                    // 00804D98
        } else {
            struct Desc64 {
                std::uint32_t _Field00; // 0x1C
                std::uint32_t _Field04; // 4
                std::uint32_t _Field08; // 0
                std::uint32_t _Field0C; // 1
            } desc64;
            desc64._Field00 = 0x1C;                         // 00804DB3
            desc64._Field04 = 4;                            // 00804DBA
            desc64._Field08 = 0;                            // 00804DC1
            desc64._Field0C = 1;                            // 00804DC8
            int second = static_cast<Vtable12C *>(vtable)->_Slot12C(
                vtable, owner, *reinterpret_cast<std::uint32_t *>(&self->_Field138),
                &desc64, &self->_Buf10C);                  // 00804DCF
            if (second < 0) {                              // 00804DD3: js
                ok = false;                                // 00804D98
            } else {
                self->_Field13C = 0x3A;                     // 00804DD5
                self->_Field140 = 0x48;                     // 00804DDF
                self->_Byte135 = 1;                        // 00804DE9
                ok = true;                                 // 00804DF0
            }
        }
    }

    // L_00804DF5: always stored, also on the failure paths.
    self->_Table6B0[index * 5] = record;                    // 00804DFB (0x14-byte stride)
    __security_check_cookie();                             // 0x008C68A1 at 00804E0A
    return ok;
}
    }
}
