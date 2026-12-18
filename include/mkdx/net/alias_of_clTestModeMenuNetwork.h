#pragma once
// alias_of_clTestModeMenuNetwork - ICF alias of a clTestModeMenuNetwork helper
// (symbol-map bucket, 1 function).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// The body receives its object in EAX (non-standard); modelled as a
// free function taking that object as the first argument.
void TestModeNetworkAliasHelper(clTestModeMenuNetwork *self);
    }
}
