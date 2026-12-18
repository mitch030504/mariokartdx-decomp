// ---------------------------------------------------------------------------
// clAppCameraManager.h - application camera registry/manager
// (vtable 0x0099C8FC, RTTI clAppCameraManager).
//
// The class keeps an MSVC std::string at +0x1C (buffer 0x1C, size 0x2C,
// capacity 0x30) and a per-camera array; the string accessor at 0x00405350 is
// the same SSO pattern as clNamCamSelectScene::GetString.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// One camera object in the manager's intrusive list; slot 1 receives the
// per-frame delta time.
class CameraViewObject {
public:
    virtual void Update(f32 dt);         // slot 1 (vtable +0x04)
};

class clAppCameraManager {
public:
    void *GetRegistryString();            // 0x00405350 (vtable slot 6)
    void UpdateAll(f32 dt);               // 0x00405590

    char string_buffer;                   // +0x001C MSVC std::string SSO buffer (0x10 bytes)
    u32 string_size;                      // +0x002C
    u32 string_capacity;                  // +0x0030
    GuestPtr field_48;                    // +0x0048 intrusive camera-list sentinel
};

} // namespace mkdx
