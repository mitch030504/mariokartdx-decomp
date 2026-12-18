// ---------------------------------------------------------------------------
// clMapObj_FCEventMyukizu.cpp - reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clMapObj_FCEventMyukizu.h"
namespace mkdx {
extern const float kMapObjField74Start;  // 0x00A18600
extern const float kMapObjField74End;    // 0x009F5F20
// 0x007316C0 - vtable slot 4: reset the 0x74 float, clear one bit of the
// bitmap at +0x64 (index 3 % +0x68), notify, and restore the 0x74 float.
// @lift 007316C0
// @this esi   (esi = ecx at entry)
// @class clMapObj_FCEventMyukizu
// @branches 0
// @indirect 0
// @extra 0x74 (float stores are wrf32, not matched by the checker)
bool clMapObj_FCEventMyukizu::Slot4()
{
    field_74 = kMapObjField74Start;                  // +0x74
    uint32_t index = 3u % static_cast<uint32_t>(bitCount); // +0x68
    bitArray[index] &= ~(1u << index);                // +0x64
    MapObjectNotify();                              // 0x0072E840
    field_74 = kMapObjField74End;                     // +0x74
    return true;
}
}
