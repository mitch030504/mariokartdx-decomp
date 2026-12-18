// B12-render continuation 4: teardown of the six render singletons.
#include <cstdint>
#include "mkdx/render/RenderSubsys.h"
namespace render {
// @lift 00404E60
// @branches 6
// @indirect 6   (free thunk x4, vtable-slot releasing dtors x2)
// @delegatedGlobals 0x8FA778 0xA57ABC
// @cc cdecl 0
//
// Tears the six render singletons down in reverse creation order and returns
// true. The SEH frame (handler 0x8FA778, /GS cookie 0xA57ABC) is elided. The
// texture board releases its vtable, calls 0x42C4B0, drops the object counter,
// restores the clEffectBase vtable and is freed; the four middle singletons
// run their destructors, drop the counter and are freed; the manager and the
// camera manager are released through vtable slot 0 with the delete flag 1.
bool DestroyRenderSubsystems()
{
    void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(g_pfnFree); // 0x00943480
    void* board = g_textureBoard;                             // 0x00404E86 [0xEAD0C4]
    if (board != nullptr) {                                   // 0x00404E96
        *reinterpret_cast<void**>(board) = &g_vtableTextureBoard; // 0x0099F884
        render_textureboard_teardown_0042C4B0();              // 0x00404EA4
        --g_renderObjectCount;                                // 0x00404EB0 [0xEAF02C]
        *reinterpret_cast<void**>(board) = &g_vtableClEffectBase; // 0x00A10394
        freeFn(board);                                        // 0x00404EBD
        g_textureBoard = nullptr;                             // 0x00404EC2
    }
    void* vfx = g_vfxManager;                                 // 0x00404EC8 [0xEAD0C0]
    if (vfx != nullptr) {                                     // 0x00404ED0
        void** vt = *reinterpret_cast<void***>(vfx);
        reinterpret_cast<void (*)(void*, int)>(vt[0])(vfx, 1); // 0x00404ED8
        g_vfxManager = nullptr;                               // 0x00404EDA
    }
    void* subsys2 = g_renderSubsys2;                          // 0x00404EE0 [0xEAD0BC]
    if (subsys2 != nullptr) {                                 // 0x00404EE7
        DestroyRenderSubsystem(static_cast<RenderSubsystem2*>(subsys2)); // 0x00404EEC (0x004109E0)
        --g_renderObjectCount;                                // 0x00404EF1
        freeFn(subsys2);                                      // 0x00404EF8
        g_renderSubsys2 = nullptr;                            // 0x00404EFD
    }
    void* views = g_viewManager;                              // 0x00404F03 [0xEAD0B8]
    if (views != nullptr) {                                   // 0x00404F0A
        render_view_manager_dtor_00412E30(views);             // 0x00404F0F
        --g_renderObjectCount;                                // 0x00404F14
        freeFn(views);                                        // 0x00404F1B
        g_viewManager = nullptr;                              // 0x00404F20
    }
    void* camera = g_cameraManager;                           // 0x00404F26 [0xEAD0B4]
    if (camera != nullptr) {                                  // 0x00404F2E
        void** vt = *reinterpret_cast<void***>(camera);
        reinterpret_cast<void (*)(void*, int)>(vt[0])(camera, 1); // 0x00404F36
        g_cameraManager = nullptr;                            // 0x00404F38
    }
    void* manager = g_renderManager;                          // 0x00404F3E [0xEAD0B0]
    if (manager != nullptr) {                                 // 0x00404F45
        render_manager_dtor_00406A90(manager);                // 0x00404F4A
        --g_renderObjectCount;                                // 0x00404F4F
        freeFn(manager);                                      // 0x00404F56
        g_renderManager = nullptr;                            // 0x00404F5B
    }
    return true;                                              // 0x00404F61
}
}
