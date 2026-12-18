// alias_of_clNBGPAttractSync - ICF alias of a clNBGPAttractSync helper.
#include "mkdx/net/alias_of_clNBGPAttractSync.h"
namespace mkdx {
    namespace net {
uint32_t helper_00717B40();  // externals: clNBGPAttractSync helper
// @lift 0071CFA0
// @this ecx
// @class clNBGPAttractSync
// @branches 7
// @indirect 0
//
// Object arrives in ECX, no stack arguments, boolean result in AL.
// When the object is the test-mode singleton the state comes from its global
// state word; otherwise the object must be a small index (unsigned <= 3), the
// net sync must be active and a sync object present, and the state is the
// result of helper_00717B40 (receiver in EAX). The function returns true only
// for state 2, 7 or 8 - written as a short-circuit chain, matching the three
// `cmp/je` pairs in the lift. The pointer compare against 3 is unsigned
// (`ja`) and is preserved.
bool AttractSyncStateIsReady(clNBGPAttractSync *self)
{
    uint32_t state;
    if (g_testModeNetwork == self) {
        state = g_testModeNetworkState;
    } else {
        if (reinterpret_cast<uintptr_t>(self) > 3)
            return false;
        if (g_netSyncFlag == 0)
            return false;
        if (g_netSyncObject == nullptr)
            return false;
        state = helper_00717B40();
    }
    return state == 2 || state == 7 || state == 8;
}
    }
}
