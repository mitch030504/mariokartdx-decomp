// ---------------------------------------------------------------------------
// SpriteAnimeDrawer.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/Common.h"
#include "mkdx/shape/SpriteAnimeDrawer.h"
namespace mkdx {
// 0x00882EF0 - constructor: vtable install only.
// @lift 00882EF0
// @this ecx
// @class SpriteAnimeDrawer
// @branches 0
// @indirect 0
SpriteAnimeDrawer::SpriteAnimeDrawer()
{
    *reinterpret_cast<void **>(this) = &g_vtable_SpriteAnimeDrawer;
}
// 0x00890240 - MSVC scalar deleting destructor (trivial destructor body).
// @lift 00890240
// @this esi   (esi = ecx at entry)
// @class SpriteAnimeDrawer
// @branches 1
// @indirect 1
SpriteAnimeDrawer *SpriteAnimeDrawer::Release(bool deleteThis)
{
    *reinterpret_cast<void **>(this) = &g_vtable_SpriteAnimeDrawer;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(this);
    }
    return this;
}
}
