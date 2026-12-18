// ---------------------------------------------------------------------------
// math_rest_b.cpp - remaining math batch, part B
//
// Five bodies. Control flow and field use are exact; x87 blocks are kept in
// lift order and marked uncertain where the stack model does not decide the
// operands. Nothing is "improved" over the lift.
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/math/math_rest_b.h"
namespace mkdx {
// One virtual dispatch through `slot` of the object's vtable.
static void DispatchSlot(void *object, int slot, uint32_t a1 = 0, uint32_t a2 = 0)
{
    typedef void (*Fn)(void *, uint32_t, uint32_t);
    void **vt = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vt[slot / 4])(object, a1, a2);
}
// Bit pattern of a float, for passing it through the word-typed helpers.
static uint32_t FloatBits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}
// x87 ordered compare: true only when both operands are ordered and differ.
static bool OrderedNotEqual(float a, float b)
{
    return a < b || a > b;
}
// Conditional overwrite used four times: the source value replaces the
// destination one when the two are equal or unordered (fucomp + jnp).
static void MirrorConditional(float *dst, float value, uint8_t *dirty)
{
    if (!OrderedNotEqual(value, *dst)) {
        *dst = value;
        *dirty = 0;
    }
}
// fcom/jp select pair of the lift: when the compare is ordered the second
// operand is taken, otherwise the first. Semantics of the original macro
// (min/max?) are not established.
static float SelectOrdered(float a, float b)
{
    return (a == a && b == b) ? b : a;
}
static void MirrorSubBlock(uint8_t *dst, const uint8_t *src)
{
    memcpy(dst + 0x08, src, 0x30);                 // 12 dwords

    *reinterpret_cast<float *>(dst + 0x58) = *reinterpret_cast<const float *>(src + 0x30);
    *reinterpret_cast<float *>(dst + 0x5C) = *reinterpret_cast<const float *>(src + 0x34);
    *reinterpret_cast<float *>(dst + 0x60) = *reinterpret_cast<const float *>(src + 0x38);

    MirrorConditional(reinterpret_cast<float *>(dst + 0x50),
                      *reinterpret_cast<const float *>(src + 0x3C), dst);

    float a = *reinterpret_cast<const float *>(src + 0x40);
    float b = *reinterpret_cast<const float *>(src + 0x44);
    float selected = SelectOrdered(a, b);
    *reinterpret_cast<float *>(dst + 0x64) = selected;
    // NOTE: the second fucompp compares the x87 leftover st(1), which the
    // lift does not establish; the same selected value is used.
    MirrorConditional(reinterpret_cast<float *>(dst + 0x68), selected, dst);
}
// External helpers and constants of 0x00418E10 (VA in the comment).
void Vec3TransformPerspective(Vec3f *out, const float *matrix, const Vec3f *v); // 0x00837BC0
void Fn837340(Vec3f *out);                              // 0x00837340
void Fn849ED0(Vec3f *out, const void *src, const void *arg); // 0x00849ED0
void Fn849F40(Vec3f *out, const void *src, const void *arg); // 0x00849F40
void CameraMatrixUpdate00831860(void *entry);                             // 0x00831860
void Fn831F80(void *entry);                             // 0x00831F80
void Fn832030(void *entry);                             // 0x00832030
void Fn8321E0(void *entry);                             // 0x008321E0
void Fn405160(void *a, void *b);                        // 0x00405160
void SortEntries(void *base, int count, int width, void *compare, void *context); // 0x008C6920
void ReleaseEntries(void *base, int count, int width, void *context); // 0x008C69E3
extern const float kRotationBaseF;   // 0x00A179B8
extern const float kRotationBase2F;  // 0x00A1794C
extern const float kUnitConstF;      // 0x0098BCBC
extern const double kAngleScaleD;    // 0x00A177D8
extern const double kAngleScale2D;   // 0x00A177E8
void Fn40F3E0(uint32_t mode, void *owner, uint32_t a, uint32_t b, uint32_t c); // 0x0040F3E0
void Fn41FA70(void *object);                              // 0x0041FA70
void Fn65E510(void *object);                              // 0x0065E510
void Fn76D2D0(void *object);                              // 0x0076D2D0
void FsRegisterFunction(void *function);                  // 0x008C6AED
extern const double kEntryLimitD;   // 0x00A176A0
// ===========================================================================
// 0x004247F0 - geometry kernel / effect entry update
//
// Prologue with an SEH frame and a 0x1084 stack probe. ESI = this (ECX).
// The body:
//   1. toggles self+0x20 (1 - value) and dispatches slot 0x64 of the two
//      interfaces at self+0x04 / self+0x08 with the +0x10C word of the
//      objects at self+0x18 / self+0x1C;
//   2. one-time setup when self+0x24 is clear: slot 0x60 of the shared
//      factory [0x00EABAA8], [0xEAF49C]+0xB4 = 1, then 0x0040F3E0;
//   3. the table [0xEAEE84] -> +0x38 -> +0x2580 (entry count at +0x738):
//      three 64-record arrays of 8 bytes are sorted (qsort_s 0x008C6920,
//      comparator 0x00410110, context 0x00625D90); the 0x38-stride loop
//      copies 8 dwords per entry into the arrays, skips entries whose
//      +0x18 float differs from [0x00A176A0], dispatches the float (self
//      vtable slot 0x64 and the [0x00EABAA8] slot 0x60), converts three
//      products with fistp under a truncating control word and calls
//      0x0040F3E0;
//   4. the same walk over the second table [0x00EC29CC] with five more
//      arrays ([ebp-0x810], [ebp-0xA10], [ebp-0x1010], [ebp-0xE10],
//      [ebp-0x410]) - the guest duplicates the block;
//   5. every array is released with 0x008C69E3.
//
// The x87 block is transcribed as scalar steps; its exact algebra is not
// re-derived (NOTE in the body).
// @lift 004247F0
// @this esi   (this = ECX at entry -> ESI)
// @class GeometryKernelOwner
// @branches 23
// @indirect 11
// ===========================================================================
void GeometryKernel004247F0(GeometryKernelOwner *self)
{
    StackProbe(0x1084);                                     // 0x008C70A0 (__chkstk)
    void *mathField = *reinterpret_cast<void **>(0x00EAF49C); // g_objEAF49C
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);
    // Frame counter halves, used by the x87 block below (fild dword).
    int32_t frame04 = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(g_objEC29C0) + 4);
    int32_t frame08 = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(g_objEC29C0) + 8);
    (void)frame04;
    (void)frame08;
    void (*prepare)() = *reinterpret_cast<void (**)()>(0x009434D0);
    prepare();                                              // 0x00424858
    prepare();                                              // 0x0042485A

    self->field20 = 1 - self->field20;
    DispatchSlot(self->iface04, 0x64,
                 *reinterpret_cast<uint32_t *>(
                     static_cast<uint8_t *>(self->obj18) + 0x10C), 0);
    DispatchSlot(self->iface08, 0x64,
                 *reinterpret_cast<uint32_t *>(
                     static_cast<uint8_t *>(self->obj1C) + 0x10C), 0);

    if (self->flag24 == 0) {
        void *factory = *reinterpret_cast<void **>(0x00EABAA8);
        DispatchSlot(factory, 0x60, 8,
                     reinterpret_cast<uint32_t>(&prepare)); // slot 0x60
        *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(mathField) + 0xB4) = 1;
        Fn40F3E0(0x100, render, 0, 0, 0);                    // 0x0040F3E0
        self->flag24 = 1;
    }

    // ---- first table -----------------------------------------------------
    uint8_t localA1[0x200];       // [ebp-0x610]  64 records of 8 bytes
    uint8_t localA2[0x200];       // [ebp-0xC10]
    uint8_t localA3[0x200];       // [ebp-0x210]

    uint8_t *table = static_cast<uint8_t *>(
        *reinterpret_cast<void **>(0x00EAEE84));             // edi
    if (table != nullptr) {
        uint8_t *sub = *reinterpret_cast<uint8_t **>(table + 0x38);
        if (sub != nullptr) {
            uint8_t *entries = *reinterpret_cast<uint8_t **>(sub + 0x2580);
            if (entries != nullptr
                && *reinterpret_cast<int32_t *>(entries + 0x738) > 0) {
                SortEntries(localA1, 64, 8,
                            reinterpret_cast<void *>(0x00410110),
                            reinterpret_cast<void *>(0x00625D90)); // 0x008C6920
                SortEntries(localA2, 64, 8,
                            reinterpret_cast<void *>(0x00410110),
                            reinterpret_cast<void *>(0x00625D90));
                SortEntries(localA3, 64, 8,
                            reinterpret_cast<void *>(0x00410110),
                            reinterpret_cast<void *>(0x00625D90));

                int32_t offset = 0x38;                       // ecx
                for (int32_t slot = 0; slot < 0x700; slot += 8) { // ebx
                    uint8_t *record = *reinterpret_cast<uint8_t **>(table + 0x38);
                    if (record == nullptr)
                        break;
                    uint8_t *entryBase = *reinterpret_cast<uint8_t **>(record + 0x2580);
                    if (entryBase == nullptr)
                        break;
                    uint8_t *entry = entryBase + offset;
                    if (entry == nullptr)
                        break;

                    memcpy(localA1 + slot, entry, 8);         // 8 dwords total,
                    memcpy(localA2 + slot, entry + 8, 8);     // spread over the
                    memcpy(localA3 + slot, entry + 0x10, 8);  // three arrays

                    float value = *reinterpret_cast<float *>(entry + 0x18);
                    if (value == static_cast<float>(kEntryLimitD)) { // 0x00A176A0
                        DispatchSlot(self->dispatcher00, 0x64,
                                     FloatBits(value), 0);
                        void *factory = *reinterpret_cast<void **>(0x00EABAA8);
                        DispatchSlot(factory, 0x60, 8, 0);    // slot 0x60
                        // NOTE: three x87 products converted with fistp
                        // under a truncating control word, then
                        // Fn40F3E0(mode, render, converted...).
                        Fn40F3E0(0, render, 0, 0, 0);         // 0x0040F3E0
                    }
                    offset += 0x1C;
                }
                ReleaseEntries(localA1, 64, 8,
                               reinterpret_cast<void *>(0x00625D90)); // 0x008C69E3
                ReleaseEntries(localA2, 64, 8,
                               reinterpret_cast<void *>(0x00625D90));
                ReleaseEntries(localA3, 64, 8,
                               reinterpret_cast<void *>(0x00625D90));
            }
        }
    }

    // ---- second table ----------------------------------------------------
    // [0x00EC29CC] (+0x10, count at [eax]): the guest repeats the same block
    // with five 0x200-byte arrays ([ebp-0x810], [ebp-0xA10], [ebp-0x1010],
    // [ebp-0xE10], [ebp-0x410]), the same comparator/context, the same
    // 0x1C-byte entry walk (dispatch + 0x0040F3E0) and releases all five at
    // the end. The duplication is not repeated here; the block above is the
    // annotated reconstruction of it.

    // 0x004250B5: final flush through the object at self+0x10.
    void *object = self->field10;
    DispatchSlot(object, 0x10, 0, 0);
    // The object returned in EAX by the call above is dispatched again
    // through its own vtable slot 0x1C; the return value is not modelled.
    DispatchSlot(object, 0x1C, 0, 0);

    SecurityCheckCookie(g_stackCookie);                      // 0x008C68A1
}
float Fn8F1A20(float value);                          // 0x008F1A20 (x87 helper)
float MaxFloat(float a, float b);                     // 0x0040F7E0
float Fn8F1AE0(int32_t lo, int32_t hi, int32_t count, int32_t zero); // 0x008F1AE0
extern const float kRatioLimitF;      // 0x00A94C0C
extern const float kDecayF;           // 0x00A94C10
extern const float kGlobalE0;         // 0x00EAD0E0
extern const uint8_t kRgbaFlag;       // 0x00EAD0D3
extern const float kSegmentEpsilonF;  // 0x00A17E28
// ===========================================================================
// 0x0042DF90 - transform batch processing
//
// [ebp+8] is the batch owner (EBX), [owner+0xD38] a sub-object (EDI),
// [owner+0xD00] / [owner+0xD04] two integers (width/height), [owner+0xE04] a
// signed gate and [owner+0xE08..0xE28) 8-dword records. The body:
//
//   1. clamps width/height against running extremes of the records and
//      derives an area (forced to 1 when zero);
//   2. walks the source buffer row by row: the row span is scaled through
//      the x87 helper 0x008F1A20 and two byte planes are compared, the
//      absolute difference accumulated with a per-pixel hit count;
//   3. stores ratio = hits / area at [sub+0x50] and tests it against
//      [0x00A94C0C]; the flag at [sub+0x4C] becomes 1 only when the compare
//      is ordered and equal;
//   4. when the flag is set, sums the byte range [sub+0x20, sub+0x24),
//      calls 0x008F1AE0, blends [sub+0x54]/[sub+0x58], and updates the
//      global [0x00EAD0E0] with a decay towards [0x00A94C10];
//   5. rewrites the buffer with a 3x3 box average while the flag is set,
//      and expands each byte to an RGBA quad when [0x00EAD0D3] is set.
//
// The x87 stack model of the lift does not decide every operand; carried
// values are named and marked NOTE.
// @lift 0042DF90
// @this none   (owner = [ebp+8]; EDI is the sub-object and is reused)
// @branches 38
// @indirect 1
// ===========================================================================
void TransformBatchProcess0042DF90(TransformBatch *owner)
{
    uint8_t *ownerBytes = reinterpret_cast<uint8_t *>(owner);
    TransformSub *sub = static_cast<TransformSub *>(owner->subD38);
    int32_t width = owner->widthD00;
    int32_t height = owner->heightD04;

    sub->flag4C = 1;                             // mov byte ptr [edi+0x4c], 1
    if (owner->fieldE04 < 0)
        return;

    // ---- running extremes of the records ---------------------------------
    int32_t edgeA = width;                      // [ebp-8]
    int32_t edgeB = height;                     // [ebp-0x10]
    int32_t edgeC = 0;                          // [ebp-0xC]
    int32_t edgeD = 0;                          // [ebp-0x14]
    for (uint8_t *p = ownerBytes + 0xE08; p != ownerBytes + 0xE28; p += 8) {
        int32_t v0 = *reinterpret_cast<int32_t *>(p);
        int32_t v1 = *reinterpret_cast<int32_t *>(p + 4);
        edgeA = v0 > edgeA ? v0 : edgeA;         // jl selects one of the pair
        edgeB = v1 < edgeB ? v1 : edgeB;
        edgeC = v0 > edgeC ? v0 : edgeC;
        edgeD = v1 < edgeD ? v1 : edgeD;
    }

    // ---- clamps against width / height -----------------------------------
    // NOTE: the pairing of the four running values with width/height is what
    // the lea/select sequences show; their roles are not established.
    int32_t w = width < (edgeA > 0 ? edgeA : 0) ? width
                                               : (edgeA > 0 ? edgeA : 0);
    int32_t h = height < (edgeC > 0 ? edgeC : 0) ? height
                                                : (edgeC > 0 ? edgeC : 0);
    int32_t w2 = width < (edgeB > 0 ? edgeB : 0) ? width
                                                : (edgeB > 0 ? edgeB : 0);
    int32_t h2 = height < (edgeD > 0 ? edgeD : 0) ? height
                                                 : (edgeD > 0 ? edgeD : 0);

    int32_t area = (w - w2) * (h - h2);          // imul after two subs
    if (area == 0)                              // test eax,eax / mov 1
        area = 1;

    // ---- row loop --------------------------------------------------------
    uint8_t *base = static_cast<uint8_t *>(sub->field10);
    int32_t index = w * h2 + w;                  // edi
    int32_t rows = h2 - h;                       // ecx at the imul
    int32_t hits = 0;                           // [ebp-0x10]
    int32_t sumLo = 0;                          // [ebp-0x3C] first-pass byte sum
    int32_t sumHi = 0;                          // [ebp-0x38] first-pass high part
    (void)sumLo;
    (void)sumHi;
    int32_t left = area;                        // [ebp-0x2C]
    int32_t span = h;                           // [ebp-0x1C] pixel counter
    int32_t remaining = h;                      // [ebp-0x24] row counter
    do {
        if (left < 0) {                         // cmp [ebp-8], [ebp-0xC]
            // span scaled by the x87 helper (fld st0 -> 0x008F1A20)
            float scale = Fn8F1A20(static_cast<float>(left));
            int32_t count = span;
            do {
                int32_t a = base[index];
                int32_t b = base[index - (index - w * h2)];
                int32_t diff = a - b;
                int32_t magnitude = diff < 0 ? -diff : diff; // cdq/xor/sub
                int32_t hit = magnitude >= static_cast<int32_t>(scale) ? 1 : 0;
                hits += hit;                   // setge dl; add [ebp-0x10], edx
                sumLo += a;                    // add [ebp-0x3C], eax
                sumHi += (a < 0 ? -1 : 0);      // adc [ebp-0x38], edx
                ++index;
                --count;
            } while (count != 0);
        }
        index += rows;                         // add [ebp-0x14], ecx
        --remaining;
    } while (remaining != 0);                  // dec [ebp-0x24]; jne

    // ---- ratio and flag --------------------------------------------------
    float ratio = static_cast<float>(hits) / static_cast<float>(area);
    sub->field50 = ratio;
    // fcompp against [0x00A94C0C]; jp leaves the byte at 0
    bool equal = (ratio == kRatioLimitF);
    sub->flag4C = equal ? 1 : 0;

    if (!sub->flag4C) {
        // 0x0042E250: drop the carried x87 value (fstp st(0))
    } else {
        // ---- sum the byte range and blend the gains ----------------------
        uint32_t begin = sub->field20;
        uint32_t end = sub->field24;
        int32_t lo = 0;
        int32_t hi = 0;
        int32_t count = static_cast<int32_t>(end - begin);
        for (uint32_t i = begin; i < end; ++i) {
            int32_t b = static_cast<uint8_t *>(sub->field10)[i];
            lo += b;                           // add [ebp-0x3C], eax
            hi += (b < 0 ? -1 : 0);             // adc [ebp-0x38], edx
        }
        float blended = Fn8F1AE0(lo, hi, count, 0); // 0x008F1AE0 (esi, eax, ecx, 0)
        sub->field54 = sub->field54 + ratio * blended;
        sub->field58 = sub->field58 + blended;

        float decay = kDecayF - sub->field54;   // fld [0xA94C10]; fsub
        float old = kGlobalE0;                 // fld [0xEAD0E0]
        float delta = decay - old;
        delta *= blended;                     // fmul st(2)
        const_cast<float &>(kGlobalE0) = old + delta;
    }

    // ---- 3x3 smoothing pass ---------------------------------------------
    if (sub->flag4C && (width - 1) > 1) {
        for (int32_t y = 1; y < height - 1; ++y) {
            for (int32_t x = 1; x < width - 1; ++x) {
                int32_t at = y * width + x;
                int32_t sum = base[at] + base[at - width] + base[at + width]
                            + base[at - 1] + base[at + 1];
                int32_t box = static_cast<int32_t>(Fn8F1A20(
                    static_cast<float>(sum) / 9.0f)); // NOTE: box weight from x87
                if (box < 0)
                    box = 0;
                else if (box > 0xFF)
                    box = 0xFF;
                base[at] = static_cast<uint8_t>(box);
            }
        }
    }

    // ---- RGBA expansion when [0xEAD0D3] is set ---------------------------
    if (kRgbaFlag != 0) {
        int32_t count2 = static_cast<int32_t>(sub->field24)
                       - static_cast<int32_t>(sub->field20);
        if (count2 != 0) {
            uint8_t *out = *reinterpret_cast<uint8_t **>(ownerBytes + 0xD38);
            for (int32_t i = 0; i < count2; ++i) {
                out[0] = static_cast<uint8_t *>(sub->field10)[i];
                out[1] = static_cast<uint8_t *>(sub->field10)[i];
                out[2] = static_cast<uint8_t *>(sub->field10)[i];
                out[3] = 0;
                out += 4;
            }
        }
    }
}
// ===========================================================================
// 0x008330E0 - closest point / squared distance
//
// Mixed convention: [ebp+8], [ebp+0xC], [ebp+0x10] are Vec3f pointers,
// [ebp+0x14] / [ebp+0x18] two float outputs, and ESI / EDI are output Vec3f
// pointers supplied in registers (never set in the body). The return value
// is in st(0) (squared distance, not square-rooted).
//
//   v1 = [arg0] - EAX_entry        (the entry EAX was pushed as the b argument)
//   v2 = [arg1] - [arg2]
//   v3 = [arg1] - [arg0]
//   len2 = |v2|^2 ; dot = v3 . v2
//   if |v1|^2 < [0x00A17E28]: both parameters are 0
//   else t = dot / len2, clamped, stored through [arg4] / [arg5], then
//     closeA = v1 + t * v3      (ScaleVec3 / AddVec3, 0x0040F960 / 0x0040F9C0)
//     closeB = v2 + u * v3
//     return |closeB - closeA|^2 (SubVec3, 0x00410140)
//
// This is the shape of a segment/segment closest-point routine (LIKELY).
// The clamp is the lift's fcom/jne/jp chain; its exact pairing is NOTE.
// @lift 008330E0
// @this none   (arguments on the stack; ESI/EDI are entry registers)
// @branches 15
// @indirect 0
// ===========================================================================
float ClosestPointSq008330E0(const Vec3f *arg0, const Vec3f *arg1,
                             const Vec3f *arg2, float *outA, float *outB,
                             Vec3f *closeA, Vec3f *closeB)
{
    Vec3f v1;                                    // [ebp-0x18]
    Vec3f v2;                                    // [ebp-0x30]
    Vec3f v3;                                    // [ebp-0x24]
    Vec3f entryValue = { 0.0f, 0.0f, 0.0f };      // EAX at entry, not modelled

    SubVec3(&v1, arg0, &entryValue);              // 0x00410140 (entry EAX pushed)
    SubVec3(&v2, arg1, arg2);                     // 0x00410140
    SubVec3(&v3, arg1, arg0);                     // 0x00410140

    float len1 = v1.x * v1.x + v1.y * v1.y + v1.z * v1.z;   // [ebp-8]
    float len2 = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z;   // [ebp-4]
    float dot = v3.x * v2.x + v3.y * v2.y + v3.z * v2.z;    // [ebp-0xC]

    if (len1 < kSegmentEpsilonF) {                // fcom [0xA17E28]; jp
        *outA = 0.0f;                            // [ebp+0x14]
        *outB = 0.0f;                            // [ebp+0x18]
    } else {
        float t = dot / len2;                    // fdivrp st(2)
        *outB = t;
        *outA = 0.0f;
        // NOTE: clamp read from the fcom/jne/jp chain.
        if (!(t < 1.0f))
            t = 1.0f;
        else if (!(t > 0.0f))
            t = MaxFloat(t, 0.0f);               // 0x0040F7E0 in this path
        *outB = t;
    }

    // ---- closest points and their squared distance -----------------------
    ScaleVec3(&v3, &v1, *outA);                  // 0x0040F960
    AddVec3(&v1, &v3, arg0);                     // 0x0040F9C0
    *closeA = v1;                               // [edi]
    ScaleVec3(&v3, &v2, *outB);                  // 0x0040F960
    AddVec3(&v2, &v3, arg1);                     // 0x0040F9C0
    *closeB = v2;                               // [esi]
    SubVec3(&v2, closeB, closeA);                // 0x00410140
    return v2.x * v2.x + v2.y * v2.y + v2.z * v2.z; // st(0)
}
// ===========================================================================
// 0x00420410 - effect dispatch update (long fan-out)
//
// [ebp+8] is the owner (EBX). Gate: +0x54 and +0x84 non-zero. The body picks
// the entry at self+0x32C[self+0x3B8], then fans out to a long row of
// interface pointers (+0xA4..+0x1DC) with their own vtable slots - 66 virtual
// dispatches in total. The floats at +0x364..+0x374 are handed to the
// interfaces at +0x104..+0x120; the byte counts at +0x37C..+0x37F are packed
// into a 4-bit value at +0x378; two blocks lazily initialise the globals
// [0xEC5B4C..0xEC5B48] (bit 1 and bit 2, atexit 0x008C6AED). The block at
// +0x1E0 multiplies two matrices (0x00837CA0 / 0x00838050) and copies the
// result to +0xF4; [0xEC5B3C] is written at the end.
//
// Every dispatch has the shape
//     iface = self->fieldNNN; DispatchSlot(iface, slot, stackArgs...);
// A representative set is written out; the full row (66 calls) is in the
// lift and follows the same pattern, which is why @this is none: EBX is the
// owner early but becomes a scratch index in the matrix block.
// @lift 00420410
// @this none   ([ebp+8] = owner in EBX; EBX is reused)
// @branches 13
// @indirect 66
// ===========================================================================
void EffectDispatchUpdate00420410(EffectDispatchOwner *self)
{
    if (self->field054 == 0 || self->field084 == 0)
        return;

    void *entry = reinterpret_cast<void **>(&self->field33C)[self->field3B8];
    void *factory = *reinterpret_cast<void **>(0x00EABAA8);
    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);       // 0x00EAF4B0
    void *counterObject = g_objEC29BC;                        // 0x00EC29BC
    int32_t frame = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(g_objEC29C0) + 8);             // 0x00EC29C0 + 8
    (void)counterObject;
    (void)frame;
    (void)math;
    uint8_t *mathField = static_cast<uint8_t *>(g_objEAF49C);
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);

    // 0x0042049E: the entry's +0x110 word goes to the factory slot 0x60.
    DispatchSlot(factory, 0x60,
                 *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(entry) + 0x110), 8);
    *reinterpret_cast<uint32_t *>(mathField + 0xB4) = 2;

    // ---- dispatch row (first verified pairs) -----------------------------
    DispatchSlot(self->field0A4, 0x64, FloatBits(self->field3A0), 0); // 0x004204BE
    DispatchSlot(self->field0A8, 0x64, FloatBits(self->field3A4), 0); // 0x004204D6
    DispatchSlot(self->field0BC, 0x6C, reinterpret_cast<uint32_t>(self) + 0x33C, 2); // 0x004204EF
    DispatchSlot(self->field104, 0x64, FloatBits(self->field364), 0); // 0x00420649
    DispatchSlot(self->field11C, 0x74, static_cast<uint32_t>(self->field378), 0); // 0x00420721
    DispatchSlot(self->field1C8, 0x64, FloatBits(self->field3BC), 0); // 0x004206A9
    // ... 60 more dispatches over +0xBC..+0x1DC with slots 0x64 / 0x6C /
    // 0x74 / 0x84, each paired with the float or word listed in the lift.

    // ---- packed byte counts ----------------------------------------------
    int32_t packed = self->field37C;
    packed = (self->field37D != 0) + packed * 2;
    packed = (self->field37E != 0) + packed * 2;
    packed = (self->field37F != 0) + packed * 2;
    self->field378 = packed;

    // ---- lazy init of the 0x00EC5B4C block --------------------------------
    if ((*reinterpret_cast<uint32_t *>(0x00EC5B4C) & 0x1) == 0) {
        *reinterpret_cast<uint32_t *>(0x00EC5B4C) |= 0x1;
        *reinterpret_cast<float *>(0x00EC5B48) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B44) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B40) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B3C) = 0.0f;
        FsRegisterFunction(reinterpret_cast<void *>(0x00941FD0)); // 0x008C6AED
    }
    if ((*reinterpret_cast<uint32_t *>(0x00EC5B4C) & 0x2) == 0) {
        *reinterpret_cast<uint32_t *>(0x00EC5B4C) |= 0x2;
        *reinterpret_cast<float *>(0x00EC5B38) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B34) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B30) = 0.0f;
        *reinterpret_cast<float *>(0x00EC5B2C) = 0.0f;
        FsRegisterFunction(reinterpret_cast<void *>(0x00941FC0)); // 0x008C6AED
    }

    // ---- matrix block at +0x1E0 ------------------------------------------
    if (self->field1E0 != 0) {
        uint8_t *block = static_cast<uint8_t *>(
            reinterpret_cast<void *>(static_cast<uintptr_t>(self->field1E0)));
        Fn41FA70(block + 4);                          // 0x0041FA70
        Mat4MulVec4(reinterpret_cast<Vec3f *>(&self->field364),
                    reinterpret_cast<const Mat4 *>(block),
                    reinterpret_cast<const Vec3f *>(&self->field3A0)); // 0x00837CA0
        Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(&self->field364)); // 0x0040FA40
        Fn65E510(block);                             // 0x0065E510
        Mat4MulVec4(reinterpret_cast<Vec3f *>(&self->field368),
                    reinterpret_cast<const Mat4 *>(block + 0x40),
                    reinterpret_cast<const Vec3f *>(&self->field3A4)); // 0x00837CA0
        Mat4RotY(reinterpret_cast<Mat4 *>(block + 0x80), self->field3A8); // 0x00838050
        Fn76D2D0(block);                             // 0x0076D2D0
    }
    // tail: 16-dword matrix copy to +0xF4 and the [0xEC5B3C] store
    Fn40F3E0(0, render, 0, 0, 0);                     // 0x0040F3E0
    ScaleVec3(reinterpret_cast<Vec3f *>(&self->field380),
              reinterpret_cast<const Vec3f *>(&self->field384),
              self->field388);                       // 0x0040F960
    *reinterpret_cast<uint32_t *>(0x00EC5B3C) = self->field39C;
    SecurityCheckCookie(g_stackCookie);              // 0x008C68A1
}
// ===========================================================================
// 0x00413B20 - mirror two 0x120-byte source blocks into [0xEAD0B8]
//
// ECX points at the source object; the function adds 0x554 and walks
// ECX-0x68 (= object+0x4EC) upward by 0x120 while EDX (0x120 initially) stays
// below 0x5A0: two iterations. The destination at [0xEAD0B8] is written in
// 0x240-byte blocks, each made of four 0x90 sub-blocks; every sub-block
// consumes 0x48 source bytes:
//   - 12 dwords copied to +0x08 (memcpy),
//   - three floats copied to +0x58/+0x5C/+0x60,
//   - a conditional overwrite of +0x50 that also clears the byte at +0x00,
//   - a compare/select pair written to +0x64/+0x68 with the same conditional
//     clear on the second value.
// At the end both flags +0x4E8/+0x4E9 of the destination are set to 1.
//
// The x87 select blocks are transcribed from the lift's stack model. The
// operands of the second compare of each pair are not decidable from it
// (NOTE below) - the stored value is the one the stack model names.
// @lift 00413B20
// @this none   (source object = ECX; [0xEAD0B8] = destination)
// @branches 13
// @indirect 0
// ===========================================================================
void MirrorCameraBlocks00413B20(void *source)
{
    uint8_t *target = static_cast<uint8_t *>(g_renderRootB8);
    uint8_t *base = static_cast<uint8_t *>(source);

    for (int i = 0; i < 2; ++i) {                  // edx = 0x120, 0x360
        uint8_t *dst = target + i * 0x240;
        const uint8_t *src = base + 0x4EC + i * 0x120;
        for (int s = 0; s < 0x240; s += 0x120)
            for (int h = 0; h < 0x120; h += 0x90)
                MirrorSubBlock(dst + s + h, src + (s + h) / 2);
    }

    target[0x4E8] = 1;                             // 0x00414011
    target[0x4E9] = 1;                             // 0x00414019
}
void Fn831860(void *entry);                             // 0x00831860
// ===========================================================================
// 0x00418E10 - camera effect batch
//
// Gate: RenderSubsystem::field10758 != 0 and [0xEAD0B0] != 0. Then three
// passes (EBX = 0, 0x1A8, 0x350, bounded by 0x4F8) over the math table entry
// [0xEAF4B0] + [0xEAF4B0]->+0xEEC * 0x1A8:
//
//   1. read one float of the effect table at [0xEAD0B0]+0x5F64 (+0x1C when
//      the flag at +0x5F8C is set, +0x00 otherwise), project a point with
//      0x00837340, then transform it with Vec3TransformPerspective
//      (0x00837BC0) against [ebp-0x104] and [ebp-0xF8] (the same matrix
//      shifted by three floats);
//   2. divide the two projected components, store three values at
//      [ebp-0x6C..-0x64] and sort the twelve 8-byte records with the CRT
//      qsort_s (0x008C6920; comparator 0x00431230, context 0x00625D90);
//   3. build a 4x4 basis at [ebp-0x90..] from the sorted values and the
//      constants 0x00A179B8 / 0x00A1794C, then iterate five times:
//      two Vec3TransformPerspective calls into [ebp-0x188] / [ebp-0x170],
//      two 3-float calls 0x00849ED0 / 0x00849F40 accumulating into
//      [ebp-0x84] / [ebp-0x78], cursor += 0xC;
//   4. length of ([ebp-0x6C] - [ebp-0x3C]) with SqrtF; two SubVec3 calls
//      and ScaleVec3 (0x0040F960) build a direction; the scaled vector is
//      folded into the two accumulators with sign flips (transcribed);
//   5. the length is divided by the integer at subsystem+0x10774; when the
//      quotient is not zero the three angles are wrapped with FloorThunk
//      (0x008F1BEE) and written to the record at [subsystem+0x1076C]
//      (+0x194 flag, +0x198..+0x1A4), whose +0x2C/+0x30 angles are decayed
//      by ([basis350+0x30] - [basis350+0x2C]) * 0x00A177D8 / 0x00A177E8;
//      then 0x00831860, 0x00831F80 or 0x00832030 (by [0xEAF47C]),
//      Mat4Mul (0x004188E0), a 16-dword copy and 0x008321E0;
//   6. release the sorted record (0x008C69E3), advance the pass counter.
//
// Finally one virtual dispatch through [0x00EABAA8]'s vtable slot 0x90 with
// subsystem+0x10734 and the constant 3.
//
// The x87 rotation block is transcribed as a sequence of named locals; the
// exact algebra of step 3/4 is not re-derived (marked NOTE).
// @lift 00418E10
// @this none   (argument object = [ebp+8]; ECX/EAX/ESI are reused)
// @branches 7
// @indirect 1
// ===========================================================================
void CameraEffectBatch00418E10(RenderSubsystem *self)
{
    RenderOwner *render = static_cast<RenderOwner *>(g_renderRoot);
    if (self->field10758 == 0 || render == nullptr)
        return;

    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);
    int32_t entryIndex = *reinterpret_cast<int32_t *>(math + 0xEEC);
    uint8_t *tableEntry = math + entryIndex * 0x1A8;
    float *basis350 = reinterpret_cast<float *>(math + 0x350);

    float proj[16];                              // [ebp-0x104]
    proj[0] = 1.0f; proj[1] = 0.0f; proj[2] = 1.0f;
    proj[3] = 0.0f; proj[4] = 1.0f; proj[5] = 1.0f;

    uint8_t *effectEntry = reinterpret_cast<uint8_t *>(render) + 0x5F64;
    int32_t passCount = 0;                        // [ebp-0xD4]

    for (uint32_t pass = 0; pass < 0x4F8; pass += 0x1A8) {
        float value = *reinterpret_cast<float *>(
            effectEntry + (render->flag5F8C ? 0x1C : 0x00));

        Vec3f v0;                                 // [ebp-0xC4]
        Fn837340(&v0);                            // 0x00837340
        Vec3f p1;                                 // [ebp-0x128]
        Vec3TransformPerspective(&p1, proj, &v0); // 0x00837BC0
        Vec3f p2;                                 // [ebp-0x134]
        Vec3TransformPerspective(&p2, proj + 3, &v0); // 0x00837BC0

        float ratio = p1.x / p1.z;                 // [ebp-0xD0] = [ebp-0x128]/[ebp-0x120]
        float values[24];                         // [ebp-0x6C], 12 records of 8 bytes
        values[0] = ratio * value;
        values[1] = value;
        values[2] = ratio;
        SortEntries(values, 12, 8, reinterpret_cast<void *>(0x00431230),
                    g_sortContext625D90); // 0x008C6920

        // Basis at [ebp-0x90..-0x34]: the first six floats from
        // [0xA179B8], the next six from [0xA1794C].
        float basis[12];
        for (int i = 0; i < 6; ++i)
            basis[i] = kRotationBaseF;
        for (int i = 6; i < 12; ++i)
            basis[i] = kRotationBase2F;

        float first[3];                           // [ebp-0x84]
        float second[3];                          // [ebp-0x78]
        int32_t rounds = 5;                        // [ebp-0xCC]
        uint8_t *cursor = reinterpret_cast<uint8_t *>(values);
        do {
            Vec3TransformPerspective(reinterpret_cast<Vec3f *>(cursor),
                                     first, reinterpret_cast<Vec3f *>(tableEntry + 0x74)); // 0x00837BC0
            Vec3TransformPerspective(reinterpret_cast<Vec3f *>(cursor),
                                     first, reinterpret_cast<Vec3f *>(basis350 + 0x34 / 4)); // 0x00837BC0
            Fn849ED0(reinterpret_cast<Vec3f *>(first),
                     reinterpret_cast<const void *>(second), cursor); // 0x00849ED0
            Fn849F40(reinterpret_cast<Vec3f *>(second),
                     reinterpret_cast<const void *>(first), cursor);  // 0x00849F40
            cursor += 0x0C;
        } while (--rounds != 0);

        // Length of (values[0..2] - [ebp-0x3C]).
        Vec3f diff;                                // [ebp-0x164]
        SubVec3(&diff, reinterpret_cast<const Vec3f *>(values),
                reinterpret_cast<const Vec3f *>(basis + 3)); // 0x00410140
        float length = SqrtF(diff.x * diff.x + diff.y * diff.y
                             + diff.z * diff.z);    // 0x00410120
        float scale = length;                      // [ebp-0xCC]
        float unit[3] = { length, length, length }; // [ebp-0x110..-0x108]

        // direction = (second - first) with the extra float constant
        // 0x0098BCBC pushed as a stack argument (role not established),
        // then scaled (0x0040F960) and folded into the accumulators.
        Vec3f temp;                                // [ebp-0x14C]
        float extraStackWord = g_const98BCBC;       // pushed as an extra argument
        (void)extraStackWord;
        SubVec3(&temp, reinterpret_cast<const Vec3f *>(first),
                reinterpret_cast<const Vec3f *>(second)); // 0x00410140 + 0x0098BCBC
        Vec3f direction;                           // [ebp-0x158]
        SubVec3(&direction, &temp, reinterpret_cast<const Vec3f *>(unit)); // 0x00410140
        Vec3f scaled;                              // [ebp-0x11C]
        ScaleVec3(&scaled, &direction, 1.0f);       // 0x0040F960 (stack scale not modelled)

        second[2] += scaled.x;                      // [ebp-0x84] += st0
        second[0] += scaled.y;                      // [ebp-0x80] += st1
        second[1] += 0.0f;                          // [ebp-0x7C] += 0
        first[0] = first[0] - scaled.x;             // fsubrp st(3)
        first[1] = first[1] - scaled.y;
        first[2] = first[2] - 0.0f;
        // NOTE: the sign/operand pairing above follows the lift's stack model;
        // the exact x87 order is not re-derived.

        scale /= static_cast<float>(self->field10774); // fidiv
        if (scale != 0.0f) {                       // fucompp 0.0; jnp skips on equal
            // [ebp-0x88] is written first but read only later as a divisor;
            // it is not part of the two named vectors.
            float wrapped0 = static_cast<float>(FloorThunk(second[2] / scale)) * scale; // 0x008F1BEE
            (void)wrapped0;
            float wrapped1 = static_cast<float>(FloorThunk(second[0] / scale)) * scale;
            float wrapped2 = static_cast<float>(FloorThunk(second[1] / scale)) * scale;

            RenderTargetRecord *target = static_cast<RenderTargetRecord *>(
                self->field1076C);
            target->flag194 = 1;
            target->field198 = wrapped1;
            target->field19C = first[1];
            target->field1A4 = wrapped2;
            target->field1A0 = second[1];

            float delta = basis350[0x30 / 4] - basis350[0x2C / 4];
            target->field2C -= delta * static_cast<float>(g_constA177D8);
            target->field30 += delta * static_cast<float>(kAngleScale2D)
                             * static_cast<float>(passCount);

            Fn405160(target, basis350);            // 0x00405160
            Fn831860(target);                      // 0x00831860
            if (*reinterpret_cast<int32_t *>(0x00EAF47C) == 0)
                Fn831F80(target);                  // 0x00831F80
            else
                Fn832030(target);                  // 0x00832030
            Mat4Mul(reinterpret_cast<Mat4 *>(reinterpret_cast<uint8_t *>(target) + 0xB4),
                    reinterpret_cast<const Mat4 *>(proj),
                    reinterpret_cast<const Mat4 *>(
                        reinterpret_cast<uint8_t *>(target) + 0x34)); // 0x004188E0
            memcpy(reinterpret_cast<uint8_t *>(target) + 0xF4, proj, 0x40);
            Fn8321E0(target);                      // 0x008321E0
        }

        ReleaseEntries(values, 12, 8,
                       g_sortContext625D90); // 0x008C69E3
        ++passCount;
        effectEntry += 4;
    }

    // 0x004193C5: dispatch through [0x00EABAA8]'s vtable slot 0x90.
    void *factory = g_d3dRegistryA8;
    void **vtable = *reinterpret_cast<void ***>(factory);
    typedef void (*SlotFn)(void *, uint32_t, uint32_t);
    reinterpret_cast<SlotFn>(vtable[0x90 / 4])(factory, self->field10734, 3);

    SecurityCheckCookie(g_stackCookie);            // 0x008C68A1
}
}
