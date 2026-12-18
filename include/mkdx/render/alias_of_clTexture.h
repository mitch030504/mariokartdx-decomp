// ---------------------------------------------------------------------------
// alias_of_clTexture.h - helpers the partitioner grouped under clTexture.
//
// Two bodies whose lifted shape is clTexture code but whose entry points are
// distinct: an array copy-construction helper and a constructor of a larger
// object that embeds a clTexture at +0x4C.
// ---------------------------------------------------------------------------
#pragma once

#include "clTexture.h"

namespace xelib {

// 0x004153F0 - copy-construct an array of clTexture elements.
// Register ABI (not a normal member): ECX = source, EAX = destination,
// [esp+4] = source end; returns the destination end in EAX.
clTexture *CopyConstructTextureArray(clTexture *dst, clTexture *src, clTexture *srcEnd);

// One element of the array copy (declared here so the call edge keeps its VA).
void CopyConstructTexture(clTexture *dst, const clTexture &src);   // 0x00414B90

// 0x00887940 - constructor of a render object that owns a clTexture.
// The class is not RTTI-identified; the layout is read from the lift.
class clTextureHolder {
public:
    clTextureHolder();                       // 0x00887940 (this in EDX)

    u8 flag00;                               // +0x00
    u8 pad01[0x3B];                          // +0x01..+0x3C
    u32 field3C;                             // +0x3C
    u32 field40;                             // +0x40
    u32 field44;                             // +0x44
    u32 field48;                             // +0x48
    clTexture texture;                       // +0x4C (0x144 bytes)
    u32 field190;                            // +0x190
    u32 field194;                            // +0x194
    u32 field198;                            // +0x198
    u32 field19C;                            // +0x19C (ctor writes 2)
    u32 field1A0;                            // +0x1A0
};

} // namespace xelib
