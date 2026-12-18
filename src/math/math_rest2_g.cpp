// ---------------------------------------------------------------------------
// math_rest2_g.cpp - B01-math continuation (cont-rest2), part G
//
// 0x00411210 - per-record activation walk of an effect record list.
// The loop bound, the per-record test chain and every field store are from
// the lift; the x87 distance algebra is written as the ordered operations
// (squares summed, square roots, one division) without asserting what the
// resulting ratio means.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_g.h"
namespace mkdx {
// ===========================================================================
// 0x00411210 - effect record list update
//
// this = [ebp+8] (ret 4, EBX after the prologue).
// @lift 00411210
// @this ebx
// @class EffectRecordList
// @branches 11
// @indirect 0
// @extra 0x250 0x368
// ===========================================================================
void EffectRecordListUpdate00411210(EffectRecordList *self)
{
    if (self->gate260 == 0)                        // cmp byte [ebx+0x260], 0
        return;
    EffectRecord *record = self->begin240;
    EffectRecord *end = self->end244;
    if (record == end)
        return;

    uint8_t *owner = reinterpret_cast<uint8_t *>(self);
    uint8_t *renderer = static_cast<uint8_t *>(g_rendererSingleton); // 0x00EAF4B0
    uint8_t *viewport = *reinterpret_cast<uint8_t **>(renderer + 0xEE8);
    uint8_t *scene = *reinterpret_cast<uint8_t **>(0x00EAD0B0);

    for (; record != end; record += 0x1C) {        // 8 records per 0xE0? stride 0x1C
        if (record->enabled18 == 0)                // cmp byte [esi+0x18], 0
            continue;

        // 0x0041126C: delta = viewport - record
        float delta[3];
        SubVec3(reinterpret_cast<Vec3f *>(delta),
                reinterpret_cast<const Vec3f *>(viewport),
                reinterpret_cast<const Vec3f *>(record)); // 0x00410140

        uint32_t index = record->index0C;          // [esi+0xC]
        // table at owner + index*0x90 + 0x50
        float scale = *reinterpret_cast<float *>(owner + index * 0x90 + 0x50);

        float len2 = delta[0] * delta[0] + delta[2] * delta[2] + delta[1] * delta[1];
        float len = SqrtF(len2);                  // 0x00410120

        int32_t count = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(g_objEC29C0) + 0x8); // 0x00EC29C0
        float numerator = static_cast<float>(count) *
                          *reinterpret_cast<float *>(viewport + 0xB4) * scale;
        numerator += numerator;                   // fadd st(0), st(0)

        float len2b = delta[2] * delta[2] + len2;
        float lenB = SqrtF(len2b);                // 0x00410120

        float ratio = numerator / lenB;           // fdivr
        if (ratio == 0.0f)                        // fcomp st(1) -> zf
            ratio = -ratio;                      // fchs
        if (ratio == static_cast<float>(
                *reinterpret_cast<int32_t *>(0x00A94FC0))) // fild / fcompp
            continue;

        // 0x00411324: viewport and the ratio go to 0x008323A0.
        if (Fn8323A0(viewport, ratio) == 0)        // test al, al
            continue;

        // 0x00411331..0x00411366: activate the record's slot.
        uint8_t *active = owner + index * 0x90;    // byte at record base
        void *entry = reinterpret_cast<void **>(owner + index * 4 + 0x250)[0];
        if (*active == 0 || entry == nullptr) {
            if (entry != nullptr)
                Fn410D00(&reinterpret_cast<void **>(owner + index * 4 + 0x250)[0]); // 0x00410D00
            *active = 1;                          // mov byte [ebx+edx*8], 1
        }

        // 0x00411366..0x00411403: fill the render context at [scene+0x4468]
        // and copy the record header into the owner's row.
        entry = reinterpret_cast<void **>(owner + index * 4 + 0x250)[0];
        uint8_t *context = *reinterpret_cast<uint8_t **>(scene + 0x4468);
        *reinterpret_cast<int32_t *>(context + 0x111EC) = self->field398;
        *reinterpret_cast<void **>(context + 0x111E8) = entry;
        *reinterpret_cast<int32_t *>(context + 0x111F0) = 0x18;
        *reinterpret_cast<int32_t *>(context + 0x111F4) = 0x150;
        *reinterpret_cast<int32_t *>(context + 0x111C4) = 0;

        uint8_t *row = owner + index * 0x90 + 0x38;
        *reinterpret_cast<uint32_t *>(row + 0x0) = record->field00;
        *reinterpret_cast<uint32_t *>(row + 0x4) = record->field04;
        *reinterpret_cast<uint32_t *>(row + 0x8) = record->field08;

        float matrix[16];
        for (float &v : matrix)
            v = 0.0f;                             // sixteen fst dword of fldz
        Fn410410(record, matrix);                 // 0x00410410

        context = *reinterpret_cast<uint8_t **>(scene + 0x4468);
        *reinterpret_cast<uint8_t **>(context + 0x111C0) = owner + index * 0x90;
        *reinterpret_cast<float **>(context + 0x111F8) = matrix;

        // 0x00411430..0x00411474: fraction of the remaining span.
        float span = static_cast<float>(
            *reinterpret_cast<int32_t *>(0x00A94FC8)) - len;
        int32_t total = *reinterpret_cast<int32_t *>(0x00A94FC8)
                      - *reinterpret_cast<int32_t *>(0x00A94FC4);
        float fraction = span / static_cast<float>(total); // fidiv
        float value = (fraction == 1.0f) ? fraction : 1.0f; // fcomp select
        record->fraction10 = value;              // fst [esi+0x10]

        Fn41C770(context, value);                  // 0x0041C770
        Fn411D60(record, self->state368);          // 0x00411D60
        ++self->count3A8;                          // inc dword [ebx+0x3a8]
    }

    SecurityCheckCookie(g_gsCookie);              // 0x008C68A1
}
}
