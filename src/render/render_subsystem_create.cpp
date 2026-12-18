// B12-render continuation 6, render group: creation of the six render
// singletons (0x00404CF0). The SEH frame and the /GS cookie are
// compiler-generated and omitted.
#include <cstdint>
#include "mkdx/render/RenderSubsys.h"
namespace render {
// Out-of-batch / later in-batch constructors (tools/externals.tsv).
void* OperatorNew(unsigned size);                     // 0x00830CA0
void* clRenderManager__ctor(void* self);              // 0x00406330 (this on the stack)
void* render_subsys_ctor_00405380(void* self);        // 0x00405380
void* render_view_manager_ctor_004124C0(void* self);  // 0x004124C0
void* render_subsys3_ctor_00410680(void* self);       // 0x00410680
void* clVfxManager_ctor_005E5080(void* self);         // 0x005E5080
void  clTextureBoard_base_ctor_00838B20(void* self);  // 0x00838B20 (this in EDX)
// @lift 00404CF0
// @branches 6
// @indirect 0
// @cc cdecl 0 (returns the bool in AL)
//
// Allocates and constructs the six render singletons in table order and
// stores them at 0xEAD0B0..0xEAD0C4. Each allocation is null-checked before its
// constructor runs; a failed allocation stores null. The texture board is the
// special case: 0x106D0 bytes, base ctor, vtable 0x99F884 written at +0, and
// the eight context words +0x10620..+0x1063C cleared. Always returns true.
bool RenderSubsystemCreate()
{
    {
        void* p = OperatorNew(0x5FB4);                     // 00404D19
        g_renderManager = p ? clRenderManager__ctor(p) : nullptr; // 00404D2E
    }
    {
        void* p = OperatorNew(0x54);                       // 00404D3E
        g_cameraManager = p ? render_subsys_ctor_00405380(p) : nullptr; // 00404D55
    }
    {
        void* p = OperatorNew(0x76C);                      // 00404D68
        g_viewManager = p ? render_view_manager_ctor_004124C0(p) : nullptr; // 00404D7F
    }
    {
        void* p = OperatorNew(0x3AC);                      // 00404D92
        g_renderSubsys2 = p ? render_subsys3_ctor_00410680(p) : nullptr; // 00404DA9
    }
    {
        void* p = OperatorNew(0x40);                       // 00404DB9
        g_vfxManager = p ? clVfxManager_ctor_005E5080(p) : nullptr; // 00404DD0
    }
    {
        void* p = OperatorNew(0x106D0);                    // 00404DE3
        if (p) {
            clTextureBoard_base_ctor_00838B20(p);          // 00404DF1 (this in EDX)
            *reinterpret_cast<uint32_t*>(p) = reinterpret_cast<uint32_t>(&g_vtableTextureBoard); // 00404DF6 vtable
            for (unsigned off = 0x10620; off <= 0x1063C; off += 4) {
                *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(p) + off) = 0; // 00404DFC-26
            }
            g_textureBoard = p;                           // 00404E2C
        } else {
            g_textureBoard = nullptr;                     // 00404E44
        }
    }
    return true;                                          // 00404E32/4A (mov al,1)
}
}
