// ---------------------------------------------------------------------------
// math_rest_c.h - remaining math batch, part C
//
// 0x004B9780: per-id effect batch submit. Iterates a zero-terminated uint16
// id list, drives a renderer object through nine vtable slots and fills a
// draw state consumed by 0x008883A0. Offsets are declared with the role the
// lift proves (CONFIRMED by a store/load, LIKELY otherwise).
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
struct EffectBatchSink;
struct EffectBatchCore;
struct EffectRenderer;
// ===== 0x00425B90 =========================================================
// The submit device (this = ECX at entry -> EBX). No single register carries
// it through the body, so @this none; the layout is documented here.
struct EffectSubmitDevice {
    uint32_t firstWord00;   // +0x00
    uint8_t pad004[0x1061C];
    void *iface10620;       // +0x10620
    void *iface10624;       // +0x10624
    void *iface10628;       // +0x10628
    void *iface1062C;       // +0x1062C
    void *iface10630;       // +0x10630
    void *iface10634;       // +0x10634
    uint8_t pad10638[0x24];
    void *iface1065C;       // +0x1065C
    void *iface10660;       // +0x10660
    void *iface10664;       // +0x10664
    void *iface10668;       // +0x10668
    uint8_t pad1066C[0x20];
    void *iface1068C;       // +0x1068C
    uint8_t pad10690[0x38];
    void *iface106C8;       // +0x106C8
    void *iface106CC;       // +0x106CC
    void *iface106D0;       // +0x106D0
    void *iface106D4;       // +0x106D4
    uint8_t pad106D8[0x04];
    void *iface106DC;       // +0x106DC
    uint8_t pad106E0[0x10];
    void *iface106F0;       // +0x106F0
    void *iface106F4;       // +0x106F4
    void *iface106F8;       // +0x106F8
    void *iface106FC;       // +0x106FC
    void *iface10700;       // +0x10700
    void *iface10704;       // +0x10704
    void *iface10708;       // +0x10708
    uint8_t pad1070C[0x04];
    uint8_t byte10710;      // +0x10710
};
// The object at [0x00EAF4B8] read by 0x00425B90 (camera scratch block).
struct MathScratchBlock {
    uint8_t pad000[0x488];
    float field488;        // +0x488
    float field48C;        // +0x48C
    float field490;        // +0x490
    uint8_t pad494[0x04];
    float field498;        // +0x498
    float field49C;        // +0x49C
    float field4A0;        // +0x4A0
    uint8_t pad4A4[0x04];
    float field4A8;        // +0x4A8
    float field4AC;        // +0x4AC
    float field4B0;        // +0x4B0
    uint8_t pad4B4[0x10];
    float field4C4;        // +0x4C4
    uint8_t pad4C8[0x10];
    float field4D8;        // +0x4D8
};
// ===== 0x00425FB0 =========================================================
// The submit device of 0x00425FB0 (this = ECX -> EDI). @this none.
struct EffectSubmitDeviceB {
    uint32_t field000;      // +0x0
    uint8_t pad004[0x10634];
    void *iface10638;       // +0x10638
    void *iface1063C;       // +0x1063C
    void *iface10640;       // +0x10640
    void *iface10644;       // +0x10644
    void *iface10648;       // +0x10648
    void *iface1064C;       // +0x1064C
    void *iface10650;       // +0x10650
    void *iface10654;       // +0x10654
    uint8_t pad10658[0x38];
    void *iface10690;       // +0x10690
    void *iface10694;       // +0x10694
    void *iface10698;       // +0x10698
    void *iface1069C;       // +0x1069C
    void *iface106A0;       // +0x106A0
    void *iface106A4;       // +0x106A4
    void *iface106A8;       // +0x106A8
    void *iface106AC;       // +0x106AC
    void *iface106B0;       // +0x106B0
    uint8_t pad106B4[0x30];
    void *iface106E4;       // +0x106E4
    void *iface106E8;       // +0x106E8
    void *iface106EC;       // +0x106EC
    uint8_t pad106F0[0x24];
    uint32_t field10714;    // +0x10714
};
// The state object passed at [ebp+8] to 0x00425FB0.
struct EffectSubmitState {
    void *record00;         // +0x00
    Vec3f field04;          // +0x04
    Vec3f field14;          // +0x14
    uint32_t field24;       // +0x24  mode compared with 1
    uint8_t pad28[0x0C];
    uint32_t field34;       // +0x34
    uint32_t field38;       // +0x38
    uint32_t field3C;       // +0x3C
    uint32_t field40;       // +0x40
    uint32_t field44;       // +0x44
    uint8_t pad48[0x10];
    uint32_t field58;       // +0x58
};
// ===== 0x004B9780 =========================================================
// The owner of 0x004B9780 ([ebp+8]). Only the fields the body names.
struct SpriteInitOwner {
    void *vtable00;         // +0x00  dispatched by slot
    int32_t count04;        // +0x04  set to -1 at the end
    uint8_t pad08[0x98];
    void *fieldA0;          // +0xA0  state object (gate byte at +0x40)
};
void SecurityCheckCookie(uint32_t cookie);                // 0x008C68A1
void Mat4Mul(Mat4 *out, const Mat4 *a, const Mat4 *b);    // 0x004188E0
bool Fn836F70(uint32_t object);                          // 0x00836F70
void Fn8382F0(float *out, float f0, float f1, float f2, float f3,
              float f4, float f5, float f6, float f7, float f8,
              float f9);                                // 0x008382F0
void Fn4B8F70(const float *matrix, uint32_t extra);       // 0x004B8F70
void Fn8883A0(const float *matrix);                       // 0x008883A0
extern const float kMatrixScaleF;  // 0x00A17E00
// ===== globals and constants ==============================================
extern uint32_t g_stackCookie;             // 0x00A57ABC  __security_cookie
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
// Owner passed at [ebp+8] to 0x004B9780 (held in EBX until the renderer is
// loaded into EBX at 0x004B9943).
struct EffectBatchOwner {
    uint8_t pad00[0x04];
    int32_t count04;         // +0x04  compared with 0 for the 0x004B8F70 argument
    uint8_t pad08[0x04];
    int32_t values0C[8];    // +0x0C  int array walked by 4 in the id==0xA path (count not established)
    uint8_t pad2C[0x6C];
    void *field98;           // +0x98  object whose first word is the ECX argument of 0x008883A0
    uint8_t pad9C[0x04];
    EffectBatchSink *sinkA0;  // +0xA0
};
// First object reached through owner+0xA0.
struct EffectBatchSink {
    EffectBatchCore *core00; // +0x00
};
// The core reached as [owner+0xA0] -> +0x00.
struct EffectBatchCore {
    uint8_t pad00[0x2C];
    EffectRenderer *renderer2C; // +0x2C  dispatched through its vtable
    uint8_t pad30[0x10];
    uint8_t enabled40;       // +0x40  tested at entry; zero skips the whole body
};
// Dispatched renderer: only its vtable pointer is used directly. The slots
// reached by 0x004B9780 are 0x14, 0x18, 0x1C, 0x20, 0x34, 0x3C, 0x44, 0x4C.
struct EffectRenderer {
    void *vtable;            // +0x00
};
// Draw state assembled on the stack and handed to 0x008883A0 together with
// the object at [owner+0x98]. The matrix is an almost-identity block whose
// stores are kept exactly as lifted.
struct EffectDrawState {
    const void *table;       // +0x00  0x00A14764
    uint32_t id;             // +0x04
    uint32_t flag;           // +0x08
    float mat[16];           // +0x0C
};
// ===== external helpers (VA in the comment) ================================
// Two call shapes of the same helper (the guest pushes 9 floats at
// 0x004B9839 and 8 at 0x004B9A87): overloads, one VA.
const float *Fn8382F0(float a, float b, float c, float d, float e, float f,
                      float g, float h, float i);        // 0x008382F0  matrix from 9 floats
const float *Fn8382F0(float a, float b, float c, float d, float e, float f,
                      float g, float h);                 // 0x008382F0  matrix from 8 floats
void Fn4B8F70(float *block, const void *ids);             // 0x004B8F70
void Fn8883A0(EffectDrawState *state, void *object);      // 0x008883A0
extern const uint8_t g_effectTableA14764[]; // 0x00A14764  table pointer stored in the draw state
extern const float g_effectScaleA17E00;    // 0x00A17E00  float scale for the matrix builder
extern const double g_effectScaleA18258;   // 0x00A18258  double scale for the running x87 value
}
