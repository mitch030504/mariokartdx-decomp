// clNBGPDisconnect - NBGP disconnect state holder.
#include "mkdx/net/clNBGPDisconnect.h"
namespace mkdx {
    namespace net {
// @lift 00716680
// @class clNBGPDisconnect
// @branches 1
// @indirect 0
//
// vtable slot 1 of clNBGPDisconnect (RTTI vftable 0x009EDE28), stdcall with
// `ret 8` (the object plus one 4-byte argument). The body touches no object
// field: it loads the stack argument, and returns it unchanged when it is
// negative, otherwise 0 (`test eax,eax / js` keeps the value, `xor eax,eax`
// zeroes the non-negative case). The role of the argument is not established;
// the structure is preserved exactly.
int clNBGPDisconnect::NormalizeCode(int code)
{
    if (code < 0)
        return code;
    return 0;
}
    }
}
