// ---------------------------------------------------------------------------
// SpriteAnimeFrameProducer.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/Common.h"
#include "mkdx/shape/SpriteAnimeFrameProducer.h"
namespace mkdx {
// 0x00882EB0 - constructor. The whole body is the vtable install; there are
// no members to initialise.
// @lift 00882EB0
// @this ecx
// @class SpriteAnimeFrameProducer
// @branches 0
// @indirect 0
SpriteAnimeFrameProducer::SpriteAnimeFrameProducer()
{
    *reinterpret_cast<void **>(this) = &g_vtable_SpriteAnimeFrameProducer;
}
// 0x00882EC0 - MSVC scalar deleting destructor. The destructor body itself is
// trivial (it only re-installs the vtable), so the lift shows the vtable store
// followed by the conditional heap release.
// @lift 00882EC0
// @this esi   (esi = ecx at entry)
// @class SpriteAnimeFrameProducer
// @branches 1
// @indirect 1
SpriteAnimeFrameProducer *SpriteAnimeFrameProducer::Release(bool deleteThis)
{
    *reinterpret_cast<void **>(this) = &g_vtable_SpriteAnimeFrameProducer;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(this);
    }
    return this;
}
}
