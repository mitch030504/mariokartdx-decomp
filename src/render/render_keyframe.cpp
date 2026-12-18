// B12-render continuation 4: keyframe list walker (VFX record reader).
#include <cstdint>
#include "mkdx/render/Keyframe.h"
namespace render {
// @lift 008A7170
// @this esi
// @class render::KeyframeTable
// @branches 11  (3 flow tests + 8 jump-table arms emitted by the lifter)
// @indirect 0   (the type switch is a dispatch_jmp through 0x8A725C, not a call)
// @cc custom 2 (this in EAX, output record in ECX)
//
// Walks the tagged keyframe list: the cursor starts at this+field0C, the second
// base at this+field18, and each node's first dword is its type tag. Tags 0-6
// advance the cursor by a per-type size; tags 5 and 6 also fill the 0x24-byte
// output record (two range words rebased by field18, a float at node+0x24 and
// the trailing range pair). A zero tag ends the walk; tags > 7 only skip the
// 4-byte tag.
void WalkKeyframes(KeyframeTable* self, KeyframeRecord* out)
{
    uint32_t* cursor = reinterpret_cast<uint32_t*>(
        reinterpret_cast<uint8_t*>(self) + self->field0C);     // 0x008A7179
    uint32_t base = reinterpret_cast<uint32_t>(
        reinterpret_cast<uint8_t*>(self) + self->field18);     // 0x008A717B
    uint32_t type = *cursor;                                   // 0x008A717D
    while (type != 0) {                                        // 0x008A7181
        ++cursor;                                             // 0x008A7190 (now node+4)
        if (type <= 7) {                                      // 0x008A7196 ja
            switch (type) {                                   // 0x008A719C [0x8A725C]
            case 0:
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x44); // 0x008A71A3
                break;
            case 1:
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x1C); // 0x008A71AB
                break;
            case 2:
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x24); // 0x008A71B3
                break;
            case 3:
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x20); // 0x008A71BB
                break;
            case 4:
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x28); // 0x008A71C3
                break;
            case 5: {                                          // 0x008A71CB
                out->w00 = cursor[1];                          // [eax+4]
                out->w04 = cursor[2] + base;                    // [eax+8]
                out->w08 = cursor[3] + base;                    // [eax+0xC]
                out->w0C = cursor[4];                          // [eax+0x10]
                out->w10 = out->w08 + 0xC;                      // 0x008A71E9
                out->w14 = cursor[4];                          // [eax+0x10]
                out->f18 = reinterpret_cast<float*>(cursor)[8]; // [eax+0x20]
                out->w1C = cursor[9] + base;                    // [eax+0x24]
                out->w20 = cursor[10] + base;                   // [eax+0x28]
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x24); // 0x008A7208
                break;
            }
            case 6: {                                          // 0x008A720D
                out->w00 = cursor[1];                          // [eax+4]
                out->w04 = cursor[2] + base;                    // [eax+8]
                out->w08 = cursor[3] + base;                    // [eax+0xC]
                out->w0C = cursor[4];                          // [eax+0x10]
                out->w10 = out->w08 + 0xC;                      // 0x008A722B
                out->w14 = cursor[4];                          // [eax+0x10]
                out->f18 = reinterpret_cast<float*>(cursor)[8]; // [eax+0x20]
                out->w1C = cursor[9] + base;                    // [eax+0x24]
                out->w20 = cursor[10] + base;                   // [eax+0x28]
                cursor = reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(cursor) + 0x2C); // 0x008A724A
                break;
            }
            default:                                           // type 7
                break;
            }
        }
        type = *cursor;                                        // 0x008A7250
    }
}
}
