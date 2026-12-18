// ---------------------------------------------------------------------------
// SoundManagerNu.cpp - 3D sound-node vector setters (0x008F0FF0-0x008F1226)
//
// Each function validates the nus3::CHandle it receives in EAX, then forwards
// three floats and a 4-character tag to 0x008ED120. The tag is the only
// difference between the four bodies:
//   0x008F0FF0 "up  "   0x008F1080 "targ"
//   0x008F1110 "velo"   0x008F11A0 "pos "
// ---------------------------------------------------------------------------
#include "mkdx/audio/SoundManagerNu.h"
namespace mkdx {
// 0x008F0FF0 - set the up vector ("up  ").
// @lift 008F0FF0
// @this esi   (esi = eax at entry: the handle)
// @class CHandle
// @branches 6
// @indirect 1
int32_t SetNodeUp(nus3::CHandle *handle, float x, float y, float z)
{
    if (handle->magic != 0x876500 ||              // +0x0C
        g_handleRefcountGate == 0 ||
        handle->targetType != g_handleTypeId ||   // +0x08
        handle->valid != 0 ||                     // +0x10
        handle->target == nullptr)                // +0x04
        return kSoundHandleInvalid;
    if (CallVirtual(handle->target, 0x08) != 0)
        return kSoundHandleInvalid;

    float vector[3] = { x, y, z };
    SetNodeVector(handle->target, vector, 0x20207075); // "up  "
    return 0;
}
// 0x008F1080 - set the target vector ("targ").
// @lift 008F1080
// @this esi   (esi = eax at entry: the handle)
// @class CHandle
// @branches 6
// @indirect 1
int32_t SetNodeTarget(nus3::CHandle *handle, float x, float y, float z)
{
    if (handle->magic != 0x876500 ||
        g_handleRefcountGate == 0 ||
        handle->targetType != g_handleTypeId ||
        handle->valid != 0 ||
        handle->target == nullptr)
        return kSoundHandleInvalid;
    if (CallVirtual(handle->target, 0x08) != 0)
        return kSoundHandleInvalid;

    float vector[3] = { x, y, z };
    SetNodeVector(handle->target, vector, 0x67726174); // "targ"
    return 0;
}
// 0x008F1110 - set the velocity vector ("velo").
// @lift 008F1110
// @this esi   (esi = eax at entry: the handle)
// @class CHandle
// @branches 6
// @indirect 1
int32_t SetNodeVelocity(nus3::CHandle *handle, float x, float y, float z)
{
    if (handle->magic != 0x876500 ||
        g_handleRefcountGate == 0 ||
        handle->targetType != g_handleTypeId ||
        handle->valid != 0 ||
        handle->target == nullptr)
        return kSoundHandleInvalid;
    if (CallVirtual(handle->target, 0x08) != 0)
        return kSoundHandleInvalid;

    float vector[3] = { x, y, z };
    SetNodeVector(handle->target, vector, 0x6F6C6576); // "velo"
    return 0;
}
// 0x008F11A0 - set the position vector ("pos ").
// @lift 008F11A0
// @this esi   (esi = eax at entry: the handle)
// @class CHandle
// @branches 6
// @indirect 1
int32_t SetNodePosition(nus3::CHandle *handle, float x, float y, float z)
{
    if (handle->magic != 0x876500 ||
        g_handleRefcountGate == 0 ||
        handle->targetType != g_handleTypeId ||
        handle->valid != 0 ||
        handle->target == nullptr)
        return kSoundHandleInvalid;
    if (CallVirtual(handle->target, 0x08) != 0)
        return kSoundHandleInvalid;

    float vector[3] = { x, y, z };
    SetNodeVector(handle->target, vector, 0x20736F70); // "pos "
    return 0;
}
}
