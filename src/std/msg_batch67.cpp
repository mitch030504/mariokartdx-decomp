// ---------------------------------------------------------------------------
// msg_batch67.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch67.h"
namespace mkdx {
    namespace stdx {
// @lift 007A3280
// @this edi   (the object is already in edi)
// @class HostA0
// @branches 1
// @indirect 8
void stamp_record_fill_007A3280(HostA0 *self)
{
    void *owner14 = self->_Field14;                         // 007A3292
    pool_commit_range(owner14, 2);                          // 0x00885CC0 at 007A329A

    struct Scratch {
        union {
            std::uint32_t _Word;
            float _Float;
        };
    };
    Scratch f4, f8, fC, f10;
    f4._Float = 0.0f;                                       // 007A32A7 (fst)
    f8._Float = 0.0f;                                       // 007A32AD (fstp)
    fC._Float = 1.0f;                                       // 007A32B8 (fst)
    f10._Float = 1.0f;                                      // 007A32C1 (fstp)

    char *base = static_cast<char *>(
        static_cast<ObjAt8C *>(self->_Field8C)->_Data40) + 0x168; // 007A32A1..007A32BB
    void *owner70 = static_cast<VtableAt14 *>(owner14)->_Owner70; // 007A32B5
    if (owner70 != nullptr) {                               // 007A32C6
        std::uint32_t index =
            static_cast<Vtable67 *>(static_cast<SlotOwner67 *>(owner70)->_Vtable0)
                ->_Slot24(owner70, g_str9FA810);            // 007A32D4
        std::uint32_t *record =
            static_cast<std::uint32_t *>(
                static_cast<SlotOwner67 *>(owner70)->_RecordTable1C) +
            index * 5;                                     // 007A32D6..007A32DC
        record[0] = reinterpret_cast<std::uint32_t>(base);  // 007A32E5
        record[1] = f4._Word;                               // 007A32E7
        record[2] = f8._Word;                               // 007A32ED
        record[3] = fC._Word;                               // 007A32F3
        record[4] = f10._Word;                              // 007A32F6
    }

    SlotTarget67 *target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x665B73BAu, 6);       // 007A330A
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x8E71215Bu, 2);       // 007A331D
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x177870E1u, 2);       // 007A3330
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x607F4077u, 5);       // 007A3343
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x1C73015Au, 1);       // 007A3356
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0x54D0A2FFu, 0);       // 007A3369
    target = static_cast<SlotTarget67 *>(self->_Field64);
    target->_Slot14(&self->_Field64, 0xEA07FFD5u, 3);       // 007A337C
    __security_check_cookie();                             // 0x008C68A1 at 007A3385
}
    }
}
