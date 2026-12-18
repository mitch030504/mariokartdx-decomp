// ---------------------------------------------------------------------------
// math_rest_d.h - remaining math batch, part D
//
// 0x00425FB0: render-state submit. The device object (ECX at entry) owns a
// block of interface pointers at +0x10638..+0x10714; every dispatch goes
// through one of them. The item ([ebp+8]) supplies the values.
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
// ===== 0x008328F0 =========================================================
// The object updated by 0x008328F0 (this = EDI at entry, kept).
struct CameraVectorState {
    uint8_t pad000[0x9F0];
    Vec3f point9F0;         // +0x9F0
    Vec3f point9FC;         // +0x9FC
    uint8_t padA08[0x0C];
    float fieldA14;         // +0xA14
    uint8_t padA18[0x4EC];
    float fieldF04;         // +0xF04
    float fieldF08;         // +0xF08
    float fieldF0C;         // +0xF0C
    float fieldF10;         // +0xF10
    uint8_t padF14[0x08];
    float fieldF1C;         // +0xF1C
};
// ===== 0x00831860 =========================================================
// The object updated by 0x00831860 ([ebp+8], this = EBX): three Vec3
// triples, declared scalar by scalar because the lift touches every offset.
struct CameraMatrixSource {
    float a00;              // +0x00
    float a04;              // +0x04
    float a08;              // +0x08
    float a0C;              // +0x0C
    float a10;              // +0x10
    float a14;              // +0x14
    float a18;              // +0x18
    float a1C;              // +0x1C
    float a20;              // +0x20
};
// ===== 0x0041C0D0 / 0x0041C770 ============================================
// The device rows of the two effect updates ([ebp+8]). Only the anchors are
// modelled; the full row is read by raw offset in the .cpp.
struct EffectRowOwner {
    uint8_t pad000[0x10FE0];
    void *iface10FE0;      // +0x10FE0
    uint8_t pad10FE4[0x04];
    void *iface10FE8;      // +0x10FE8
    void *iface10FF4;      // +0x10FF4
    void *iface10FF8;      // +0x10FF8
    void *iface10FFC;      // +0x10FFC
    void *iface11000;      // +0x11000
    uint8_t pad11004[0x111BC - 0x11004];
    void *iface111BC;      // +0x111BC
    void *iface111C0;      // +0x111C0
    uint8_t pad111C4[0x111E8 - 0x111C4];
    uint32_t field111E8;   // +0x111E8
    uint32_t field111EC;   // +0x111EC
    uint32_t field111F0;   // +0x111F0
    uint32_t field111F4;   // +0x111F4
    uint32_t field111F8;   // +0x111F8
};
void SecurityCheckCookie(uint32_t cookie);              // 0x008C68A1
// ===== globals and constants ==============================================
extern uint32_t g_stackCookie;       // 0x00A57ABC  __security_cookie
extern void *g_mathRoot;            // 0x00EAF4B0  math singleton
extern void *g_renderRoot;           // 0x00EAD0B0  render singleton
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x04, +0x08 ints)
extern void *g_renderRootB8;        // 0x00EAD0B8  mirror target object
extern void *g_objEAF49C;           // 0x00EAF49C  math/global object
extern float g_cam470;              // 0x00EAF470
extern float g_cam478;              // 0x00EAF478
extern float g_angle2148;           // 0x00EC2148
extern float g_angle214C;           // 0x00EC214C
extern float g_angle2150;           // 0x00EC2150
extern float g_angle2154;           // 0x00EC2154
extern float g_angle2158;           // 0x00EC2158
extern float g_angle215C;           // 0x00EC215C
extern float g_angle2160;           // 0x00EC2160
extern float g_angle2164;           // 0x00EC2164
extern float g_angle2168;           // 0x00EC2168
extern float g_angle216C;           // 0x00EC216C
extern float g_angle2170;           // 0x00EC2170
extern float g_angle2174;           // 0x00EC2174
// The device object of 0x00425FB0 (ECX at entry, kept in EDI).
struct RenderDevice {
    uint8_t pad00000[0x10638];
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
    void *field10714;      // +0x10714
};
// The item submitted by 0x00425FB0 ([ebp+8], kept in EBX; EBX advances by
// 0x14 before the last pair of dispatches).
struct EffectItem {
    void *vtable00;        // +0x00  only its first words are read (+0x10..+0x40)
    uint32_t field04[4];   // +0x04  address taken (lea) for a dispatch
    uint8_t pad14[0x10];
    int32_t field24;      // +0x24  compared with 1
    uint8_t pad28[0x0C];
    void *field34;        // +0x34  optional object with a word at +0x10C
    void *field38;        // +0x38
    void *field3C;        // +0x3C
    void *field40;        // +0x40
    void *field44;        // +0x44
    uint8_t pad48[0x10];
    void *field58;        // +0x58
};
// The render root at [0x00EAD0B0] (only the fields this body touches).
struct FrameServices {
    uint8_t pad0000[0x12D0];
    uint32_t field12D0;     // +0x12D0
    uint8_t pad12D4[0x140];
    uint32_t field1414;     // +0x1414
};
// The object at [0x00EAF4B8] (only the fields this body touches).
struct EffectRootB8 {
    uint8_t pad000[0x4EC];
    uint8_t field4EC;      // +0x4EC  byte argument of slot 0x84
    float field4F0;        // +0x4F0
    float field4F4;        // +0x4F4
    float field4F8;        // +0x4F8
    uint8_t pad4FC[0x10];
    uint8_t field50C;      // +0x50C  byte argument of slot 0x84
};
// ===== external helpers (VA in the comment) ================================
bool Fn836F70(void *object);                            // 0x00836F70  boolean test
extern void *g_effectRootB8;         // 0x00EAF4B8  effect singleton used for the last dispatches
}
