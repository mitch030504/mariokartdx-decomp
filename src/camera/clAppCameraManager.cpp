// ---------------------------------------------------------------------------
// clAppCameraManager.cpp
// ---------------------------------------------------------------------------
#include "mkdx/camera/clAppCameraManager.h"
#include "mkdx/camera/clNamCamSelectScene.h"    // Sub_00833670
namespace mkdx {
// 0x00405350 - vtable slot 6: string accessor. Initialise the string at
// +0x1C from the descriptor at 0x99C8A0 when empty; return the heap pointer
// for capacity >= 0x10, else the SSO buffer.
// @lift 00405350
// @this edi
// @class clAppCameraManager
// @branches 2
// @indirect 0
// @extra 0x1C (the buffer is reached through a lea into eax, never as [edi+0x1C])
void *clAppCameraManager::GetRegistryString()
{
    if (string_size == 0)                 // +0x2C
        Sub_00833670(&string_buffer, (void *)0x0099C8A0); // 0x00833670
    if (string_capacity >= 0x10)           // +0x30
        return *(void **)&string_buffer;  // +0x1C
    return &string_buffer;               // +0x1C
}
}
