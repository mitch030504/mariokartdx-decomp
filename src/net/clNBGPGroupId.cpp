// clNBGPGroupId - NBGP group-id holder.
#include "mkdx/net/clNBGPGroupId.h"
namespace mkdx {
    namespace net {
// @lift 00716620
// @this ecx
// @class clNBGPGroupId
// @branches 2
// @indirect 0
//
// vtable slot 1 (0x009EDE14), `ret 8` (object + two stack arguments).
//   if (step < 1) return step - 1;
//   if (field_04 != 1) return 0;
//   group_id = (int32_t)(int8_t)*src;
//   return 1;
// `step` is [ebp+0xC], `src` is [ebp+8]. The signed compare (`jge`) keeps
// the negative-step case returning step-1.
int clNBGPGroupId::SetGroupIdFromBuffer(const uint8_t *src, int step)
{
    if (step < 1)
        return step - 1;
    if (field_04 != 1)
        return 0;
    group_id = static_cast<int32_t>(static_cast<int8_t>(*src));
    return 1;
}
// @lift 00716650
// @this ecx
// @class clNBGPGroupId
// @branches 2
// @indirect 0
//
// vtable slot 2 (0x009EDE14), `ret 8`.
//   if (step < 1) return step - 1;
//   if (field_04 != 1) return 0;
//   *dst = (uint8_t)group_id;
//   return 1;
// Same guard as slot 1, but the id flows out of the object.
int clNBGPGroupId::StoreGroupIdToBuffer(uint8_t *dst, int step)
{
    if (step < 1)
        return step - 1;
    if (field_04 != 1)
        return 0;
    *dst = static_cast<uint8_t>(group_id);
    return 1;
}
    }
}
