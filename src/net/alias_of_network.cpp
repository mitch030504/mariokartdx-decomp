// alias_of_network - ICF aliases of network helpers.
#include "mkdx/net/alias_of_network.h"
namespace mkdx {
    namespace net {
void helper_00483090(void *self, void *arg);  // externals: 0x00483090
void network_member_005BB770(uint32_t a0, uint32_t a1, uint32_t a2,
                             uint32_t a3, uint32_t a4, float a5,
                             uint32_t a6, uint32_t a7);  // externals: 0x005BB770
// @lift 00483060
// @this esi
// @class NetworkListHead
// @branches 0
// @indirect 0
//
// Re-initialises the intrusive list: the caller-side helper 0x00483090 runs
// first with (this, head->next), then the sentinel is made circular again
// (next/prev/self all point at itself) and the count is cleared.
void NetworkListHead::Reset()
{
    helper_00483090(this, head->next);
    head->next = head;
    head->prev = head;
    head->self = head;
    count = 0;
}
// @lift 004CCF40
// @this eax
// @class NetworkCallbackObject
// @branches 1
// @indirect 0
//
// Object arrives in EAX, one float stack argument (`ret 4`). When field_18
// is non-null it forwards eight values to 0x005BB770; the float argument is
// written over the top of the stack before the second push of field_18, so it
// lands between field_18 and field_24 in the argument list:
//   network_member_005BB770(f20, f28, f24, f50, f18, value, f8, f4);
// Nothing is returned (EAX is not written back).
void NetworkCallbackObject::Forward(float value)
{
    if (field_18 == 0)
        return;
    network_member_005BB770(field_20, field_28, field_24, field_50,
                            field_18, value, field_08, field_04);
}
    }
}
