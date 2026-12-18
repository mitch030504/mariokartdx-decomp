// socket - thin socket handle wrapper (symbol-map bucket).
#include "mkdx/net/socket.h"
namespace mkdx {
    namespace net {
// @lift 00719C60
// @this esi
// @class Socket
// @branches 1
// @indirect 1
// @extra 0x0 (handle is reached as [esi], no explicit displacement)
//
// if (handle >= 0) closesocket(handle); handle = -1.
// The lift tests the dword at [ESI] with `test eax,eax / js` - signed - so a
// negative descriptor (the closed sentinel) skips the import call. The import
// 0x009436F8 is the only indirect call; there are no direct guest calls.
void Socket::Close()
{
    if (handle >= 0)
        g_closesocket(handle);
    handle = -1;
}
    }
}
