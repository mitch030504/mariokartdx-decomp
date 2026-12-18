// ---------------------------------------------------------------------------
// clAppCameraBase.h - application camera base object.
//
// RTTI clAppCameraBase, vtable 0x0099C894, 2 slots. Size 0x1B0 (proven floor
// by the clProductCamera constructors): the object embeds the 0x1A8-byte
// camera parameter block at +4 (type corpus mkdx_camera_params_1a8).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// 0x1A8-byte camera parameter block (type corpus, CONFIRMED).
struct CameraParams {
    f32 position[3];                       // +0x0000
    f32 target[3];                         // +0x000C
    f32 up[3];                             // +0x0018
    f32 fov;                               // +0x0024
    f32 aspect;                            // +0x0028
    f32 near_plane;                        // +0x002C
    f32 far_plane;                         // +0x0030
    f32 matrix_world[0x10];                 // +0x0034
    f32 matrix_view[0x10];                  // +0x0074
    f32 matrix_projection[0x10];            // +0x00B4
    f32 matrix_view_projection[0x10];       // +0x00F4
    f32 frustum_planes[0x18];               // +0x0134
    u8 ortho_projection;                   // +0x0194
    u8 reserved_0195[3];                   // +0x0195
    f32 ortho_bounds[4];                   // +0x0198
};

// The application camera registry checked by 0x0061C6B0 (0x00EAD0B4).
extern GuestPtr g_appCameraRegistry;        // 0x00EAD0B4

class clAppCameraBase {
public:
    virtual ~clAppCameraBase();            // slot 0
    void InitBase();                       // 0x0061C6B0 (vtable install + registry hook)

    CameraParams params;                   // +0x0004 (0x1A8 bytes)
};

// 0x008314E0 - clear the parameter block and run its default init.
void ClearCameraParams(CameraParams *params);

// 0x00831650 - default initialisation of the camera parameters (this in EAX).
void InitCameraParams(CameraParams *params);

// 0x00405600 - registry hook called when the registry exists (role LIKELY:
// remove/refresh the camera entry).
void UpdateCameraRegistry(clAppCameraBase *camera);

} // namespace mkdx
