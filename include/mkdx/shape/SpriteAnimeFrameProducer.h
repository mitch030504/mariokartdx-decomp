// ---------------------------------------------------------------------------
// SpriteAnimeFrameProducer.h
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

// RTTI class SpriteAnimeFrameProducer (docs/plans/re/rtti-map.json).
// Vtable 0x00A143AC. No data members are proven: the only allocation the
// class family performs is 4 bytes (the vptr), see 0x00882EC4.
class SpriteAnimeFrameProducer {
public:
    SpriteAnimeFrameProducer();                          // 0x00882EB0
    virtual ~SpriteAnimeFrameProducer();                 // vtable 0x00A143AC
    SpriteAnimeFrameProducer *Release(bool deleteThis);  // 0x00882EC0
};

extern void *g_vtable_SpriteAnimeFrameProducer;          // 0x00A143AC

} // namespace mkdx
