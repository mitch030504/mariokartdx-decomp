// ---------------------------------------------------------------------------
// clAbnmlCndBase.h - abnormal-condition base object and its parameter block.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
// Parameter block reached through clAbnmlCndBase::field28.
class AbnmlCndParam {
public:
    u8 pad00[8];
    float field08;             // +0x08
    u8 pad0C[4];
    float field10;             // +0x10
};
// Abnormal-condition base (this in ECX for all three reconstructed getters).
// Angle source reached through clAbnmlCndBase::field08.
class AbnmlCndAngleSource {
public:
    u8 pad00[0x14];
    float angle14;             // +0x14
};

class clAbnmlCndBase {
public:
    void *GetField4();         // 0x00883A80
    float GetParam8();         // 0x00642590
    float GetParam10();        // 0x006425A0
    u8 pad00[4];
    void *field04;             // +0x04
    u8 pad08[0x20];
    AbnmlCndParam *field28;    // +0x28
    float GetNegativeDelta(); // recovered from clAbnmlCndBase.cpp
    void InitVtable(); // recovered from clAbnmlCndBase.cpp
    void SetFromParam(float, void*); // recovered from clAbnmlCndBase.cpp
    void UpdateDebugState(void*); // recovered from clAbnmlCndBase.cpp
    float delta0C;             // +0x0C
    u8 pad10[4];
    float limit14;             // +0x14
    u8 pad18[8];
    void *field2C;             // +0x2C
    AbnmlCndAngleSource *field08; // +0x08  angle source read by 0x00641FD0
    u32 flags18;               // +0x18
    u8 pad1C[4];
    s32 field20;               // +0x20  handle/sound id; -1 = none
    s32 field24;               // +0x24
};
// Abnormal-condition registry used by 0x006416E0 and 0x00641FD0.
extern void *g_abnmlRegistry;       // 0x00EC2A34
extern u8 g_abnmlModeFlag;          // 0x00EAF507
extern void *g_abnmlShared;         // 0x00EAFA0C
// 0x008F0EE0 - opaque runtime helper called with a null argument.
void Sub8F0EE0(void *arg);
// 0x0040F960 - three-component float helper (out in EAX, value on the stack).
void Sub40F960(void *out, float value);
// Angle-to-unit divisor, 30.0.
extern double g_abnmlDivisor30;     // 0x00A17748
// Clip-space point written by 0x00837BC0.
struct Vec3 {
    float x;                   // +0x00
    float y;                   // +0x04
    float z;                   // +0x08
};
// Argument object of 0x00641FD0. Only the fields the function reads are
// modelled; the identity of the object is not established (LIKELY the player
// or camera-side object that owns the condition state).
class AbnmlCndStateSource {
public:
    // Vtable slot 6 (+0x18): the current condition state selector.
    virtual s32 GetState();
};
class AbnmlCndTarget {
public:
    u8 pad00[0xCC];
    void *fieldCC;             // +0xCC  owner of the view object
    u8 padD0[0x278];
    u8 flag348;                // +0x348 condition-enabled byte
    u8 pad349[0x4FF];
    AbnmlCndStateSource *field848;  // +0x848 state source
    u8 pad84C[0x320];
    u8 transform36C[0x40];      // +0x36C transform passed to 0x00607380
};
// View object reached through [target+0xCC] -> vtable slot 31 (+0x7C).
class AbnmlCndView {
public:
    u8 pad00[0x24];
    float angle24;             // +0x24  angle, read and written back
};
// Owner at [target+0xCC]. GetView is guest vtable slot 31 (+0x7C); it is
// modelled as the only virtual here.
class AbnmlCndViewOwner {
public:
    virtual AbnmlCndView *GetView();
};
// Camera/render root (0x00EAF4B0): the per-view node lives at +0xEE8
// (docs/plans/re/rendering-camera.md); +0xF4 of that node is the projector
// argument of 0x00607380.
class RenderRoot {
public:
    u8 pad00[0xEE8];
    u8 *viewNode;              // +0xEE8
};
// Render/task globals read by 0x00607380.
extern RenderRoot *g_renderRoot;    // 0x00EAF4B0
extern void *g_labelRing;           // 0x00EAF4A4  text-label ring owner
extern u8 g_textBuffer[0x200];      // 0x00EC5798  shared sprintf buffer
// Screen constants used to map clip space to pixels (0x00A79B1C/20).
extern s32 g_screenWidth;           // 0x00A79B1C  (1360 at run time)
extern s32 g_screenHeight;          // 0x00A79B20  (768 at run time)
// Float/double constants read from the image.
extern float g_negOneFloat;         // 0x00992668  -1.0f
extern double g_halfDouble;         // 0x00A177D8  0.5
// 0x00837BC0 - transforms a vec3 by a 4x4 matrix and divides by w, falling
// back to zero when |w| is tiny (symbol map, confirmed). Register ABI in this
// caller: out in EDX, the transform in ECX, the view object on the stack.
Vec3 *Vec3TransformPerspective(Vec3 *out, const void *transform, const void *view);
// 0x00421770 - expands a packed ARGB colour (ECX) into four floats at EAX
// using the 1/255 scale at 0x00A17920. NOTE: the symbol map calls this
// "memcpy"; the lifted body is a colour unpack, not a block copy.
void UnpackColorToFloat4(float *out, u32 color);
// 0x00849890 - appends a screen-space text label; the guest frame is a
// variadic stack record (x, y, text, colour as four floats) packed for
// 0x00849910.
void ScreenLabelAppend(int x, int y, const char *text, const float *color);
// 0x00943394 (IAT) MSVCR100.dll!vsprintf_s - the shared formatting path.
int VSprintfVa(char *dst, size_t size, const char *format, void *args);
// 0x0076A540 - clCarActDamageSlip state check (symbol map).
s32 clCarActDamageSlipStateCheck(s32 mode);
// 0x00607380 - projects a point and draws a formatted debug label there.
bool DrawProjectedLabel(void *transform, const char *format, double a, double b);
// 0x004B75D0 - CHandle forwarding target used to create the condition
// handle stored in clAbnmlCndBase::field20.
s32 ForwardToSub4B75D0(void *registry, s32 selector);
// 0x008F1C06 - thin wrapper around MSVCR100.dll!_CIsqrt.
float SqrtThunk1C06(float value);
// 0x008F1C0C - thin wrapper around MSVCR100.dll!_CIpow.
float PowThunk1C0C(float base, float exponent);
// 0x008F1A20 - MSVC __ftol2: x87/SSE float -> int conversion.
s32 Ftol2(float value);
}
