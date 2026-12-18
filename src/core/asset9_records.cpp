// asset9_records.cpp - cont-asset9 rank/record update (see
// include/mkdx/core/asset_cont9.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Indirect calls are written as vtable-slot calls or through the named
// IAT pointer, with the slot/address in the comment.
#include <cstring>
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont9.h"
namespace mkdx {
typedef unsigned long long u64t;
// Out-of-batch helpers (register conventions from the lift).
u32 Sub74BF10(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); // 0x0074BF10
u32 Sub7B8780(u32 a, u32 b, u32 c);        // 0x007B8780
void AssetBinLoadString(void *self, void *record); // 0x00433F80
u64t Sub8C7050(u32 low, u32 high, u32 count); // 0x008C7050 (64-bit shift helper)
// IAT slots used as indirect calls.
extern int (*g_iat9433AC)(void *);         // 0x009433AC
extern int (*g_iat9433A0)(void *);         // 0x009433A0
extern int (*g_iat943354)(void *, void *, int, void *, int); // 0x00943354
// Guest globals used here. Declared in this file rather than in a header so
// the inherited functions of the earlier continuations do not have to
// reference them.
extern u32 g_raceManager;        // 0x00EAEE90
extern u32 g_raceParamEAEE80;    // 0x00EAEE80
extern u32 g_raceParamEAEEB8;    // 0x00EAEEB8
extern u32 g_rankIndex;          // 0x00A7AF18
extern u32 g_rankStrings;        // 0x00EB92D0
extern u32 g_rankGlobalEC3840;   // 0x00EC3840
extern u8 g_rankByteEB8F9C;      // 0x00EB8F9C
extern u8 g_rankByteEB8FDC;      // 0x00EB8FDC
extern u8 g_rankByteEB8FE4;      // 0x00EB8FE4
extern u8 g_rankByteEB8FE8;      // 0x00EB8FE8
extern u8 g_rankByteEB8FEC;      // 0x00EB8FEC
extern u32 g_rankParamEB8FAC;    // 0x00EB8FAC
extern u32 g_rankParamEB8FB0;    // 0x00EB8FB0
// The +0x64 submit object: vtable slot +0x14 with (id, value).
static u32 SubmitRankParam(void *object, u32 id, u32 value)
{
    u32 vt = *(u32 *)object;
    return ((u32 (*)(void *, u32, u32)) * (u32 *)(vt + 0x14))(object, id,
                                                              value);
}
// The 64-bit packed value and the millisecond time derived from it. The
// operations are the lift's shld/shl/add/adc chain, written as 64-bit C++.
struct PackedValue {
    u32 hi;                   // [ebp-0x88]
    u32 lo;                   // [ebp-0x8C]
};
static PackedValue PackBytes(u32 lead, u32 b0, u32 b1, u32 b2, u32 b3,
                             u32 b4)
{
    u64t v = lead;
    v = (v << 5) + b0;
    v *= 3;
    v = (v << 5) + b1;
    v *= 3;
    v = (v << 3) + b2;
    v *= 15;
    v = (v << 2) + b3;
    v *= 15;
    v = (v << 2) + b4;
    return PackedValue{(u32)(v >> 32), (u32)v};
}
// ((byte at p-0xA) + lo*60) * 1000 + word at p-8
static u32 PackedTime(const PackedValue &v, u32 byte, u32 word)
{
    return (byte + v.lo * 60) * 1000 + word;
}
// ---------------------------------------------------------------------------
// 0x006C7270 - rank dummy data update (symbol map
// asset_rankdummydata_bin_006C7270). Owner at [ebp+8] in EBX, ret 4.
//
// Copies the display parameters from the race objects, builds the eight-dword
// name at +0x22C (through the [0x943354] formatter when [0xA7AF18] is set,
// otherwise through 0x007B8780), derives the packed time bytes +0x247/+0x248/
// +0x24A, fills the ten records at +0x26E, then walks the 0xA9B850 entry
// table selecting the best entry by the packed value and copying it to
// +0x25C.
// ---------------------------------------------------------------------------
// @lift 006C7270
// @this ebx
// @class RankDummyOwner
// @branches 24
// @indirect 11
void RankDummyUpdate(RankDummyOwner *self)
{
    // 006C729E: display parameters.
    if (g_raceManager != 0) {
        u32 obj = g_raceManager;
        u32 vt = *(u32 *)obj;
        u32 r = ((u32 (*)(void *)) * (u32 *)(vt + 0x20))((void *)(uintptr_t)obj);
        self->field23D = *(u8 *)(r + 0x38C);
        self->field23E = *(u8 *)(r + 0x398);
        self->field23F = g_rankByteEB8F9C;
        self->field240 = g_rankByteEB8FDC;
        self->field24C = *(u32 *)((u32)(uintptr_t)g_assetParamManager + 0x108);
    }

    // 006C735B: the name at +0x22C.
    if (g_rankIndex != 0xFFFFFFFF) {
        u32 record = g_rankStrings + g_rankIndex * 0x34;
        u32 out = 0;                                   // [ebp-0x84]
        g_iat943354(&out, (u8 *)self + 0x22C, 0x11, (void *)(uintptr_t)record,
                    -1);
    } else {
        u32 src = Sub7B8780(g_rankGlobalEC3840, self->field23E,
                            self->field23D);
        memcpy((u8 *)self + 0x22C, (void *)(uintptr_t)src, 0x20); // 8 dwords
    }

    if (g_raceManager != 0) {
        // 006C73CA: packed time bytes from the +0x74 value.
        u32 value = *(u32 *)(g_raceParamEAEE80 + 0x74);
        self->field247 = (u8)(value / 0x3E8 / 60);
        self->field248 = (u8)(value / 0x3E8 % 60);
        self->field24A = (u16)(value % 0x3E8);

        // 006C7457: clear ten 0x30-byte records at +0x26E.
        u8 *rec = (u8 *)self + 0x26E;
        for (int i = 0; i < 10; i++) {
            rec[-0x12] = 0;
            *(u32 *)(rec - 1) = 0;
            rec[3] = 0;
            *(u32 *)(rec + 4) = 0;
            *(u16 *)(rec + 8) = 0;
            rec[0xA] = 0;
            *(u16 *)(rec + 0xC) = 0;
            *(u32 *)(rec + 0xE) = 0xFFFFFFFF;
            *(u32 *)(rec + 0x12) = 0;
            *(u16 *)(rec + 0x16) = 0;
            rec[0x18] = 0;
            rec += 0x30;
        }

        // 006C74A4: build the name record and load it when the flag allows.
        u32 r = Sub74BF10(g_itemTableSelector, g_itemTableIndexB,
                          g_rankParamEB8FAC, g_rankParamEB8FB0,
                          g_itemTableIndexA, 0xA);        // 0x0074BF10
        self->field621 = (u8)r;
        if (r == 0) {
            // 006C74E5: the 0x30-byte record opened from 0x009A8E44, then
            // ten 0x30-byte copies from (record.field20 + 0x30) + 0x21.
            struct {
                u32 field00;       // +0x00
                u32 field04;       // +0x04
                u32 field08;       // +0x08
                u32 field0C;       // +0x0C
                u32 field10;       // +0x10
                u32 field14;       // +0x14
                u32 field18;       // +0x18
                u32 field1C;       // +0x1C
                u32 field20;       // +0x20
                u32 field24;       // +0x24
                u32 field28;       // +0x28
                u32 field2C;       // +0x2C
            } record;
            Memset(&record, 0, 0x30);
            AssetBinLoadString((void *)0x009A8E44, &record); // 0x00433F80
            const u8 *src = record.field20
                                ? (const u8 *)(uintptr_t)(record.field20 + 0x30)
                                : 0;
            u8 *dst = (u8 *)self + 0x26D;
            for (int i = 0; i < 10; i++) {
                // Byte-wise copy of the 0x30-byte record: four dwords, then
                // the byte/half-word fields at +0x10..+0x2B.
                memcpy(dst - 0x11, src + 0x00, 0x10);
                dst[-1] = src[0x10];
                dst[0] = src[0x11];
                dst[1] = src[0x12];
                dst[2] = src[0x13];
                dst[3] = src[0x14];
                dst[4] = src[0x15];
                *(u16 *)(dst + 5) = *(u16 *)(src + 0x16);
                dst[7] = src[0x19];
                dst[8] = src[0x1A];
                dst[9] = src[0x1B];
                dst[0xA] = src[0x1C];
                dst[0xB] = src[0x1D];
                *(u16 *)(dst + 0xD) = *(u16 *)(src + 0x1E);
                *(u32 *)(dst + 0xF) = *(u32 *)(src + 0x20);
                *(u16 *)(dst + 0x13) = *(u16 *)(src + 0x24);
                dst[0x15] = src[0x26];
                dst[0x16] = src[0x27];
                dst[0x17] = src[0x28];
                dst[0x18] = src[0x29];
                dst[0x19] = src[0x2A];
                src += 0x3C;
                dst += 0x30;
            }
            WorkerThreadTeardown(&record);                  // 0x008494D0
        }
    }

    // 006C7602: submit the nine 0x44-byte entries (pair + 1 per entry).
    for (u32 *entry = (u32 *)0xA9B850; entry < (u32 *)0xA9BAF8;
         entry += 0x11) {
        SubmitRankParam(self->submit64, entry[1], 1);
        SubmitRankParam(self->submit64, entry[0], 1);
    }

    // 006C7633: submit the same entries through the +0x64 object.
    for (u32 *entry = (u32 *)0xA9B850; entry < (u32 *)0xA9BAF8;
         entry += 0x11) {
        SubmitRankParam(self->submit64, entry[1], 1);
        SubmitRankParam(self->submit64, entry[0], 1);
    }

    // 006C7669: remaining bytes.
    self->field244 = g_rankByteEB8FE4;
    self->field245 = g_rankByteEB8FE8;
    self->field246 = g_rankByteEB8FEC;
    self->field242 = *(u16 *)(g_raceParamEAEEB8);
    self->field241 = *(u8 *)(g_raceParamEAEEB8 + 4);

    // 006C76BE: pack the +0x250..+0x256 fields (the +0x250 half-word through
    // the 64-bit shift helper 0x008C7050, then the lift's shift/add chain).
    PackedValue selfValue;
    {
        u32 sign = 0;                                     // cdq of a u16
        u64t v = Sub8C7050(self->field250, sign, 0xD);     // 0x008C7050
        v = (v << 5) + self->field252;
        v = v * 3 + self->field253;
        v = v * 15 + self->field254;
        v = (v << 2) + self->field255;
        v = v * 15 + self->field256;
        selfValue = PackedValue{(u32)(v >> 32), (u32)v};
    }
    u32 ownerTime =
        (self->field247 * 60 + self->field248) * 1000 + self->field24A;

    // 006C76EC: reset the entry index, then walk the entry table.
    self->field228 = 0xA;
    for (u32 i = 0; i < 10; i++) {
        if (self->field620 != 0)
            break;
        const u8 *p = (u8 *)self + 0x282 + i * 0x30;
        PackedValue v = PackBytes(*(const u16 *)(p - 2), p[0], p[1], p[2],
                                  p[3], p[4]);
        u32 recordTime = PackedTime(v, p[0xFFFFFFF6], *(const u16 *)(p - 8));

        // 006C78CD: the exact comparison chain (owner time / packed value
        // against the record's).
        bool select;
        if (ownerTime != recordTime) {
            select = (s32)ownerTime < (s32)recordTime;
        } else if (selfValue.lo == v.lo && selfValue.hi == v.hi) {
            select = self->field24C < *(const u32 *)(p - 6);
        } else if (selfValue.hi != v.hi) {
            select = (s32)selfValue.hi < (s32)v.hi;
        } else {
            select = selfValue.lo < v.lo;                  // unsigned
        }
        if (!select) {
            // 006C797D: when +0x24C matches the record, remember the index
            // and submit the table entry.
            if (self->field24C == *(const u32 *)(p - 6)) {
                self->field228 = i;
                SubmitRankParam(self->submit64,
                                *(const u32 *)((const u8 *)0xA9B850 +
                                               i * 0x44),
                                0);
            }
            continue;
        }

        // 006C790C: select, save the old entry and overwrite it.
        self->field228 = i;
        self->field620 = 1;
        u8 work[0x30];
        memcpy(work, p - 0x26, 0x30);                       // [ebp-0xC8]
        memcpy((void *)(uintptr_t)(p - 0x26), (u8 *)self + 0x22C, 0x30);
        SubmitRankParam(self->submit64, *(const u32 *)(p - 0x28), 0);
        SubmitRankParam(self->submit64, *(const u32 *)(p - 0x24), 0);
        if (self->field24C == 0xFFFFFFFF)                   // [ebp-0xA8]
            break;
    }
}
}
