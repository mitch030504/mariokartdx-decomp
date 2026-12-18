#pragma once
// alias_of_clNBGPGNRequestRoom - ICF aliases of clNBGPGNRequestRoom helpers
// (symbol-map bucket, 2 functions).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// 0x0071D3E0: -1 when the sync object is absent, else the helper result.
int RequestRoom_CheckSyncObject();
// 0x0071D560: marks which of four slots equals the test-mode singleton.
bool RequestRoom_MarkSlots();
    }
}
