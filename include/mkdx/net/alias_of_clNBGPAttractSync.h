#pragma once
// alias_of_clNBGPAttractSync - ICF alias of a clNBGPAttractSync helper
// (symbol-map bucket, 1 function).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPAttractSync;
// 0x0071CFA0: true when the sync state is 2, 7 or 8.
bool AttractSyncStateIsReady(clNBGPAttractSync *self);
    }
}
