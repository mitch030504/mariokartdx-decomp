// ---------------------------------------------------------------------------
// clAppCameraBase.cpp - vtable install hook and parameter block init.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clAppCameraBase.h"
namespace mkdx {
// 0x0061C6B0 - install the clAppCameraBase vtable and, when the application
// camera registry exists, notify it about this camera.
// @lift 0061C6B0
// @this ecx
// @class clAppCameraBase
// @branches 1
// @indirect 0
void clAppCameraBase::InitBase()
{
    // vtable = 0x0099C894 (implicit in C++)
    if (g_appCameraRegistry != 0)           // 0x00EAD0B4
        UpdateCameraRegistry(this);        // 0x00405600
}
// 0x008314E0 - clear the three vectors and the four matrices of the
// parameter block (fov/aspect/near/far and the frustum/ortho tail are left
// untouched), then tail-call the default init 0x00831650.
// Original ABI: this in ECX (moved to EAX), block in EAX.
// @lift 008314E0
// @this eax
// @class CameraParams
// @branches 0
// @indirect 0
// @extra 0x00 (position base is a bare [eax] access, not a +offset)
// @delegated 0x04..0x130 (element-wise clears of the named vectors/matrices)
void ClearCameraParams(CameraParams *params)
{
    for (int i = 0; i < 3; ++i) {
        params->position[i] = 0.0f;         // +0x0000
        params->target[i] = 0.0f;           // +0x000C
        params->up[i] = 0.0f;               // +0x0018
    }
    for (int i = 0; i < 0x10; ++i) {
        params->matrix_world[i] = 0.0f;            // +0x0034
        params->matrix_view[i] = 0.0f;             // +0x0074
        params->matrix_projection[i] = 0.0f;       // +0x00B4
        params->matrix_view_projection[i] = 0.0f;  // +0x00F4
    }
    InitCameraParams(params);              // 0x00831650 (tail call)
}
}
