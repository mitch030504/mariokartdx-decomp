// ---------------------------------------------------------------------------
// math_rest_e.h - remaining math batch, part E
//
// 0x0041C770: effect queue submit (ret 8: queue at [ebp+8], float at
// [ebp+0xC]). The queue owns an interface table at +0x10FC8..+0x111F8 and a
// record pointer at +0x111C0. Every dispatch goes through one of them.
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
struct EffectRecord;
// The state object read through EBX by 0x004FE108.
struct FragmentState {
    uint8_t pad000[0x320];
    uint32_t field320;      // +0x320
    uint32_t field324;      // +0x324
    uint8_t pad328[0x04];
    uint8_t field32C;       // +0x32C
    uint8_t pad32D[0x03];
    uint32_t field330;      // +0x330
    uint8_t pad334[0x08];
    uint32_t field33C;      // +0x33C  reached by lea only
    uint8_t pad340[0x18];
    uint32_t field358;      // +0x358
    uint32_t field35C;      // +0x35C
    uint8_t pad360[0x04];
    uint8_t field364;      // +0x364
    uint8_t pad365[0x03];
    uint32_t field368;      // +0x368
    uint8_t pad36C[0x08];
    uint32_t field374;      // +0x374  reached by lea only
};
void SecurityCheckCookie(uint32_t cookie);             // 0x008C68A1
void Fn4DCA30(float a, float b);                          // 0x004DCA30
void Fn4BEFC0(void *object);                              // 0x004BEFC0
// ===== globals and constants ==============================================
extern uint32_t g_stackCookie;      // 0x00A57ABC  __security_cookie
// The queue submitted by 0x0041C770 ([ebp+8], kept in EBX until the tail
// where EBX is reloaded from +0x10FC8).
struct EffectQueue {
    uint8_t pad00000[0x10FC8];
    void *iface10FC8;      // +0x10FC8  reloaded into EBX in the tail
    uint8_t pad10FCC[0x764];
    uint32_t value10730;   // +0x10730
    uint8_t pad10734[0x140];
    uint32_t value10874;   // +0x10874
    uint8_t pad10878[0x140];
    uint32_t value109B8;   // +0x109B8
    uint8_t pad109BC[0x140];
    uint32_t value10AFC;   // +0x10AFC
    uint8_t pad10B00[0x140];
    uint32_t value10C40;   // +0x10C40
    uint8_t pad10C44[0x140];
    uint32_t value10D84;   // +0x10D84
    uint8_t pad10D88[0x144];
    uint32_t value10ECC;   // +0x10ECC
    uint8_t pad10ED0[0xFC];
    uint32_t value10FCC;   // +0x10FCC  (0x0041C0D0 path only)
    void *iface10FD4;      // +0x10FD4  (0x0041C0D0 path only)
    uint8_t pad10FD8[0x08];
    uint32_t value10FE0;   // +0x10FE0
    void *iface10FE8;      // +0x10FE8  dispatched through slots 0x04, 0x10, 0x1C
    uint8_t pad10FEC[0x08];
    uint32_t value10FF4;   // +0x10FF4
    void *iface10FF8;      // +0x10FF8
    void *iface10FFC;      // +0x10FFC
    void *iface11000;      // +0x11000
    void *iface11004;      // +0x11004
    void *iface11008;      // +0x11008
    void *iface1100C;      // +0x1100C
    void *iface11010;      // +0x11010
    void *iface11014;      // +0x11014
    void *iface11018;      // +0x11018
    uint8_t pad1101C[0x14];
    void *iface11030;      // +0x11030
    void *iface11034;      // +0x11034
    void *iface11038;      // +0x11038
    void *iface1103C;      // +0x1103C
    void *iface11040;      // +0x11040
    uint8_t pad11044[0x20];
    void *iface11064;      // +0x11064
    void *iface11068;      // +0x11068
    void *iface1106C;      // +0x1106C
    void *iface11070;      // +0x11070
    void *iface11074;      // +0x11074
    uint8_t pad11078[0x1C];
    void *iface11094;      // +0x11094
    void *iface11098;      // +0x11098
    void *iface1109C;      // +0x1109C
    void *iface110A0;      // +0x110A0
    void *iface110A4;      // +0x110A4
    void *iface110A8;      // +0x110A8
    void *iface110AC;      // +0x110AC
    void *iface110B0;      // +0x110B0
    uint8_t pad110B4[0x08];
    void *iface110BC;      // +0x110BC
    void *iface110C0;      // +0x110C0
    uint8_t pad110C4[0xF0];
    uint32_t value111B4;   // +0x111B4
    uint32_t value111B8;   // +0x111B8
    EffectRecord *record111BC; // +0x111BC  (0x0041C0D0 path)
    EffectRecord *record111C0; // +0x111C0
    uint32_t value111C4;   // +0x111C4
    uint8_t pad111C8[0x20];
    uint32_t value111E8;   // +0x111E8
    uint32_t value111EC;   // +0x111EC
    uint32_t value111F0;   // +0x111F0
    uint32_t value111F4;   // +0x111F4
    uint32_t value111F8;   // +0x111F8
};
// The record at queue+0x111C0. Only float words are read, at many offsets.
struct EffectRecord {
    uint8_t pad00[0x08];
    float field08;         // +0x08
    float field0C;         // +0x0C
    float field10;         // +0x10
    float field14;         // +0x14
    float field18;         // +0x18
    float field1C;         // +0x1C
    float field20;         // +0x20
    float field24;         // +0x24
    float field28;         // +0x28
    float field2C;         // +0x2C
    float field30;         // +0x30
    float field34;         // +0x34
    float field38;         // +0x38
    uint8_t pad3C[0x08];
    float field44;         // +0x44
    uint8_t pad48[0x08];
    float field50;         // +0x50
    uint8_t pad54[0x04];
    float field58;         // +0x58
    float field5C;         // +0x5C
    float field60;         // +0x60
    float field64;         // +0x64
    float field68;         // +0x68
};
// The camera object at [0x00EAF4B0] -> +0xEE8 (fields used here).
struct EffectCamera {
    Vec3f position;        // +0x00
    uint8_t pad0C[0x28];
    float matrix34[16];    // +0x34
    uint8_t pad74[0x80];
    float matrixF4[16];    // +0xF4
};
// The object at [0x00EAF4B0].
struct EffectRoot {
    uint8_t pad00[0xEE8];
    EffectCamera *cameraEE8; // +0xEE8
};
// The render root at [0x00EAD0B0] as seen here.
struct EffectRenderRoot {
    uint8_t pad00[0x8B0];
    uint32_t field8B0;     // +0x8B0
    uint8_t pad8B4[0x04];
    uint32_t field8B8;     // +0x8B8
    uint8_t pad8BC[0x5698];
    float field5F54;       // +0x5F54
};
// The D3D10 resource/effect registry at [0x00EABAA8] (LIKELY, from the
// subsystem notes): its first word is an object with a vtable.
struct D3DRegistry {
    void *object00;        // +0x00
};
// ===== external helpers (VA in the comment) ================================
void EffectTruncate0040F3E0(uint32_t a, uint32_t b, uint32_t c, uint32_t d); // 0x0040F3E0
void Fn847640(void);                                   // 0x00847640
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
extern void *g_objEAF49C;           // 0x00EAF49C  render-state object (G_PRENDERSTATE)
extern void *g_d3dRegistryA8;       // 0x00EABAA8  D3D10 resource/effect registry (LIKELY)
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x04, +0x08)
}
