// ---------------------------------------------------------------------------
// math_rest_h.h - remaining math batch, part H
//
// 0x004247F0: effect sort/submit pass. Owner in ECX at entry (-> ESI),
// no stack arguments (ret). The body gathers entries of the [0x00EAEE84]
// chain into staging records, sorts them with 0x008C6920, submits through
// the render interfaces and releases them with 0x008C69E3.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// The owner of 0x004247F0 (ECX at entry, kept in ESI except for the final
// reload at 0x4250B5).
struct EffectSortOwner {
    void *object00;        // +0x00  vtable-bearing sub-object
    void *field04;         // +0x04
    void *field08;         // +0x08
    uint8_t pad0C[0x04];
    void *field10;         // +0x10  last object dispatched in the tail
    void *field18;         // +0x18
    void *field1C;         // +0x1C
    uint32_t field20;      // +0x20  rewritten as 1 - value
    uint8_t field24;       // +0x24  one-shot flag
};

// ===== external helpers (VA in the comment) ================================

void StackProbe(uint32_t size);                        // 0x008C70A0  __chkstk
void EffectTruncate0040F3E0(uint32_t a, uint32_t b, uint32_t c, uint32_t d); // 0x0040F3E0
void SortEntries(void *base, uint32_t count, uint32_t width,
                 void *comparator, void *context);     // 0x008C6920  qsort_s-like
void ReleaseEntries(void *base, uint32_t count, uint32_t width,
                    void *context);                   // 0x008C69E3
void SecurityCheckCookie(uint32_t cookie);             // 0x008C68A1

// ===== globals and constants ==============================================

extern uint32_t g_stackCookie;      // 0x00A57ABC  __security_cookie
extern void *g_renderRoot;          // 0x00EAD0B0  render singleton
extern void *g_objEAF49C;           // 0x00EAF49C  render-state object (G_PRENDERSTATE)
extern void *g_d3dRegistryA8;       // 0x00EABAA8  D3D10 resource/effect registry (LIKELY)
extern void *g_objEC29C0;           // 0x00EC29C0  frame counter object (+0x04, +0x08)
extern void *g_objEC29CC;           // 0x00EC29CC  counted list object (count at +0x00, first at +0x10)
extern void *g_objEAEE84;           // 0x00EAEE84  chain object walked by the sort block
extern void *g_obj9434D0;          // 0x009434D0  indirect call target (no vtable load)
extern void *g_comparator410110;     // 0x00410110  sort comparator
extern void *g_sortContext625D90;    // 0x00625D90  sort context
extern const double g_constA176A0;   // 0x00A176A0
extern const double g_constA17860;   // 0x00A17860
extern const float g_constA17688;    // 0x00A17688
extern const double g_constA177D8;   // 0x00A177D8
extern const double g_constA18068;   // 0x00A18068

} // namespace mkdx
