// ---------------------------------------------------------------------------
// msg_batch68.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch68.h"
namespace mkdx {
    namespace stdx {
// @lift 00804760
// @this esi   (the host arrives in ecx and is copied to esi; index at [ebp+8])
// @class Host47
// @extra 0x08, 0x10C, 0x138   (reached by arithmetic / lea, not by a direct offset)
// @branches 5
// @indirect 4
bool namcamtex_setup_00804760(Host47 *self, std::int32_t index)
{
    if (index < 0 || index > 3)                             // 0080477E..00804785
        index = 0;                                         // 00804787

    char local18[0x18];                                    // [ebp-0x18]
    g_fn9434CC(local18, g_strA0DFBC, index);                // 0x009434CC at 0080479B

    OwnerEABAA8 *owner = g_ptrEABAA8;                       // 008047A1
    char *record = reinterpret_cast<char *>(self) + 0x58 + index * 0x144; // 008047B2

    bool ok;
    if (owner == nullptr) {                                 // 008047B8
        ok = false;                                        // 008047BA
    } else {
        void *recordVtable = *reinterpret_cast<void **>(record); // 008047C1
        void (*slot4)(void *) =
            *reinterpret_cast<void (**)(void *)>(
                static_cast<char *>(recordVtable) + 4);     // 008047C3
        slot4(record);                                     // 008047C8: call eax

        struct Desc44 {
            std::uint32_t _Field00;  // 0xD5
            std::uint32_t _Field04;  // 0x108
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
        desc44._Field00 = 0xD5;                             // 008047F5
        desc44._Field04 = 0x108;                            // 008047FC
        desc44._Field08 = 1;                               // 008047D1
        desc44._Field0C = 1;                               // 008047D4
        desc44._Field10 = 0x1C;                             // 00804803
        desc44._Field14 = 1;                               // 008047D7
        desc44._Field18 = 0;                               // 008047E8
        desc44._Field1C = 2;                               // 0080480A
        desc44._Field20 = 8;                               // 00804811
        desc44._Field24 = 0x10000;                          // 00804818
        desc44._Field28 = 0;                               // 008047EB

        void *vtable = static_cast<OwnerEABAA8 *>(owner)->_Field0; // 008047CA
        int first = static_cast<Vtable124 *>(vtable)->_Slot124(
            vtable, owner, &desc44, 0, &self->_Field138);   // 0080481F
        if (first < 0) {                                   // 00804823: jns
            ok = false;                                    // 00804825
        } else {
            struct Desc64 {
                std::uint32_t _Field00; // 0x1C
                std::uint32_t _Field04; // 4
                std::uint32_t _Field08; // 0
                std::uint32_t _Field0C; // 1
            } desc64;
            desc64._Field00 = 0x1C;                         // 00804840
            desc64._Field04 = 4;                            // 00804847
            desc64._Field08 = 0;                            // 0080484E
            desc64._Field0C = 1;                            // 00804855
            int second = static_cast<Vtable12C *>(vtable)->_Slot12C(
                vtable, owner, *reinterpret_cast<std::uint32_t *>(&self->_Field138),
                &desc64, &self->_Buf10C);                  // 0080485C
            if (second < 0) {                              // 00804860: js
                ok = false;                                // 00804825
            } else {
                self->_Field13C = 0xD5;                     // 00804862
                self->_Field140 = 0x108;                    // 0080486C
                self->_Byte135 = 1;                        // 00804876
                ok = true;                                 // 0080487D
            }
        }
    }

    // L_00804882: always stored, also on the failure paths.
    self->_Table8[index * 5] = record;                      // 00804888 (0x14-byte stride)
    __security_check_cookie();                             // 0x008C68A1 at 00804894
    return ok;
}
    }
}
