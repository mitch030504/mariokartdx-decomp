// clAbnmlHandleVirus.cpp - see include/mkdx/core/clAbnmlHandleVirus.h.
#include "mkdx/core/clAbnmlHandleVirus.h"
namespace mkdx {
// 0x00646CD0 - forwards (0xAE, 2) to the car-action effect helper with the
// object in ECX (stack argument) and 2 in EAX.
// @lift 00646CD0
// @this none (the object is [ebp+8], the code 0xAE is pushed and 2 is in EAX)
// @branches 0
// @indirect 0
void SetAbnormalFlag(void *object)
{
    CarActEffectHelper(object, 0xAE, 2);   // 0x00668D00
}
// 0x00643960 - vtable slot 2: updates the condition effect, then dispatches
// the +0x44 slot of this object's vtable; when the argument's +0x348 byte is
// set it also forwards a 1.0 value to the virus helper. Object in ECX.
// @lift 00643960
// @this ecx
// @class clAbnmlHandleVirus
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable load is `[esi]`, with no explicit +0 offset)
void clAbnmlHandleVirus::VSlot2(void *arg)
{
    AbnmlCndRubsEffectUpdate(arg);                // 0x00641850
    void *vtbl = *(void **)this;                   // +0x00
    void (*slot)(void *, void *) = *(void (**)(void *, void *))((u8 *)vtbl + 0x44);
    slot(this, arg);
    if (*(u8 *)((u8 *)arg + 0x348) != 0) {
        // real: eax = 0x30, esi = [0x00EAEEA8], stack = 1.0f (over the pushed ECX)
        AbnormalHandleVirusHelper(g_virusHelperArg, 0x30, 1.0f); // 0x0076B5C0
    }
}
// 0x0076AD70 - fills the 0x18-byte entry at [ebp+8] from shape-table record
// (index*3 + 0x1BC) of the 4-byte table: scale * +0xA0 into +0x04, then the
// record's +0x04 (twice), +0x08 and a zero. Object in ECX.
// @lift 0076AD70
// @this ecx
// @class clAbnmlHandleVirus
// @branches 0
// @indirect 0
// @extra 0xA0 (the scale is read as a float, not counted)
void clAbnmlHandleVirus::BuildEntryA(void *out)
{
    u8 index = *(u8 *)((u8 *)out + 1);
    float *record = (float *)((u8 *)g_shapeTable + (index * 3 + 0x1BC) * 4);
    AbnormalState *state = g_abnormalState;
    state->field138 = 0x1E0028;                    // +0x138
    state->field13C = 0;                           // +0x13C
    state->field136 = 0;                           // +0x136
    *(float *)((u8 *)out + 0x04) = fieldA0 * record[1];
    *(float *)((u8 *)out + 0x08) = record[1];
    *(float *)((u8 *)out + 0x0C) = record[1];
    *(float *)((u8 *)out + 0x14) = record[2];
    *(float *)((u8 *)out + 0x10) = 0.0f;
}
// 0x0076AEB0 - as 0x0076AD70 but with the 8-byte-stride record
// (index*3 + 0x10B) and five record floats copied to +0x08..+0x14. Object in
// ECX.
// @lift 0076AEB0
// @this ecx
// @class clAbnmlHandleVirus
// @branches 0
// @indirect 0
// @extra 0xA0 (the scale is read as a float, not counted)
void clAbnmlHandleVirus::BuildEntryB(void *out)
{
    u8 index = *(u8 *)((u8 *)out + 1);
    float *record = (float *)((u8 *)g_shapeTable + (index * 3 + 0x10B) * 8);
    AbnormalState *state = g_abnormalState;
    state->field138 = 0x1E0028;                    // +0x138
    state->field13C = 0;                           // +0x13C
    state->field136 = 0;                           // +0x136
    *(float *)((u8 *)out + 0x04) = fieldA0 * record[1];
    *(float *)((u8 *)out + 0x08) = record[2];
    *(float *)((u8 *)out + 0x0C) = record[3];
    *(float *)((u8 *)out + 0x10) = record[4];
    *(float *)((u8 *)out + 0x14) = record[5];
}
// 0x006439A0 - dispatch slot 3: forwards the argument to the slot at
// vt[0x13] (+0x4C), then (when the argument's +0x348 byte is set and the shared helper
// block exists) programs the abnormal-state header and runs the helper.
// Object in ECX; one stack argument, ret 4.
// @lift 006439A0
// @this ecx
// @class clAbnmlHandleVirus
// @branches 3
// @indirect 1
void clAbnmlHandleVirus::VSlot3(void *arg)
{
    void **vt = *(void ***)this;                       // +0x00
    ((void (*)(void *, void *))vt[0x13])(this, arg);   // call [vt + 0x4C]

    if (*(u8 *)((u8 *)arg + 0x348) == 0)
        return;
    VirusHelperArg *helper = (VirusHelperArg *)g_virusHelperArg;  // 0x00EAEEA8
    if (helper == nullptr)
        return;
    if (helper->state04 != 0x30) {
        Sub76B8B0();                                  // 0x0076B8B0
    } else {
        helper->state04 = 0x86;
        for (u32 *p = helper->fields08; p < helper->fields08 + 9; p++)
            *p = 0;
        helper->fieldA8 = 0;                          // +0xA8
        AbnormalState *state = g_abnormalState;       // 0x00EC2A08
        state->field138 = 0x1E0028;                   // +0x138
        state->field136 = 0;                          // +0x136
        state->field13C = 0;                          // +0x13C
        Sub76B8B0();
    }
    Sub641D90(this, arg);                             // 0x00641D90
}
// 0x00643AC0 - dispatch slot 16: lets the effect update run, calls vt[0x11] (+0x44),
// restores the +0x14 float, and when the argument is active feeds the shared
// helper block. Object in ESI; one stack argument, ret 4.
// @lift 00643AC0
// @this esi
// @class clAbnmlHandleVirus
// @branches 2
// @indirect 1
// @extra 0x14 (float access is not counted by the checker)
void clAbnmlHandleVirus::VSlot16(void *arg)
{
    float saved = field14;                            // +0x14
    AbnmlCndRubsEffectUpdate(arg);                    // 0x00641850
    void **vt = *(void ***)this;
    ((void (*)(void *, void *))vt[0x11])(this, arg);   // call [vt + 0x44]
    field14 = saved;                                  // +0x14

    if (*(u8 *)((u8 *)arg + 0x348) == 0)
        return;
    void *helper = g_virusHelperArg;                  // 0x00EAEEA8
    if (helper == nullptr)
        return;
    AbnormalHandleVirusHelper(helper, 0x30, 1.0f);    // 0x0076B5C0 (code in EAX)
}
// 0x0076AE40 - fills one VirusEntry from the shape table: picks the record by
// the entry's kind byte, scales by the handler's +0xA0 float, stores the
// association radius fields and programs the abnormal-state header.
// Object in ECX; entry on the stack, ret 4.
// @lift 0076AE40
// @this ecx
// @class clAbnmlHandleVirus
// @branches 0
// @indirect 0
// @extra 0xA0 (float read is not counted by the checker)
void clAbnmlHandleVirus::BuildEntryB_variant2(void *out)
{
    VirusEntry *entry = (VirusEntry *)out;
    u8 *record = (u8 *)g_shapeTable + entry->byte01 * 8 + 0x7B8;  // 0x00EAEF50

    entry->field0C = 0.0f;                             // +0x0C
    entry->field04 = fieldA0 * *(float *)(record + 4); // +0xA0, +0x04
    entry->field10 = *(float *)(record + 0x0C);        // +0x10
    float radius = *(float *)(record + 8);
    s32 scaled = (s32)SqrtF(radius);                   // 0x008F1A20
    entry->field08 = scaled * 2;                       // +0x08

    AbnormalState *state = g_abnormalState;           // 0x00EC2A08
    state->field138 = 0x1E0028;                        // +0x138
    state->field136 = 0;                              // +0x136
    state->field13C = 0;                              // +0x13C

    entry->field20 = entry->field08 / 2;               // +0x20, signed
}
// 0x0076B5C0 - helper: looks the shape kind up, stores it on the block, runs
// the kind setup, converts its x87 result to a fixed-point field and dispatches
// through the kind table. Block in ESI, code in EAX, value on the stack.
// @lift 0076B5C0
// @this esi
// @class clAbnmlHandleVirus
// @branches 0
// @indirect 1
// @extra 0xA0 (float store is not counted by the checker)
void AbnormalHandleVirusHelper(void *block, u32 code, float value)
{
    clAbnmlHandleVirus *b = (clAbnmlHandleVirus *)block;
    b->code04 = code;                                 // +0x04

    u8 *shape = (u8 *)g_shapeTable + code * 4;         // 0x00EAEF50
    b->flag74 = shape[0];                             // +0x74
    b->flag75 = shape[1];                             // +0x75

    float scale = Sub76AA20(shape[0]);                 // 0x0076AA20 (result in st0)
    b->fieldB0 = (u32)(long long)(scale * g_virusScale60);   // +0xB0, 0x00A17738 (60.0)
    b->fieldA0 = value;                               // +0xA0
    g_virusDispatch[shape[0]](b);                      // 0x00A79B28
}
}
