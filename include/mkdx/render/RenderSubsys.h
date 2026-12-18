#pragma once
// Render subsystem singleton table (B12-render continuation 4).
#include <stdint.h>
namespace render {
// Already reconstructed / in-batch helpers.
struct RenderSubsystem2;
// The six render singletons allocated by 0x00404CF0.
extern void* g_renderManager;   // 0x00EAD0B0 scene/render manager (0x5FB4)
extern void* g_cameraManager;   // 0x00EAD0B4 camera manager (0x54)
extern void* g_viewManager;     // 0x00EAD0B8 view manager (0x76C)
extern void* g_renderSubsys2;   // 0x00EAD0BC render subsystem (0x3AC)
extern void* g_vfxManager;      // 0x00EAD0C0 clVfxManager (0x40)
extern void* g_textureBoard;    // 0x00EAD0C4 clTextureBoard (0x106D0)
// Shared teardown machinery.
extern uint32_t g_renderObjectCount; // 0x00EAF02C decremented per released object
extern void*    g_pfnFree;           // 0x00943480 free/delete thunk
extern uint8_t  g_vtableTextureBoard; // 0x0099F884 clTextureBoard vtable
extern uint8_t  g_vtableClEffectBase; // 0x00A10394 clEffectBase vtable
bool DestroyRenderSubsystems(); // 0x00404E60
void DestroyRenderSubsystem(RenderSubsystem2* self); // 0x004109E0
void render_textureboard_teardown_0042C4B0();        // 0x0042C4B0
void render_view_manager_dtor_00412E30(void* views); // 0x00412E30
void render_manager_dtor_00406A90(void* manager);    // 0x00406A90
}
