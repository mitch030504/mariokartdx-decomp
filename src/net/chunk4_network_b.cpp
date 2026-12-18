// chunk4_network_b - B17-net continuation, chunk 4 (menu state family).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
namespace {

// Calls the function pointer at `slotOffset` of the object's inner vtable.
// The lift passes the outer object as the first stack argument and `arg` as
// the second, with the inner object as the this pointer (ECX). Returns the
// callee's EAX.
void *InvokeSlot(void *object, uint32_t slotOffset, uint32_t arg)
{
    void *inner = *static_cast<void **>(object);
    void *(*fn)(void *, void *, uint32_t) =
        *reinterpret_cast<void *(*)(void *, void *, uint32_t)>(
            static_cast<uint8_t *>(inner) + slotOffset);
    return fn(inner, object, arg);
}

// Publishes the state derived from the active byte and the busy flag:
// active: busy ? 3 : 4, idle: busy ? 0 : 2.
void PublishState(NetMenuStateObject *object)
{
    if (object->byte_00 != 0)
        object->field_198 = object->field_19C != 0 ? 3 : 4;
    else
        object->field_198 = object->field_19C != 0 ? 0 : 2;
}

// Dispatching tail shared by the three variants: publish the state, run the
// +0x3C dispatcher and then its two follow-up slots on the result.
void DispatchState(NetMenuStateObject *object)
{
    void *result = InvokeSlot(object->field_3C, 0x30, object->field_198);
    InvokeSlot(result, 0x10, 0);
    InvokeSlot(result, 0x1C, 0);
}

}  // namespace
// @lift 00887EB0
// @this esi
// @class NetMenuStateObject
// @branches 3
// @indirect 4
// @extra 0x0
// @delegated 0x198 0x3C
//
// Menu state update variant A: notifies the +0x1B8 child with the +0x158
// value, publishes the state, dispatches it through +0x3C and marks the busy
// flag 1.
void network__member_00887EB0(NetMenuStateObject *object)
{
    InvokeSlot(object->field_1B8, 0x64, object->field_158);
    DispatchState(object);
    object->field_19C = 1;
}
// @lift 00887F40
// @this esi
// @class NetMenuStateObject
// @branches 3
// @indirect 4
// @extra 0x0
// @delegated 0x198 0x3C
//
// Menu state update variant B: same as 0x00887EB0 but the first call passes 0
// and the busy flag ends at 2.
void network__member_00887F40(NetMenuStateObject *object)
{
    InvokeSlot(object->field_1B8, 0x64, 0);
    DispatchState(object);
    object->field_19C = 2;
}
// @lift 00887FD0
// @this esi
// @class NetMenuStateObject
// @branches 3
// @indirect 4
// @extra 0x0
// @delegated 0x198 0x19C 0x3C
//
// Menu state update variant C: the first call goes to the +0x1BC child with
// the incoming EDX object's +0x10C dword; the busy flag is not rewritten.
void network__member_00887FD0(NetMenuStateObject *object, NetMenuAux *aux)
{
    InvokeSlot(object->field_1BC, 0x64, aux->field_10C);
    DispatchState(object);
}
    }
}
