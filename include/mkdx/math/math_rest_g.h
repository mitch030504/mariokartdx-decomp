// ---------------------------------------------------------------------------
// math_rest_g.h - remaining math batch, part G
//
// 0x00420410: effect draw-list submit, the largest dispatch body of the
// batch (66 indirect dispatches). Owner at [ebp+8] (EBX), ret 4.
//
// Field map of the owner (EBX-relative, from the lift; every one is a 32-bit
// word unless marked):
//   0x04 object            0x32C array base (indexed by +0x3B8)
//   0x54 word (guard)      0x33C..0x35C 16-dword blocks handed to slots
//   0x84 word (guard/arg)  0x338 byte   0x364..0x374 floats
//   0x88 0x8C 0x90 0x94    0x378 word (selector store)
//   0x98 word              0x37C..0x37F bytes (selector inputs)
//   0xA0 word              0x380 0x384 0x388 floats
//   0xA4..0x120,           0x38C 16-dword block source
//   0x164..0x1E0,          0x39C 0x3A0 0x3A4 floats
//   0x2F0 0x328            0x3A8 0x3AC 0x3B0 0x3B4 floats
//                          0x3B8 word (index; written back as 1-index)
//                          0x3BC word
// The interface/value pairs submitted through slot 0x64 are
// (0xE0,0x84) (0xE4,0x88) (0xE8,0x8C) (0xEC,0x90) (0xF0,0x94) (0xFC,0xA0)
// (0x104,0x364) (0x108,0x368) (0x10C,0x36C) (0x114,0x370) (0x1C8,0x3BC)
// (0x120,0x374); the slots that take a staged float are
// 0xA4/0x3A0 0xA8/0x3A4 0xC4/0x3A8 0xC8/0x3AC 0xCC/0x3B0 0xD0/0x3B4.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// The owner object of 0x00420410 (structure-first: only the fields the
// reconstructed blocks name are declared; the map above is the full list).
struct EffectDrawList {
    uint8_t pad00[0x04];
    void *field04;         // +0x04  dispatched in the tail
    uint8_t pad08[0x4C];
    uint32_t field54;      // +0x54  guard
    uint8_t pad58[0x2C];
    uint32_t field84;      // +0x84  guard and submit argument
    uint8_t pad88[0x154];
    void *record1DC;       // +0x1DC
    void *record1E0;       // +0x1E0
    uint8_t pad1E4[0x144];
    void *field328;        // +0x328  object with a word at +0x10C
    void *entries32C[0x23]; // +0x32C  table indexed by +0x3B8
    uint32_t index3B8;     // +0x3B8 index; written back as 1-index
};

// The record selected by owner->entries32C[index], read at +0x110.
struct EffectDrawEntry {
    uint8_t pad00[0x110];
    void *field110;        // +0x110
};

// ===== external helpers (VA in the comment) ================================

void Fn41FA70(void *a, void *b);                      // 0x0041FA70  (ECX, ESI)
void Fn65E510(uint32_t a, uint32_t b, float *out);     // 0x0065E510
void EffectTruncate0040F3E0(uint32_t a, uint32_t b, uint32_t c, uint32_t d); // 0x0040F3E0
void FsRegisterFunction(void *fn);                    // 0x008C6AED  _onexit-style registration
void SecurityCheckCookie(uint32_t cookie);           // 0x008C68A1

// ===== globals and constants ==============================================

extern uint32_t g_stackCookie;        // 0x00A57ABC  __security_cookie
extern void *g_renderRoot;            // 0x00EAD0B0  render singleton
extern void *g_d3dRegistryA8;         // 0x00EABAA8  D3D10 resource/effect registry (LIKELY)
extern void *g_objEAF49C;             // 0x00EAF49C  render-state object (G_PRENDERSTATE)
extern void *g_mathRoot;              // 0x00EAF4B0  math singleton
extern void *g_objEC29BC;             // 0x00EC29BC  object read for the rotation angle
extern void *g_objEC29C0;             // 0x00EC29C0  frame counter object
extern void *g_objEAEE84;            // 0x00EAEE84  chain object (two nested pointers)
extern void *g_objEAEE90;            // 0x00EAEE90  object dispatched in the 0x1CC block
extern void *g_atExit941FD0;          // 0x00941FD0  registered with 0x008C6AED
extern void *g_atExit941FC0;          // 0x00941FC0  registered with 0x008C6AED
extern uint32_t g_renderFlagsEC5B4C; // 0x00EC5B4C  bit set per initialisation block
extern float g_renderFloatEC5B2C;     // 0x00EC5B2C
extern float g_renderFloatEC5B30;     // 0x00EC5B30
extern float g_renderFloatEC5B34;     // 0x00EC5B34
extern float g_renderFloatEC5B38;     // 0x00EC5B38
extern float g_renderFloatEC5B3C;     // 0x00EC5B3C
extern float g_renderFloatEC5B40;     // 0x00EC5B40
extern float g_renderFloatEC5B44;     // 0x00EC5B44
extern float g_renderFloatEC5B48;     // 0x00EC5B48
extern const float g_constA94F54;     // 0x00A94F54
extern const float g_constA94F58;     // 0x00A94F58
extern const float g_constA94F5C;     // 0x00A94F5C
extern const float g_constA94F60;     // 0x00A94F60
extern const float g_constEAD0D4;     // 0x00EAD0D4
extern const uint32_t g_constEAD0D8;  // 0x00EAD0D8
extern const float g_constAAAC40;     // 0x00AAAC40
extern const float g_constA18280;     // 0x00A18280
extern const float g_constA1827C;     // 0x00A1827C
extern const double g_constA179A8;    // 0x00A179A8
extern const float g_constA17A70;     // 0x00A17A70
extern const float g_const98BCBC;     // 0x0098BCBC
extern const int32_t g_countA79B1C;   // 0x00A79B1C
extern const int32_t g_countA79B20;   // 0x00A79B20

} // namespace mkdx
