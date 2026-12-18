// asset8_kart.cpp - cont-asset8 kart functions (see
// include/mkdx/core/asset_cont8.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Indirect calls are written as vtable-slot calls with the slot offset
// in the comment.
#include <cstring>
#include "mkdx/core/asset_cont8.h"
namespace mkdx {
// 0x00682280 - seven-argument record submit (node, record, three selectors,
// two constants).
void Sub682280(u32 node, u32 record, u32 idx220, u32 idx228, u32 zero5,
               u32 zero6, u32 one);
// 0x00682510 - node scale setter (node in ECX, scale pushed).
void Sub682510(void *node, float scale);
// 0x00686600 - special case for slot 9 (owner pushed).
void Sub686600(void *self);
// 0x006873A0 - submit (object in ECX, owner pushed).
void Sub6873A0(void *object, void *self);
// 0x0068AB90 - one-argument sub-update.
void Sub68AB90(u32 value);
// 0x007BF3D0 - byte query.
u8 Sub7BF3D0(void);
// 0x0085A660 - 0xD4-byte block initialiser (object in EAX).
u32 Sub85A660(void *object);
// 0x0040F960 - writes a three-float result (out in EAX, source in ECX).
u32 *Sub40F960(void *out, void *source);
// 0x0040F9C0 - three-float helper (out in EAX, first operand in ECX, second
// operand and a float pushed).
u32 *Sub40F9C0(void *out, void *first, void *second, float scale);
// Guest globals used here. Declared in this file rather than in a header so
// the inherited functions of the earlier continuations do not have to
// reference them.
extern u32 g_kartRecordAlt;       // 0x009C53B4
extern u32 g_kartTableA[];        // 0x00A906C8
extern u32 g_kartTableB[];        // 0x00A90718
extern u32 g_kartTableC[];        // 0x00A90820
extern float g_kartScale[];      // 0x00A90960
extern float g_kartFloat98BCBC;   // 0x0098BCBC
extern u32 g_kartDesc9BD4B8;      // 0x009BD4B8
// ---------------------------------------------------------------------------
// 0x006851B0 - normal kart update (symbol map asset_normal_kart_bin_006851B0).
// Owner at [ebp+8] in EBX, ret 4.
//
// The +0x224 variant selects a record from the +0x22C/+0x228 tables (or the
// fixed 0x009C53B4 when it is 3 and +0x21C is set); the record and three
// selectors are submitted to 0x00682280. The +0x818 object's vtable computes a
// transform (+0x83C and the three floats +0x840..+0x848). A per-slot table
// walk then fills the +0xAA8 vector array and the +0xB2C records: six dword
// pairs per row, each non-zero pair entry resolving a vtable value at +0x128,
// and a 0xD4-byte copy when the row's first dword is less than the +0xC8
// vtable result. Finally 0x00685DF0 (JugemuKartUpdate) and 0x006873A0 run.
// ---------------------------------------------------------------------------
// @lift 006851B0
// @this ebx
// @class NormalKartUpdateOwner
// @branches 37
// @indirect 10
void NormalKartUpdate(NormalKartUpdateOwner *self)
{
    // 006851C4: record selected by the +0x224 variant.
    u32 variant = self->field224;
    u32 record;
    if (variant == 3 && self->field21C != 0) {
        record = g_kartRecordAlt;                          // 0x009C53B4
    } else {
        u32 col = self->field22C + variant * 4;
        u32 table = g_kartTableC[col];                      // 0x00A90820
        record = *(u32 *)(table + self->field228 * 8 + 4);
    }

    // 006851FB: submit the record with the current slot node.
    u32 slot = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
    Sub682280(slot, record, self->field220, self->field228, 0, 0, 1);

    // 00685222: transform through the +0x818 object's vtable.
    if (self->field818 != 0) {
        u32 obj = *(u32 *)(uintptr_t)self->field818;
        u32 result;
        if (obj != 0) {
            u32 vt = *(u32 *)obj;
            result = ((u32 (*)(void *, void *)) * (u32 *)(vt + 0x58))(
                (void *)(uintptr_t)obj, (void *)0x009BD4B8);
        } else {
            result = 0xFFFFFFFF;                           // or eax, -1
        }
        self->field83C = result;

        // 00685249: fldz stored into six slots - two zero vec3s.
        float vec10[3] = {0.0f, 0.0f, 0.0f};                // [ebp-0x10]
        float vec1C[3] = {0.0f, 0.0f, 0.0f};                // [ebp-0x1C]
        // 00685269: vtable +0x74 with the two vec3 outputs and a zero.
        u32 vt2 = *(u32 *)obj;
        ((void (*)(void *, u32, float *, float *)) * (u32 *)(vt2 + 0x74))(
            (void *)(uintptr_t)obj, 0, vec1C, vec10);

        // 0068527C: scalar chain, then three floats stored from the result.
        u32 local3C;                                       // [ebp-0x3C]
        u32 local48[3];                                    // [ebp-0x48]
        u32 *tmp = Sub40F9C0(&local3C, vec10, vec1C,
                            g_kartFloat98BCBC);            // 0x0040F9C0
        u32 *out = Sub40F960(local48, tmp);                 // 0x0040F960
        self->field840 = out[0];
        self->field844 = out[1];
        self->field848 = out[2];
    }

    // 006852B9: scale for the 0x00682510 call (node in ECX, scale pushed).
    {
        u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
        float scale;
        if (self->field21D != 0)
            scale = 1.0f;                                  // fld1
        else
            scale = g_kartScale[self->field220];            // 0x00A90960
        Sub682510((void *)(uintptr_t)node, scale);
    }

    // 006852F6: optional sub-update when neither flag blocks it.
    if (self->field234 == 0 && self->field21D == 0) {
        u32 subSlot = *(u32 *)((u8 *)self + 0x258 + self->field8A4 * 4);
        if (subSlot != 0)
            Sub68AB90(1);
    }
    if (self->field228 == 9)
        Sub686600(self);
    {
        u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
        u32 sub = *(u32 *)(node + 0x108);
        u32 obj = *(u32 *)sub;
        if (obj != 0)
            *(u32 *)(obj + 0x150) = *(u32 *)(node + 0x104);
    }

    // 00685354: the render path is skipped by the flags or the render manager.
    if (self->field234 != 0 || self->field21D != 0)
        goto tail;
    if (g_renderManager != 0 && (Sub7BF3D0() & 0xFF) != 0)
        goto tail;

    {
        // 00685384: choose the row table.
        u32 tableBase = g_kartTableB[self->field228];       // 0x00A90718
        if (tableBase == 0)
            tableBase = g_kartTableA[self->field220];       // 0x00A906C8
        if ((s32)*(u32 *)tableBase < 0)
            goto tail;

        u32 tableCursor = tableBase;                       // [ebp-0x2C]
        u32 outCursor = (u32)(uintptr_t)self + 0xB2C;       // [ebp-0x28]
        u32 vecCursor = (u32)(uintptr_t)self + 0xAA8;       // [ebp-0x20]
        u32 row = 0;                                       // [ebp-0x30]
        do {
            // 006853D4: six dword pairs per row.
            for (u32 k = 1; k <= 6; k++) {
                if (*(u32 *)(tableCursor + k * 4) == 0)
                    continue;
                u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
                u32 sub = *(u32 *)(node + 0x108);
                u32 obj = *(u32 *)sub;
                u32 arg = *(u32 *)(outCursor + k * 4 - 8);
                u32 value;
                if (obj != 0) {
                    u32 vt = *(u32 *)obj;
                    value = ((u32 (*)(void *, u32)) * (u32 *)(vt + 0x128))(
                        (void *)(uintptr_t)obj, arg);
                } else {
                    value = 0xFFFFFFFF;                    // or eax, -1
                }
                *(u32 *)(outCursor + k * 4 - 4) = value;
            }

            // 00685511: compare the row's first dword with the +0xC8 vtable
            // result; on less, copy a 0xD4-byte block and fill six word pairs.
            u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
            u32 sub = *(u32 *)(node + 0x108);
            u32 obj = *(u32 *)sub;
            u32 vt = *(u32 *)obj;
            u32 cur = *(u32 *)tableCursor;
            u32 cmp = ((u32 (*)(void *)) * (u32 *)(vt + 0xC8))(
                (void *)(uintptr_t)obj);
            if ((s32)cur < (s32)cmp) {
                u32 block = (u32)(uintptr_t)OperatorNew(0xD4);   // 0x00830CA0
                block = block != 0 ? Sub85A660((void *)(uintptr_t)block) : 0;
                *(u32 *)(uintptr_t)vecCursor = block;

                u32 src = ((u32 (*)(void *, u32)) * (u32 *)(vt + 0xC4))(
                    (void *)(uintptr_t)obj, cur);
                memcpy((void *)(uintptr_t)block, (void *)(uintptr_t)src, 0xD4);

                // Six (condition, value, destination) word pairs, in the
                // guest order: the +0x8C..+0x96 words are set to 0xFFFF and
                // the +0x98..+0xA2 words take the table's u16 values.
                static const struct {
                    u32 cond;
                    u32 value;
                    u32 dstA;
                    u32 dstB;
                } pairs[6] = {
                    {0xFFFFFFFCu, 0x00, 0x8C, 0x98},
                    {0x04, 0x08, 0x90, 0x9C},
                    {0x0C, 0x10, 0x8E, 0x9A},
                    {0x14, 0x18, 0x92, 0x9E},
                    {0x1C, 0x20, 0x94, 0xA0},
                    {0x24, 0x28, 0x96, 0xA2},
                };
                u32 blockPtr = *(u32 *)(uintptr_t)vecCursor;
                for (int p = 0; p < 6; p++) {
                    if (*(u32 *)(outCursor + pairs[p].cond) != 0) {
                        *(u16 *)(blockPtr + pairs[p].dstA) = 0xFFFF;
                        *(u16 *)(blockPtr + pairs[p].dstB) =
                            *(u16 *)(outCursor + pairs[p].value);
                    }
                }
                vecCursor += 4;   // only when a block was allocated
            }

            row++;
            tableCursor = tableBase + row * 0x1C;
            outCursor += 0x30;
        } while ((s32)*(u32 *)tableCursor >= 0);
    }

tail:
    JugemuKartUpdate((JugemuKartOwner *)(void *)self);      // 0x00685DF0
    Sub6873A0((void *)(uintptr_t)self->field230, self);     // 0x006873A0
}
}
