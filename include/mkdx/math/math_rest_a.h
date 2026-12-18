// ---------------------------------------------------------------------------
// math_rest_a.h - remaining math batch, part A
//
// Four bodies of the continuation list: two draw-list updates
// (0x00411210, 0x00413580), an effect submit (0x00417C30) and a render
// object batch (0x004CB8A0). Only the offsets the reconstructed functions
// touch are declared, with the role they were proven to have (CONFIRMED when
// a store/load decides it, LIKELY otherwise).
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
// ===== 0x00411210 =========================================================
// One entry of the 0x1C-stride array [self+0x240, self+0x244).
struct MathDrawEntry {
    Vec3f position;          // +0x00
    int32_t index;           // +0x0C  selects the per-entry block and tables
    float value10;           // +0x10  written back by the update
    uint8_t pad14[4];
    uint8_t enabled18;       // +0x18
    uint8_t pad19[3];
};
// One 0x90-byte block of the owner, selected by MathDrawEntry::index.
struct MathDrawBlock {
    uint8_t pad00[0x38];
    Vec3f axis38;            // +0x38
    Vec3f axis44;            // +0x44
    float scale50;           // +0x50
    uint8_t pad54[0x3C];
};
// Owner updated by 0x00411210 (self = [ebp+8], ret 4).
struct MathDrawList {
    uint8_t pad000[0x38];
    uint8_t blockBytes38[0x208]; // +0x38  inline 0x90-stride blocks (count dynamic)
    MathDrawEntry *begin240; // +0x240
    MathDrawEntry *end244;   // +0x244
    uint8_t pad248[0x08];
    int32_t renderId250[4];  // +0x250  per-entry render ids (indexed; count not established)
    uint8_t enabled260;      // +0x260
    uint8_t pad261[0x107];
    uint32_t owner368;       // +0x368  handed to 0x00411D60
    uint8_t pad36C[0x2C];
    uint32_t id398;          // +0x398
    uint8_t pad39C[0x0C];
    uint32_t processed3A8;   // +0x3A8
};
// Camera object at [0x00EAF4B0] -> +0xEE8.
struct MathCamera {
    Vec3f position;          // +0x00
    uint8_t pad0C[0xA8];
    float scaleB4;           // +0xB4
};
// Render queue at [0x00EAD0B0] -> +0x4468 (fields used by this batch).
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
// The root at [0x00EAD0B0]: only the render queue pointer is used here.
struct RenderRoot {
    uint8_t pad00000[0x4468];
    void *queue4468;         // +0x4468
};
// ===== 0x00413580 =========================================================
// The object updated by 0x00413580 (this = ECX at entry, moved to EDI).
struct EffectCameraList {
    uint8_t pad000[0x480];
    uint32_t begin480;       // +0x480  first entry of the 0x34-stride array
    uint32_t end484;         // +0x484  end of the array
    uint8_t pad488[0x60];
    uint8_t enabled4E8;       // +0x4E8
    uint8_t field4E9;        // +0x4E9  second flag, read through the EDI alias
    uint8_t pad4EA[0x276];
    uint32_t field760;       // +0x760  read through the EDI alias
    uint32_t count768;       // +0x768  incremented through the EDI alias
};
// One 0x34-stride entry of the array above.
struct EffectCameraEntry {
    Vec3f position;          // +0x00
    Vec3f field0C;           // +0x0C
    uint32_t field18;        // +0x18  optional pointer with a table at +0x10C
    uint32_t field1C;        // +0x1C
    uint32_t field20;        // +0x20  selects the per-entry block
    float field24;           // +0x24  result written back
    uint8_t pad28[4];
    uint8_t flag2C;          // +0x2C
    uint8_t pad2D[3];
    float field30;           // +0x30
};
// ===== 0x00417C30 =========================================================
// The render device submitted by 0x00417C30 (this = ECX at entry, kept in EBX).
// Every +0x106xx word is an interface pointer whose vtable is dispatched.
struct EffectRenderDevice {
    uint8_t pad00000[0x10620];
    void *iface10620;        // +0x10620
    uint8_t pad10624[0x3C];
    void *iface10660;        // +0x10660
    void *iface10664;        // +0x10664
    void *iface10668;        // +0x10668
    void *iface1066C;        // +0x1066C
    void *iface10670;        // +0x10670
    uint8_t pad10674[0x24];
    void *iface10698;        // +0x10698
    uint8_t pad1069C[0x4C];
    void *iface106E8;        // +0x106E8
    uint8_t pad106EC[0x04];
    void *iface106F0;        // +0x106F0
    void *iface106F4;        // +0x106F4
    uint8_t pad106F8[0x34];
    void *iface1072C;        // +0x1072C
    uint8_t pad10730[0x08];
    void *iface10738;        // +0x10738
    void *iface1073C;        // +0x1073C
    void *iface10740;        // +0x10740
    uint8_t pad10744[0x7C];
    uint8_t count107C0;      // +0x107C0
    uint8_t pad107C1[0x4F];
    uint32_t field10810;     // +0x10810
};
// The item submitted by 0x00417C30 ([ebp+8]).
struct EffectSubmitItem {
    uint32_t field00;        // +0x00
    Vec3f field04;           // +0x04
    float field0C;           // +0x0C  sample value compared against 1.0 / 0.0
    uint32_t field10;        // +0x10  matrix pointer
    uint32_t field14;        // +0x14  stored into the device at the end
};
// A dispatched interface: the object starts with its vtable pointer. The
// offsets 0x64 / 0x6C / 0x74 / 0x84 are vtable slots reached through the
// interface pointer (the lift reads [ecx+slot] after loading the vtable).
struct EffectInterface {
    void *vtable;            // +0x00
};
// ===== 0x004CB8A0 =========================================================
// Owner of the render batch ([ebp+8]).
struct RenderBatchOwner {
    uint8_t pad00[0x04];
    void *sub04;             // +0x04  object with a table at +0x298 and vec at +0x50
    void *field08;           // +0x08  object with a mode byte at +0x100
    uint8_t flag0C;          // +0x0C
    uint8_t pad0D[0xAB];
    int32_t countB8;         // +0xB8
    uint8_t padBC[0x04];
    void *ptrC0;             // +0xC0  record array, stride 0xF8
    void *ptrC4;             // +0xC4  auxiliary array, stride 0xF8
    int32_t *indicesC8;      // +0xC8  record index per entry
};
// Mode object reached through owner+0x08.
struct RenderBatchMode {
    uint8_t pad00[0x100];
    uint8_t mode100;         // +0x100
};
// The sub-object at owner+0x04.
struct RenderBatchSub04 {
    uint8_t pad00[0x50];
    float field50;           // +0x50
    float field54;           // +0x54
    float field58;           // +0x58
    uint8_t pad5C[0x04];
    float field60;           // +0x60
    float field64;           // +0x64
    uint8_t pad68[0x230];
    uint32_t field298;       // +0x298
};
// One 0xF8-stride record of the batch (owner+0xC0).
struct RenderBatchRecord {
    uint8_t pad00[0x40];
    uint32_t field40[16];    // +0x40  copied from the +0xE0 source
    uint32_t field80;        // +0x80
    uint32_t field84;        // +0x84
    uint32_t field88;        // +0x88
    uint32_t field8C;        // +0x8C
    uint8_t pad90[0x40];
    uint32_t fieldD0;        // +0xD0
    uint32_t fieldD4;        // +0xD4
    uint32_t fieldD8;        // +0xD8
    uint32_t fieldDC;        // +0xDC
    void *fieldE0;           // +0xE0  source record (+0x90 block, +0xE8..F4 gains)
    uint8_t padE4[0x04];
    float fieldE8;           // +0xE8
    float fieldEC;           // +0xEC
    float fieldF0;           // +0xF0
    float fieldF4;           // +0xF4
};
// One 0xF8-stride auxiliary record (owner+0xC4).
struct RenderBatchAux {
    uint8_t pad00[0x78];
    Vec4f vec78;             // +0x78
    uint8_t pad88[0x40];
    float gainC8;            // +0xC8
    float gainCC;            // +0xCC
    float gainD0;            // +0xD0
    float gainD4;            // +0xD4
};
// ===== external helpers (VA in the comment) ================================
void BuildMatrixFromAxis(Mat4 *out, const Vec3f *axis);   // 0x00410410
void Fn410D00(int32_t *slot);                             // 0x00410D00
void Fn411D60(MathDrawEntry *entry, uint32_t *owner);     // 0x00411D60
bool Fn8323A0(MathCamera *camera, float value);           // 0x008323A0
void EffectRowUpdate0041C770(RenderQueue *queue, float value);           // 0x0041C770
void SecurityCheckCookie(uint32_t cookie);                // 0x008C68A1
void Fn413010(void *a, void *b);                          // 0x00413010
void Fn4123C0(void *matrix, const Vec3f *axis);            // 0x004123C0
void Fn414030(void *object);                              // 0x00414030
void EffectRowUpdate0041C0D0(void *queue, float value);                  // 0x0041C0D0
void Fn418890(void *out, void *a, void *b);               // 0x00418890
Vec4f *Vec3NormalizeRec4(Vec4f *v);                       // 0x004187F0
void Fn4D4DD0(void *matrix, void *source);                // 0x004D4DD0
void Fn4D4F40(void *matrix, void *source, void *sub);     // 0x004D4F40
void Fn4BECC0(float *matrix, float x, float y, float z);  // 0x004BECC0
void Fn4BED50(uint32_t sub298, const uint32_t *stackBlock, const void *a,
              const void *b, const float *matrix, const void *c,
              const float *out);                         // 0x004BED50
void *CopyVec4(void *dst, const void *src);               // 0x008997A0
// ===== globals and constants ==============================================
extern uint32_t g_stackCookie;      // 0x00A57ABC  __security_cookie
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x08 int)
extern const int32_t kMathCountA;    // 0x00A94FC0  integer constant compared with a ratio
extern const int32_t kMathCountB;    // 0x00A94FC4
extern const int32_t kMathCountC;    // 0x00A94FC8
extern const int32_t kMathLimitB;    // 0x00A94FB0
extern const int32_t kMathLimitB4;   // 0x00A94FB4
extern const float kAngleConstF;     // 0x0099269C
void Fn41C770(RenderQueue *queue, float value);           // 0x0041C770
void Fn41C0D0(void *queue, float value);                  // 0x0041C0D0
}
