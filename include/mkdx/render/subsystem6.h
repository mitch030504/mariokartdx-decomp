// ---------------------------------------------------------------------------
// subsystem6.h - the VFX element dispatcher 0x004D9220 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x004D9220 dispatches one VFX element to the per-type update kernel that
// matches its selector, then transforms the element points and maintains a
// cached previous point plus its deltas.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace d3d10_res {

// --- the dispatcher object (arrives in EAX, moved to ESI) ------------------
struct VfxEmitter {
    u32 count10;                        // +0x10  entry count for the type scan
    u32 entries14;                      // +0x14  array of entry pointers
    u32 selector48C;                    // +0x48C element type selector
};

// --- the output object (hidden register argument EDI) ---------------------
struct VfxOutput {
    u32 field114;                       // +0x114 accumulator
};

// --- one 0x1D4-byte VFX element record (base [ebp+0xC] + index*0x1D4) -----
struct VfxEntry {
    u32 object;                         // +0x00  pointer to a 4x4 transform
    u32 pad04[0x21];                    // +0x04..0x87
    f32 vec88;                          // +0x88
    f32 vec8C;                          // +0x8C
    f32 vec90;                          // +0x90
    f32 vec94;                          // +0x94
    u32 pad98[0x41];                    // +0x98..0x19B
    f32 delta19C;                       // +0x19C
    f32 delta1A0;                       // +0x1A0
    f32 delta1A4;                       // +0x1A4
    u32 pad1A8;                         // +0x1A8
    f32 prev1AC;                        // +0x1AC
    f32 prev1B0;                        // +0x1B0
    f32 prev1B4;                        // +0x1B4
    f32 prev1B8;                        // +0x1B8
    f32 offset1BC;                      // +0x1BC
    f32 offset1C0;                      // +0x1C0
    f32 offset1C4;                      // +0x1C4
};

// --- the 4x4 transform at VfxEntry::object --------------------------------
struct Transform4x4 {
    f32 m[16];                          // +0x00..0x3C column-major
};

// --- the twelve per-type kernels (thiscall: this in ECX) -----------------
// Stack-argument counts are as transcribed at the call sites; the symbol map
// records ret 0x18 for most of them (one pushed dword is then not popped and
// is discarded by the caller's frame reset) and ret 8 for 0x513300.
u32 giant_x87_transform(GuestPtr self, u32 a8, u32 a10, u32 a14, u32 edi,
                         GuestPtr ctx, GuestPtr object, u32 a18); // 0x00513300
u32 vfx_type_update_kernel_00523AC0(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x00523AC0
u32 vfx_type_update_kernel_00534E10(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x00534E10
u32 vfx_type_update_kernel_00546880(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x00546880
u32 vfx_type_update_kernel_00563620(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x00563620
u32 vfx_type_update_kernel_00573540(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x00573540
u32 vfx_matrix_batch_kernel_00586200(GuestPtr self, u32 a8, u32 a10,
                                      u32 edi, GuestPtr ctx, GuestPtr object,
                                      u32 a18);                   // 0x00586200
u32 vfx_type_update_kernel_0058DC40(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x0058DC40
u32 vfx_matrix_batch_kernel_00595920(GuestPtr self, u32 a8, u32 a10,
                                      u32 edi, GuestPtr ctx, GuestPtr object,
                                      u32 a18);                   // 0x00595920
u32 vfx_type_update_kernel_0059D8E0(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x0059D8E0
u32 vfx_type_update_kernel_005A9530(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x005A9530
u32 vfx_type_update_kernel_005B1680(GuestPtr self, u32 a8, u32 a10,
                                     u32 edi, GuestPtr ctx, GuestPtr object,
                                     u32 a18);                    // 0x005B1680

} // namespace d3d10_res
