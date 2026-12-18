// clHttpReq_Develop - developer HTTP request object.
#include "mkdx/net/clHttpReq_Develop.h"
#include "mkdx/net/clHttpAdministrator.h"
namespace mkdx {
    namespace net {
void clHttpRequestBase__vtable_init_00483BF0();  // externals: 0x00483BF0
// 0x00485850: receiver in ECX (field_20), second value in EDX (the
// subobject), one stack argument (0). Returns a dword.
uint32_t msg_result_00485850(void *receiver, void *edxArg, uint32_t stackArg);
// @lift 00605ED0
// @this ecx
// @class clHttpReq_Develop
// @branches 2
// @indirect 0
// @extra 0x1148 0x14 0x18 0x20 (only reached through ESI = ECX or with lea)
// @delegated 0x4 (ECX is reloaded with g_httpAdministrator at 0x605F00; the
// +0x4 store is clHttpAdministrator::field_04, not a field of this)
//
// vtable slot 2 of 0x009B6180, `ret 4`.
// A non-zero mode just clears g_httpAdministrator->field_04 and returns.
// Otherwise the subobject pointer is this+0x1148 (or 0 when this is null),
// msg_result_00485850 is called with field_20 as receiver, the subobject in
// EDX and one zero stack argument, field_14 and field_18 are set to 2, and
// g_httpAdministrator->field_04 receives the call result.
void clHttpReq_Develop::StartRequest(int mode)
{
    if (mode != 0) {
        g_httpAdministrator->field_04 = 0;
        return;
    }
    void *sub = this ? reinterpret_cast<uint8_t *>(this) + 0x1148 : nullptr;
    uint32_t result = msg_result_00485850(field_20, sub, 0);
    field_14 = 2;
    field_18 = 2;
    g_httpAdministrator->field_04 = result;
}
// @lift 00606070
// @this ecx
// @class clHttpReq_Develop
// @branches 1
// @indirect 1
// @extra 0x1148 (the subobject base stays in ESI; the member is named in the source)
//
// vtable slot 0 of 0x009B6180, `ret 4`, object returned in EAX.
// Stores the embedded subobject's vtable 0x009B36B8 at +0x1148, calls
// clHttpRequestBase__vtable_init_00483BF0, then if bit 0 of the flag is set
// decrements the live block counter and frees the outer object.
clHttpReq_Develop *clHttpReq_Develop::dtor_009B6180(bool freeObject)
{
    *reinterpret_cast<uint32_t *>(sub_1148) = 0x009B36B8;
    clHttpRequestBase__vtable_init_00483BF0();
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 00606490
// @this ecx
// @class clHttpReq_Develop
// @branches 0
// @indirect 0
//
// Adjustor thunk, no stack frame: ECX -= 0x1148 then tail-jumps to
// dtor_009B6180. The jump is a DCALL in the lift, so it counts as one call.
clHttpReq_Develop *clHttpReq_Develop::vslot2_009B6194(bool freeObject)
{
    clHttpReq_Develop *outer =
        reinterpret_cast<clHttpReq_Develop *>(reinterpret_cast<uint8_t *>(this) - 0x1148);
    return outer->dtor_009B6180(freeObject);
}
    }
}
