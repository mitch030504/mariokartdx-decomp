// ---------------------------------------------------------------------------
// d3d10_resource7.cpp - d3d10-resource group (continuation pass
// cont-backend5-res): the 0x48-byte projection record builder 0x0042AC40.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_resource5.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x0042AC40 - build one 0x48-byte projection record
// ---------------------------------------------------------------------------
// 0x0042AC40 - early-out when the owner's +0x08 count is <= 0, then read the
// two dimensions of 0xEC29C0, halve them with the sign-corrected shift
// ((x - sign) >> 1, i.e. a truncating division by two), convert them with
// fild and run a 19-value x87 chain over the halves and the two integer
// arguments. The record at owner+0x14 gets (only these are written):
//   +0x00 = 0/w - 1     +0x04 = 1 - 0/h     +0x08 = 0
//   +0x14 = arg8/w - 1  +0x18 = 1           +0x1C = 0    +0x28 = -1
//   +0x2C = 1 - argC/h  +0x30 = 0
//   +0x3C = arg8/w - 1  +0x40 = 1 - argC/h  +0x44 = 0
// Original ABI: owner in EAX, two integer arguments on the stack (ret 8).
// Note (rounding): every x87 result is kept in extended precision until the
// f32 store, while the C++ float expressions below round at every operation;
// the last bit of each stored value can differ. Note (operand order): the
// fdivrp/fdivr/fsubr/fsub directions are taken from the lift's SSA model and
// are not independently established.
// @lift 0042AC40
// @this eax the owner (FloatRecordOwner)
// @class FloatRecordOwner
// @branches 1
// @indirect 0
void BuildProjectionRecord(FloatRecordOwner *owner, s32 arg8, s32 argC)
{
    if (owner->count08 <= 0)                      // +0x08
        return;
    ProjectionRecord48 *record = reinterpret_cast<ProjectionRecord48 *>(
        AsPointer(owner->output14));              // +0x14
    ProjectionSource *source = reinterpret_cast<ProjectionSource *>(
        AsPointer(g_projectionEC29C0));           // 0x00EC29C0
    // The halving keeps the sign correction of the original `cdq; sub; sar 1`.
    s32 halfW = source->width04 / 2;              // +0x04
    s32 halfH = source->height08 / 2;             // +0x08
    f32 w = static_cast<f32>(halfW);              // [ebp-8]
    f32 h = static_cast<f32>(halfH);              // [ebp-4]

    f32 minusOne = 0.0f / w - 1.0f;               // fdivrp st(2), fsub
    record->field00 = minusOne;                  // +0x00
    f32 one = 1.0f - 0.0f / h;                    // fdivr st(4), fsubr st(3)
    record->field04 = one;                       // +0x04
    record->field08 = 0.0f;                      // +0x08

    f32 x = static_cast<f32>(arg8) / w;           // fild [ebp+8], fdivrp st(7)
    f32 xm = x - 1.0f;                            // fsub st(4)
    record->field14 = xm;                        // +0x14
    record->field18 = one;                       // +0x18
    record->field1C = 0.0f;                       // +0x1C
    record->field28 = minusOne;                  // +0x28

    f32 y = static_cast<f32>(argC) / h;           // fild [ebp+0xC], fdivp st(3)
    f32 ym = 1.0f - y;                           // fsub
    record->field2C = ym;                        // +0x2C
    record->field30 = 0.0f;                      // +0x30
    record->field3C = xm;                        // +0x3C
    record->field40 = ym;                        // +0x40
    record->field44 = 0.0f;                      // +0x44
}
}
