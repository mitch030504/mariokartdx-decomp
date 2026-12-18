// B12-render continuation 3: camera effect state copy.
#include <cstring>
#include "mkdx/render/CameraState.h"
namespace render {
// @lift 00405160
// @branches 0
// @indirect 0
// @cc custom 0 (destination in EAX, source in EDX; ret)
//
// Copies the 0x1A8-byte camera effect state. Scalars are copied field by
// field; the four 16-dword blocks at +0x34 / +0x74 / +0xB4 / +0xF4 are the
// REP MOVSD copies of the lift (each is 64 bytes). No object identity is
// implied: both pointers are plain buffers.
void CopyCameraEffectState(CameraEffectState* dst, const CameraEffectState* src)
{
    for (int i = 0; i < 9; ++i) {                          // 0x00405160-8B
        dst->head[i] = src->head[i];
    }
    dst->f24 = src->f24;                                  // 0x00405194-97
    dst->f28 = src->f28;                                  // 0x0040519B-9F
    dst->f2C = src->f2C;                                  // 0x004051A5-AB
    dst->f30 = src->f30;                                  // 0x004051B3-B6
    std::memcpy(dst->block34, src->block34, sizeof(dst->block34)); // 0x004051B9
    std::memcpy(dst->block74, src->block74, sizeof(dst->block74)); // 0x004051C6
    std::memcpy(dst->blockB4, src->blockB4, sizeof(dst->blockB4)); // 0x004051D9
    std::memcpy(dst->blockF4, src->blockF4, sizeof(dst->blockF4)); // 0x004051EC
    for (int i = 0; i < 24; ++i) {                         // 0x004051EE-0x5308
        dst->tail134[i] = src->tail134[i];
    }
    dst->byte194 = src->byte194;                          // 0x0040530E-14
    dst->f198 = src->f198;                                // 0x0040531A-20
    dst->f19C = src->f19C;                                // 0x00405327-2E
    dst->f1A0 = src->f1A0;                                // 0x00405334-3A
    dst->f1A4 = src->f1A4;                                // 0x00405340-46
}
}
