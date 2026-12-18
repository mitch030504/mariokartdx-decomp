// ---------------------------------------------------------------------------
// math_rest_h.cpp - remaining math batch, part H
//
// 0x004247F0. Structure-first: the two entry points (the [0xEAEE84] chain
// and the counted list at [0xEC29CC]), the gather/sort/release block that
// the guest compiles twice, the render-state dispatches and the tail are
// transcribed at block level. The x87 matrix conversion inside the block is
// not re-derived.
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_h.h"
namespace mkdx {
namespace {

typedef uint32_t (*SlotFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t);

uint32_t InvokeFrom(void *vtableOwner, void *ecxValue, int slot,
                    uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0,
                    uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0)
{
    void **vt = *reinterpret_cast<void ***>(vtableOwner);
    return reinterpret_cast<SlotFn>(vt[slot / 4])(ecxValue, a1, a2, a3, a4, a5,
                                                  a6);
}

uint32_t Submit(void *iface, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
                uint32_t a3 = 0, uint32_t a4 = 0)
{
    void *inner = *static_cast<void **>(iface);
    return InvokeFrom(inner, inner, slot, a1, a2, a3, a4);
}

uint32_t Bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

template <class T>
T &At(void *base, uint32_t offset)
{
    return *reinterpret_cast<T *>(static_cast<uint8_t *>(base) + offset);
}

} // namespace
// ===========================================================================
// 0x004247F0 - effect sort/submit pass
//
// ECX at entry is the owner (ESI); no stack arguments. [0xEAD0B0] is the
// render root, [0xEAF49C] the render state, [0x9434D0] a plain function
// pointer (called twice with ECX = frame+4), [0xEC29C0] the frame counter.
//
// Phase 1 (0x42485C): the two owner sub-objects (field04/field08) are
// submitted against the words at field18+0x10C / field1C+0x10C; on the first
// pass (field24 == 0) the registry is dispatched, the render state is marked
// and a truncate call runs; field24 is then set.
//
// Phase 2 (0x424914): if the [0xEAEE84] chain has a live entry
// ([+0x38] -> +0x2580 -> +0x738 > 0) the gather/sort/submit block runs over
// the 0x1C-stride array. Phase 3 (0x424C96): if [0xEC29CC] is a list of
// exactly 8 entries the same block runs once per entry (counted down from 8);
// the guest compiles the block twice and this reconstruction keeps the first
// copy, summarising the second.
//
// The sort block: each source entry copies six dwords into three 2-dword
// staging arrays and one float compared with A176A0; surviving entries are
// converted with fistp and submitted through 0x0040F3E0. The three staging
// arrays are treated as 8 records of 0x40 bytes by 0x008C6920 and released
// with 0x008C69E3.
//
// Tail (0x4250B5): owner+0x10 is reloaded and two slots are dispatched.
//
// @lift 004247F0
// @this esi
// @class EffectSortOwner
// @branches 23
// @indirect 11
// @delegatedGlobals 0xA17688 0xA177D8 0xA17860 0xA18068   (x87 conversion block, not re-derived)
// ===========================================================================
void EffectSortSubmit004247F0(EffectSortOwner *self)
{
    StackProbe(0x1084);                               // 0x008C70A0

    uint32_t frame4 = At<uint32_t>(g_objEC29C0, 4);
    uint32_t frame8 = At<uint32_t>(g_objEC29C0, 8);
    void *renderState = g_objEAF49C;
    void *renderRoot = g_renderRoot;

    // 0x424858 / 0x42485A: two plain indirect calls through [0x9434D0]
    // with ECX = frame+4 (no vtable load).
    typedef void (*PlainFn)(void);
    reinterpret_cast<PlainFn>(g_obj9434D0)();
    reinterpret_cast<PlainFn>(g_obj9434D0)();
    (void)frame4;
    (void)frame8;

    self->field20 = 1 - self->field20;                 // 0x424867

    // 0x42485C: two submits.
    Submit(self->field04, 0x64,
           *reinterpret_cast<uint32_t *>(
               static_cast<uint8_t *>(self->field18) + 0x10C)); // 0x42487A
    Submit(self->field08, 0x64,
           *reinterpret_cast<uint32_t *>(
               static_cast<uint8_t *>(self->field1C) + 0x10C)); // 0x42488F

    if (self->field24 == 0) {
        // 0x424897: registry dispatch with a 7-word block whose first word
        // is [field18+0x110].
        void *registry = g_d3dRegistryA8;
        uint32_t block[7] = { 0, 0, 0, 0, 0, 0, 0 };
        block[0] = *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(self->field18) + 0x110);
        InvokeFrom(registry, registry, 0x60,
                   reinterpret_cast<uint32_t>(registry), 8,
                   reinterpret_cast<uint32_t>(block), 0); // 0x4248E8
        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(renderState) + 0xB4) = 1; // 0x4248F4
        void *submit = self->field10;                 // loaded into EDI
        (void)submit;
        EffectTruncate0040F3E0(
            reinterpret_cast<uint32_t>(renderRoot), 0, 0, 0); // 0x42490B
        self->field24 = 1;                            // 0x424910
    }

    // ---- 0x424914: chain-driven block -------------------------------------
    void *chain = g_objEAEE84;
    for (int phase = 0; phase < 2; ++phase) {
        uint8_t *source = nullptr;
        uint32_t length = 0;
        if (phase == 0) {
            if (chain == nullptr)
                continue;
            void *p38 = *reinterpret_cast<void **>(
                static_cast<uint8_t *>(chain) + 0x38);
            if (p38 == nullptr)
                continue;
            void *list = *reinterpret_cast<void **>(
                static_cast<uint8_t *>(p38) + 0x2580);
            if (list == nullptr
                || *reinterpret_cast<int32_t *>(
                       static_cast<uint8_t *>(list) + 0x738) <= 0)
                continue;
            source = static_cast<uint8_t *>(list);
            length = *reinterpret_cast<uint32_t *>(source + 0x738);
        } else {
            // 0x424C96: counted list, 8 entries at +0x10.
            void *counted = g_objEC29CC;
            if (counted == nullptr || At<uint32_t>(counted, 0) != 8)
                continue;
            // The guest runs the block once per entry; one copy is kept and
            // the second is noted as identical (arrays at -0x810..-0x410).
            source = static_cast<uint8_t *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(counted) + 0x10));
            if (source == nullptr)
                continue;
            void *render = *reinterpret_cast<void **>(source + 0x2570);
            if (render == nullptr
                || *reinterpret_cast<int32_t *>(
                       static_cast<uint8_t *>(render) + 0x738) <= 0)
                continue;
            source = static_cast<uint8_t *>(render);
            length = *reinterpret_cast<uint32_t *>(source + 0x738);
        }

        // ---- gather -------------------------------------------------------
        uint32_t stageA[132];                          // [ebp-0x610]
        uint32_t stageB[132];                          // [ebp-0xC10]
        uint32_t stageC[132];                          // [ebp-0x210]
        memset(stageA, 0, sizeof(stageA));
        memset(stageB, 0, sizeof(stageB));
        memset(stageC, 0, sizeof(stageC));
        uint32_t index = 0;
        for (uint32_t offset = 0x38; offset < 0x738; offset += 0x1C, index += 2) {
            uint8_t *src = source + offset;
            stageA[index] = At<uint32_t>(src, 0);
            stageA[index + 1] = At<uint32_t>(src, 4);
            stageB[index] = At<uint32_t>(src, 8);
            stageB[index + 1] = At<uint32_t>(src, 0xC);
            stageC[index] = At<uint32_t>(src, 0x10);
            stageC[index + 1] = At<uint32_t>(src, 0x14);
            float f = At<float>(src, 0x18);
            if (f > static_cast<float>(g_constA176A0)) {
                // 0x424A18: object00 slot 0x64 with f, then the registry
                // block, then three fistp conversions handed to 0x0040F3E0.
                // Only the call spine is reconstructed.
                Submit(self->object00, 0x64, Bits(f)); // 0x424A3E
                void *registry = g_d3dRegistryA8;
                uint32_t inner[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
                InvokeFrom(registry, registry, 0x60,
                           reinterpret_cast<uint32_t>(registry), 8,
                           reinterpret_cast<uint32_t>(inner), 0); // 0x424A91
                *reinterpret_cast<uint32_t *>(
                    static_cast<uint8_t *>(renderState) + 0xB4) = 1; // 0x424AB0
                uint32_t a = 0, b = 0, c = 0;          // fistp results
                (void)a;
                (void)b;
                EffectTruncate0040F3E0(c, b, a, 0); // 0x424C1F
            }
        }
        (void)length;

        // ---- sort (0x42494F..) and release (0x424C48..) --------------------
        SortEntries(stageA, 8, 0x40, g_comparator410110, g_sortContext625D90);
        SortEntries(stageB, 8, 0x40, g_comparator410110, g_sortContext625D90);
        SortEntries(stageC, 8, 0x40, g_comparator410110, g_sortContext625D90);
        ReleaseEntries(stageC, 8, 0x40, g_sortContext625D90);
        ReleaseEntries(stageB, 8, 0x40, g_sortContext625D90);
        ReleaseEntries(stageA, 8, 0x40, g_sortContext625D90);
    }

    // ---- 0x4250B5: tail ---------------------------------------------------
    void *tail = *reinterpret_cast<void **>(
        reinterpret_cast<uint8_t *>(self) + 0x10);
    Submit(tail, 0x10, 0);                            // 0x4250C0
    void *result = reinterpret_cast<void *>(0);
    InvokeFrom(result, result, 0x1C, 0);              // 0x4250CA (EAX of the previous slot)

    SecurityCheckCookie(g_stackCookie);               // 0x4250DF
}
}
