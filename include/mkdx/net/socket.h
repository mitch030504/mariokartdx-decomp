#pragma once
// socket - thin socket handle wrapper (symbol-map bucket, 1 function).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// One guest object, `this` in ESI. Only field 0 is touched.
class Socket {
public:
    void Close();

    int32_t handle;  // +0x0 guest socket descriptor (-1 when closed)
};
    }
}
