// alias_of_clTestModeMenuNetwork - ICF alias of a clTestModeMenuNetwork helper.
#include "mkdx/net/alias_of_clTestModeMenuNetwork.h"
namespace mkdx {
    namespace net {
// The helper this alias forwards to (0x00717AF0, clTestModeMenuNetwork group).
void clTestModeMenuNetwork__helper_00717AF0(clTestModeMenuNetwork *self,
                                            clTestModeMenuNetwork *arg);
// @lift 0071CE40
// @branches 2
// @indirect 0
//
// Object arrives in EAX; no stack arguments, plain `ret`.
//   byte [self] = 0;
//   if (g_netSyncFlag != 0 && g_netSyncObject != 0)
//       clTestModeMenuNetwork__helper_00717AF0(g_testModeNetwork, self);
// The callee takes its receiver in EAX (g_testModeNetwork) and reads `self`
// from the stack - the same non-standard ABI the pilot documented for
// 0x00605730. Both globals are byte/dword tests, in that order.
void TestModeNetworkAliasHelper(clTestModeMenuNetwork *self)
{
    *reinterpret_cast<uint8_t *>(self) = 0;
    if (g_netSyncFlag != 0 && g_netSyncObject != 0)
        clTestModeMenuNetwork__helper_00717AF0(static_cast<clTestModeMenuNetwork *>(g_testModeNetwork), self);
}
    }
}
