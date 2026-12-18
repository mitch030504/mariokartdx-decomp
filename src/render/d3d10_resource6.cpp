// ---------------------------------------------------------------------------
// d3d10_resource6.cpp - d3d10-resource group (continuation pass
// cont-backend5-res): the effect-slot matrix update, the per-slot float
// update and the effect-parameter setup.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_resource5.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x00680390 - apply the scaled effect matrix to one slot
// ---------------------------------------------------------------------------
// 0x00680390 - guard: the +0x08 sub-object must exist; mode 2 is remapped to
// 0, any other non-zero mode returns. Then 0x6E5900 fills a 0x58-byte local
// from the +0x04 handle, the 0x30-byte table record at [0xEAEE9C]+0x138
// indexed by it supplies the +0x2C float, the ratio +0x578/+0x57C is
// computed, the scale matrix diag(ratio,ratio,ratio,1) is built and passed to
// the three interfaces of the sub-object (vtable +0xE8, +0xE8, +0x5C); the
// ratio is stored at interface00+0x148, the +0x18 byte is set, the +0x54
// slots of the first two interfaces run, and 0x847D70 is called.
// Original ABI: this in ECX, mode at [esp+4], target in EDX (ret 4).
// Note: the local record float scaled by (2.0 - ratio^3) at [ebp-0x94] is
// never read again (dead store kept as written). The first 0x4188E0 result is
// only used as the argument of the second call.
// @lift 00680390
// @this esi the effect slot (this arrives in ECX and is moved to ESI)
// @class EffectSlot
// @branches 10
// @indirect 5
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void UpdateEffectSlot(EffectSlot *slot, u32 mode, void *target)
{
    SlotSubObjects *sub = reinterpret_cast<SlotSubObjects *>(
        AsPointer(slot->object08));                  // +0x08
    if (sub == nullptr)
        return;
    if (mode == 2)
        mode = 0;
    else if (mode != 0)
        return;

    u8 sourceA4[0x58];                                // [ebp-0xA4]
    FillMatrixSource6E5900(reinterpret_cast<void *>(slot->field04),
                           sourceA4);                 // 0x006E5900
    EffectTable *table = reinterpret_cast<EffectTable *>(
        AsPointer(g_effectTableEAEE9C));              // 0x00EAEE9C
    f32 recordValue = table->records138[slot->field04].field2C; // +0x2C
    f32 ratio = slot->field578 / slot->field57C;      // +0x578/+0x57C

    f32 matrixA[16];                                  // [ebp-0x8C]
    BuildMatrix838180(sourceA4, matrixA);              // 0x00838180

    // fcompp (+0x57C vs +0x578): the cube block runs only when
    // +0x57C > +0x578 (then the ratio is below 1).
    if (slot->field57C > slot->field578) {
        f32 ratio3 = ratio * ratio * ratio;
        recordValue = (static_cast<f32>(g_doubleTwo) - ratio3) * recordValue;
    }

    // Scale matrix at [ebp-0x4C]: diag(ratio, ratio, ratio, 1).
    f32 matrixB[16];
    for (u32 i = 0; i < 16; ++i)
        matrixB[i] = 0.0f;
    matrixB[15] = 1.0f;
    matrixB[0] = ratio;
    matrixB[5] = ratio;
    matrixB[10] = ratio;
    u32 *composed = MatrixHelper4188E0(matrixB, target); // 0x004188E0
    u32 *result = MatrixHelper4188E0(composed, target);  // 0x004188E0
    for (u32 i = 0; i < 16; ++i)
        matrixA[i] = reinterpret_cast<f32 *>(result)[i];

    if (sub->interface00 != 0) {                     // +0x00
        *reinterpret_cast<f32 *>(static_cast<u8 *>(AsPointer(sub->interface00)) + 0x148) = ratio;
        if (sub->interface00 != 0) {
            void **vtable = *reinterpret_cast<void ***>(
                AsPointer(sub->interface00));
            typedef void (*Fn)(void *, const f32 *);
            reinterpret_cast<Fn>(vtable[0xE8 / 4])(
                AsPointer(sub->interface00), matrixA);
        }
    }
    if (sub->interface04 != 0) {                     // +0x04
        void **vtable = *reinterpret_cast<void ***>(
            AsPointer(sub->interface04));
        typedef void (*Fn)(void *, const f32 *);
        reinterpret_cast<Fn>(vtable[0xE8 / 4])(
            AsPointer(sub->interface04), matrixA);
    }
    if (sub->interface08 != 0) {                     // +0x08
        void **vtable = *reinterpret_cast<void ***>(
            AsPointer(sub->interface08));
        typedef void (*Fn)(void *, const f32 *);
        reinterpret_cast<Fn>(vtable[0x5C / 4])(
            AsPointer(sub->interface08), matrixA);
    }
    sub->field18 = 1;                               // +0x18
    if (sub->interface00 != 0) {
        void **vtable = *reinterpret_cast<void ***>(
            AsPointer(sub->interface00));
        typedef void (*Fn)(void *);
        reinterpret_cast<Fn>(vtable[0x54 / 4])(AsPointer(sub->interface00));
    }
    if (sub->interface04 != 0) {
        void **vtable = *reinterpret_cast<void ***>(
            AsPointer(sub->interface04));
        typedef void (*Fn)(void *);
        reinterpret_cast<Fn>(vtable[0x54 / 4])(AsPointer(sub->interface04));
    }
    Call847D70(sub);                                // 0x00847D70 (arg EAX, EDI=mode)
}
// ---------------------------------------------------------------------------
// 0x00410F20 - per-slot float update
// ---------------------------------------------------------------------------
// 0x00410F20 - first pass (exact): when the flags table pointer is non-null
// and the 0x1C-byte record vector at host+0x240 is non-empty, every record
// with +0x14 index <= 0x3F copies the table byte at [flags + index + 4] into
// record+0x18. Second pass: for each of the eight slot pointers at
// host+0x388 (non-null only), when +0x98 compares above zero (x87, 0x41 pair
// idiom) subtract value/60.0 from +0x98, rearrange +0x50 with a three-way
// x87 compare, store +0x98 back and call 0x410E40(slot, value).
// Original ABI: flags table in EDX, value at [esp+4] (ret 4).
// Note: the operand order of the x87 block is not fully established; the
// comments keep the flag tests exactly as the lift records them and the
// min/max choice is marked.
// @lift 00410F20
// @branches 11
// @indirect 0
void UpdateSlotFloats(f32 value, const u8 *flags)
{
    FloatSlotHost *host = reinterpret_cast<FloatSlotHost *>(
        AsPointer(g_pRenderObject3AC));             // 0x00EAD0BC
    if (flags != nullptr) {
        for (u8 *record = reinterpret_cast<u8 *>(AsPointer(host->begin240));
             record != reinterpret_cast<u8 *>(AsPointer(host->end244));
             record += 0x1C) {
            u32 index = *reinterpret_cast<u32 *>(record + 0x14);
            if (index <= 0x3F)
                *reinterpret_cast<u8 *>(record + 0x18) = flags[index + 4];
        }
    }

    GuestPtr *slots = reinterpret_cast<GuestPtr *>(
        AsPointer(host->array388));                  // +0x388
    for (u32 i = 0; i < 8; ++i) {
        FloatSlot *slot = reinterpret_cast<FloatSlot *>(AsPointer(slots[i]));
        if (slot == nullptr)
            continue;
        // fld +0x98; fcomp st(2); test ah,0x41; jne skip: the x87 stack at
        // this point holds the value and two zeros, so the compared source
        // is a zero (LIKELY: the guard is +0x98 > 0).
        if (!(slot->field98 > 0.0f))                 // +0x98 (operand LIKELY)
            continue;
        slot->field98 = slot->field98 - value / static_cast<f32>(g_doubleFps);
        // +0x50 three-way compare (fcomp/fucompp permutations): the exact
        // min/max rearrangement is not established; the flag tests are
        // 0x5 (C0|C2 parity) and 0x44.
        f32 rearranged = slot->field50;              // +0x50
        slot->field98 = rearranged;                  // the arranged value is stored back
        Call410E40(slot, value);                     // 0x00410E40
    }
}
// ---------------------------------------------------------------------------
// 0x0073FD80 - effect parameter setup
// ---------------------------------------------------------------------------
// 0x0073FD80 - when the caller's +0x18CD50 byte is set: run 0x410280 for the
// eight 0x68-byte records at [0xEAD0B0]+0xC, run the +0x30 slot of the
// +0x447C host, clear its +0x1061C, set root+0x5E61, create the texture and
// views (0x418CD0) on the +0x4478 host, clamp the cached +0x5EFC into
// [0.0, 3.0] (0x94677C) and store it into +0x111D0 of the +0x4468 host and
// into +0x107DC of +0x447C, copy the triple at [0xEAF4B8]+0x4C4 into
// +0x5E64..+0x5E6C, call 0x740420(caller), then 0x410F20 with the int
// conversion (0x8F1A20) of the float argument and the caller's
// +0x25AC/+0x25B0 data. When the byte is clear: run the +0x30 slot, clear
// +0x1061C, set +0x5E61 = 0 and run vtable +0x04 of the interface at
// [root+0x4478]+0x10620.
// Original ABI: caller at [esp+4], float at [esp+8] (ret 8).
// Note: both clamp selections are x87 min/max permutations; the first one is
// read as clamp(v, 0.0, 3.0), the second one's operand order is not
// established.
// @lift 0073FD80
// @branches 9
// @indirect 3
void SetupEffectParameters73FD80(EffectCaller *caller, f32 value)
{
    SceneRoot73FD *root = reinterpret_cast<SceneRoot73FD *>(
        AsPointer(g_pSceneRoot));                    // 0x00EAD0B0
    if (caller->field18CD50 != 0) {                   // +0x18CD50
        for (u32 i = 0; i < 8; ++i)
            Call410280(i);                           // 0x00410280
        EffectHost447C *hostC = reinterpret_cast<EffectHost447C *>(
            AsPointer(root->field447C));             // +0x447C
        void **vtableC = *reinterpret_cast<void ***>(hostC);
        typedef void (*Fn)(void *);
        reinterpret_cast<Fn>(vtableC[0x30 / 4])(hostC);
        hostC->field1061C = 0;                        // +0x1061C
        EffectHost4478 *host8 = reinterpret_cast<EffectHost4478 *>(
            AsPointer(root->field4478));             // +0x4478
        root->field5E61 = 1;                          // +0x5E61
        Call418CD0(host8);                           // 0x00418CD0 (this ECX)

        // Clamp the cached +0x5EFC: first selection clamp(v, 0.0, 3.0)
        // (LIKELY: the 3.0 upper bound is compared first, then the 0.0 left
        // by fldz).
        f32 cached = root->field5EFC;                 // +0x5EFC
        f32 first = cached > g_floatThree ? g_floatThree
                    : cached < 0.0f ? 0.0f : cached;
        // Second selection: compares the cached value against the first
        // selection and stores one of them (operand order not established).
        f32 second = cached < first ? cached : first;
        *reinterpret_cast<f32 *>(
            static_cast<u8 *>(AsPointer(root->field4468)) + 0x111D0) = first;
        *reinterpret_cast<f32 *>(
            static_cast<u8 *>(AsPointer(root->field447C)) + 0x107DC) = second;

        const u32 *triple = reinterpret_cast<const u32 *>(
            static_cast<u8 *>(AsPointer(g_pRendererB8)) + 0x4C4); // 0x00EAF4B8
        root->field5E64 = triple[0];                  // +0x5E64
        root->field5E68 = triple[1];                  // +0x5E68
        root->field5E6C = triple[2];                  // +0x5E6C
        Call740420(caller);                          // 0x00740420
        if (g_pRenderObject3AC == 0)                 // 0x00EAD0BC
            return;
        Call8F1A20();                                // 0x008F1A20 float->int
        s32 converted = static_cast<s32>(value);
        void *data = caller->field25AC != 0
                         ? static_cast<void *>(&caller->field25B0)
                         : nullptr;
        Call410F20(converted, data);                  // 0x00410F20 (arg in EDX)
        return;
    }
    EffectHost447C *hostC = reinterpret_cast<EffectHost447C *>(
        AsPointer(root->field447C));                 // +0x447C
    void **vtableC = *reinterpret_cast<void ***>(hostC);
    typedef void (*Fn)(void *);
    reinterpret_cast<Fn>(vtableC[0x30 / 4])(hostC);
    hostC->field1061C = 0;                            // +0x1061C
    void *iface = static_cast<u8 *>(AsPointer(root->field4478)) + 0x10620; // +0x4478/+0x10620
    root->field5E61 = 0;                              // +0x5E61
    void **vtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<Fn>(vtable[0x04 / 4])(iface);
}
// ---------------------------------------------------------------------------
// 0x0060FA30 - effect parameter setup (caller variant)
// ---------------------------------------------------------------------------
// 0x0060FA30 - the same body as 0x0073FD80 without the +0x18CD50 gate:
// 0x410280 for the eight 0x68-byte records, the +0x30 slot of the +0x447C
// host, clear +0x1061C, set root+0x5E61, 0x418CD0 on +0x4478, the clamp of
// +0x5EFC into [0.0, 3.0] stored at +0x111D0/+0x107DC, the triple copy from
// [0xEAF4B8]+0x4C4, 0x60F820(caller), and - when [0xEAD0BC] is set - 0x410F20
// with the int conversion of the float argument and the caller's
// +0xC7880/+0xC7884 index data.
// Original ABI: caller at [esp+4], float at [esp+8] (ret 8).
// Note: same x87 clamp permutation uncertainty as 0x0073FD80.
// @lift 0060FA30
// @branches 8
// @indirect 1
void SetupEffectParameters60FA30(EffectCaller60 *caller, f32 value)
{
    SceneRoot73FD *root = reinterpret_cast<SceneRoot73FD *>(
        AsPointer(g_pSceneRoot));                    // 0x00EAD0B0
    for (u32 i = 0; i < 8; ++i)
        Call410280(i);                               // 0x00410280
    EffectHost447C *hostC = reinterpret_cast<EffectHost447C *>(
        AsPointer(root->field447C));                 // +0x447C
    void **vtableC = *reinterpret_cast<void ***>(hostC);
    typedef void (*Fn)(void *);
    reinterpret_cast<Fn>(vtableC[0x30 / 4])(hostC);
    hostC->field1061C = 0;                            // +0x1061C
    EffectHost4478 *host8 = reinterpret_cast<EffectHost4478 *>(
        AsPointer(root->field4478));                 // +0x4478
    root->field5E61 = 1;                              // +0x5E61
    Call418CD0(host8);                               // 0x00418CD0 (this ECX)

    // Clamp the cached +0x5EFC: first selection clamp(v, 0.0, 3.0), second
    // selection's operand order not established (see 0x0073FD80).
    f32 cached = root->field5EFC;                     // +0x5EFC
    f32 first = cached > g_floatThree ? g_floatThree
                : cached < 0.0f ? 0.0f : cached;
    f32 second = cached < first ? cached : first;
    *reinterpret_cast<f32 *>(
        static_cast<u8 *>(AsPointer(root->field4468)) + 0x111D0) = first;
    *reinterpret_cast<f32 *>(
        static_cast<u8 *>(AsPointer(root->field447C)) + 0x107DC) = second;

    GuestPtr triplePtr = g_pRendererB8;               // 0x00EAF4B8
    const u32 *triple = reinterpret_cast<const u32 *>(
        static_cast<u8 *>(AsPointer(triplePtr)) + 0x4C4);
    root->field5E64 = triple[0];                      // +0x5E64
    root->field5E68 = triple[1];                      // +0x5E68
    root->field5E6C = triple[2];                      // +0x5E6C
    Call60F820(caller);                              // 0x0060F820
    if (g_pRenderObject3AC == 0)                     // 0x00EAD0BC
        return;
    void *data = caller->fieldC7880 != 0
                     ? static_cast<void *>(&caller->fieldC7884)
                     : nullptr;
    Call8F1A20();                                    // 0x008F1A20 float->int
    s32 converted = static_cast<s32>(value);
    Call410F20(converted, data);                      // 0x00410F20 (arg EDX)
}
}
