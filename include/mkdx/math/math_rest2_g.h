// ---------------------------------------------------------------------------
// math_rest2_g.h - B01-math continuation (cont-rest2), part G
//
// 0x00411210 - per-record update of an effect record list: walks a
// 0x1C-stride array, tests each record against the viewport distance and
// activates the ones that pass. this = [ebp+8] (ret 4).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "rest2_common.h"
#include "mkdx/math/math.h"

namespace mkdx {

// One 0x1C-byte record of the list.
struct EffectRecord {
    uint32_t field00;          // +0x00
    uint32_t field04;          // +0x04
    uint32_t field08;          // +0x08
    uint32_t index0C;          // +0x0C  index into the owner's tables
    float fraction10;          // +0x10
    uint32_t field14;          // +0x14
    uint8_t enabled18;         // +0x18
    uint8_t pad19[0x3];
};

// The list owner (this).
class EffectRecordList {
public:
    uint8_t pad00[0x240];
    EffectRecord *begin240;    // +0x240
    EffectRecord *end244;      // +0x244
    uint8_t pad248[0x8];
    void *entries250;          // +0x250  indexed table, reached via [eax*4]
    uint8_t pad254[0xC];
    uint8_t gate260;           // +0x260
    uint8_t pad261[0x107];
    uint8_t state368[0x30];     // +0x368  lea only
    int32_t field398;          // +0x398
    uint8_t pad39C[0xC];
    int32_t count3A8;          // +0x3A8
};

void EffectRecordListUpdate00411210(EffectRecordList *self); // 0x00411210

// Stubs: direct callees outside this slice.
uint8_t Fn8323A0(void *viewport, float scale);   // 0x008323A0
void Fn410D00(void *entry);                       // 0x00410D00
void Fn410410(void *record, float *matrix);       // 0x00410410
void Fn41C770(void *context, float value);        // 0x0041C770
void Fn411D60(void *record, void *state);         // 0x00411D60

extern void *g_rendererSingleton;   // 0x00EAF4B0
extern void *g_objEC29C0;           // 0x00EC29C0
extern uint32_t g_gsCookie;         // 0x00A57ABC
void SecurityCheckCookie(uint32_t cookie);       // 0x008C68A1

} // namespace mkdx
