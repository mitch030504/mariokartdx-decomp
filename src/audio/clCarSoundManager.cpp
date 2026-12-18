// ---------------------------------------------------------------------------
// clCarSoundManager.cpp - reconstructed from the lift (B16-audio)
// ---------------------------------------------------------------------------
#include "mkdx/audio/audio.h"
namespace mkdx {
// 0x008EF8D0 - attach a named sound resource to a handle. Returns an
// HRESULT-style code. Handle in EDI, out slot on the stack (cdecl).
// @lift 008EF8D0
// @this none  (the handle is EDI; the out slot is a stack argument)
// @class none
// @branches 4
// @indirect 0
int32_t AttachSoundHandle(nus3::CHandle *handle, void **outTarget)
{
    if (g_soundReadyB != 0)
        return 0x80000002;                      // sound system not initialized
    if (g_soundReadyA == 0)
        return 0x80000003;
    if (handle == nullptr)
        return 0x80000005;                      // invalid argument

    void *target = nullptr;
    if (QuerySoundResource(&target, g_soundResourceTable) == 0)
        handle->assign(target);                // 0x008EFBE0
    if (outTarget != nullptr)
        *outTarget = target;
    return 0;
}
// 0x008EFBE0 - nus3::CHandle::assign: retarget a handle to a new refcounted
// object, releasing the old target. This in EAX, source in ESI.
// @lift 008EFBE0
// @this eax
// @class CHandle
// @branches 5
// @indirect 0
int32_t nus3::CHandle::assign(void *source)
{
    if (magic != 0x876500)                      // +0x0C
        return 0x80000020;                      // invalid handle

    if (targetType == g_handleTypeId) {          // +0x08
        if (target != nullptr && g_handleRefcountGate != 0) { // +0x04
            uint32_t *refcount = reinterpret_cast<uint32_t *>(
                static_cast<char *>(target) + 0x1C);
            if (*refcount != 0)
                --*refcount;
        }
        target = source;
        ++*reinterpret_cast<uint32_t *>(static_cast<char *>(source) + 0x1C);
        valid = 0;                              // +0x10
        return 0;
    }

    targetType = g_handleTypeId;
    target = source;
    ++*reinterpret_cast<uint32_t *>(static_cast<char *>(source) + 0x1C);
    valid = 0;
    return 0;
}
}
