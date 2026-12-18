#pragma once
// allnet_auth - All.Net authentication object (4 functions in this group).
// The object holds an active byte, a connection pointer, timing floats and
// retry counters; the connection is driven through virtual slots.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
extern void *g_messageSystem;  // 0x00AAAC3C error/message queue owner
class AllNetAuth {
public:
    void EmitResultMessage(void *object);  // 0x004018A0
    void Poll();                           // 0x00401960
    void Update();                         // 0x004019E0
    bool IsResultPending();                // 0x00462040

    uint8_t byte_00;    // +0x0  active flag
    void *field_04;    // +0x4  connection object (virtual slots)
    float field_0C;     // +0xC  timing ratio
    float field_10;     // +0x10 timing ratio
    int32_t field_14;   // +0x14 retry countdown
    int32_t field_18;   // +0x18
    int32_t field_1C;   // +0x1C timeout counter
    int32_t field_20;   // +0x20
    uint8_t byte_24;    // +0x24 state flag
};
extern AllNetAuth *g_allNetAuth;  // 0x00EC29FC
    }
}
