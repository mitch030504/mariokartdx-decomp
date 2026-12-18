// ---------------------------------------------------------------------------
// msg_batch57.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch57.h"
namespace mkdx {
    namespace stdx {
// @lift 00782500
// @this edi   (no prologue: the object is already in edi)
// @class DispatchOwner
// @extra 0x0C   (text context address, reached by lea only)
// @branches 3
// @indirect 8
void state_text_refresh_00782500(DispatchOwner *self)
{
    // The result is tested on its low byte only (cmp al, 2 / cmp al, 4).
    std::uint32_t result =
        self->_State64->_Slot20(&self->_State64, 0x1381B415u); // 00782511
    if (static_cast<std::uint8_t>(result) != 2 &&
        static_cast<std::uint8_t>(result) != 4)                // 00782515 / 00782519
        return;                                               // 0078264B

    ++self->_Index8C;                                         // 0078251F
    if (self->_Index8C == 0) {                                 // 00782533: je 0x7825c6 (zf from inc)
        self->_State64->_Slot14(&self->_State64, 0x29B8CCDFu, 1u); // 007825CF
        self->_State64->_Slot14(
            &self->_State64, 0x55D9E904u,
            static_cast<std::uint32_t>(self->_Index8C + 1));   // 007825E8
        print_4032E0(&self->_Text0C, g_format9F70E0,
                     self->_Owner94->_Data40);                  // 0x004032E0 at 007825FC
        print_4032E0(&self->_Text0C, g_format9F70EC,
                     self->_Owner94->_Data40);                  // 0x004032E0 at 00782613
        self->_State64->_Slot14(
            &self->_State64, 0x501857DAu,
            (self->_Flag90 != 0 ? 1u : 0u) + 4u);               // 00782636
        self->_State64->_Slot14(&self->_State64, 0x1381B415u, 1u); // 00782649
    } else {
        self->_State64->_Slot14(
            &self->_State64, 0x29B8CCDFu,
            static_cast<std::uint32_t>(self->_Index8C + 1));   // 00782542
        const std::uint32_t *recordA =
            static_cast<const std::uint32_t *>(self->_Owner94->_Data40) +
            g_dispatchTableA_99043C[self->_Index8C] * 5;       // 0078254A..0078255D
        print_4032E0(&self->_Text0C, g_format9F70E0,
                     recordA);                                 // 0x004032E0 at 00782569
        self->_State64->_Slot14(
            &self->_State64, 0x55D9E904u,
            static_cast<std::uint32_t>(self->_Index8C));       // 00782584
        const std::uint32_t *recordB =
            static_cast<const std::uint32_t *>(self->_Owner94->_Data40) +
            g_dispatchTableB_990438[self->_Index8C] * 5;       // 0078258C..0078259F
        print_4032E0(&self->_Text0C, g_format9F70EC,
                     recordB);                                 // 0x004032E0 at 007825AB
        self->_State64->_Slot14(&self->_State64, 0x1381B415u, 2u); // 007825C1
    }
}
    }
}
