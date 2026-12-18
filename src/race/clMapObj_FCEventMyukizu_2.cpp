// ---------------------------------------------------------------------------
// clMapObj_FCEventMyukizu_2.cpp - reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clMapObj_FCEventMyukizu_2.h"
namespace mkdx {
extern const float kMapObjField74Start;  // 0x00A18600
extern const float kMapObjField74End;    // 0x00946778
// 0x00731700 - vtable slot 4: same shape as 007316C0 with a different final
// 0x74 constant.
// @lift 00731700
// @this esi   (esi = ecx at entry)
// @class clMapObj_FCEventMyukizu_2
// @branches 0
// @indirect 0
// @extra 0x74 (float stores are wrf32, not matched by the checker)
bool clMapObj_FCEventMyukizu_2::Slot4()
{
    field_74 = kMapObjField74Start;                  // +0x74
    uint32_t index = 3u % static_cast<uint32_t>(bitCount); // +0x68
    bitArray[index] &= ~(1u << index);                // +0x64
    MapObjectNotify();                              // 0x0072E840
    field_74 = kMapObjField74End;                     // +0x74
    return true;
}
}
