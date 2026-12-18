#pragma once
// B12-render continuation 14: the D3D10 device paths 0x00841E00 (reset),
// 0x008425A0 (present) and 0x008435D0 (timing report).
//
// The object they work on is the render subsystem singleton returned by the
// lazy getter 0x0083AFA0 (symbol-map `lazy_singleton_getter`, confirmed).  Its
// guarded accessors are named in the symbol map: 0x00838E70 get_field_0x15C,
// 0x0083AAD0 get_field_0x3A4, 0x0083AB10 get_field_0x3A8, 0x0083AD10
// get_field_0x3F0, 0x0083AD90 get_field_0x3EC - all "critical-section-guarded
// get of the dword field at +NNN on the render singleton".  The byte at
// [0x00A5C33F] decides whether the guard callbacks at [0x00943170] /
// [0x0094316C] are called with the section object at [0x00EABAAC]; the
// pairing is the compiler's inlined guard, so the two callbacks are kept as
// opaque function pointers in the exact call order of the lift.
#include <stdint.h>
namespace render {
// The render subsystem singleton (0x0083AFA0).  Field names are by offset
// (LIKELY); only the offsets touched by the three D3D10 paths are listed.
struct RenderSubsys {
    uint8_t  pad00[0x8];
    uint32_t field_008;      // +0x8
    uint8_t  pad0C[0x150];
    uint32_t field_15C;      // +0x15C
    uint8_t  pad160[0x8];
    uint32_t field_168;      // +0x168
    uint32_t field_16C;      // +0x16C
    uint32_t field_170;      // +0x170
    uint32_t field_174;      // +0x174
    uint32_t field_178;      // +0x178
    uint32_t field_17C;      // +0x17C
    uint32_t field_180;      // +0x180
    uint32_t field_184;      // +0x184
    uint32_t field_188;      // +0x188
    uint32_t field_18C;      // +0x18C
    uint32_t field_190;      // +0x190
    uint32_t field_194;      // +0x194
    uint32_t field_198;      // +0x198
    uint32_t field_19C;      // +0x19C
    uint32_t field_1A0;      // +0x1A0
    uint8_t  pad1A4[0x4];
    uint32_t field_1A8;      // +0x1A8
    uint32_t field_1AC;      // +0x1AC
    uint32_t field_1B0;      // +0x1B0
    uint32_t field_1B4;      // +0x1B4
    uint32_t field_1B8;      // +0x1B8
    uint32_t field_1BC;      // +0x1BC
    uint32_t field_1C0;      // +0x1C0
    uint32_t field_1C4;      // +0x1C4
    uint32_t field_1C8;      // +0x1C8
    uint32_t field_1CC;      // +0x1CC
    uint32_t field_1D0;      // +0x1D0
    uint32_t field_1D4;      // +0x1D4
    uint32_t field_1D8;      // +0x1D8
    uint32_t field_1DC;      // +0x1DC
    uint32_t field_1E0;      // +0x1E0
    uint32_t field_1E4;      // +0x1E4
    uint32_t field_1E8;      // +0x1E8
    uint32_t field_1EC;      // +0x1EC
    float    timing_1F0; // +0x1F0
    float    timing_1F4; // +0x1F4
    float    timing_1F8; // +0x1F8
    float    timing_1FC; // +0x1FC
    float    timing_200; // +0x200
    float    timing_204; // +0x204
    float    timing_208; // +0x208
    float    timing_20C; // +0x20C
    float    timing_210; // +0x210
    float    timing_214; // +0x214
    float    timing_218; // +0x218
    float    timing_21C; // +0x21C
    float    timing_220; // +0x220
    float    timing_224; // +0x224
    float    timing_228; // +0x228
    float    timing_22C; // +0x22C
    float    timing_230; // +0x230
    float    timing_234; // +0x234
    uint8_t  pad238[0xC3];
    uint8_t  field_2FB;      // +0x2FB
    uint8_t  pad2FC[0x12];
    uint8_t  field_30E;      // +0x30E
    uint8_t  pad30F[0x3];
    uint8_t  field_312;      // +0x312
    uint8_t  field_313;      // +0x313
    uint8_t  field_314;      // +0x314
    uint8_t  pad315[0x51];
    uint8_t  field_366;      // +0x366
    uint8_t  pad367[0x91D];
    char     logBuf[0x800];  // +0xC84
};
extern RenderSubsys* GetProcessSingleton(); // 0x0083AFA0 lazy_singleton_getter
// Guarded accessors of the render singleton (symbol-map names).
uint32_t get_field_0x15C(RenderSubsys* s); // 0x00838E70
uint32_t get_field_0x3A4(RenderSubsys* s); // 0x0083AAD0
uint32_t get_field_0x3A8(RenderSubsys* s); // 0x0083AB10
uint32_t get_field_0x3F0(RenderSubsys* s); // 0x0083AD10
uint32_t get_field_0x3EC(RenderSubsys* s); // 0x0083AD90
// Guard state: [0xA5C33F] active, [0x943170]/[0x94316C] callbacks,
// [0xEABAAC] the object they receive.
extern uint8_t g_renderGuardActive;      // 0x00A5C33F
extern void (*g_renderGuardFnA)(void*);  // 0x00943170
extern void (*g_renderGuardFnB)(void*);  // 0x0094316C
extern uint32_t g_renderGuardObject;     // 0x00EABAAC
// 0x009433D4: logging callback (format string at 0x00AA8230).
extern int (*g_logProc)(char*, int, const char*, ...); // 0x009433D4
extern char g_gpuTimingFormat[];         // 0x00AA8230
extern uint32_t g_allocCount;     // 0x00EAF02C
extern void (*g_freeProc)(void*); // 0x00943480
// 0x00841E00: reset/teardown of the device-owned singleton fields.  One stack
// argument (byte at [ebp+8], release flag); cdecl, no ret pop.
void D3d10DeviceReset(bool releaseResources);
// 0x008425A0: present/clear path (called by the reset path and by the frame).
void D3d10DevicePresent();
}
