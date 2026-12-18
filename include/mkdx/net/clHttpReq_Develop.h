#pragma once
// clHttpReq_Develop - developer HTTP request object (RTTI vtables
// 0x009B6180 / 0x009B6194, 4 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clHttpReq_Develop {
public:
    // vtable slot 2 of 0x009B6180 (0x00605ED0).
    void StartRequest(int mode);
    // vtable slot 0 of 0x009B6180 (0x00606070): subobject at +0x1148.
    clHttpReq_Develop *dtor_009B6180(bool freeObject);
    // vtable slot 2 of 0x009B6194 (0x00606490): adjustor thunk, -0x1148.
    clHttpReq_Develop *vslot2_009B6194(bool freeObject);

    uint32_t field_14;    // +0x14  state, set to 2 on start
    uint32_t field_18;    // +0x18  state, set to 2 on start
    void *field_20;      // +0x20  receiver passed to 0x00485850
    uint8_t sub_1148[1];  // +0x1148 embedded subobject (vtable 0x009B36B8)
};
    }
}
