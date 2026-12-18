// ---------------------------------------------------------------------------
// alias_of_clTexture.cpp - array copy helper and embedded-texture ctor.
// ---------------------------------------------------------------------------
#include "mkdx/render/alias_of_clTexture.h"
namespace xelib {
// 0x004153F0 - copy-construct [src, srcEnd) into dst.
// The lift walks two pointers in lockstep, 0x144 bytes per element, and skips
// the copy-ctor when the destination slot is null.
// @lift 004153F0
// @this eax   (edi = eax = destination; ecx = esi = source; [ebp+8] = srcEnd)
// @class clTexture
// @branches 3
// @indirect 0
clTexture *CopyConstructTextureArray(clTexture *dst, clTexture *src, clTexture *srcEnd)
{
    while (src != srcEnd) {
        if (dst != nullptr)
            CopyConstructTexture(dst, *src);   // 0x00414B90 copy-ctor
        src = reinterpret_cast<clTexture *>(
            reinterpret_cast<uintptr_t>(src) + sizeof(clTexture));
        dst = reinterpret_cast<clTexture *>(
            reinterpret_cast<uintptr_t>(dst) + sizeof(clTexture));
    }
    return dst;
}
// 0x00887940 - constructor of the unnamed clTextureHolder.
// Original ABI: `this` arrives in EDX; the embedded clTexture at +0x4C is
// constructed with ECX = this + 0x4C.
// @lift 00887940
// @this edx
// @class clTextureHolder
// @branches 0
// @indirect 0
// @delegated 0x4C-0x190 (clTexture ctor 0x00836AD0 on the member at +0x4C)
// @extra 0x0 (flag00 is accessed as [edx] without a displacement) and 0x4C (texture addressed through lea)
clTextureHolder::clTextureHolder()
{
    flag00 = 0;                                // +0x00
    field3C = 0;                               // +0x3C
    field40 = 0;                               // +0x40
    field44 = 0;                               // +0x44
    field48 = 0;                               // +0x48
    new (&texture) clTexture();                // +0x4C via 0x00836AD0
    field190 = 0;                              // +0x190
    field194 = 0;                              // +0x194
    field198 = 0;                              // +0x198
    field1A0 = 0;                              // +0x1A0
    field19C = 2;                              // +0x19C

}
// 0x00414B90 - clTexture copy-ctor element used by the array copy.
void CopyConstructTexture(clTexture *dst, const clTexture &src)
{
    new (dst) clTexture(src);
}
}
