// vfx14_mass_particle_eval.cpp - B14-fx continuation 14, group `vfx`.
// 005E5F02: mid-entry fragment of MassParticle__helper_005E5DF0
// (0x5E5DF0..0x5E6073, stdcall ret 0x1C). The PE shows two entries: the
// fall-through at 0x5E5F00 (`je 0x5e5f79`; when the clVfx vtable call at
// +0x54 returns non-zero) and the short jump 0x5E5F50 from the arg_20 == 0
// path after the +0x24 call. The head 0x5E5DF0 is not reconstructed here;
// the frame facts it establishes are documented below.
#include "mkdx/fx/vfx14.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E5F02 MassParticle__helper_005E5F02   [reconstructed]
// Inherited frame (head 0x5E5DF0):
//   EBX = [ebp+8] (args.arg_08), ESI/EBP live, EDI = a value the head rounded
//   to a multiple of 4 (0x5E5E42..0x5E5E66), [ebp+0xB] = 1 (0x5E5E0C).
//   locals: [ebp-0x64] curve block (0x24 bytes), [ebp-0x40] point block,
//   [ebp-0x30] byte, [ebp-0x2C..-0x20] request block,
//   [ebp-0x1C..-0x10] dispatch descriptor.
//
// 1. entry = *args.arg_10; Bm3RequestResource__helper(entry /*ECX*/,
//    &[ebp-0x2C] /*EAX*/) fills four dwords, copied to [ebp-0x40];
// 2. with the entry non-null, singleton->vtable[0x2C](entry) runs;
// 3. 005E6120(EBX /*owner*/, &[ebp-0x64] /*track*/, &[ebp-0x40]);
// 4. *args.arg_10 is dispatched through vtable[0x30];
// 5. descriptor {0, 5, EDI, EDI}; if the byte flag arg_20 is set the +0x54
//    call fills it and returns a byte, else +0x24 fills it and the byte is
//    [ebp+0xB];
// 6. when that byte is set and the entry is non-null: release through +0x2C,
//    build vertices with 005E6290(scale = args.arg_0C, out = the entry,
//    strip = EDI, rows = EDI), release/dispatch again;
// 7. the same descriptor fill and byte check repeats for args.arg_18 with
//    005E6420(out = previous out, strip = EDI, rows = EDI).
// @lift 005E5F02
// @this ebx   (inherited arg_08; there is no incoming ecx)
// @class clVfxManager
// @branches 10
// @indirect 10
void MassParticle__helper_005E5F02(MassParticleEvalArgs &args, uint32_t edi)
{
    VfxSingleton *singleton = reinterpret_cast<VfxSingleton *>(g_EC2B68);

    // Caller-frame locals, declared here with the offsets they occupy.
    uint8_t track_64[0x24];        // [ebp-0x64] sample track block
    uint32_t point_40[4];          // [ebp-0x40..-0x34]
    uint8_t byte_30;              // [ebp-0x30]
    uint32_t request_2C[4];        // [ebp-0x2C..-0x20]
    VfxDispatchDesc desc;         // [ebp-0x1C..-0x10]

    uint8_t byte_0B = 1;   // [ebp+0xB]: scratch byte in the arg_08 slot

    uint32_t entry = *reinterpret_cast<uint32_t *>(args.arg_10);
    byte_30 = 1;                                                  // 005E5F0C
    guest::Bm3RequestResource__helper_004BE130(reinterpret_cast<void *>(entry), request_2C);
    point_40[0] = request_2C[0];                                   // 005E5F1E
    point_40[1] = request_2C[1];                                   // 005E5F24
    point_40[2] = request_2C[2];                                   // 005E5F27
    point_40[3] = request_2C[3];                                   // 005E5F2A
    (void)byte_30;

    uint32_t eax;
    if (entry != 0)
        eax = singleton->vtable->slot_2C(singleton, entry);        // 005E5F3D
    else
        eax = 0;                                                  // 005E5F52

    vfx_curve_track_sample_005E6120(
        reinterpret_cast<VfxCurveVertex *>(eax),
        reinterpret_cast<VfxCurveSampleOwner *>(args.arg_08),
        reinterpret_cast<VfxCurveTrack *>(track_64), point_40);

    eax = *reinterpret_cast<uint32_t *>(args.arg_10);
    if (eax != 0)
        singleton->vtable->slot_30(singleton, eax);                // 005E5F77

    desc.field_00 = 0;                                            // 005E5F83
    desc.field_04 = 5;                                            // 005E5F8A
    desc.field_08 = edi;                                          // 005E5F91
    desc.field_0C = edi;                                          // 005E5F94

    uint8_t bl;
    uint32_t esi = entry;
    if (args.arg_20) {
        bl = singleton->vtable->slot_54(singleton, &desc, args.arg_14);
    } else {
        singleton->vtable->slot_24(singleton, &desc, args.arg_14);
        esi = args.arg_14;
        bl = byte_0B;
    }

    if (bl) {
        eax = *reinterpret_cast<uint32_t *>(esi);
        if (eax != 0)
            singleton->vtable->slot_2C(singleton, eax);            // 005E5FD7
        eax = reinterpret_cast<uint32_t>(vfx_curve_vertex_build_005E6290(
            reinterpret_cast<VfxCurveVertexSourceAlt *>(track_64),
            reinterpret_cast<const float *>(args.arg_0C),
            reinterpret_cast<float *>(eax), static_cast<int32_t>(edi),
            static_cast<int32_t>(edi)));
        eax = *reinterpret_cast<uint32_t *>(esi);
        if (eax != 0)
            singleton->vtable->slot_30(singleton, eax);            // 005E5FFD
    }

    if (args.arg_20) {
        esi = args.arg_18;                                        // 005E600B
        byte_0B = bl =
            singleton->vtable->slot_54(singleton, &desc, args.arg_18);
    } else {
        singleton->vtable->slot_24(singleton, &desc, args.arg_18);
        esi = args.arg_18;                                        // 005E6030
    }

    if (bl) {
        eax = *reinterpret_cast<uint32_t *>(esi);
        if (eax != 0)
            singleton->vtable->slot_2C(singleton, eax);            // 005E6049
        eax = reinterpret_cast<uint32_t>(vfx_curve_vertex_build_b_005E6420(
            reinterpret_cast<VfxCurveVertexSource *>(track_64),
            reinterpret_cast<float *>(eax), static_cast<int32_t>(edi),
            static_cast<int32_t>(edi)));
        eax = *reinterpret_cast<uint32_t *>(esi);
        if (eax != 0)
            singleton->vtable->slot_30(singleton, eax);            // 005E606B
    }
}
}
