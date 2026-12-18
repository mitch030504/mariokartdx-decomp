// ---------------------------------------------------------------------------
// math6.cpp - the renderer batch flusher 0x00836850 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/math6.h"
namespace render {
// ---------------------------------------------------------------------------
// 0x00836850 - flush the pending draw items of the render batch
// ---------------------------------------------------------------------------
// 0x00836850 - while [batch+0x4E64] is non-zero:
//   * copy the 3-dword range descriptor [batch+0x4E54] with 0x8982D0
//     (out[0]=src[0], out[1]=0, out[2]=src[0xC]);
//   * resolve the item: container = out[0]; if non-null container =
//     [container]; index = out[2]; if ([container+8] <= index)
//     index -= [container+8]; item = [[container+4] + index*4];
//   * if [item+0x20] != 0 draw one 4-vertex quad: the 4 floats
//     [item+0x10..0x1C] go to the outgoing block and the four int
//     conversions of [item+0..0xC] (__ftol2, in that reverse order) plus the
//     constant 1 are pushed; the call is 0x836510 with the batch as the first
//     argument;
//   * otherwise draw three 2-vertex quads through 0x8360E0, each with an
//     8-dword outgoing block;
//   * advance: ++[+0x4E60], wrap it to 0 when [+0x4E5C] <= it, --[+0x4E64],
//     and when that reaches 0 also clear [+0x4E60].
// Original ABI: no arguments, no this register, ret 0; the object is the
// global [0xEAF4A8] kept in ESI.
// Note: the x87 stores are exact; the 2-vertex calls' argument blocks are
// listed as they land on the stack (the original builds them bottom-up, so
// the last written pair is the first C++ argument).
// @lift 00836850
// @this esi the batch renderer [0xEAF4A8]
// @class RenderBatch
// @branches 8
// @indirect 0
// @extra 0x4E54   (the range descriptor is reached by lea, not by a load)
void FlushRenderBatch()
{
    RenderBatch *batch = reinterpret_cast<RenderBatch *>(
        AsPointer(g_pRenderBatch));               // 0x00EAF4A8
    if (batch->pending4E64 == 0)                   // +0x4E64
        return;
    do {
        u32 range[3];                             // [ebp-0x2C]
        stl_range_copy_008982D0(range, &batch->range4E54); // 0x008982D0
        u32 *container = reinterpret_cast<u32 *>(AsPointer(range[0]));
        if (container != nullptr)
            container = reinterpret_cast<u32 *>(AsPointer(container[0]));
        u32 index = range[2];
        u32 count = container[2];                  // +0x08
        if (count <= index)
            index -= count;
        DrawItem *item = reinterpret_cast<DrawItem *>(
            AsPointer(reinterpret_cast<u32 *>(
                AsPointer(container[1]))[index])); // +0x04 array

        if (item->flag20 != 0) {                   // +0x20
            // 0x008368D2: four __ftol2 conversions (f0C, f08, f04, f00) and
            // the float block [item+0x10..0x1C]; the argument order below is
            // the resulting stack order (batch first).
            draw_quad_4v(AsGuestPtr(batch), __ftol2(item->f00),
                         __ftol2(item->f04), __ftol2(item->f08),
                         __ftol2(item->f0C), 1, item->f10, item->f14,
                         item->f18, item->f1C);    // 0x00836510
        } else {
            // 0x00836958: block {f10,f14,f18,f1C} {f8+f0,f4} {f0,f4}.
            draw_quad_2v(item->f00, item->f04, item->f08 + item->f00,
                         item->f04, item->f10, item->f14, item->f18,
                         item->f1C);              // 0x008360E0
            // 0x008369B8: block {f10,f14,f18,f1C} {f8+f0,fC+f4} {f8+f0,f4}.
            draw_quad_2v(item->f08 + item->f00, item->f04,
                         item->f08 + item->f00, item->f0C + item->f04,
                         item->f10, item->f14, item->f18,
                         item->f1C);              // 0x008360E0
            // 0x00836A1E: block {f10,f14,f18,f1C} {f8+f0,fC+f4} {f0,fC+f4}.
            draw_quad_2v(item->f00, item->f0C + item->f04,
                         item->f08 + item->f00, item->f0C + item->f04,
                         item->f10, item->f14, item->f18,
                         item->f1C);              // 0x008360E0
        }

        // 0x00836A83: advance the ring index and the pending count.
        if (batch->pending4E64 != 0) {             // +0x4E64
            ++batch->index4E60;                   // +0x4E60
            if (batch->count4E5C <= batch->index4E60) // +0x4E5C
                batch->index4E60 = 0;
            --batch->pending4E64;
            if (batch->pending4E64 == 0)
                batch->index4E60 = 0;
        }
    } while (batch->pending4E64 != 0);             // +0x4E64
}
}
