// ---------------------------------------------------------------------------
// msg_batch66.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch66.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9790
// @this esi   (the host arrives in ecx and is copied to esi)
// @class PopupHost7F
// @extra 0x194   (table access with a double index, not counted by the checker)
// @branches 3
// @indirect 2
void popup_title_refresh_007F9790(PopupHost7F *self)
{
    void *owner178 = self->_Field178;                       // 007F979A ([ebp-4])
    State148Object *state148 =
        static_cast<State148Object *>(self->_Field148);     // 007F97A0 (ebx)

    Eaeeb8Object *category = g_ptrEAEEB8;                   // 007F97A9
    std::uint32_t v0 = category->_Field0;                   // 007F97B1 (pushed)
    void *v4 = category->_Field4;                           // 007F97B4 (ecx)
    std::uint32_t v8 = category->_Field8;                   // 007F97AE ([ebp-0x24], never read)
    (void)v8;
    std::uint32_t vC = category->_FieldC;                   // 007F97BA ([ebp-0x20], never read)
    (void)vC;
    std::uint32_t v10 = category->_Field10;                 // 007F97BD ([ebp-0x1C])

    struct Scratch {
        union {
            std::uint32_t _Word;
            float _Float;
        };
    };
    struct TextOut {
        std::uint32_t _Field0;   // [ebp-0x18]
        Scratch _Field4;         // [ebp-0x14]
        Scratch _Field8;         // [ebp-0x10]
        Scratch _FieldC;         // [ebp-0x0C]
        Scratch _Field10;        // [ebp-0x08]
    };
    TextOut out;

    itemcategory_record_get_006F4410(v4, &out, v0);        // 0x006F4410 at 007F97CC

    std::uint32_t offset;
    if (v4 == nullptr && out._Field0 - 0x86u <= 0x82u) {     // 007F97D1..007F97E4
        offset = out._Field8._Word + 0xCu;                  // 007F97E6 / 007F97E9
    } else {
        offset = out._Field8._Word + 8u;                    // 007F97EE / 007F97F1
    }

    out._Field4._Float = 0.0f;                              // 007F97FC (fst)
    out._Field8._Float = 0.0f;                              // 007F9802 (fstp)
    out._FieldC._Float = 1.0f;                              // 007F980D (fst)
    out._Field10._Float = 1.0f;                             // 007F9813 (fstp)

    void *base40 = static_cast<Owner178 *>(owner178)->_Data40; // 007F9805 / 007F980A
    out._Field0 = reinterpret_cast<std::uint32_t>(base40) + offset * 5 * 4; // 007F9816

    void *owner70 = static_cast<VtableAt8 *>(state148->_Field8)->_Owner70; // 007F97F6..007F97F9
    if (owner70 != nullptr) {                               // 007F981B
        std::uint32_t slotIndex =
            static_cast<Vtable70 *>(static_cast<SlotOwner70 *>(owner70)->_Vtable0)
                ->_Slot24(owner70, g_str9F6464);            // 007F9829
        std::uint32_t *record =
            static_cast<std::uint32_t *>(
                static_cast<SlotOwner70 *>(owner70)->_RecordTable1C) +
            slotIndex * 5;                                 // 007F982B..007F9834
        record[0] = out._Field0;                            // 007F983A
        record[1] = out._Field4._Word;                      // 007F983F
        record[2] = out._Field8._Word;                      // 007F9845
        record[3] = out._FieldC._Word;                      // 007F984B
        record[4] = out._Field10._Word;                     // 007F984E
    }

    // L_007F9851
    std::uint32_t index = self->_Field188;                  // 007F9851
    std::uint32_t base = self->_Field18C;                   // 007F985D
    SlotTarget66 *target =
        static_cast<SlotTarget66 *>(state148->_Field58);   // 007F9857
    std::uint32_t value = self->_Field194[base + index * 4]; // 007F9866
    value += v10;                                          // 007F986D
    target->_Slot14(&state148->_Field58, 0xA649D964u, value); // 007F987A
}
    }
}
