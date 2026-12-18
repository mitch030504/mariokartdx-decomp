// ---------------------------------------------------------------------------
// subsystem6.cpp - the VFX element dispatcher 0x004D9220 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/subsystem6.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x004D9220 - dispatch one VFX element and transform its points
// ---------------------------------------------------------------------------
// 0x004D9220 - selector [object+0x48C] picks one of twelve per-type kernels
// (two jump tables at 0x4D9594 / 0x4D95AC, chosen by the byte argument
// [ebp+0x1C] == 1); every case calls the kernel with this in ECX and the
// pushed block (arg8, arg10, [arg14 for case 0], EDI, incoming ECX, object,
// [ebp+0x18]). Then [EDI+0x114] += (returned EAX - [ebp+0x18]).
// Afterwards, when the selector is 4 or 5 - or when one of the first
// min([object+0x10], 0x40) entries at [object+0x14] has type 0x13 - the
// [ebp+0x10] elements at [ebp+0x14] (indices) are transformed:
//   entry = [ebp+0xC] + index*0x1D4;
//   out = transpose(4x4 at [entry+0x00]) * [entry+0x88..0x94]
//         + [entry+0x1BC..0x1C4] (the last component gets no offset);
//   when out differs from the cached [entry+0x1AC..0x1B8], the deltas
//   out - cached go to [entry+0x19C..0x1A4] and the cache is refreshed.
// Original ABI: object in EAX (moved to ESI), incoming ECX also passed to
// every kernel, EDI is a hidden register argument (output object), six stack
// arguments at [ebp+8/0xC/0x10/0x14/0x18/0x1C], plain ret (caller cleans).
// Note: the number of stack dwords each kernel pops is not established (the
// symbol map records ret 0x18 for most, ret 8 for 0x513300); every push is
// transcribed and leftovers are discarded by the caller's frame reset.
// Note: the x87 permutation of the delta stores at 0x4D952A is taken from the
// lift's stack model; the natural reading (delta = out - cached, per
// component) is written here and the exact fsubp directions are not
// independently established.
// @lift 004D9220
// @this esi the dispatcher object (arrives in EAX, moved to ESI)
// @class VfxEmitter
// @branches 34
// @indirect 0
void DispatchVfxElement(VfxEmitter *object, GuestPtr ctx, GuestPtr edi,
                        u32 arg8, u32 argC, s32 arg10, const u32 *arg14,
                        u32 arg18, u8 mode1C)
{
    VfxOutput *output = reinterpret_cast<VfxOutput *>(AsPointer(edi));
    u32 result = 0;

    // 0x004D9235: two jump tables, selected by the mode byte.
    if (mode1C == 1) {
        switch (object->selector48C) {              // +0x48C
        case 0:
            result = giant_x87_transform(argC, arg8, arg10, AsGuestPtr(arg14),
                                         edi, ctx, AsGuestPtr(object),
                                         arg18);       // 0x00513300
            break;
        case 1:
            result = vfx_type_update_kernel_00523AC0(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00523AC0
            break;
        case 2:
            result = vfx_type_update_kernel_00534E10(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00534E10
            break;
        case 3:
            result = vfx_type_update_kernel_00546880(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00546880
            break;
        case 4:
            result = vfx_type_update_kernel_00563620(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00563620
            break;
        case 5:
            result = vfx_type_update_kernel_00573540(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00573540
            break;
        default:
            break;
        }
    } else {
        switch (object->selector48C) {              // +0x48C
        case 0:
            result = vfx_matrix_batch_kernel_00586200(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00586200
            break;
        case 1:
            result = vfx_type_update_kernel_0058DC40(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x0058DC40
            break;
        case 2:
            result = vfx_matrix_batch_kernel_00595920(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x00595920
            break;
        case 3:
            result = vfx_type_update_kernel_0059D8E0(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x0059D8E0
            break;
        case 4:
            result = vfx_type_update_kernel_005A9530(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x005A9530
            break;
        case 5:
            result = vfx_type_update_kernel_005B1680(
                argC, arg8, arg10, edi, ctx, AsGuestPtr(object),
                arg18);                                 // 0x005B1680
            break;
        default:
            break;
        }
    }

    // 0x004D939C: [EDI+0x114] += (returned EAX - [ebp+0x18]).
    output->field114 += result - arg18;             // +0x114

    // 0x004D93A4: run the transform loop when the selector is 4/5 or when one
    // of the first min([+0x10], 0x40) entries has type 0x13.
    u32 selector = object->selector48C;             // +0x48C
    bool run = selector == 4 || selector == 5;
    if (!run) {
        s32 n = static_cast<s32>(object->count10);  // +0x10
        if (n - 0x40 >= 0)
            n = 0x40;
        if (n == 0)
            return;
        const u32 *types = reinterpret_cast<const u32 *>(
            AsPointer(object->entries14));          // +0x14
        bool found = false;
        for (s32 i = 0; i < n; ++i) {
            const u32 *record = reinterpret_cast<const u32 *>(
                AsPointer(types[i]));
            if (record[0] == 0x13)
                found = true;
        }
        run = found;
    }
    if (!run)
        return;
    if (arg10 <= 0)
        return;

    // 0x004D93F4: transform each indexed element.
    for (s32 i = 0; i < arg10; ++i) {
        VfxEntry *entry = reinterpret_cast<VfxEntry *>(
            argC + arg14[i] * 0x1D4u);
        Transform4x4 *m = reinterpret_cast<Transform4x4 *>(
            AsPointer(entry->object));              // +0x00
        f32 v0 = entry->vec88;                        // +0x88
        f32 v1 = entry->vec8C;                        // +0x8C
        f32 v2 = entry->vec90;                        // +0x90
        f32 v3 = entry->vec94;                        // +0x94
        // out = transpose(M) * v: each component is v dot one stored column.
        f32 x = m->m[0] * v0 + m->m[4] * v1 + m->m[8] * v2 + m->m[12] * v3
                + entry->offset1BC;                  // +0x1BC
        f32 y = m->m[1] * v0 + m->m[5] * v1 + m->m[9] * v2 + m->m[13] * v3
                + entry->offset1C0;                  // +0x1C0
        f32 z = m->m[2] * v0 + m->m[6] * v1 + m->m[10] * v2 + m->m[14] * v3
                + entry->offset1C4;                  // +0x1C4
        f32 w = m->m[3] * v0 + m->m[7] * v1 + m->m[11] * v2 + m->m[15] * v3;
        if (x != entry->prev1AC || y != entry->prev1B0 ||  // +0x1AC..0x1B8
            z != entry->prev1B4 || w != entry->prev1B8) {
            entry->delta19C = x - entry->prev1AC;   // +0x19C
            entry->delta1A0 = y - entry->prev1B0;   // +0x1A0
            entry->delta1A4 = z - entry->prev1B4;   // +0x1A4
            entry->prev1AC = x;                    // +0x1AC
            entry->prev1B0 = y;                    // +0x1B0
            entry->prev1B4 = z;                    // +0x1B4
            entry->prev1B8 = w;                    // +0x1B8
        }
    }
}
}
