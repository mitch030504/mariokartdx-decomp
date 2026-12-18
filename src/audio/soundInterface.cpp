// ---------------------------------------------------------------------------
// soundInterface.cpp - sound interface binders and 3D node queries
//
// Reconstructed from the lifted bodies (lift/<VA>.c). The object layout is
// SoundInterface (nusoundCore.h); all calls through guest vtables are written
// with their byte slot because the interface is not fully established.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
namespace mkdx {
// 0x008F0200 - bind the +0x38 subobject of the interface. The resolver at
// subobject+0x04 is called first (this in ECX, four stack arguments); when it
// succeeds, the two interface pointers at vtable slots +0x0C/+0x10 are cached
// into +0x04/+0x08 and the subobject address is saved at +0x30.
// @lift 008F0200
// @this edi
// @class SoundInterface
// @branches 1
// @indirect 5
void BindPrimaryInterface(SoundInterface *self, uint32_t a, uint32_t b)
{
    void *sub = reinterpret_cast<void *>(static_cast<uintptr_t>(self->field38));
    using Resolve = uint32_t (*)(void *, uint32_t, uint32_t, uint32_t, uint32_t);
    Resolve resolve = *reinterpret_cast<Resolve *>(
        reinterpret_cast<uintptr_t>(sub) + 0x04);
    if (resolve(sub, b, a, 0, 0) != 0)
        return;
    self->field04 = CallVirtual(sub, 0x0C);
    self->field08 = CallVirtual(sub, 0x10);
    self->field30 = self->field38;
    void *cached = reinterpret_cast<void *>(
        static_cast<uintptr_t>(self->field30));
    self->field04 = CallVirtual(cached, 0x0C);
    self->field08 = CallVirtual(cached, 0x10);
}
// 0x008F04A0 - same binder for the +0x13C subobject (the second embedded
// interface of the object), caching into +0x04/+0x08 and saving the
// subobject address at +0x138.
// @lift 008F04A0
// @this edi
// @class SoundInterface
// @branches 1
// @indirect 5
void BindSecondaryInterface(SoundInterface *self, uint32_t a, uint32_t b)
{
    void *sub = reinterpret_cast<void *>(static_cast<uintptr_t>(self->field13C));
    using Resolve = uint32_t (*)(void *, uint32_t, uint32_t, uint32_t, uint32_t);
    Resolve resolve = *reinterpret_cast<Resolve *>(
        reinterpret_cast<uintptr_t>(sub) + 0x04);
    if (resolve(sub, b, a, 0, 0) != 0)
        return;
    self->field04 = CallVirtual(sub, 0x0C);
    self->field08 = CallVirtual(sub, 0x10);
    self->field138 = self->field13C;
    void *cached = reinterpret_cast<void *>(
        static_cast<uintptr_t>(self->field138));
    self->field04 = CallVirtual(cached, 0x0C);
    self->field08 = CallVirtual(cached, 0x10);
}
// 0x008F0900 - read the current position of a sound node. The handle must be
// releasable; the node's target then provides two 32-bit values through the
// vtable slots +0x98 and +0x9C and the result is first * 1000 / second.
// Returns 0x80000000 on any failure. ABI: handle in ESI, out pointer in EDI.
// @lift 008F0900
// @branches 4
// @indirect 2
int32_t GetSoundPositionMs(nus3::CHandle *handle, uint32_t *outMilliseconds)
{
    if (!outMilliseconds)
        return 0x80000000;
    *outMilliseconds = 0;
    if (CanReleaseHandle(handle))
        return 0x80000000;
    void *target = handle->target;
    uint32_t first = 0;
    uint32_t second = 0;
    if (CallVirtual1(target, 0x98, &first) != 0)
        return 0x80000000;
    if (CallVirtual1(target, 0x9C, &second) != 0)
        return 0x80000000;
    *outMilliseconds = first * 1000 / second;
    return 0;
}
// 0x008F0EE0 - queue the "koyf" command for one CHandle. The handle is
// validated with the inlined release guard; the command record carries the
// handle target and the argument as its value. Returns 0x80000019 when the
// guard fails, otherwise the queue result.
// @lift 008F0EE0
// @this esi
// @class CHandle
// @branches 6
// @indirect 1
int32_t ReleaseHandleCommand(nus3::CHandle *handle, uint32_t argument)
{
    if (handle->magic != 0x876500)
        return 0x80000019;
    if (!g_handleRefcountGate)
        return 0x80000019;
    if (handle->targetType != g_handleTypeId)
        return 0x80000019;
    if (handle->valid)
        return 0x80000019;
    if (!handle->target)
        return 0x80000019;
    void *target = handle->target;
    uint32_t targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slot = *reinterpret_cast<uint32_t *>(targetVtable + 0x08);
    if (reinterpret_cast<uint32_t (*)(void *)>(slot)(target) != 0)
        return 0x80000019;
    struct {
        uint32_t tag;                           // +0x00
        uint32_t size;                          // +0x04
        uint32_t source;                        // +0x08
        uint32_t field0C;                       // +0x0C untouched
        uint32_t value;                         // +0x10
    } command;
    command.tag = 0x666F796B;                    // "koyf"
    command.size = 4;
    command.source = reinterpret_cast<uint32_t>(target);
    command.value = argument;
    return QueueHandleCommand(
        reinterpret_cast<HandleCommand *>(&command), 0x14);
}
}
