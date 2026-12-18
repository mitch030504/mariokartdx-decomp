// B12-render continuation 14: the D3D10 device reset path 0x00841E00.
//
// Teardown of the render-subsystem singleton (0x0083AFA0): each owned pointer
// field is read under the inlined guard, released through its vtable, and
// zeroed.  The first field (+0x174) gates the whole body; the tail also runs
// the present path (0x008425A0) and frees +0x08 when the caller's release flag
// is set.  No x87 instructions (PE count 0).
//
// Structure note: the guest's guard is `if ([0xA5C33F]) [0x943170 or
// 0x94316C](&[0xEABAAC])` repeated at every access.  It is kept verbatim, in
// the same order; the two callbacks are opaque function pointers (LIKELY
// enter/leave of the render critical section).
#include <cstdint>
#include "mkdx/render/D3d10Device.h"
namespace render {
// The guest calls vtable[byteOffset/4] with the object pushed as argument.
static void CallVtable(void* obj, unsigned byteOffset)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + byteOffset))(obj);
}
// @lift 00841E00
// @class RenderSubsys
// @branches 84
// @indirect 82
// @cc cdecl, one byte argument at [ebp+8] (release flag); no ret pop
//
// Name: remaining.tsv/symbol-map `d3d10_device_reset` (confirmed band, role from
// the body: releases the singleton's device blocks and re-runs the present
// path).
void D3d10DeviceReset(bool releaseResources)
{
    RenderSubsys* s = GetProcessSingleton(); // 0x841E07
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841E13/0x841E22
    void* obj174 = reinterpret_cast<void*>(static_cast<uintptr_t>(s->field_174)); // 0x841E2B
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841E3B
    if (!obj174)                             // 0x841E43
        return;

    s = GetProcessSingleton();               // 0x841E49
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841E5E
    uint32_t t15C = s->field_15C;             // 0x841E67
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841E74
    if (t15C) {                              // 0x841E7A
        s = GetProcessSingleton();           // 0x841E7E
        void* p = reinterpret_cast<void*>(
            static_cast<uintptr_t>(get_field_0x15C(s))); // 0x841E84
        if (p) CallVtable(p, 8);              // 0x841E8F
    }
    CallVtable(obj174, 0x114);                // 0x841E9A

    s = GetProcessSingleton();               // 0x841E9C
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841EB1
    s->field_314 = 1;                        // 0x841EBA
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841EC8

    s = GetProcessSingleton();               // 0x841ECE
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841EE3
    uint8_t bl = s->field_313;                // 0x841EEC
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841EF9

    s = GetProcessSingleton();               // 0x841F03
    uint32_t p3A4 = get_field_0x3A4(s);       // 0x841F09
    s = GetProcessSingleton();               // 0x841F14
    uint32_t p3EC = get_field_0x3EC(s);       // 0x841F1A
    if (bl)                                  // 0x841EFF/0x841F01
        reinterpret_cast<void (*)(uint32_t)>(static_cast<uintptr_t>(p3A4))(p3EC); // 0x841F20
    s = GetProcessSingleton();               // 0x841F22
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841F37
    s->field_313 = 0;                        // 0x841F46
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841F54

    s = GetProcessSingleton();               // 0x841F5E
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841F73
    uint32_t p180 = s->field_180;             // 0x841F7C
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841F89
    if (p180) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p180)), 8); // 0x841F95
    s = GetProcessSingleton();               // 0x841F97
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841FAC
    s->field_180 = 0;                        // 0x841FB5
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841FC6

    s = GetProcessSingleton();               // 0x841FC8
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x841FDD
    uint32_t p184 = s->field_184;             // 0x841FE6
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x841FF3
    if (p184) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p184)), 8); // 0x841FFF
    s = GetProcessSingleton();               // 0x842001
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842016
    s->field_184 = 0;                        // 0x84201F
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842030

    s = GetProcessSingleton();               // 0x842032
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842047
    uint32_t p18C = s->field_18C;             // 0x842050
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x84205D
    if (p18C) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p18C)), 8); // 0x842069
    s = GetProcessSingleton();               // 0x84206B
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842080
    s->field_18C = 0;                        // 0x842089
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x84209A

    s = GetProcessSingleton();               // 0x84209C
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8420B1
    uint32_t p188 = s->field_188;             // 0x8420BA
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8420C7
    if (p188) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p188)), 8); // 0x8420D3
    s = GetProcessSingleton();               // 0x8420D5
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8420EA
    s->field_188 = 0;                        // 0x8420F3
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842104

    s = GetProcessSingleton();               // 0x842106
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84211B
    uint8_t b312 = s->field_312;              // 0x842124
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842131
    if (b312) {                              // 0x842137
        s = GetProcessSingleton();           // 0x84213B
        uint32_t p3A8 = get_field_0x3A8(s);   // 0x842141
        s = GetProcessSingleton();           // 0x84214C
        uint32_t p3F0 = get_field_0x3F0(s);   // 0x842152
        reinterpret_cast<void (*)(uint32_t)>(static_cast<uintptr_t>(p3A8))(p3F0); // 0x842158
    }
    s = GetProcessSingleton();               // 0x84215A
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84216F
    s->field_312 = 0;                        // 0x84217E
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x84218C

    s = GetProcessSingleton();               // 0x842196
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8421AB
    s->field_314 = 0;                        // 0x8421B4
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8421C2

    s = GetProcessSingleton();               // 0x8421C4
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8421D9
    s->field_366 = 1;                        // 0x8421E2
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8421F0

    s = GetProcessSingleton();               // 0x8421F2
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842207
    uint32_t p17C = s->field_17C;             // 0x842210
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x84221D
    if (p17C) {                              // 0x84221F
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(p17C));
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(uint32_t, uint32_t, void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x28))(0, 0, obj); // 0x84222D
        CallVtable(obj, 8);                  // 0x842235
    }
    s = GetProcessSingleton();               // 0x842237
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84224C
    s->field_17C = 0;                        // 0x842255
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842266

    s = GetProcessSingleton();               // 0x842268
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84227D
    s->field_366 = 0;                        // 0x842286
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842294

    s = GetProcessSingleton();               // 0x842296
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8422AB
    uint32_t* arr = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(s->field_16C)); // 0x8422B4
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8422C1

    s = GetProcessSingleton();               // 0x8422C7
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8422DC
    uint32_t count = s->field_170;            // 0x8422E9
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8422F6
    for (uint32_t k = 0; k < count; ++k) {    // 0x842302
        uint32_t e = arr[k];                 // 0x842302
        if (e) {                             // 0x842305
            CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 8); // 0x84230F
            arr[k] = 0;                      // 0x842311
        }
    }
    --g_allocCount;                          // 0x84231D
    g_freeProc(arr);                         // 0x842324

    s = GetProcessSingleton();               // 0x84232D
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842339/0x842348
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842351
    s->field_16C = 0;                        // 0x842357
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842368

    s = GetProcessSingleton();               // 0x84236A
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84237F
    s->field_170 = 0;                        // 0x842388
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842399

    s = GetProcessSingleton();               // 0x84239B
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8423B0
    uint32_t p168 = s->field_168;             // 0x8423B9
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8423C6
    if (p168) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p168)), 8); // 0x8423D2
    s = GetProcessSingleton();               // 0x8423D4
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x8423E9
    s->field_168 = 0;                        // 0x8423F2
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842403

    D3d10DevicePresent();                    // 0x842405

    s = GetProcessSingleton();               // 0x84240A
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84241F
    uint32_t p178 = s->field_178;             // 0x842428
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842435
    if (p178) CallVtable(reinterpret_cast<void*>(static_cast<uintptr_t>(p178)), 8); // 0x842441
    s = GetProcessSingleton();               // 0x842443
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842458
    s->field_178 = 0;                        // 0x842461
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842472

    CallVtable(obj174, 8);                    // 0x84247D
    s = GetProcessSingleton();               // 0x84247F
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842494
    s->field_174 = 0;                        // 0x84249D
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x8424AE

    if (releaseResources) {                  // 0x8424B0
        s = GetProcessSingleton();           // 0x8424B6
        if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                            // 0x8424CB
        void* p08 = reinterpret_cast<void*>(static_cast<uintptr_t>(s->field_008)); // 0x8424D4
        if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                            // 0x8424DE
        if (p08) {                           // 0x8424E0
            --g_allocCount;                  // 0x8424E4
            g_freeProc(p08);                 // 0x8424EB
        }
        s = GetProcessSingleton();           // 0x8424F4
        if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                            // 0x842509
        s->field_008 = 0;                    // 0x842512
        if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                            // 0x842520
    }

    s = GetProcessSingleton();               // 0x842522
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x842532
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842542
    s->field_190 = 0;                        // 0x84254B
    s->field_194 = 0;                        // 0x842551
    s->field_198 = 0;                        // 0x842557
    s->field_19C = 0;                        // 0x84255D
    s->field_1A0 = 0;                        // 0x842563

    s = GetProcessSingleton();               // 0x842569
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);                                // 0x84257E
    s->field_30E = 0;                        // 0x842587
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);                                // 0x842595
}
}
