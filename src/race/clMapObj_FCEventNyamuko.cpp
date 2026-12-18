// ---------------------------------------------------------------------------
// clMapObj_FCEventNyamuko.cpp - reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clMapObj_FCEventNyamuko.h"
namespace mkdx {
extern const float kMapObjField74Start;  // 0x00A18600
// 0x00731740 - vtable slot 4: same shape as 007316C0; the final 0x74 value is
// 0.0f (fldz).
// @lift 00731740
// @this esi   (esi = ecx at entry)
// @class clMapObj_FCEventNyamuko
// @branches 0
// @indirect 0
// @extra 0x74 (float stores are wrf32, not matched by the checker)
bool clMapObj_FCEventNyamuko::Slot4()
{
    field_74 = kMapObjField74Start;                  // +0x74
    uint32_t index = 3u % static_cast<uint32_t>(bitCount); // +0x68
    bitArray[index] &= ~(1u << index);                // +0x64
    MapObjectNotify();                              // 0x0072E840
    field_74 = 0.0f;                                 // +0x74
    return true;
}
}
