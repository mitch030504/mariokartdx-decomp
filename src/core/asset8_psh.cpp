// asset8_psh.cpp - cont-asset8 PSH submission functions (see
// include/mkdx/core/asset_cont8.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. The x87 chains are transcribed from the lift's _fpN assignments. The
// guest works in 80-bit extended precision and this C++ works in double, so
// the last bits of the float chains may differ - noted, not "fixed".
#include "mkdx/core/asset_cont8.h"
namespace mkdx {
// 0x008A8150 - descriptor submit (called with a value in EDX and one pushed
// argument; the exact register roles are not established).
void Sub8A8150(void *object, u32 value);
// 0x008A9050 - shader/vtable init. It is called with 0x009B43A4 in ECX, an
// object pointer in EDX and four pushed arguments; the parameter roles beyond
// the push order are not established.
u32 ShaderVtableInit(void *desc, void *object, const void *string,
                     const void *descArg, u32 one, u32 zero);
// 0x005EA820 - constructor of the submission block.
void Sub5EA820(void *block);
// 0x005EAA70 - submits the block (id, block, shader result).
void Sub5EAA70(u32 id, void *block, u32 shader);
// 0x00428F40 - builds a string from a base string and a descriptor; returns
// the string address in EAX.
GuestString *Sub428F40(GuestString *out, const GuestString *base,
                       const void *desc);
// 0x008AAA20 - releases the object stored at [ebp-0xBC].
void Sub8AAA20(void *object);
// 0x00EC38AC / 0x00EC38B0 - running counters bumped by the submitted amount.
// Declared here rather than in a header so the inherited functions of the
// earlier continuations do not have to reference them.
extern float g_uintToFloatBias;  // 0x00A17688 (also declared in pimpl_cont4.h)
extern u32 g_pshCountA;           // 0x00EC38AC
extern u32 g_pshCountB;           // 0x00EC38B0
// The 0x9C-byte submission block built at [ebp-0x1B0]. +0x14..+0x3B are
// written by the 005EA820 constructor, never here; +0x3C.. is six float rows.
struct PshSubmitBlock {
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u8 pad14[0x28];           // +0x14 (constructor)
    float rows[6][4];         // +0x3C
};
// The character pointer of a GuestString: the heap pointer when the capacity
// is at least 0x10, the small-string buffer otherwise.
static const void *StringData(const GuestString &s)
{
    return s.capacity < 0x10 ? (const void *)s.data.sso
                            : (const void *)s.data.heap;
}
// ---------------------------------------------------------------------------
// 0x005ED560 - PSH asset submit (symbol map asset_psh_005ED560). This in EDX
// (moved to ESI), two stack arguments ([ebp+8] id, [ebp+0xC] record in EDI)
// and a third implicit pointer argument in ECX; ret 8.
//
// The function picks a name by the +0x14C byte of the [self+0x28] object,
// builds three guest strings (assign + two derived names), initialises a
// shader block, builds a 6x4 float block from the [self+0x28] float fields and
// two chained x87 expressions, and submits it (005EA820/008A8150/005EAA70)
// before two vtable calls on the [0x00EC337C] singleton and two counter adds.
// ---------------------------------------------------------------------------
// @lift 005ED560
// @this esi
// @class PshSubmitOwner
// @branches 11
// @indirect 5
// @extra 0xC8 (x87 float read)
void PshAssetSubmit(PshSubmitOwner *self, u32 id, PshSubmitRecord *record,
                    void *ecxArg)
{
    // 005ED58E: arguments.
    u32 handle = id;                                    // [ebp-0xA8]
    void *ecxPtr = ecxArg;                              // [ebp-0x70]

    // 005ED596: the global object, and the flag selecting the name.
    void *massParticle = g_massParticle;                 // 0x00EC2B60
    u8 flag = *(u8 *)((u8 *)(uintptr_t)self->field28 + 0x14C);
    const char *name = flag != 0 ? (const char *)0x009B47D8
                                 : (const char *)0x009B47F4;

    // 005ED5C1: nameA = name (length includes the terminator).
    GuestString nameA;
    nameA.data.sso[0] = 0;                               // [ebp-0x2C]
    nameA.size = 0;                                      // [ebp-0x1C]
    nameA.capacity = 0xF;                                // [ebp-0x18]
    const char *scan = name;
    do {
        scan++;
    } while (scan[-1] != 0);
    StringAssign(&nameA, name, (u32)(scan - name));      // 0x00404BA0

    // 005ED5EA: two derived strings, descriptors 0x009B442C and 0x009B4434.
    GuestString str48;
    GuestString str64;
    GuestString *p48 = Sub428F40(&str48, &nameA, (void *)0x009B442C); // 0x00428F40
    GuestString *p64 = Sub428F40(&str64, &nameA, (void *)0x009B4434); // 0x00428F40

    // 005ED638: shader block init: descriptor 0x009B43A4 in ECX, the global
    // object +0x2C in EDX, the two strings and two constants pushed.
    u32 shader = ShaderVtableInit((void *)0x009B43A4,
                                  (u8 *)massParticle + 0x2C,
                                  StringData(*p64), (void *)0x009B43A4,
                                  1, 0);                 // 0x008A9050

    // 005ED64D: release the two derived strings.
    if (p64->capacity >= 0x10) {
        g_liveBlockCount--;                             // 0x00EAF02C
        g_free(p64->data.heap);                         // 0x00943480
    }
    p64->capacity = 0xF;
    p64->size = 0;
    p64->data.sso[0] = 0;
    if (p48->capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(p48->data.heap);
    }

    // 005ED692: the [self+0x30] object and the [self+0x50] release target.
    void *obj30 = (void *)(uintptr_t)self->field30;      // [ebp-0xA4]
    void *obj50 = (void *)(uintptr_t)self->field50;      // [ebp-0xBC]
    PshSubmitBlock block;
    p48->capacity = 0xF;
    p48->size = 0;
    p48->data.sso[0] = 0;
    Sub5EA820(&block);                                  // 0x005EA820

    // 005ED6BC: when the +0x10 flag of the record is set its four dwords are
    // hashed in place (xorshift-style mixing), then the first float chain.
    if (record->field10 != 0) {
        u32 v0 = record->field00;
        u32 h = (v0 << 11) ^ v0;
        u32 v1 = record->field04;
        record->field00 = v1;
        u32 v2 = record->field08;
        record->field04 = v2;
        u32 v3 = record->field0C;
        record->field08 = v3;
        v3 = (v3 >> 11) ^ h;
        v3 = (v3 >> 8) ^ h;
        v3 ^= record->field0C;
        record->field0C = v3;
    }

    // 005ED6ED: first x87 chain. It leaves (int + 0.001) on the x87 stack for
    // the second chain; the product constants are the PE values noted below.
    u32 raw0 = record->field0C;
    float fInt0 = (float)(s32)raw0;
    if ((s32)raw0 < 0)
        fInt0 += g_uintToFloatBias;      // 2^32, unsigned-int correction
    double qMulA = *(double *)0x00A17A78;   // 2^-32
    double qMulB = *(double *)0x00A183E8;   // ~0.998...
    double qAdd = *(double *)0x00A178C0;    // 0.001
    float f6C = (float)qAdd;                // fstp [ebp-0x6C]
    double pending = (double)fInt0 + qAdd;  // left on the x87 stack

    // 005ED71D: second hash of the same four dwords when the flag is set.
    if (record->field10 != 0) {
        u32 v0 = record->field00;
        u32 h = (v0 << 11) ^ v0;
        u32 v1 = record->field04;
        record->field00 = v1;
        u32 v2 = record->field08;
        record->field04 = v2;
        u32 v3 = record->field0C;
        record->field08 = v3;
        v3 = (v3 >> 11) ^ h;
        v3 = (v3 >> 8) ^ h;
        v3 ^= record->field0C;
        record->field0C = v3;
    }

    // 005ED74A: second x87 chain (the [edi+0xC] value again).
    u32 raw1 = record->field0C;
    float fInt1 = (float)(s32)raw1;
    if ((s32)raw1 < 0)
        fInt1 += g_uintToFloatBias;
    float fDC = (float)(pending + (double)fInt1 * qMulA * qMulB);

    // 005ED779: fldz stored twice, then the four floats of 0x00946780 (2.0).
    float zero = 0.0f;
    float fD4 = zero;                      // [ebp-0xD4]
    float fD0 = zero;                      // [ebp-0xD0]
    float fA = *(float *)0x00946780;        // 2.0f
    float f90 = fA, f8C = fA, f88 = fA, f84 = fA;
    // 005ED7A5: four floats of 0x00992668 (-1.0).
    float fB = *(float *)0x00992668;        // -1.0f
    float fA0 = fB, f9C = fB, f98 = fB, f94 = fB;

    // 005ED7C3: integer read through the entry ECX pointer.
    float f8 = (float)(s32)*(u32 *)((u8 *)ecxPtr + 0x0C);   // [ebp-0x70]
    double qMulC = *(double *)0x00A176E0;   // 2.0

    // 005ED7CF: two float products. The fstp of the first stores the loaded
    // constant (2.0), not the product - transcribed as such.
    float f80 = (float)qMulC;               // [ebp-0x80]
    float f7C = (float)((double)self->fieldC8 *
                       *(float *)((u8 *)(uintptr_t)self->field28 + 0x124) *
                       f8 * f8 * qMulC *
                       *(float *)((u8 *)(uintptr_t)self->field28 + 0x128));
    float f78 = zero;                      // [ebp-0x78]
    float f74 = zero;                      // [ebp-0x74]

    // 005ED800: eight floats from the [self+0x28] object.
    const u8 *obj28 = (const u8 *)(uintptr_t)self->field28;
    float fCC = *(float *)(obj28 + 0x12C);
    float fC8 = *(float *)(obj28 + 0x130);
    float fC4 = *(float *)(obj28 + 0x134);
    float fC0 = *(float *)(obj28 + 0x138);
    float fB8 = *(float *)(obj28 + 0x13C);
    float fB4 = *(float *)(obj28 + 0x140);
    float fB0 = *(float *)(obj28 + 0x144);
    float fAC = *(float *)(obj28 + 0x148);

    // 005ED860: fill the block. field00 is the +0x34 id, +0x04..+0x10 zero.
    block.field00 = self->field34;
    block.field04 = 0;
    block.field08 = 0;
    block.field0C = 0;
    block.field10 = 0;
    block.rows[0][0] = fDC;
    block.rows[0][1] = f6C;                 // [ebp-0xD8]
    block.rows[0][2] = fD4;
    block.rows[0][3] = fD0;
    block.rows[1][0] = f80;
    block.rows[1][1] = f7C;
    block.rows[1][2] = f78;
    block.rows[1][3] = f74;
    block.rows[2][0] = fCC;
    block.rows[2][1] = fC8;
    block.rows[2][2] = fC4;
    block.rows[2][3] = fC0;
    block.rows[3][0] = fB8;
    block.rows[3][1] = fB4;
    block.rows[3][2] = fB0;
    block.rows[3][3] = fAC;
    block.rows[4][0] = f90;
    block.rows[4][1] = f8C;
    block.rows[4][2] = f88;
    block.rows[4][3] = f84;
    block.rows[5][0] = fA0;
    block.rows[5][1] = f9C;
    block.rows[5][2] = f98;
    block.rows[5][3] = f94;

    // 005ED992: submit the [obj30+0xC] descriptor, then the block.
    Sub8A8150(*(void **)((u8 *)obj30 + 0x0C), 0);        // 0x008A8150
    Sub5EAA70(handle, &block, shader);                   // 0x005EAA70

    // 005ED9B0: two vtable calls on the [0x00EC337C] singleton.
    void *manager = g_assetManager;                      // 0x00EC337C
    void *obj = *(void **)manager;
    // The first call sets no ECX; only the two stack arguments are visible.
    ((void (*)(void *, int)) * (u32 *)((u8 *)obj + 0x48))(manager, 1);
    // The second sets ECX = the object and pushes manager, amount, 0.
    u32 amount = self->field10;
    ((void (*)(void *, u32, int)) * (u32 *)((u8 *)obj + 0x24))(manager, amount, 0);
    g_pshCountA += amount;                               // 0x00EC38AC
    g_pshCountB += amount;                               // 0x00EC38B0
    Sub8AAA20(obj50);                                   // 0x008AAA20

    // 005ED9E5: release nameA.
    if (nameA.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(nameA.data.heap);
    }
}
}
