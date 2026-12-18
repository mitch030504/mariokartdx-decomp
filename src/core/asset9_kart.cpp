// asset9_kart.cpp - cont-asset9 kart functions (see
// include/mkdx/core/asset_cont9.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Indirect calls are written as vtable-slot calls with the slot offset
// in the comment.
#include <cstring>
#include "mkdx/core/asset_cont8.h"
#include "mkdx/core/clLineManager.h"
#include "mkdx/core/asset_cont9.h"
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
// 0x00830CA0 - operator new (already named OperatorNew in asset.h).
// 0x004605E0 - name-parameter lookup on the guest string.
u32 Sub4605E0(const void *string);
// 0x008C7050 - second CRT helper used by 006C7270.
void *Sub8C7050(void *dst, const void *src, u32 count);
// Guest globals used here. Declared in this file rather than in a header so
// the inherited functions of the earlier continuations do not have to
// reference them.
extern u32 g_kartRecordAlt;       // 0x009C53B4
extern u32 g_kartTableA[];        // 0x00A906C8
extern u32 g_kartTableB[];        // 0x00A90718
extern u32 g_kartTableC[];        // 0x00A90820
extern float g_kartScale[];      // 0x00A90960
extern float g_kartFloat98BCBC;   // 0x0098BCBC
extern u32 g_kartDescTable;       // 0x00995FC0
extern u32 g_renderManager;       // 0x00EAEE6C
extern u32 g_kartGlobalEB8FE0;    // 0x00EB8FE0
extern u32 g_kartGlobalEC29D0;    // 0x00EC29D0
// ---------------------------------------------------------------------------
// 0x006856A0 - normal kart update with name parameters (symbol map
// asset_normal_kart_bin_006856A0). Owner at [ebp+8] in EBX, ret 4.
//
// Same prefix as 006851B0 (record selection, submit, transform, scale, slot-9
// special case and +0x108 write), then the same 0x1C-byte-stride table walk.
// The difference is the per-row body: each of the six non-zero row dwords at
// +0x04..+0x18 is turned into a two-dword output pair (a string id from
// 0x004605E0 and the +0x128 vtable value), and the row's first dword drives a
// 0xD4-byte block copy with six conditional word pairs.
// ---------------------------------------------------------------------------
// @lift 006856A0
// @this ebx
// @class NormalKartUpdateOwner
// @branches 43
// @indirect 11
void NormalKartNameUpdate(NormalKartUpdateOwner *self)
{
    // 006856BB: record selected by the +0x224 variant.
    u32 record;
    if (self->field224 == 3 && self->field21C != 0) {
        record = g_kartRecordAlt;                          // 0x009C53B4
    } else {
        u32 col = self->field22C + self->field224 * 4;
        u32 table = g_kartTableC[col];                      // 0x00A90820
        record = *(u32 *)(table + self->field228 * 8 + 4);
    }

    // 006856F5: submit the record with the current slot node.
    u32 slot = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
    Sub682280(slot, record, self->field220, self->field228, 0, 0, 1);

    // 0068571C: transform through the +0x818 object's vtable.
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

        // 00685743: six zero floats, then vtable +0x74 with two vec3 outputs.
        float vec10[3] = {0.0f, 0.0f, 0.0f};                // [esp+0x48]
        float vec1C[3] = {0.0f, 0.0f, 0.0f};                // [esp+0x54]
        u32 vt2 = *(u32 *)obj;
        ((void (*)(void *, u32, float *, float *)) * (u32 *)(vt2 + 0x74))(
            (void *)(uintptr_t)obj, 0, vec1C, vec10);

        // 0068577E: scalar chain with 0x0098BCBC, then three floats stored.
        u32 local3C;                                       // [esp+0x38]
        u32 local48[3];                                    // [esp+0x40]
        u32 *tmp = Sub40F9C0(&local3C, vec10, vec1C,
                            g_kartFloat98BCBC);            // 0x0040F9C0
        u32 *out = Sub40F960(local48, tmp);                 // 0x0040F960
        self->field840 = out[0];
        self->field844 = out[1];
        self->field848 = out[2];
    }

    // 006857BF: scale for the 0x00682510 call (node in ECX, scale pushed).
    {
        u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
        float scale;
        if (self->field21D != 0)
            scale = 1.0f;                                  // fld1
        else
            scale = g_kartScale[self->field220];            // 0x00A90960
        Sub682510((void *)(uintptr_t)node, scale);
    }

    // 006857FC: optional sub-update when neither flag blocks it.
    if (self->field234 == 0 && self->field21D == 0) {
        u32 subSlot = *(u32 *)((u8 *)self + 0x258 + self->field8A4 * 4);
        if (subSlot != 0)
            Sub68AB90(0);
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

    // 0068585A: the render path is skipped by the flags or the render manager.
    if (self->field234 != 0 || self->field21D != 0)
        goto tail;
    if (g_renderManager != 0 && (Sub7BF3D0() & 0xFF) != 0)
        goto tail;

    {
        // 0068588A: choose the row table.
        u32 tableBase = g_kartTableB[self->field228];       // 0x00A90718
        if (tableBase == 0)
            tableBase = g_kartTableA[self->field220];       // 0x00A906C8
        u32 rowIndex = 0;                                  // [esp+0x28]
        u32 lineManager = (u32)(uintptr_t)g_lineManager;   // [esp+0x18] 0x00EC29D0
        (void)lineManager;
        u32 outCursor = (u32)(uintptr_t)self + 0xB2C;       // [esp+0x1C]
        u32 vecCursor = (u32)(uintptr_t)self + 0xAA8;       // [esp+0x20]
        u32 row = tableBase;                               // [esp+0x14]
        if ((s32)*(u32 *)row < 0)
            goto tail;

        do {
            // One pair writer per non-zero row dword: formats a stack string,
            // assigns it to a guest string, looks its id up (0x004605E0) and
            // resolves the +0x128 vtable value. The two destination dwords
            // are at outCursor + dstA / dstB.
            auto namePair = [&](u32 source, s32 dstA, s32 dstB) {
                if (source == 0)
                    return;
                // 00685900: the formatter at 0x009434CC receives a
                // 0x100-byte buffer, the output cursor and the
                // +0x220-indexed descriptor value at +0x0C (0x54-byte
                // records, 0x14-byte rows).
                char text[0x100];
                Memset(text, 0, 0xFF);
                text[0xFF] = 0;
                u32 desc = g_kartDescTable + self->field220 * 0x54;
                u32 descValue = *(u32 *)(desc + source * 0x14 + 0x0C);
                g_iat9434CC(text, (void *)(uintptr_t)outCursor, (int)descValue, 0); // 0x009434CC

                // 00685964: strlen, then the string assign and the lookup.
                u32 length = (u32)strlen(text);
                u8 name[0x18];
                *(u32 *)(name + 0x14) = 0xF;
                *(u32 *)(name + 0x10) = 0;
                name[0] = 0;
                StringAssign(name, text, length);          // 0x00404BA0
                u32 id = Sub4605E0(name);                  // 0x004605E0
                *(u32 *)(outCursor + dstA) = id;

                // 00685989: +0x128 vtable value (or -1).
                u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
                u32 sub = *(u32 *)(node + 0x108);
                u32 obj = *(u32 *)sub;
                u32 mapped;
                if (obj != 0) {
                    u32 vt = *(u32 *)obj;
                    mapped = ((u32 (*)(void *, u32)) * (u32 *)(vt + 0x128))(
                        (void *)(uintptr_t)obj, id);
                } else {
                    mapped = 0xFFFFFFFF;                  // or eax, -1
                }
                *(u32 *)(outCursor + dstB) = mapped;
            };
            namePair(*(u32 *)(row + 4), -4, 0);
            namePair(*(u32 *)(row + 8), 4, 8);
            namePair(*(u32 *)(row + 0xC), 0xC, 0x10);
            namePair(*(u32 *)(row + 0x10), 0x14, 0x18);
            namePair(*(u32 *)(row + 0x14), 0x1C, 0x20);
            namePair(*(u32 *)(row + 0x18), 0x24, 0x28);

            // 00685C30: the row's first dword vs the +0xC8 vtable result.
            u32 src = *(u32 *)row;
            u32 node = *(u32 *)((u8 *)self + 0x894 + self->field8A4 * 4);
            u32 sub = *(u32 *)(node + 0x108);
            u32 obj = *(u32 *)sub;
            u32 vt = *(u32 *)obj;
            u32 limit = ((u32 (*)(void *)) * (u32 *)(vt + 0xC8))(
                (void *)(uintptr_t)obj);
            if ((s32)src < (s32)limit) {
                void *block = OperatorNew(0xD4);            // 0x00830CA0
                block = block != 0 ? (void *)(uintptr_t)Sub85A660(block) : 0;
                *(u32 *)(uintptr_t)vecCursor = (u32)(uintptr_t)block;

                u32 copied = ((u32 (*)(void *, u32)) * (u32 *)(vt + 0xC4))(
                    (void *)(uintptr_t)obj, src);
                memcpy(block, (void *)(uintptr_t)copied, 0xD4);

                // 00685CB0: six conditional word pairs.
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
                for (int p = 0; p < 6; p++) {
                    if (*(u32 *)(outCursor + pairs[p].cond) != 0) {
                        *(u16 *)((u32)(uintptr_t)block + pairs[p].dstA) = 0xFFFF;
                        *(u16 *)((u32)(uintptr_t)block + pairs[p].dstB) =
                            *(u16 *)(outCursor + pairs[p].value);
                    }
                }
                vecCursor += 4;
            }

            // 00685D82: next row (0x1C bytes) and next output record (0x30).
            rowIndex++;
            row = tableBase + rowIndex * 0x1C;
            outCursor += 0x30;
        } while ((s32)*(u32 *)row >= 0);
    }

tail:
    JugemuKartUpdate((JugemuKartOwner *)(void *)self);      // 0x00685DF0
    Sub6873A0((void *)(uintptr_t)self->field230, self);     // 0x006873A0
}
}
