// clTaskBaseCont8.cpp - see include/mkdx/core/clTaskBaseCont8.h.
//
// Continuation of the clTaskBase group (cont-task8-cltask, B09-core). Each
// function carries its @lift VA and the measured shape annotations; the
// reconstruction keeps the guest's exact compare signedness, field widths and
// uninitialised values.
#include "mkdx/core/clTaskBaseCont8.h"
#include "mkdx/core/clTaskBaseCont6.h"
namespace mkdx {
namespace {
const Vec4 kVec4Zero = {0.0f, 0.0f, 0.0f, 0.0f};

// Length of a NUL-terminated byte string (the guest walks it byte by byte).
u32 StrLen(const char *text)
{
    u32 n = 0;
    while (text[n] != 0)
        ++n;
    return n;
}

// Bit pattern of a float, for the u32 field mirrors.
u32 FloatBits(float value)
{
    u32 bits;
    __builtin_memcpy(&bits, &value, 4);
    return bits;
}
}
// ---------------------------------------------------------------------------
// 0064B7D0 - fills a 0xAC-byte vector block (symbol map:
// clTaskBase__helper_0064B7D0, cdecl; the object arrives in eax and is copied
// to esi, so @this is esi).
//
// Seven 16-byte vectors are built at +0x00..+0x6C. Each one is a base vector
// scaled twice by 0x00660250 and then added onto a zeroed scratch vector by
// 0x006602A0 (the guest keeps the zero operand in its stack scratch; adding
// +0.0 is kept because it also normalises -0.0). The tail stores zero words at
// +0x70/+0x78, a zero float at +0x74, copies the +0x10 vector to +0x7C and the
// +0x00 vector to +0x8C and +0x9C. What the block is used for is not
// established; the field names stay neutral.
// ---------------------------------------------------------------------------
// @lift 0064B7D0
// @this esi
// @class clTaskBase
// @branches 0
// @indirect 0
// @extra 0x0,0x74
void clTaskBase::InitVectorBlock()
{
    Vec4 tmp, scaled;

    // +0x00: {1.0, 0.3, 0.3, 1.0} * 1.5 * 2.0
    {
        const Vec4 base = {1.0f, g_const98BCD8, g_const98BCD8, 1.0f};
        Vec4Scale(&base, g_const948D5C, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field00 = w[0];
        field04 = w[1];
        field08 = w[2];
        field0C = w[3];
    }
    // +0x10: {1.0, 0.72, 0.3, 1.0} * 1.2 * 2.0
    {
        const Vec4 base = {1.0f, g_constA17AA0, g_const98BCD8, 1.0f};
        Vec4Scale(&base, g_const992688, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field10 = w[0];
        field14 = w[1];
        field18 = w[2];
        field1C = w[3];
    }
    // +0x20: {1.0, 0.83, 0.0, 1.0} * 1.0 * 2.0
    {
        const Vec4 base = {1.0f, g_constA17D08, 0.0f, 1.0f};
        Vec4Scale(&base, 1.0f, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field20 = w[0];
        field24 = w[1];
        field28 = w[2];
        field2C = w[3];
    }
    // +0x30: {0.2, 0.5, 0.2, 1.0} * 1.5 * 2.0
    {
        const Vec4 base = {g_const99318C, g_const98BCBC, g_const99318C, 1.0f};
        Vec4Scale(&base, g_const948D5C, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field30 = w[0];
        field34 = w[1];
        field38 = w[2];
        field3C = w[3];
    }
    // +0x40: {0.3, 0.3, 1.1, 1.0} * 1.5 * 2.0
    {
        const Vec4 base = {g_const98BCD8, g_const98BCD8, g_constA17D04, 1.0f};
        Vec4Scale(&base, g_const948D5C, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field40 = w[0];
        field44 = w[1];
        field48 = w[2];
        field4C = w[3];
    }
    // +0x50: {0.24, 0.38, 0.68, 1.0} * 1.4 * 2.0
    {
        const Vec4 base = {g_constA17D00, g_constA17CFC, g_constA17CF8, 1.0f};
        Vec4Scale(&base, g_constA17BA4, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field50 = w[0];
        field54 = w[1];
        field58 = w[2];
        field5C = w[3];
    }
    // +0x60: {0.75, 0.44, 0.76, 1.0} * 1.5 * 2.0
    {
        const Vec4 base = {g_constA177CC, g_constA17CF4, g_constA17CF0, 1.0f};
        Vec4Scale(&base, g_const948D5C, &tmp);
        Vec4Scale(&tmp, g_const946780, &scaled);
        Vec4Add(&kVec4Zero, &scaled, &tmp);
        u32 *w = (u32 *)&tmp;
        field60 = w[0];
        field64 = w[1];
        field68 = w[2];
        field6C = w[3];
    }

    field70 = 0;
    *(float *)&field74 = 0.0f;    // 0064BB71: fstp dword ptr [esi + 0x74]
    field78 = 0;

    // The three tail copies read back the vectors just stored.
    field7C = field10;
    field80 = field14;
    field84 = field18;
    field88 = field1C;
    field8C = field00;
    field90 = field04;
    field94 = field08;
    field98 = field0C;
    field9C = field00;
    fieldA0 = field04;
    fieldA4 = field08;
    fieldA8 = field0C;
}
// ---------------------------------------------------------------------------
// 00601550 - task state machine step (symbol map: clTaskBase__member_00601550,
// thiscall). The object arrives in eax and is copied to esi (@this esi).
//
// Two words drive it: +0xFC is the state (only 0 and 1 are processed; a
// signed compare against 2 returns otherwise) and +0xF0 the sub-state, a
// 12-entry jump table at 0x601970 (0 -> 0x601582, 1 -> 0x60160C, 2 ->
// 0x60161F, 3 -> 0x601653, 4 -> 0x6016F3, 5 -> 0x601733, 6 -> 0x60180E,
// 7 -> 0x60185D, 8 -> 0x601785, 9 -> 0x6017B2, 10 -> 0x60188D,
// 11 -> 0x6018E6; an unsigned compare against 0xB guards the table).
// Each sub-state polls an asynchronous request pair {result, handle} kept in
// the object: 0xFFFFFED3 is "busy" (a channel request is re-submitted through
// 0x6095C0), 0 is "done" and 0xFFFFFE70 is a stage-specific code that sets the
// sub-state back to 1. All exits clear al, so the step reports false.
// ---------------------------------------------------------------------------
// @lift 00601550
// @this esi
// @class clTaskBase
// @branches 56
// @indirect 8
// @extra 0x0
bool clTaskBase::StepTaskState()
{
    u32 *entry;
    u32 value;
    u32 handle;
    bool ready;
    u32 resultA;
    u32 resultB;

    if ((s32)fieldFC >= 2)
        return false;
    if (fieldF0 > 0x0B)
        return false;

    switch (fieldF0) {
    case 0:
        // The pair at +0x00/+0x04 (indexed by the state) gates the start.
        entry = (u32 *)((u8 *)this + fieldFC * 8);
        value = entry[0];
        if (value == 0 && entry[1] == fieldFC)
            goto setSubState1;
        if (value != 0xFFFFFED3)
            return false;
        handle = entry[1];
        if (handle == 0)
            goto submit43;
        if (handle != 1)
            return false;
        goto submit45;

    case 1:
        field100 = 0;
        return false;

    case 2:
        entry = (u32 *)((u8 *)this + fieldFC * 8);
        if (entry[0] != 0 || entry[1] != fieldFC)
            return false;
        if (!TryStartStageA(fieldFC))
            return false;
        fieldF0 = 3;
        return false;

    case 3:
        if (*(u8 *)&fieldEC == 0)
            return false;
        value = fieldE4;
        if (value == 0) {
            fieldFC = 2;
            fieldF0 = 1;
            if (field88 != 0x400)
                return false;
            field88 = 0x100;
            return false;
        }
        if (value != 0xFFFFFED3)
            return false;
        handle = fieldE8;
        if (handle == 0)
            goto submit43;
        if (handle != 1)
            return false;
        goto submit45;

    case 4:
        entry = (u32 *)((u8 *)this + fieldFC * 8);
        if (entry[0] != 0 || entry[1] != fieldFC)
            return false;
        value = TryStartStageB();
        if (value == 0xFFFFFE70)
            goto setSubState1;
        if (value != 1)
            return false;
        fieldF0 = 5;
        return false;

    case 5:
        if (*(u8 *)&field14 == 0)
            return false;
        value = field10;
        if (value == 0)
            goto setState2Sub1;
        if (value != 0xFFFFFED3)
            return false;
        goto submit43;

    case 6:
        // Asynchronous request through [0x94374C]; out buffer +0x104.
        if (*(u8 *)&field104 != 0)
            return false;
        value = ((u32 (*)(u32, u32, void *, void *))g_requestFnB)(
            fieldFC, fieldF8, (void *)0x00601350, (void *)&field104);
        if (value != 1)
            return false;
        *(u8 *)&field104 = (u8)value;
        field100 = 5;
        fieldF0 = 7;
        return false;

    case 7:
        if (*(u8 *)&field104 != 0)
            return false;
        fieldF8 = 6;
        goto setState2Sub1;

    case 8:
        // Asynchronous request through [0x94374C]; out buffer +0x18.
        value = ((u32 (*)(u32, u32, void *, void *))g_requestFnA)(
            fieldFC, fieldF4, (void *)0x00601330, (void *)((u8 *)this + 0x18));
        if (value == 1) {
            field100 = 9;
            fieldF0 = 9;
        }
        [[fallthrough]];

    case 9:
        if (*(u8 *)&field1C == 0)
            return false;
        value = field18;
        if (value == 0) {
            fieldFC = 2;
            fieldF4 = 0x0A;
            return false;
        }
        if (value == 0xFFFFFED3)
            goto submit43;
        field18 = 0;
        field1C = 0;
        ResetState(fieldF4);
        return false;

    case 10:
        // Two query pairs; the first arms the flag, the second decides
        // whether the machine restarts or stops.
        value = ((u32 (*)(u32))g_queryFnA)(0);
        if (value == 1) {
            ready = true;
        } else {
            value = ((u32 (*)(u32))g_queryFnA)(1);
            ready = (value == 1);
        }
        resultB = ((u32 (*)(u32))g_queryFnB)(0);
        resultA = ((u32 (*)(u32))g_queryFnB)(1);
        if (resultB == 1 || resultA == 1) {
            if (ready) {
                fieldF0 = 0x0B;
                return false;
            }
            goto restart;
        }
        if (ready)
            return false;
        goto restart;

    case 11:
        // The mode at +0x100 selects the word compared against 3.
        value = field100;
        ready = false;
        if (value == 1 || value == 2) {
            if (*(u32 *)((u8 *)this + fieldFC * 8) == 3)
                ready = true;
        } else if (value == 3) {
            if (fieldE4 == 3)
                ready = true;
        } else if (value == 4) {
            if (field10 == 3)
                ready = true;
        } else if (value == 6) {
            if (field18 == 3)
                ready = true;
        }
        value = ((u32 (*)(u32))g_queryFnA)(0);
        if (value != 1) {
            value = ((u32 (*)(u32))g_queryFnA)(1);
            if (value != 1)
                goto restart;
        }
        if (!ready)
            return false;
        goto restart;
    }

restart:
    fieldF0 = 1;
    fieldFC = 2;
    ResetState(0);
    return false;

setState2Sub1:
    fieldFC = 2;
setSubState1:
    fieldF0 = 1;
    return false;

submit43:
    {
        u32 owner = **(u32 **)0x00AAAC3C;   // consumed in edi by 0x6095C0
        (void)owner;
    }
    Sub6095C0(0x43);
    field00 = 0xFFFFFFFF;
    field04 = 2;
    ((u8 *)g_deviceContext)[0x194] = 0;
    return false;

submit45:
    {
        u32 owner = **(u32 **)0x00AAAC3C;   // consumed in edi by 0x6095C0
        (void)owner;
    }
    Sub6095C0(0x45);
    field08 = 0xFFFFFFFF;
    field0C = 2;
    ((u8 *)g_deviceContext)[0x195] = 0;
    return false;
}
// ---------------------------------------------------------------------------
// 007155E0 - slot-state update (symbol map: clTaskBase__helper_007155E0,
// cdecl, one stack argument; the object arrives at [ebp+8] and is kept in ebx,
// so @this is ebx).
//
// Gate: the +0x348 byte. The +0x2A0 slot pointer is lazily set from the device
// cache index ([0xA7AF18]) times 0x48 when the device flag and [0xEC3750] are
// live. When the [0xEAEE64] owner exists, its vtable slots 3 and 4 are polled
// and their bytes OR-ed into the +0x36C/+0x36D latches. A pending request
// (+0x320) advances the +0x314 index within +0x318+3 (or +0x318+7 in state 2)
// and arms the block below: the owner's vtable slots 0..2 return floats stored
// at +0x384..+0x390, and +0x374 counts frames (raised when [0xEAEE80] reports
// 7 or 8). Past 0x12C frames four records are packed from the +0x2A0 slot
// through 0x721470/0x721300; each is swapped into the +0x120.. block. Then the
// +0x344 state machine (0..3) programs the slot's +0x40..+0x46 header and calls
// one of the 0x715E00 / 0x715E90 / 0x716010 handlers.
//
// Field roles stay neutral; the branch structure, the x87 compare results
// (7200.0 at 0xA17E90) and every call are the guest's.
// ---------------------------------------------------------------------------
// @lift 007155E0
// @this ebx ([ebp+8])
// @class clTaskBase
// @branches 49
// @indirect 8
// @extra 0x354,0x388,0x38C,0x390,0x3A0 (indexed/float-only accesses)
void clTaskBase::UpdatePackedSlots()
{
    clTaskBase *object = this;
    u32 *owner;
    u32 *vtbl;
    s32 result;
    bool advanced;
    u32 count;
    u32 index;
    u32 value;
    u32 tempPtr;
    u32 saved[0x12];
    u32 dstPacked[2];
    u8 sourceBuf[0x1C];

    if (*(u8 *)&field348 == 0)
        return;
    if (field2A0 == 0) {
        if (g_deviceFlagA == 0 || *(u32 *)0x00EC3750 == 0)
            return;
        field324 = g_deviceCache;
        field2A0 = (u32)object + field324 * 0x48;
    }
    if (*(u32 *)0x00EAEE64 == 0)
        return;

    result = Sub71D760();
    if (result < 0)
        result = 0;
    if (field328 != (u32)result)
        field328 = (u32)result;

    advanced = false;
    if (*(u8 *)&field320 != 0) {
        count = field318;
        index = field314;
        if (index < count + 3 || (field344 == 2 && index < count + 7)) {
            field314 = index + 1;
            advanced = true;
        }
    }

    owner = *(u32 **)0x00EAEE64;
    vtbl = (u32 *)*owner;
    field36Cb |= ((u8 (*)(void *))vtbl[3])(owner);
    field36Db |= ((u8 (*)(void *))vtbl[4])(owner);

    if (advanced) {
        field384 = field314;
        field388f = ((float (*)(void *))vtbl[0])(owner);
        *(float *)&field38C = ((float (*)(void *))vtbl[1])(owner);
        field390f = ((float (*)(void *))vtbl[2])(owner);
        field390f = ((float (*)(void *))vtbl[2])(owner);

        // L157CC? no - still inside the armed block: the latches are
        // shifted into +0x394/+0x395 and cleared, then +0x374 may be raised.
        field394b = field36Cb;
        field395b = field36Db;
        *(u16 *)&field36Cb = 0;
        field396b = 0;
        if (field374 == 0) {
            result = Sub749280((void *)*(u32 *)0x00EAEE80);
            if (result == 7 || Sub749280((void *)*(u32 *)0x00EAEE80) == 8)
                field374 = 1;
        }
    }

    // L15761
    value = field374;
    if ((s32)value <= 0)
        goto packDone;
    ++value;
    if (field34Ab == 0) {
        field374 = value;
        field396b = 1;
        goto packDone;
    }
    field374 = value;
    field396b = 1;
    if ((s32)value <= 0x12C)
        goto packDone;
    if (field37Cb == 0) {
        for (u32 offset = 0; offset < 0x40; offset += 8) {
            Sub721470(sourceBuf, (void *)(field2A0 + offset));
            ((PackedSource *)sourceBuf)->b14 = 1;
            CopyPackedState((PackedSource *)sourceBuf, (PackedState *)dstPacked);
        }
    }
    field37Cb = 1;

packDone:
    // L157CC: the cached bytes are shifted into the +0x397.. view.
    field398b = field37Cb;
    field397b = field333b;
    field399b = field335b;
    field39Ab = field337b;
    field39Bb = field339b;
    field39Cb = field33Bb;
    CopyPackedState((PackedSource *)((u8 *)object + 0x384), (PackedState *)dstPacked);
    {
        u32 *slot = (u32 *)field2A0;
        u32 packed0 = dstPacked[0];
        u32 packed1 = dstPacked[1];
        for (u32 i = 0; i < 0x12; ++i)
            saved[i] = slot[i];
        slot[0] = packed0;
        slot[1] = packed1;
        if (advanced) {
            for (u32 i = 0; i < 0x0E; ++i)
                slot[2 + i] = saved[i];
        }
    }

    // L15864: slot header from the +0x344 state.
    {
        u8 *slotHeader = (u8 *)field2A0;
        switch (field344) {
        case 0: {
            slotHeader[0x40] = 0;
            u8 dl = field349b;
            *(u16 *)(slotHeader + 0x42) = 0xFFFF;
            slotHeader[0x41] = dl;
            break;
        }
        case 1: {
            slotHeader[0x40] = 1;
            u8 dl = field349b;
            *(u16 *)(slotHeader + 0x42) =
                (u16)(*(u16 *)(slotHeader + 0x42) + 0xFFFF);
            slotHeader[0x41] = dl;
            break;
        }
        case 2:
        case 3: {
            slotHeader[0x40] = (field344 == 2) ? 2 : 3;
            u8 dl = field349b;
            *(u16 *)(slotHeader + 0x42) = 0;
            slotHeader[0x41] = dl;
            break;
        }
        }
    }

    // L158C7: when the slot index equals its cached copy, the slot header
    // receives the +0x330 word and the +0x332 byte.
    if (field324 == field328) {
        u8 *slotHeader = (u8 *)field2A0;
        *(u16 *)(slotHeader + 0x44) = *(u16 *)&field330;
        slotHeader[0x46] = field332b;
    }

    // L158F5: four slot records (0x60 apart) are packed while the byte
    // array at +0x354 and the 4-entry float array at +0x294 are walked.
    Sub721250((void *)field2A0);
    {
        u32 i = 0;                                    // [ebp-0x10]
        u32 mask = 1;                                 // [ebp-0xC]
        u32 recordCursor = (u32)object;                // [ebp+8]
        u32 recordSourceCursor = (u32)object + 0x120;  // [ebp-8]
        u32 floatIndex = 0xC4;                         // [ebp-0x14]
        u32 negBase = 0xFFFFFCAC - (u32)object;        // [ebp-0x18]
        for (;;) {
            // L15933
            index = negBase + (u32)object + 0x354 + i;  // == i
            if (g_deviceCache == i) {
                if (*(u32 *)0x00A7AF24 == 0x0C) {
                    ((u8 *)object)[0x354 + i] = 0;
                    goto loopContinue;
                }
            } else if (index <= 3 && g_deviceFlagA != 0 &&
                       *(u32 *)0x00EC3750 != 0) {
                if (Sub717B40(i) == 0x0C) {
                    ((u8 *)object)[0x354 + i] = 0;
                    goto loopContinue;
                }
            }
            // L1597B
            if (Sub71D700() == 0) {
                ((u8 *)object)[0x354 + i] = 0;
                goto loopContinue;
            }
            // L15990
            if (field37Cb == 0) {
                float x = *(float *)((u8 *)object + floatIndex + 0x294);
                if (x > g_constA17E90) {
                    ((u8 *)object)[0x354 + i] = 0;
                    goto loopContinue;
                }
            }
            // L159B7
            ((u8 *)object)[0x354 + i] = 1;
            field368 |= mask;
            if (i != field324) {
                u32 sub = *(u32 *)(*(u32 *)0x00EC3750 + 4);
                tempPtr = sub + 0x0C;
                ((void (*)(u32, u32))g_releaseTwo)(*(u32 *)(sub + 0x10), 0xFFFFFFFF);
                {
                    u32 root = *(u32 *)(*(u32 *)0x00EC3750 + 4);
                    u32 *src = (u32 *)(*(u32 *)(root + floatIndex) + 0x10);
                    u32 *dst = (u32 *)recordCursor;
                    for (u32 k = 0; k < 0x12; ++k)
                        dst[k] = src[k];
                }
                ((void (*)(u32))g_releaseOne)(*(u32 *)(tempPtr + 4));
            }
            // L15A16
            Sub715280((void *)recordSourceCursor, (void *)recordCursor);
        loopContinue:
            // L15A22
            recordSourceCursor += 0x60;
            recordCursor += 0x48;
            ++i;
            floatIndex += 4;
            mask = (mask << 1) | (mask >> 31);
            if ((s32)floatIndex >= 0xD4)
                break;
        }
    }

    switch (field344) {
    case 0:
        Sub715E00(object);
        break;
    case 1:
        Sub715E90(object, (void *)field2A0);
        break;
    case 2:
        if (field314 >= 7) {
            field318 = 1;
            field344 = 3;
        }
        break;
    case 3:
        Sub716010(object);
        break;
    }

    if (field344 == 1) {
        float x = (float)((double)field3A0f + g_constA176D0);
        field3A0f = x;
        if (x >= g_constA17E90) {
            LogEnabled((const void *)0x009EDD74, 2);
            Sub71D560();
        }
    }
    Sub715B10(object);
}
// ---------------------------------------------------------------------------
// 007E61B0 - constructor of the clTaskBase-derived node with vtable
// 0x00A084BC (installed after the 0x00A101D0 base vtable). The object arrives
// at [ebp+8] and is returned in eax; @this is ebx.
//
// The object is linked into the task-manager list at [[0xEC3740]+8] (head
// +0, tail +4, previous node at +0x10), a 0x3A4-byte sub-object is created
// (0x7D26D0) into +0x1C, two 0x405EF0 sub-objects are constructed at +0x20
// and +0x88, and the +0x24..+0xEC block is filled with constants: twelve
// 1.0 floats, then a table of floats read from the image (see the per-field
// comments), a word 0x101 at +0x84 and a word 1 at +0xEC. The constants were
// read from the image and the exact store sequence was settled from the PE
// bytes (the lift drops fxch; the x87 spill block at 0x7E634B stores the
// values it already held).
//
// A path descriptor for 0x9A4470 is resolved with 0x00433E10 (descriptor
// through esi) and indexes a 0x124-byte entry table: entry + 0x00/+0x04/
// +0x08/+0x0C/+0x14/+0x18 feed a staged 7-dword block handed to 0x007D2D80.
// Three update records (kinds 9, 4, 0x0D; handlers 0x7E69C0/0x7E69D0/
// 0x7E69E0) are appended to the [0xEAF4B4]+4 lists at +0x480, +0x200 and
// +0x680 and kept in +0xF0/+0xF4/+0xF8.
//
// The SEH prologue/epilogue (fs:[0], cookie 0xA57ABC) is runtime bookkeeping
// and is not reproduced.
// ---------------------------------------------------------------------------
// @lift 007E61B0
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 16
// @indirect 0
// @extra 0x0,0x20,0x88 (register-only receivers),0x74,0x78,0x7C,0x80,0x84,0x8C,0x90,0x94,0x98,0x9C,0xA0,0xA4,0xA8,0xAC,0xB0,0xB4,0xB8,0xBC,0xC0,0xC4,0xCC,0xD0,0xD4,0xD8,0xDC,0xE0,0xE4,0xE8 (float/x87 stores)
clTaskBase *clTaskBase::Init_A084BC(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    // Link into the task-manager list (head at +0, tail at +4).
    {
        u32 *manager = (u32 *)g_taskManager;
        u32 *list = (u32 *)manager[2];
        if (list[0] == 0)
            list[0] = (u32)self;
        u32 prev = list[1];
        if (prev != 0) {
            *(u32 *)(prev + 0x10) = (u32)self;
            self->field0C = prev;
        }
        list[1] = (u32)self;
    }

    self->vtable = (void *)0x00A084BC;
    {
        void *sub = OperatorNew(0x3A4);
        self->field1C = sub ? Sub7D26D0(sub) : 0;
    }
    Sub405EF0(&self->field20);
    Sub405EF0(&self->field88);

    self->fieldF0 = 0;
    self->fieldF4 = 0;
    self->fieldF8 = 0;
    self->fieldFC = 0;

    // ------------------------------------------------------------------
    // Entry table lookup: path 0x9A4470 -> 0x124-byte entry.
    // ------------------------------------------------------------------
    AssetDescriptor record;   // written by 0x433E10 through esi
    asset_map_lookup_or_open((void *)0x009A4470);

    u8 *entry = (u8 *)(record.field44 ? record.field44 + 0x18 : 0);
    entry += (u32)record.field3C * 0x124 + 0x1F8;

    // Staged block handed to 0x007D2D80: the guest keeps it on the stack and
    // passes its address; the dword at +0x0C is never written before the call.
    struct Stage {
        float f00;        // [ebp-0x2C] entry +0x00
        float f04;        // [ebp-0x28] entry +0x04
        float f08;        // [ebp-0x24] entry +0x08
        float unwritten;  // [ebp-0x20]
        float f10;        // [ebp-0x1C] entry +0x0C
        float f14;        // [ebp-0x18] entry +0x14
        float f18;        // [ebp-0x14] entry +0x04
    } stage;
    stage.f00 = *(float *)(entry + 0x00);
    stage.f04 = *(float *)(entry + 0x04);
    stage.f08 = *(float *)(entry + 0x08);
    stage.f10 = *(float *)(entry + 0x0C);
    stage.f14 = *(float *)(entry + 0x14);
    stage.f18 = *(float *)(entry + 0x04);
    float dead = g_const992668;   // [ebp-0x88]: stored, never read
    (void)dead;

    Sub8494D0(&record);

    // The 0x12 argument and the descriptor at [ebp-0xA0] (data pointer, the
    // address of stage.f10, the scaled entry +0x18 value, 1.0, 1.0) are the
    // guest's call frame.
    float *stageValue = &stage.f10;
    float stageScale = (float)((double)*(float *)(entry + 0x18) * g_constA18740);
    struct StageArgs {
        float *data;
        float *value;
        float scale;
        float oneA;
        float oneB;
    } args = { (float *)&stage, stageValue, stageScale, 1.0f, 1.0f };
    Sub7D2D80(0x12, (float **)&args, 0);

    // ------------------------------------------------------------------
    // Constant block +0x24..+0xEC (exact stores, PE-verified order).
    // ------------------------------------------------------------------
    field24 = FloatBits(1.0f);
    field28 = FloatBits(1.0f);
    field2C = FloatBits(1.0f);
    field34 = FloatBits(1.0f);
    field30 = FloatBits(1.0f);
    field38 = FloatBits(1.0f);
    field3C = FloatBits(1.0f);
    field40 = FloatBits(1.0f);
    field44 = FloatBits(1.0f);
    field48 = FloatBits(1.0f);
    field4C = FloatBits(1.0f);
    field50 = FloatBits(1.0f);
    field54 = FloatBits(g_constA17EF0);
    field58 = FloatBits(g_constA17EEC);
    field5C = FloatBits(g_constA178B0);
    field74 = FloatBits(g_constA17790);
    field78 = FloatBits(g_const946784);
    field64 = FloatBits(g_constA17EE8);
    field7C = FloatBits(g_constA17EDC);
    field68 = FloatBits(g_constA17EE4);
    field6C = FloatBits(g_constA17EE0);
    field80 = FloatBits(g_constA17ED8);
    field70 = FloatBits(1.0f);
    *(u16 *)&field84 = 0x101;
    field8C = FloatBits(g_const946784);
    field90 = FloatBits(g_const946784);
    field94 = FloatBits(g_const946784);
    field9C = FloatBits(g_constA17ED4);
    field98 = FloatBits(1.0f);
    fieldA0 = FloatBits(g_constA17ED4);
    fieldA4 = FloatBits(g_constA17ED4);
    fieldA8 = FloatBits(1.0f);
    fieldAC = FloatBits(0.0f);
    fieldB0 = FloatBits(0.0f);
    fieldB4 = FloatBits(0.0f);
    fieldB8 = FloatBits(1.0f);
    fieldBC = FloatBits(g_constA17B94);
    fieldC0 = FloatBits(g_constA17ED0);
    fieldC4 = FloatBits(1.0f);
    fieldDC = FloatBits(0.0f);
    fieldE0 = FloatBits(0.0f);
    fieldCC = FloatBits(0.0f);
    fieldE4 = FloatBits(0.0f);
    fieldD0 = FloatBits(0.0f);
    fieldD4 = FloatBits(g_constA17ECC);
    fieldE8 = FloatBits(g_constA17EC8);

    // ------------------------------------------------------------------
    // Three update records appended to the [0xEAF4B4]+4 lists.
    // ------------------------------------------------------------------
    auto registerUpdate = [](u32 kind, u32 owner, u32 handler, u32 tail,
                             u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = owner;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    fieldF0 = registerUpdate(9, (u32)self, 0x007E69C0, 0, 0x480);
    fieldF4 = registerUpdate(4, (u32)self, 0x007E69D0, 0, 0x200);
    fieldF8 = registerUpdate(0x0D, (u32)self, 0x007E69E0, 1, 0x680);
    *(u16 *)&fieldEC = 1;
    fieldD8 = FloatBits(1.0f);

    return self;
}
// ---------------------------------------------------------------------------
// 007F41B0 - constructor of the clTaskBase-derived node with vtable
// 0x00A0971C (installed after the 0x00A101D0 base vtable). Eight stack
// arguments (ret 0x20): the object at [ebp+8] (kept in ebx, so @this is ebx),
// a selector argument at [ebp+0xC] and six more words at [ebp+0x10..0x24].
//
// The object is linked into the task-manager list ([[0xEC3740]+8]), a
// 0x3A4-byte sub-object is created into +0x4DC (0x7D26D0) and two 0x405EF0
// sub-objects are constructed at +0x4E0 and +0x548. A lookup of the 0xA03DDC
// descriptor (0x849420) yields a sub-object that 0x7F4120 validates and
// 0x7F4C20 attaches to +0x1C.
//
// The selector (signed [ebp+0xC] > 3) picks two of the argument words for a
// 6-way switch (jump table 0x7F4844: 0..2 -> 0x7F4380, 3..5 -> 0x7F43F8;
// >5 skips): it stages six floats plus a descriptor {two pointers into the
// stage, three floats, a tail pointer, a float and a byte} that 0x7D2D80
// consumes (descriptor address pushed, one argument word pushed, the switch
// value in ecx). The +0x4E4..+0x5AC block is filled with constants (exact
// stores settled from the PE bytes; the lift drops the fxch shuffles).
// Three update records (kinds 9, 4, 0x0D; handlers 0x7F4AE0/0x7F4B00/
// 0x7F4B10) are appended to the [0xEAF4B4]+4 lists at +0x480/+0x200/+0x680
// and kept in +0x5B0/+0x5B4/+0x5B8.
//
// The SEH prologue/epilogue (fs:[0], cookie 0xA57ABC) is runtime bookkeeping
// and is not reproduced; field roles stay neutral.
// ---------------------------------------------------------------------------
// @lift 007F41B0
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 20
// @indirect 0
// @extra 0x0,0x1C (register-only receivers),0x1C4,0x1D8,0x1F4,0x1F8,0x4E0,0x534,0x538,0x53C,0x540,0x548,0x59C,0x5A0,0x5A4,0x5A8 (float-only or lea-only accesses)
clTaskBase *clTaskBase::Init_A0971C(void *mem, u32 argC, u32 arg10, u32 arg14,
                                    u32 arg18, u32 arg1C, u32 arg20, u32 arg24)
{
    clTaskBase *self = (clTaskBase *)mem;
    (void)arg10;   // saved to [ebp-0x44], never read
    (void)arg14;   // saved to [ebp-0x40], never read
    u32 selector;
    u32 value;
    u32 lookup[8];        // [ebp-0x94]
    float stage[6];       // [ebp-0x2C]
    struct StageDesc {
        float *first;     // [ebp-0x68] -> stage[0]
        float *second;    // [ebp-0x64] -> stage[4]
        float f60;        // [ebp-0x60]
        float f5C;        // [ebp-0x5C]
        float f58;        // [ebp-0x58]
        void *tail;       // [ebp-0x54]
        float f50;        // [ebp-0x50]
        u32 f4C;          // [ebp-0x4C] byte
    } desc;
    u8 scratch[0x60];     // [ebp-0x558] scratch object of 0x7F3F30

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    {
        u32 *list = (u32 *)((u32 *)g_taskManager)[2];
        if (list[0] == 0)
            list[0] = (u32)self;
        u32 prev = list[1];
        if (prev != 0) {
            *(u32 *)(prev + 0x10) = (u32)self;
            self->field0C = prev;
        }
        list[1] = (u32)self;
    }

    self->vtable = (void *)0x00A0971C;
    Sub7F3F30(&self->field1C);
    {
        void *sub = OperatorNew(0x3A4);
        self->field4DC = sub ? Sub7D26D0(sub) : 0;
    }
    Sub405EF0(&self->field4E0);
    Sub405EF0(&self->field548);

    Sub7F3F30(scratch);

    self->field5B0 = 0;
    self->field5B4 = 0;
    self->field5B8 = 0;
    self->field5BC = 0;

    // Lookup descriptor at [ebp-0x94]; the guest zeroes these words only.
    lookup[7] = 0;             // [ebp-0x78]
    lookup[6] = 0;             // [ebp-0x74]
    lookup[0] = 0;             // [ebp-0x94]
    lookup[1] = 0;             // [ebp-0x90]
    lookup[2] = 0;             // [ebp-0x8C]
    *(u8 *)&lookup[4] = 0;     // [ebp-0x84]
    lookup[4] = 0;             // [ebp-0x80]
    lookup[5] = 0;             // [ebp-0x7C]

    if (Sub849420((void *)0x00A03DDC, lookup) != 0 &&
        Sub7F4120((void *)lookup[1]))
        Sub7F4C20(&self->field1C, (void *)lookup[1]);

    Sub8494D0(lookup);

    // ------------------------------------------------------------------
    // Selector and staging block.
    // ------------------------------------------------------------------
    selector = ((s32)argC > 3) ? 1 : 0;

    stage[0] = 0.0f;          // [ebp-0x2C]
    stage[1] = 0.0f;          // [ebp-0x28]
    stage[2] = 0.0f;          // [ebp-0x24]
    stage[5] = 0.0f;          // [ebp-0x14]
    stage[4] = 0.0f;          // [ebp-0x18]
    stage[3] = 0.0f;          // [ebp-0x1C]

    desc.first = 0;           // [ebp-0x68]
    desc.second = 0;          // [ebp-0x64]
    desc.tail = 0;            // [ebp-0x54]
    desc.f60 = 1.0f;
    desc.f5C = 0.0f;
    desc.f58 = 0.0f;
    desc.f50 = g_const992668;  // -1.0f
    *(u8 *)&desc.f4C = 1;

    value = selector ? arg20 : arg18;
    switch (value) {
    case 0:
    case 1:
    case 2: {
        // Entry table: [[0xEAEE78]+0x104] is the base, entry = base + id*0x124.
        u32 base = *(u32 *)(*(u32 *)0x00EAEE78 + 0x104);
        u8 *entry = (u8 *)(base + value * 0x124);
        stage[0] = *(float *)(entry + 0x00);
        stage[1] = *(float *)(entry + 0x04);
        stage[2] = *(float *)(entry + 0x08);
        stage[3] = *(float *)(entry + 0x0C);
        stage[4] = *(float *)(entry + 0x10);
        stage[5] = *(float *)(entry + 0x14);
        desc.first = &stage[0];
        desc.second = &stage[4];
        desc.tail = entry + 0x1C;
        desc.f50 = *(float *)(entry + 0x11C);
        *(u8 *)&desc.f4C = (*(u8 *)(entry + 0x120) != 0) ? 1 : 0;
        desc.f60 = *(float *)((u8 *)self + 0x1C4);
        desc.f5C = *(float *)((u8 *)self + 0x1F4);
        desc.f58 = *(float *)((u8 *)self + 0x1F8);
        break;
    }
    case 3:
    case 4:
    case 5: {
        // Float records: [[0xEAEE78]+0x10C] is the base, id*7 floats per record.
        u32 id = selector ? arg24 : arg1C;
        u32 base = *(u32 *)(*(u32 *)0x00EAEE78 + 0x10C);
        u8 *entry = (u8 *)(base + id * 7 * 4);
        stage[0] = *(float *)(entry + 0x00);
        stage[1] = *(float *)(entry + 0x04);
        stage[2] = *(float *)(entry + 0x08);
        stage[3] = *(float *)(entry + 0x0C);
        stage[4] = *(float *)(entry + 0x10);
        stage[5] = *(float *)(entry + 0x14);
        desc.first = &stage[0];
        desc.second = &stage[4];
        desc.tail = entry + 0x1C;
        desc.f60 = *(float *)((u8 *)self + 0x1D8);
        break;
    }
    }

    Sub7D2D80((u32)(selector ? arg24 : arg1C), (float **)&desc, value);

    Sub8494D0(&lookup);

    // ------------------------------------------------------------------
    // Constant block +0x4E4..+0x5AC (exact stores, PE-verified order).
    // ------------------------------------------------------------------
    field4E4 = FloatBits(1.0f);
    field4E8 = FloatBits(1.0f);
    field4EC = FloatBits(1.0f);
    field4F4 = FloatBits(1.0f);
    field4F0 = FloatBits(1.0f);
    field4F8 = FloatBits(1.0f);
    field4FC = FloatBits(1.0f);
    field500 = FloatBits(1.0f);
    field504 = FloatBits(1.0f);
    field508 = FloatBits(1.0f);
    field50C = FloatBits(1.0f);
    field510 = FloatBits(1.0f);
    field514 = FloatBits(g_constA17EF0);
    field518 = FloatBits(g_constA17EEC);
    field51C = FloatBits(g_constA178B0);
    field534f = g_constA17790;
    field538f = g_const946784;
    field524 = FloatBits(g_constA17EE8);
    field528 = FloatBits(g_constA17EE4);
    field53Cf = g_constA17EDC;
    field52C = FloatBits(g_constA17EE0);
    field530 = FloatBits(1.0f);
    field540f = g_constA17ED8;
    *(u16 *)&field544 = 0x101;
    field54C = FloatBits(g_const946784);
    field550 = FloatBits(g_const946784);
    field554 = FloatBits(g_const946784);
    field558 = FloatBits(1.0f);
    field55C = FloatBits(g_constA17ED4);
    field560 = FloatBits(g_constA17ED4);
    field564 = FloatBits(g_constA17ED4);
    field568 = FloatBits(1.0f);
    field56C = FloatBits(0.0f);
    field570 = FloatBits(0.0f);
    field574 = FloatBits(0.0f);
    field578 = FloatBits(1.0f);
    field57C = FloatBits(g_constA17B94);
    field580 = FloatBits(g_constA17ED0);
    field584 = FloatBits(1.0f);
    field59Cf = 0.0f;
    field5A0f = 0.0f;
    field58C = FloatBits(0.0f);
    field5A4f = 0.0f;
    field590 = FloatBits(0.0f);
    field594 = FloatBits(g_constA17ECC);
    field5A8f = g_constA17EC8;
    field598 = FloatBits(1.0f);
    *(u16 *)&field5AC = 1;

    // ------------------------------------------------------------------
    // Three update records appended to the [0xEAF4B4]+4 lists.
    // ------------------------------------------------------------------
    auto registerUpdate = [](u32 kind, u32 owner, u32 handler, u32 tail,
                             u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = owner;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    field5B0 = registerUpdate(9, (u32)self, 0x007F4AE0, 0, 0x480);
    field5B4 = registerUpdate(4, (u32)self, 0x007F4B00, 0, 0x200);
    field5B8 = registerUpdate(0x0D, (u32)self, 0x007F4B10, 1, 0x680);

    return self;
}
// ---------------------------------------------------------------------------
// 007D0380 - constructor of the clTaskBase-derived node with vtable
// 0x00A04BC4 (installed after the 0x00A101D0 base vtable); the object arrives
// at [ebp+8] and is returned in eax (ret 4), so @this is ebx.
//
// After the task-manager list insert the block at +0x1CC is constructed
// (0x7D02C0), a 0x14-element array of 0x2C-byte elements is built at +0x2E0
// (element ctor 0x7D0200, argument 0x625D90), and three update records
// (kinds 4, 9, 0x0D; handlers 0x7CFD40/0x7CFD60/0x7D1230) are appended to the
// [0xEAF4B4]+4 lists at +0x200/+0x480/+0x680 and kept at +0x1BC/+0x1C0/+0x1C4.
// The +0x1F4..+0x2D8 block is filled with constants (exact stores settled from
// the PE bytes). The loop over the 0x14 array elements (index 0x0E skipped)
// formats a per-slot name, resolves it in the [0xEC29D0] registry and fills
// each element from the +0x1F4/+0x200 tables. Finally a 0x228-byte pool node
// is allocated with the allocator-failure handler trio and its first
// sub-object is dispatched through vtable slot 0x5C into +0x654.
//
// The SEH prologue/epilogue (fs:[0], cookie 0xA57ABC) is runtime bookkeeping
// and is not reproduced; field roles stay neutral.
// ---------------------------------------------------------------------------
// @lift 007D0380
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 25
// @indirect 6
// @extra 0x0,0x4C,0x1CC (register/lea-only receivers),0x20C,0x264,0x268,0x26C,0x270,0x2CC,0x2D0,0x2D4,0x2D8 (float-only stores)
clTaskBase *clTaskBase::Init_A04BC4(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *list;

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    list = (u32 *)((u32 *)g_taskManager)[2];
    if (list[0] == 0)
        list[0] = (u32)self;
    if (list[1] != 0) {
        *(u32 *)(list[1] + 0x10) = (u32)self;
        self->field0C = list[1];
    }
    list[1] = (u32)self;

    self->vtable = (void *)0x00A04BC4;
    self->field30 = 0x0F;
    self->field2C = 0;
    *(u8 *)&self->field1C = 0;

    *(float *)&self->field4C = 0.0f;
    self->field38 = 0;
    self->field3C = 0x16;
    self->field40 = 0x1F;
    self->field44 = 0;
    self->field48 = 0;
    self->field50 = 0xFFFFFFFF;
    self->field1BC = 0;
    self->field1C0 = 0;
    self->field1C4 = 0;
    self->field1C8 = 0;

    Sub7D02C0(&self->field1CC);
    ArrayConstruct((u8 *)self + 0x2E0, 0x2C, 0x14,
                   (void (*)(void *))0x007D0200, (void *)0x00625D90);

    self->field650 = 0;
    self->field654 = 0;
    self->field658 = 0;
    self->field65C = 0;
    self->field660 = 0;
    self->field668 = 0;

    auto registerUpdate = [](u32 kind, u32 owner, u32 handler, u32 tail,
                             u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = owner;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    self->field1BC = registerUpdate(4, (u32)self, 0x007CFD40, 0, 0x200);
    self->field1C0 = registerUpdate(9, (u32)self, 0x007CFD60, 0, 0x480);
    self->field1C4 = registerUpdate(0x0D, (u32)self, 0x007D1230, 1, 0x680);
    self->field1C8 = g_slotOwner;

    Sub620770(0);

    // ------------------------------------------------------------------
    // Constant block +0x1F4..+0x2D8 (exact stores, PE-verified order).
    // ------------------------------------------------------------------
    field1F4 = g_entryTable0;
    field1F8 = g_entryTable1;
    field1FC = g_entryTable2;
    field200 = g_entryTable3;
    field204 = g_entryTable4;
    field208 = g_entryTable5;
    field20C = FloatBits(g_const992374);       // 60.0f
    field214 = FloatBits(g_constA17D08);
    field218 = FloatBits(g_constA17D08);
    field21C = FloatBits(g_constA17D08);
    field224 = FloatBits(1.0f);
    field220 = FloatBits(1.0f);
    field228 = FloatBits(1.0f);
    field22C = FloatBits(1.0f);
    field234 = FloatBits(1.0f);
    field230 = FloatBits(1.0f);
    field238 = FloatBits(1.0f);
    field23C = FloatBits(1.0f);
    field240 = FloatBits(1.0f);
    field244 = FloatBits(0.0f);
    field248 = FloatBits(g_const992668);
    field24C = FloatBits(g_const992668);
    field254 = FloatBits(g_constA17CF8);
    field258 = FloatBits(g_constA18458);
    field25C = FloatBits(g_constA17EE4);
    field264f = 0.0f;
    field260 = FloatBits(1.0f);
    field26Cf = 0.0f;
    field268f = 0.0f;
    field270f = 1.0f;
    field27C = FloatBits(g_constA17D08);
    field280 = FloatBits(g_constA17D08);
    field284 = FloatBits(g_constA17D08);
    field28C = FloatBits(1.0f);
    field288 = FloatBits(1.0f);
    field290 = FloatBits(1.0f);
    field294 = FloatBits(1.0f);
    field29C = FloatBits(1.0f);
    field298 = FloatBits(1.0f);
    field2A0 = FloatBits(1.0f);
    field2A4 = FloatBits(1.0f);
    field2A8 = FloatBits(1.0f);
    field2AC = FloatBits(0.0f);
    field2B0 = FloatBits(g_const992668);
    field2B4 = FloatBits(1.0f);
    field2CCf = 0.0f;
    field2D4f = 0.0f;
    field2BC = FloatBits(g_constA17CF8);
    field2D0f = 0.0f;
    field2D8f = 0.0f;
    field2C0 = FloatBits(g_constA18458);
    field2C4 = FloatBits(g_constA17EE4);
    field2C8 = FloatBits(1.0f);

    // ------------------------------------------------------------------
    // Name lookup for text 0xA04B0C (length 0x24) and attachment of the
    // found sub-object to +0x1CC.
    // ------------------------------------------------------------------
    auto resolveName = [](const char *text, u32 length, void *registry,
                          u32 *out) -> bool {
        GuestString name;      // 0x1C-byte SSO string built on the stack
        name.capacity14 = 0xF;
        name.size10 = 0;
        name.pad18 = 0;
        name.buffer00[0] = 0;
        StringAssign(&name, text, length);
        return Sub4601E0(0, registry, &name, out);
    };

    {
        u32 found = 0;      // [ebp-0x128]
        if (resolveName((const char *)0x00A04B0C, 0x24,
                                (void *)g_registryEC29D0, &found) &&
            Sub7D0330((void *)found))
            Sub7D0C10(&self->field1CC, (void *)found);
    }

    // ------------------------------------------------------------------
    // 0x14-element table at +0x2FC.
    // ------------------------------------------------------------------
    {
        u8 textBuf[0x104];   // [ebp-0x114]
        u32 index = 0;      // [ebp-0x128]
        u8 *record = (u8 *)self + 0x2FC;
        float stage[3];     // [ebp-0x134] {1.0, A17AAC, A18454}
        float out[3];       // [ebp-0x150] / [ebp-0x120]

        while (index < 0x14) {
            if (index != 0x0E) {
                stage[0] = 1.0f;
                stage[1] = g_constA17AAC;   // -1.2f
                stage[2] = g_constA18454;   // 6.5f

                Sub40F9C0(stage, out, &self->field1F4);
                *(float *)(record - 0x0C) = out[0];
                *(float *)(record - 0x08) = out[1];
                *(float *)(record - 0x04) = out[2];

                Sub40F9C0(stage, out, &self->field200);
                *(float *)(record) = out[0];
                *(float *)(record + 0x04) = out[1];
                *(float *)(record + 0x08) = out[2];
                *(float *)(record + 0x0C) = *(float *)&self->field20C;

                ((void (*)(u32, void *, void *, u32))g_formatSlot)(
                    0x104, textBuf, (void *)0x00A04AE0,
                    *(u32 *)(g_nameTable + index * 4));

                u32 found = 0;
                if (resolveName((const char *)textBuf,
                                        StrLen((const char *)textBuf),
                                        (void *)g_registryEC29D0, &found) &&
                    Sub7D0250((void *)found))
                    Sub7D0CA0(record - 0x1C);
            }
            ++index;
            record += 0x2C;
        }
    }

    // ------------------------------------------------------------------
    // 0x228-byte pool node.
    // ------------------------------------------------------------------
    ++g_objectCount;
    {
        u32 node = ((u32 (*)(u32))g_allocFn)(0x228);
        if (node == 0) {
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(void *, void *, u32, u32))g_insertFn)(
                (void *)0xEAB8A0, (void *)0xA10178, 0x228, g_objectCount);
            ((void (*)(u32, void *, void *, u32))g_registerFn)(
                0, (void *)0xEAB8A0, (void *)0xA10168, 0x51000);
        } else {
            ((u32 *)node)[0] = 0;
            ((u32 *)node)[1] = 0;
            ((u32 *)node)[2] = 0;
            ((u32 *)node)[3] = 0;
            *(u16 *)(node + 0x18) = 1;
            ((u32 *)node)[7] = 0;
        }

        // L_007D0B65
        self->field650 = node;
        Sub847AC0(0x009A0210, 0x00A04B9C, 0, 8, 0, 0);
        u32 owner = self->field650;
        u32 first = *(u32 *)owner;
        if (first == 0) {
            self->field654 = 0xFFFFFFFF;
        } else {
            u32 vtbl = *(u32 *)first;
            u32 (*slot)(void *) = *(u32 (**)(void *))(vtbl + 0x5C);
            self->field654 = slot((void *)0x00A03DA8);
        }
    }
    return self;
}
// ---------------------------------------------------------------------------
// 007CECD0 - constructor of the clTaskBase-derived node with vtable
// 0x00A04AA4 (installed after the 0x00A101D0 base vtable); the object arrives
// at [ebp+8] and is returned in eax (ret 4), so @this is ebx.
//
// The task-manager list insert is followed by the +0x1A4 block construction
// (0x7CE9B0), a 0x14-element array of 0x38-byte elements at +0x2C0 (element
// ctor 0x7CEA80, argument 0x625D90) and three update records (kinds 4, 9,
// 0x0D; handlers 0x7CFD40/0x7CFD60/0x7D1230) appended to the [0xEAF4B4]+4
// lists at +0x200/+0x480/+0x680 and kept in +0x194/+0x198/+0x19C. The dword
// range +0x50..+0x18C is filled with -1 and the [0xEAEEB0]+0x670 table is
// cleared (0x21 entries of 0x24 bytes, first byte only). The +0x1F4..+0x2B8
// block is filled with constants (exact stores settled from the PE bytes).
// A name built from 0xA049DC is resolved in the [0xEC29D0] registry and the
// found object attached to +0x1A4 (0x7CF5C0). The loop over the 0x14 elements
// (index 0x0E skipped) formats a per-slot name, resolves it and hands the
// element to 0x7CF660. Finally a 0x3DC-byte pool node is allocated with the
// allocator-failure handler trio and 0x7BC940 builds +0x724 from it.
//
// The SEH prologue/epilogue (fs:[0], cookie 0xA57ABC) is runtime bookkeeping
// and is not reproduced; field roles stay neutral.
// ---------------------------------------------------------------------------
// @lift 007CECD0
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 26
// @indirect 5
// @extra 0x0,0x48,0x50,0x1A4,0x2C0 (register/lea-only),0x1C0,0x1D0,0x1EC,0x244,0x248,0x24C,0x250,0x2AC,0x2B0,0x2B4,0x2B8 (float-only stores)
clTaskBase *clTaskBase::Init_A04AA4(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    {
        u32 *list = (u32 *)((u32 *)g_taskManager)[2];
        if (list[0] == 0)
            list[0] = (u32)self;
        if (list[1] != 0) {
            *(u32 *)(list[1] + 0x10) = (u32)self;
            self->field0C = list[1];
        }
        list[1] = (u32)self;
    }

    self->vtable = (void *)0x00A04AA4;
    self->field30 = 0x0F;
    self->field2C = 0;
    *(u8 *)&self->field1C = 0;

    *(float *)&self->field48 = 0.0f;
    self->field38 = 0;
    self->field3C = 0x16;
    self->field40 = 0x1F;
    self->field44 = 0;
    self->field4C = 0xFFFFFFFF;
    *(u16 *)&self->field190 = 1;
    self->field194 = 0;
    self->field198 = 0;
    self->field19C = 0;
    self->field1A0 = 0;

    Sub7CE9B0(&self->field1A4);
    ArrayConstruct((u8 *)self + 0x2C0, 0x38, 0x14,
                   (void (*)(void *))0x007CEA80, (void *)0x00625D90);

    self->field720 = 0;
    self->field724 = 0;
    self->field728 = 0;
    self->field72C = 0;
    self->field730 = 0;
    self->field738 = 0;

    auto registerUpdate = [](u32 kind, u32 owner, u32 handler, u32 tail,
                             u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = owner;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    self->field194 = registerUpdate(4, (u32)self, 0x007CFD40, 0, 0x200);
    self->field198 = registerUpdate(9, (u32)self, 0x007CFD60, 0, 0x480);
    self->field19C = registerUpdate(0x0D, (u32)self, 0x007D1230, 1, 0x680);

    // +0x50..+0x18C = -1
    for (u32 *p = &self->field50; p != (u32 *)&self->field190; ++p)
        *p = 0xFFFFFFFF;

    self->field1A0 = g_slotOwner;
    {
        u8 *entry = (u8 *)g_slotOwner + 0x670;
        u32 count = 0x21;
        do {
            *entry = 0;
            entry += 0x24;
        } while (--count);
    }

    self->field1B4 = g_slotTableA;
    self->field1B8 = g_slotTableB;
    self->field1BC = g_slotTableC;
    *(float *)&self->field1C0 = 0.0f;
    self->field1C4 = g_entryTableA0;
    self->field1C8 = g_entryTableA1;
    self->field1CC = g_entryTableA2;
    *(float *)&self->field1D0 = 0.0f;
    self->field1D4 = g_entryTableA3;
    self->field1D8 = g_entryTableA4;
    self->field1DC = g_entryTableA5;
    self->field1E0 = g_entryTableA6;
    self->field1E4 = g_entryTableA7;
    self->field1E8 = g_entryTableA8;
    *(float *)&self->field1EC = g_const992374;   // 60.0f

    // ------------------------------------------------------------------
    // Constant block +0x1F4..+0x2B8 (exact stores, PE-verified order).
    // ------------------------------------------------------------------
    field1F4 = FloatBits(g_constA17D08);
    field1F8 = FloatBits(g_constA17D08);
    field1FC = FloatBits(g_constA17D08);
    field204 = FloatBits(1.0f);
    field200 = FloatBits(1.0f);
    field208 = FloatBits(1.0f);
    field20C = FloatBits(1.0f);
    field214 = FloatBits(1.0f);
    field210 = FloatBits(1.0f);
    field218 = FloatBits(1.0f);
    field21C = FloatBits(1.0f);
    field220 = FloatBits(1.0f);
    field224 = FloatBits(0.0f);
    field228 = FloatBits(g_const992668);
    field22C = FloatBits(g_const992668);
    field234 = FloatBits(g_constA17CF8);
    field238 = FloatBits(g_constA18458);
    *(float *)&field244 = 0.0f;
    field23C = FloatBits(g_constA17EE4);
    *(float *)&field24C = 0.0f;
    field240 = FloatBits(1.0f);
    *(float *)&field248 = 0.0f;
    field250f = 1.0f;
    field25C = FloatBits(g_constA17D08);
    field260 = FloatBits(g_constA17D08);
    field264 = FloatBits(g_constA17D08);
    field26C = FloatBits(1.0f);
    field268 = FloatBits(1.0f);
    field270 = FloatBits(1.0f);
    field274 = FloatBits(1.0f);
    field278 = FloatBits(1.0f);
    field27C = FloatBits(1.0f);
    field280 = FloatBits(1.0f);
    field284 = FloatBits(1.0f);
    field288 = FloatBits(1.0f);
    field28C = FloatBits(0.0f);
    field290 = FloatBits(g_const992668);
    field294 = FloatBits(1.0f);
    field29C = FloatBits(g_constA17CF8);
    field2A0 = FloatBits(g_constA18458);
    field2A4 = FloatBits(g_constA17EE4);
    field2A8 = FloatBits(1.0f);
    *(float *)&field2AC = 0.0f;
    *(float *)&field2B4 = 0.0f;
    *(float *)&field2B0 = 0.0f;
    field2B8f = 0.0f;

    auto resolveName = [](const char *text, u32 length, void *registry,
                          u32 *out) -> bool {
        GuestString name;
        name.capacity14 = 0xF;
        name.size10 = 0;
        name.pad18 = 0;
        name.buffer00[0] = 0;
        StringAssign(&name, text, length);
        return Sub4601E0(0, registry, &name, out);
    };

    // Name 0xA049DC (length 0x24) resolved against the [0xEC29D0] registry.
    {
        u32 found = 0;
        if (resolveName((const char *)0x00A049DC, 0x24,
                        (void *)g_registryEC29D0, &found) &&
            Sub7CEA30((void *)found))
            Sub7CF5C0(&self->field1A4, (void *)found);
    }

    // ------------------------------------------------------------------
    // 0x14-element table at +0x2C0.
    // ------------------------------------------------------------------
    {
        u8 nameBuf[0x104];   // [ebp-0x118]
        u32 index = 0;      // [ebp-0x12C]
        u32 found = 0;     // [ebp-0x130]
        void *registry = (void *)g_registryEC29D0;   // [ebp-0x134]

        nameBuf[0] = 0;
        Memset(nameBuf + 1, 0, 0x103);

        for (u8 *element = (u8 *)self + 0x2C0; index < 0x14;
             ++index, element += 0x38) {
            if (index == 0x0E)
                continue;
            *(u32 *)(element + 0x10) = g_entryTableA3;
            *(u32 *)(element + 0x14) = g_entryTableA4;
            *(u32 *)(element + 0x18) = g_entryTableA5;
            *(u32 *)(element + 0x1C) = g_entryTableA6;
            *(u32 *)(element + 0x20) = g_entryTableA7;
            *(u32 *)(element + 0x24) = g_entryTableA8;
            *(float *)(element + 0x28) = g_const992374;   // 60.0f
            *(float *)(element + 0x2C) = 0.0f;
            *(float *)(element + 0x30) = 0.0f;
            *(float *)(element + 0x34) = 0.0f;

            // The 0x9434CC slot is the one used as the allocation-failure
            // handler elsewhere; here it formats (buffer, 0xA049B0, name).
            ((void (*)(void *, void *, u32))g_insertFn)(
                nameBuf, (void *)0x00A049B0,
                *(u32 *)(g_nameTableB + index * 4));

            if (resolveName((const char *)nameBuf,
                            StrLen((const char *)nameBuf), registry, &found) &&
                Sub7CEAE0((void *)found))
                Sub7CF660(element, (void *)found);
        }
    }

    // ------------------------------------------------------------------
    // 0x3DC-byte pool node.
    // ------------------------------------------------------------------
    ++g_objectCount;
    {
        u32 node = ((u32 (*)(u32))g_allocFn)(0x3DC);
        if (node == 0) {
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(u32, u32, u32, u32))g_insertFn)(
                0x00EAB8A0, 0x00A10178, 0x3DC, g_objectCount);
            ((void (*)(u32, u32, u32, u32))g_registerFn)(
                0, 0x00EAB8A0, 0x00A10168, 0x51000);
            self->field724 = 0;
        } else {
            self->field724 = Sub7BC940((void *)node, (void *)0x00A04A7C,
                                       (void *)0x00A04A70, 1);
        }
    }
    return self;
}
}
