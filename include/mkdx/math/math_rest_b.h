// ---------------------------------------------------------------------------
// math_rest_b.h - remaining math batch, part B
//
// Five bodies: a block mirror into [0xEAD0B8] (0x00413B20), a camera matrix
// update (0x00418E10), an x87 geometry kernel (0x004247F0), a long x87
// transform (0x0042DF90) and a collision capsule kernel (0x008330E0).
// Overlays declare only the offsets the bodies touch.
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
// ===== shared =============================================================
// Math singleton at [0x00EAF4B0]: camera at +0xEE8, viewport matrices at
// +0xF4, second table at +0xEAF4B8 etc.
struct MathRoot {
    uint8_t pad000[0xF4];
    void *viewportF4;        // +0xF4
    uint8_t padF8[0xDF0];
    void *cameraEE8;         // +0xEE8
};
// Render singleton at [0x00EAD0B0]: the queue at +0x4468.
struct RenderRoot {
    uint8_t pad00000[0x4468];
    void *queue4468;         // +0x4468
};
// Queue object written by the batch.
struct RenderQueue {
    uint8_t pad00000[0x111B8];
    uint32_t field111B8;     // +0x111B8
    uint32_t field111BC;     // +0x111BC
    uint32_t field111C0;     // +0x111C0
    uint32_t field111C4;     // +0x111C4
    uint32_t field111E8;     // +0x111E8
    uint32_t field111EC;     // +0x111EC
    uint32_t field111F0;     // +0x111F0
    uint32_t field111F4;     // +0x111F4
    uint32_t field111F8;     // +0x111F8
};
// Camera object at [0x00EAF4B0] -> +0xEE8 (position xyz first, floats after).
struct MathCamera {
    Vec3f position;          // +0x00
    uint8_t pad0C[0xA8];
    float scaleB4;           // +0xB4
};
// Mirror destination at [0x00EAD0B8] as seen by 0x00413B20.
struct MirrorTarget {
    uint8_t blocks[0x4E8];
    uint8_t flag4E8;         // +0x4E8
    uint8_t flag4E9;         // +0x4E9
};
// ===== 0x00418E10 =========================================================
// (No single register carries the argument object; @this none.)
// The render subsystem passed at [ebp+8].
struct RenderSubsystem {
    uint8_t pad00000[0x10734];
    uint32_t field10734;     // +0x10734
    uint8_t pad10738[0x20];
    uint32_t field10758;     // +0x10758  gate: update only when non-zero
    uint8_t pad1075C[0x10];
    void *field1076C;        // +0x1076C  per-entry target record
    uint32_t field10770;     // +0x10770
    int32_t field10774;      // +0x10774  divisor (int)
};
// The render owner at [0x00EAD0B0] as seen here.
struct RenderOwner {
    uint8_t pad00000[0x4468];
    void *queue4468;         // +0x4468
    uint8_t pad446C[0x1AF8];
    uint8_t effectTable5F64; // +0x5F64  base of a 4-byte-stride entry array
    uint8_t pad5F65[0x27];
    uint8_t flag5F8C;        // +0x5F8C
};
// Target record reached through RenderSubsystem::field1076C.
struct RenderTargetRecord {
    uint8_t pad000[0x2C];
    float field2C;           // +0x2C
    float field30;           // +0x30
    uint8_t pad34[0x160];
    uint8_t flag194;         // +0x194
    float field198;          // +0x198
    float field19C;          // +0x19C
    float field1A0;          // +0x1A0
    float field1A4;          // +0x1A4
};
// ===== 0x00420410 =========================================================
// (No single register carries the owner; @this none. The body touches 92
// offsets of the object at [ebp+8] - see the lift for the full map.)
// The object updated by 0x00420410 (only the fields this reconstruction
// names; the lift touches 92 offsets).
struct EffectDispatchOwner {
    void *field004;         // +0x04
    uint8_t pad008[0x4C];
    uint32_t field054;      // +0x54  gate (render list)
    uint8_t pad058[0x2C];
    uint32_t field084;      // +0x84  gate (second list)
    uint8_t pad088[0x1C];
    void *field0A4;      // +0xA4
    void *field0A8;      // +0xA8
    uint8_t pad0AC[0x10];
    void *field0BC;      // +0xBC
    uint8_t pad0C0[0x44];
    void *field104;      // +0x104
    uint8_t pad108[0x14];
    void *field11C;      // +0x11C
    uint8_t pad120[0xA8];
    void *field1C8;      // +0x1C8
    uint8_t pad1CC[0x14];
    uint32_t field1E0;      // +0x1E0
    uint8_t pad1E4[0x10C];
    uint32_t field2F0;      // +0x2F0
    uint8_t pad2F4[0x34];
    uint32_t field328;      // +0x328
    uint8_t pad32C[0x10];
    uint32_t field33C[8];   // +0x33C  per-index table (0x32C is indexed)
    uint8_t pad35C[0x08];
    float field364;        // +0x364
    float field368;        // +0x368
    float field36C;        // +0x36C
    float field370;        // +0x370
    float field374;        // +0x374
    int32_t field378;      // +0x378
    uint8_t field37C;      // +0x37C
    uint8_t field37D;      // +0x37D
    uint8_t field37E;      // +0x37E
    uint8_t field37F;      // +0x37F
    uint32_t field380;      // +0x380
    uint32_t field384;      // +0x384
    uint32_t field388;      // +0x388
    uint8_t pad38C[0x10];
    uint32_t field39C;      // +0x39C
    float field3A0;        // +0x3A0
    float field3A4;        // +0x3A4
    float field3A8;        // +0x3A8
    float field3AC;        // +0x3AC
    float field3B0;        // +0x3B0
    float field3B4;        // +0x3B4
    int32_t field3B8;      // +0x3B8  index into +0x32C
    float field3BC;        // +0x3BC
};
// ===== 0x004247F0 =========================================================
// Owner of 0x004247F0 (this = ECX).
struct GeometryKernelOwner {
    uint8_t pad000[0x18];
    uint32_t field18;        // +0x18
    uint8_t pad1C[0x04];
    uint32_t field20;        // +0x20
    uint8_t pad24[0x0C];
    uint32_t field30;        // +0x30
    uint8_t pad34[0x04];
    uint32_t field38;        // +0x38
    uint8_t pad3C[0x32C];
    uint32_t field368;       // +0x368
    void *dispatcher00;     // +0x00  // recovered from batch variant
    void *field10;          // +0x10  // recovered from batch variant
    uint8_t flag24;         // +0x24  one-time init flag  // recovered from batch variant
    void *iface04;          // +0x04  // recovered from batch variant
    void *iface08;          // +0x08  // recovered from batch variant
    void *obj18;            // +0x18  // recovered from batch variant
    void *obj1C;            // +0x1C  // recovered from batch variant
};
// ===== 0x0042DF90 =========================================================
// Owner of 0x0042DF90 (this = EDI at entry, kept).
struct TransformBatch {
    uint8_t pad000[0x08];
    uint32_t field08;        // +0x08
    uint8_t pad0C[0x08];
    float field14;           // +0x14
    float field18;           // +0x18
    float field1C;           // +0x1C
    float field20;           // +0x20
    float field24;           // +0x24
    float field28;           // +0x28
    float field2C;           // +0x2C
    float field30;           // +0x30
    uint8_t pad34[0x04];
    float field38;           // +0x38
    float field3C;           // +0x3C
    float field40;           // +0x40
    float field44;           // +0x44
    int32_t fieldE04;        // +0xE04  signed gate  // recovered from batch variant
    int32_t heightD04;       // +0xD04  // recovered from batch variant
    void *subD38;            // +0xD38  sub-object (also the RGBA output)  // recovered from batch variant
    int32_t widthD00;        // +0xD00  // recovered from batch variant
};
// The sub-object at owner+0xD38.
struct TransformSub {
    uint8_t pad00[0x10];
    void *field10;           // +0x10  byte buffer
    uint8_t pad14[0x0C];
    uint32_t field20;        // +0x20  range begin
    uint32_t field24;        // +0x24  range end
    uint8_t pad28[0x24];
    uint8_t flag4C;          // +0x4C
    float field50;           // +0x50
    float field54;           // +0x54
    float field58;           // +0x58
};
// ===== 0x008330E0 =========================================================
// Owner of 0x008330E0 (this = ECX): the capsule fields live here.
struct CapsuleOwner {
    uint8_t pad000[0x04];
    Vec3f point04;           // +0x04
    Vec3f point10;           // +0x10
    uint8_t pad1C[0x04];
    float radius20;          // +0x20
    uint8_t pad24[0x0C];
    float limit30;           // +0x30
};
// ===== external helpers (VA in the comment) ===============================
void SecurityCheckCookie(uint32_t cookie);               // 0x008C68A1
void StackProbe(uint32_t size);                           // 0x008C70A0  __chkstk
void Fn418890(void *out, void *a, void *b);               // 0x00418890
Vec4f *Vec3NormalizeRec4(Vec4f *v);                       // 0x004187F0
void Mat4Mul(Mat4 *out, const Mat4 *a, const Mat4 *b);    // 0x004188E0
void Fn431230(void *object);                              // 0x00431230
void Fn40F3E0(uint32_t mode, void *owner, uint32_t a, uint32_t b, uint32_t c); // 0x0040F3E0
void Fn8F1C00();                                         // 0x008F1C00  cos
void Fn8F1BFA();                                         // 0x008F1BFA  sin
void Fn94341C();                                         // 0x0094341C  floor
float Fn410120(float value);                             // 0x00410120  sqrt
void Fn410140(void *out, void *a, void *b);               // 0x00410140  subtract
void Fn410410(void *out, void *axis);                     // 0x00410410
// ===== globals and constants ==============================================
extern uint32_t g_stackCookie;      // 0x00A57ABC  __security_cookie
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
extern void *g_renderRootB8;        // 0x00EAD0B8  mirror target object
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x08 int)
extern void *g_objEAF49C;           // 0x00EAF49C  math/global object
extern void *g_objEC29BC;           // 0x00EC29BC
extern void *g_d3dRegistryA8;       // 0x00EABAA8  D3D10 resource/effect registry (LIKELY)
extern void *g_sortContext625D90;   // 0x00625D90  sort context
extern const float g_const98BCBC;   // 0x0098BCBC
extern const double g_constA177D8;  // 0x00A177D8
}
