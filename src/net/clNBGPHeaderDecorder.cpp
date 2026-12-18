// clNBGPHeaderDecorder - NBGP packet-header decoder (symbol-map class).
#include "mkdx/net/clNBGPHeaderDecorder.h"
namespace mkdx {
    namespace net {
// @lift 00849410
// @class clNBGPHeaderDecorder
// @branches 0
// @indirect 0
//
// The address appears in a run of function pointers (indirect dispatch
// table), so the signature is fixed by that table use, not by the body: the
// body only zeroes EAX and returns with `ret 8` (stdcall, two stack
// arguments, both unused). It is kept as a stub returning 0 - no behaviour is
// invented beyond what the bytes show.
int clNBGPHeaderDecorder::DecodeHeaderStub(uint32_t arg0, uint32_t arg1)
{
    (void)arg0;
    (void)arg1;
    return 0;
}
    }
}
