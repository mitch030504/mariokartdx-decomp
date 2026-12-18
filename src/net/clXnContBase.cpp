// clXnContBase - engine-side container base and the matrix/vector helpers
// grouped with it by caller cluster.
#include "mkdx/net/clXnContBase.h"
namespace mkdx {
    namespace net {
// 0x006F3FB0: continues the field initialisation (large table init).
void clXnContBase__member_006F3FB0(clXnContBase *self);
float x87_scale_00433D20(float a, float b);                 // 0x00433D20
void x87_result_00433D40(float *out, float value);          // 0x00433D40
void __ArrayUnwind(void *ptr, uint32_t size, int count, void (*dtor)(void *));  // 0x008C69E3
// --- externals used below (outside the batch) ------------------------------
void three_component_vector_arithmetic_0040F960(uint32_t arg, float *v, float s);  // 0x0040F960
uint32_t clCarActItemUnionTankShooter__member_00415300(uint32_t first, uint32_t second);  // 0x00415300
uint32_t L_00414FA0(uint32_t first, uint32_t second);                      // 0x00414FA0
void math_subsystem_00413580(void *object);                                // 0x00413580
void clXnContBase__helper_004133D0(void *object);                         // 0x004133D0
// Remaining members read by these functions but not reconstructed in this
// slice are kept by offset in the header.
// @lift 007662A0
// @this ecx
// @class clXnContBase
// @branches 0
// @indirect 0
//
// Copies the two dwords at +0x758/+0x75C to the caller's buffer.
void clXnContBase::GetPair(uint32_t *out)
{
    out[0] = field_758;
    out[1] = field_75C;
}
// @lift 00837820
// @this ecx
// @class XnMatrix4
// @branches 0
// @extra 0x0 (m[0] read without an explicit +0)
// @delegated 0x4 0x8 0xC 0x10 0x14 0x18 0x1C 0x20 0x24 0x28 0x2C 0x30 0x34 0x38 0x3C (array elements of m[16])
// @indirect 0
//
// Transposes the 4x4 float matrix: out[j*4 + i] = m[i*4 + j]. The lift stages
// the source in stack slots first, which is just the compiler's evaluation
// order; the stores are the same transpose.
void XnMatrix4::TransposeTo(float *out) const
{
    out[0] = m[0];
    out[1] = m[4];
    out[2] = m[8];
    out[3] = m[12];
    out[4] = m[1];
    out[5] = m[5];
    out[6] = m[9];
    out[7] = m[13];
    out[8] = m[2];
    out[9] = m[6];
    out[10] = m[10];
    out[11] = m[14];
    out[12] = m[3];
    out[13] = m[7];
    out[14] = m[11];
    out[15] = m[15];
}
// @lift 00849CB0
// @this ecx
// @class XnVector3
// @branches 1
// @extra 0x0 0x4 0x8 (float accesses use rdf32/wrf32, which the checker does not match)
// @indirect 0
//
// Orthogonalises/renormalises `b` against `a`:
//   len2 = a.x^2 + a.y^2 + a.z^2
//   out = 0,0,0
//   when len2 is zero (or unordered) out stays 0 and len2 is returned in all
//   three components;
//   otherwise dot = b . a, scale = dot / len2 computed by the x87 helpers
//   0x00433D20 / 0x00433D40 and their 3-float result is stored to out.
// The exact contract of the two math helpers is not established; the values
// handed to them and the store width are.
void BuildFrameVector(const XnVector3 *a, const XnVector3 *b, float *out)
{
    float len2 = a->x * a->x + a->y * a->y + a->z * a->z;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    if (len2 == 0.0f) {
        out[0] = len2;
        out[1] = len2;
        out[2] = len2;
        return;
    }
    float dot = b->x * a->x + b->y * a->y + b->z * a->z;
    float scale = x87_scale_00433D20(dot, len2);
    float result[3];
    x87_result_00433D40(result, scale);
    out[0] = result[0];
    out[1] = result[1];
    out[2] = result[2];
}
// @lift 00600140
// @this eax
// @class clXnContBase
// @branches 0
// @indirect 0
//
// Resets the block at +0x778..+0x794 to zero, stores -1 at +0x798 and zeroes
// +0x79C..+0x7AC. The lift builds the zero as (uint16)0 | ((uint16)0 << 16).
void clXnContBase::ResetBlock()
{
    uint32_t value = 0;
    field_778 = value;
    field_77C = value;
    field_780 = value;
    field_784 = value;
    field_788 = value;
    field_78C = value;
    field_790 = value;
    field_794 = value;
    field_798 = 0xFFFFFFFF;
    field_79C = value;
    field_7A0 = value;
    field_7A4 = value;
    field_7A8 = value;
    field_7AC = value;
}
// @lift 006F3F20
// @this esi
// @class clXnContBase
// @branches 0
// @indirect 0
//
// Initialises the +0x26C..+0x950 fields: five zero dwords, flag 1 at +0x28C,
// a zero pair at +0x4A8, 0x5B8D7F at +0x4B0, a zero word at +0x4B4, five zero
// dwords at +0x4B8, -1 at +0x93C, 0 at +0x94C, 0x16 at +0x950, then continues
// through 0x006F3FB0.
clXnContBase *clXnContBase::InitFields()
{
    field_26C = 0;
    field_270 = 0;
    field_274 = 0;
    field_278 = 0;
    field_27C = 0;
    field_28C = 1;
    field_4A8 = 0;
    field_4AC = 0;
    field_4B0 = 0x5B8D7F;
    field_4B4 = 0;
    field_4B8 = 0;
    field_4BC = 0;
    field_4C0 = 0;
    field_4C4 = 0;
    field_4C8 = 0;
    field_93C = 0xFFFFFFFF;
    field_94C = 0;
    field_950 = 0x16;
    clXnContBase__member_006F3FB0(this);
    return this;
}
// @lift 00875C30
// @this ecx
// @class clXnContBase
// @branches 1
// @indirect 1
//
// ret 4 (flags). Runs the teardown at 0x00875F20 first (parent name
// clXnContBase__vtable_init_00875F20; destructor-shaped), then if bit 0 of the
// argument is set accounts one live block less and frees this. Returns this.
clXnContBase *clXnContBase::Release(uint32_t flags)
{
    this->~clXnContBase();
    if ((flags & 1) != 0) {
        g_liveBlockCount -= 1;
        g_free(this);
    }
    return this;
}
// @lift 00875F20
// @this esi
// @class clXnContBase
// @branches 5
// @indirect 5
// @delegatedGlobals 0x00A57ABC (stack-cookie seed), 0x008F34CD (SEH handler)
//
// Destructor body (vtable 0x00A142BC installed at +0x0). Each of the five
// owned slots +0x78, +0x6C, +0x70, +0x74, +0x7C, when non-null, is released
// through its own vtable slot 0 with argument 1 and then cleared. Three
// arrays of four 0xC-byte elements at +0x6B0, +0x200 and +0x1D0 are destroyed
// with __ArrayUnwind and the element destructor 0x00625D90.
clXnContBase::~clXnContBase()
{
    *reinterpret_cast<uint32_t *>(this) = reinterpret_cast<uint32_t>(g_vtable_A142BC);
    auto release = [](uint32_t &slot) {
        if (slot != 0) {
            void **object = reinterpret_cast<void **>(slot);
            void (*fn)(void *, int) = reinterpret_cast<void (*)(void *, int)>(object[0]);
            fn(object, 1);
            slot = 0;
        }
    };
    release(field_78);
    release(field_6C);
    release(field_70);
    release(field_74);
    release(field_7C);
    __ArrayUnwind(reinterpret_cast<uint8_t *>(this) + 0x6B0, 0xC, 4,
                  reinterpret_cast<void (*)(void *)>(0x00625D90));
    __ArrayUnwind(reinterpret_cast<uint8_t *>(this) + 0x200, 0xC, 4,
                  reinterpret_cast<void (*)(void *)>(0x00625D90));
    __ArrayUnwind(reinterpret_cast<uint8_t *>(this) + 0x1D0, 0xC, 4,
                  reinterpret_cast<void (*)(void *)>(0x00625D90));
}
// @lift 0069FA70
// @branches 2
// @indirect 0
//
// Custom ABI: the object is in EAX, no stack arguments, no return value.
// Walks 6 x 0x14 = 120 records of 0x10 bytes starting at +0xF5C: the first
// four dwords of each record are zeroed, and the four dwords 0x780 bytes
// further are set to 6 (the two arrays are 0x780 bytes apart, so together
// they are 240 contiguous 0x10-byte records).
void xn_init_slot_tables_0069FA70(clXnContBase *self)
{
    uint32_t *p = reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(self) + 0xF5C);
    for (int i = 0; i < 0x780 / 4; i++)
        *p++ = 0;
    for (int i = 0; i < 0x780 / 4; i++)
        *p++ = 6;
}
// @lift 00412FA0
// @this ecx
// @class clXnContBase
// @branches 3
// @indirect 0
//
// ret 0xC (a, b, c). EAX = source record (three dwords), EDX = slot index.
// The manager at [0xEAD0B8] holds a dword vector at +0x750/+0x754. A negative
// or out-of-range index and a null slot are ignored; otherwise the slot object
// receives source[0..2] at +0x38..+0x40 and the three stack arguments at
// +0x44..+0x4C. The slot object's class is not established.
void clXnContBase::SetSlotRecord(uint32_t index, const uint32_t *source, uint32_t a,
                                 uint32_t b, uint32_t c)
{
    clXnContBase *manager = reinterpret_cast<clXnContBase *>(g_xnManager);
    if (static_cast<int32_t>(index) < 0)
        return;
    uint32_t count = (manager->field_754 - manager->field_750) >> 2;
    if (index >= count)
        return;
    uint32_t *slots = reinterpret_cast<uint32_t *>(manager->field_750);
    if (slots[index] == 0)
        return;
    uint32_t target = slots[index];
    *reinterpret_cast<uint32_t *>(target + 0x38) = source[0];
    *reinterpret_cast<uint32_t *>(target + 0x3C) = source[1];
    *reinterpret_cast<uint32_t *>(target + 0x40) = source[2];
    *reinterpret_cast<uint32_t *>(target + 0x44) = a;
    *reinterpret_cast<uint32_t *>(target + 0x48) = b;
    *reinterpret_cast<uint32_t *>(target + 0x4C) = c;
}
// @lift 006F4140
// @this ecx
// @class clXnContBase
// @branches 2
// @indirect 0
// @extra 0x280, 0x284, 0x288
//
// Fills 0x1E records of 0x14 bytes starting at +0x14 with (-1, 0xB, 5, -1, -1),
// zeroes the floats at +0x280/+0x284/+0x288 and the dwords +0x26C..+0x27C,
// clears the byte at +0x4B4 and derives +0x4A8: when +0x4B0 is negative the
// old value is kept; otherwise +0x4A8 is +0x4AC clamped at zero. The record
// array and the meaning of the values are not established.
void clXnContBase::InitTables()
{
    uint32_t *record = reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(this) + 0x14);
    for (uint32_t i = 0; i < 0x1E; i++) {
        record[0] = 0xFFFFFFFF;
        record[1] = 0xB;
        record[2] = 5;
        record[3] = 0xFFFFFFFF;
        record[4] = 0xFFFFFFFF;
        record += 5;
    }
    field_280 = 0.0f;
    field_284 = 0.0f;
    field_288 = 0.0f;
    field_26C = 0;
    field_270 = 0;
    field_274 = 0;
    field_278 = 0;
    field_27C = 0;
    uint32_t end = field_4B0;
    uint32_t begin = field_4AC;
    reinterpret_cast<uint8_t *>(&field_4B4)[0] = 0;
    uint32_t result = end;
    if (static_cast<int32_t>(end) >= 0) {
        result = (static_cast<int32_t>(begin) <= 0) ? 0 : begin;
    }
    field_4A8 = result;
}
// @lift 00413350
// @this edi
// @class clXnContBase
// @branches 2
// @indirect 0
//
// The manager at [0xEAD0B8] (EDI). Zeroes +0x764/+0x768, then for the two
// begin/end pairs +0x740/+0x744 and +0x730/+0x734, when the pair differs,
// calls a helper with the end pointer and the *uninitialised* stack dword at
// [ebp-4] (the lift never writes it - preserved as-is) and stores the result in
// the end field. Finally calls 0x004133D0 and 0x00413580 on the manager.
void clXnContBase::FlushVectors()
{
    clXnContBase *manager = reinterpret_cast<clXnContBase *>(g_xnManager);
    uint32_t uninitialised = 0;  // [ebp-4]: read by the lift, never written
    manager->field_764 = 0;
    manager->field_768 = 0;
    if (manager->field_740 != manager->field_744) {
        uint32_t result =
            clCarActItemUnionTankShooter__member_00415300(manager->field_744, uninitialised);
        manager->field_744 = result;
    }
    if (manager->field_730 != manager->field_734) {
        uint32_t result = L_00414FA0(manager->field_734, uninitialised);
        manager->field_734 = result;
    }
    clXnContBase__helper_004133D0(manager);
    math_subsystem_00413580(manager);
}
// @lift 00879CE0
// @this edi
// @class clXnContBase
// @branches 0
// @indirect 0
// @extra 0x24, 0x28, 0x2C
//
// EDI is the object, [ebp+8] is returned unchanged. 0x00412300 is called with
// this+0x54 in EAX and a 3-float scratch buffer in ESI; its returned pointer's
// three floats are added to the object's +0x24/+0x28/+0x2C floats and the sum
// is handed to 0x0040F960 with ECX = the sum and a 1.0f stack constant.
uint32_t clXnContBase::AddOffsetVector(uint32_t arg)
{
    float scratch[3];
    // ECX is live-in here and not part of the result, so the middle argument is
    // not modelled.
    float *v = vec3_cross_wrapper(reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(this) + 0x54),
                                  nullptr, scratch);
    float sum[3];
    sum[0] = v[0] + field_24;
    sum[1] = v[1] + field_28;
    sum[2] = v[2] + field_2C;
    three_component_vector_arithmetic_0040F960(arg, sum, 1.0f);
    return arg;
}
// @lift 0087E740
// @branches 0
// @indirect 0
//
// EDI is a 3-float output vector, [ebp+8] a source transform; ret 4.
// Zeroes the output, copies the three floats returned by 0x00410140
// (ECX = source+4, EAX = scratch), overwrites them with the three floats
// returned by 0x00412300 (EAX = source+0x58, ECX = output, ESI = scratch) and
// adds the source floats at +0x28/+0x2C/+0x30.
XnVector3 *xn_forward_vector_0087E740(XnVector3 *out, XnTransform *source)
{
    float scratch[3];
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    float *v = component3_vector_subtract_00410140(&source->field_04, scratch);
    out->x = v[0];
    out->y = v[1];
    out->z = v[2];
    v = vec3_cross_wrapper(reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(source) + 0x58),
                           reinterpret_cast<float *>(out), scratch);
    out->x = v[0];
    out->y = v[1];
    out->z = v[2];
    out->x += source->field_28;
    out->y += source->field_2C;
    out->z += source->field_30;
    return out;
}
// @lift 0087F430
// @branches 1
// @indirect 0
//
// EDI is the transform, [ebp+8] an input 3-float vector; ret 4. The ECX vector
// argument falls back to EDI+4 when it is null. 0x00410140 (ECX, EAX=scratch)
// returns three floats; 0x00412300 (EAX=local, ECX=input, ESI=scratch) returns
// three floats; 0x00837CA0 (EDX=local, EAX=scratch, stack=EDI+0x17C) returns
// the final three floats, which replace the local. The transform then
// accumulates the input at +0x10/+0x14/+0x18 and the local at +0x34/+0x38/+0x3C.
void clXnContBase::AccumulateTransform(const XnVector3 *delta, uint32_t vector)
{
    float scratch[3];  // [ebp-0x18]
    float local[3];    // [ebp-0xC]
    if (vector == 0)
        vector = reinterpret_cast<uint32_t>(reinterpret_cast<uint8_t *>(this) + 4);
    float *v = component3_vector_subtract_00410140(reinterpret_cast<void *>(vector), scratch);
    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    v = vec3_cross_wrapper(local, const_cast<float *>(reinterpret_cast<const float *>(delta)), scratch);
    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    v = vec3_transform_affine(local, scratch,
                              reinterpret_cast<void *>(reinterpret_cast<uint8_t *>(this) + 0x17C));
    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    XnTransform *transform = reinterpret_cast<XnTransform *>(this);
    transform->field_10 += delta->x;
    transform->field_14 += delta->y;
    transform->field_18 += delta->z;
    transform->field_34 += local[0];
    transform->field_38 += local[1];
    transform->field_3C += local[2];
}
// --- 004131A0 -------------------------------------------------------------
// @lift 004131A0
// @this ebx
// @class clXnContBase
// @branches 7
// @indirect 3
//
// Slot-vector release, ret 4 (this at [ebp+8]). Walks eight entries of the
// +0x750 vector; entries past the current end are skipped. For a live slot:
//   * the +0x90 owned object is released through vtable slot 0 with argument
//     1 and the pointer cleared;
//   * the +0x23C owned object is released through vtable slot 2 and cleared;
//   * the slot object itself is freed through g_free after one live-block
//     decrement, and the slot is set to null.
// The bounds and null tests continue the loop (they jump to the increment),
// they do not break it.
void clXnContBase::ReleaseSlotVector()
{
    for (int32_t index = 0; index < 8; ++index) {
        int32_t count = static_cast<int32_t>(
            (reinterpret_cast<uint8_t *>(field_754) - reinterpret_cast<uint8_t *>(field_750)) >> 2);
        if (index < 0 || index >= count)
            continue;
        XnSlotObject **slots = reinterpret_cast<XnSlotObject **>(field_750);
        XnSlotObject *slot = slots[index];
        if (slot == nullptr)
            continue;
        if (slot->field_90 != nullptr) {
            void (*release)(XnSlotOwned *, int) =
                reinterpret_cast<void (*)(XnSlotOwned *, int)>(slot->field_90->vtable_00[0]);
            release(slot->field_90, 1);
            slot->field_90 = nullptr;
        }
        if (slot->field_23C != nullptr) {
            void (*destroyOwned)(XnSlotOwned *) =
                reinterpret_cast<void (*)(XnSlotOwned *)>(slot->field_23C->vtable_00[2]);
            destroyOwned(slot->field_23C);
            slot->field_23C = nullptr;
        }
        if (slot != nullptr) {
            --g_liveBlockCount;
            g_free(slot);
        }
        slots[index] = nullptr;
    }
}
// --- 006F3FB0 -------------------------------------------------------------
// @lift 006F3FB0
// @this esi
// @class clXnContBase
// @branches 2
// @indirect 0
// @extra 0x0 0x4CC 0x51C 0x290 0x56C 0x7FC 0x954 (field_00 is stored as [esi]; the rest are indirect/lea accesses)
//
// Constructor body, no ret (this in ESI), tail-calls 0x006F4140 (InitTables).
// Zeroes the first five dwords, sets the +0x28C byte to 1, clears
// +0x4B8..+0x4C8, stores -1 at +0x93C/+0x940/+0x944/+0x948, sets +0x950 to
// 0x16, then:
//   * 0x14 iterations zeroing the pair (+0x4CC, +0x51C);
//   * 0x86 iterations zeroing the pair (+0x290, +0x56C);
//   * +0x784..+0x7F8 zeroed, then 0x50 dwords at +0x7FC;
//   * memset(+0x954, 0, 0x32), +0x986/+0x98A/+0x98E cleared.
void clXnContBase::Construct()
{
    field_00 = 0;  // the lift zeroes [esi]..[esi+0x10] as five dwords
    field_04 = 0;
    field_08 = 0;
    field_0C = 0;
    field_10 = 0;
    field_28C = 1;
    field_4B8 = 0;
    field_4BC = 0;
    field_4C0 = 0;
    field_4C4 = 0;
    field_4C8 = 0;
    field_93C = 0xFFFFFFFF;
    field_94C = 0;
    field_950 = 0x16;
    for (uint32_t i = 0; i != 0x14; ++i) {
        field_4CC[i] = 0;
        field_51C[i] = 0;
    }
    field_940 = 0xFFFFFFFF;
    field_944 = 0xFFFFFFFF;
    field_948 = 0xFFFFFFFF;
    for (uint32_t i = 0; i != 0x86; ++i) {
        field_290[i] = 0;
        field_56C[i] = 0;
    }
    field_784 = 0;
    field_788 = 0;
    field_78C = 0;
    field_790 = 0;
    field_794 = 0;
    field_798 = 0;
    field_79C = 0;
    field_7A0 = 0;
    field_7A4 = 0;
    field_7A8 = 0;
    field_7AC = 0;
    field_7B0 = 0;
    field_7B4 = 0;
    field_7B8 = 0;
    field_7BC = 0;
    field_7C0 = 0;
    field_7C4 = 0;
    field_7C8 = 0;
    field_7CC = 0;
    field_7D0 = 0;
    field_7D4 = 0;
    field_7D8 = 0;
    field_7DC = 0;
    field_7E0 = 0;
    field_7E4 = 0;
    field_7E8 = 0;
    field_7EC = 0;
    field_7F0 = 0;
    field_7F4 = 0;
    field_7F8 = 0;
    for (uint32_t i = 0; i != 0x50; ++i)
        field_7FC[i] = 0;
    guest_memset_008C6F7E(field_954, 0, sizeof(field_954));    field_986 = 0;
    field_98A = 0;
    field_98E = 0;
    InitTables();
}
static bool x87_unordered(float value)
{
    // PF after fcom: set only when the operand is NaN.
    return !(value == value);
}
// --- 00876A40 -------------------------------------------------------------
// @lift 00876A40
// @this ecx
// @class clXnContBase
// @branches 2
// @indirect 0
// @delegated 0x98 0x9C (accessed through field_7C's object, which replaces ECX)
//
// Adjusts the float pair (+0x98, +0x9C) of the object at this+0x7C against the
// float argument, ret 4. The first float is rewritten from the argument, then
// the second is compared with the new first and stored back on both paths.
// The x87 stack choreography is modelled by the lift line by line; the
// operand order of the fsub/fsubrp sequences is not decided by the bytes, so
// only the two stores and the compare-branch are claimed.
void clXnContBase::AdjustPair(float delta)
{
    XnPairObject *inner = reinterpret_cast<XnPairObject *>(field_7C);
    float first = inner->field_98;
    float second = inner->field_9C;
    if (!x87_unordered(first))
        inner->field_98 = delta - first;  // fsubp st(4) as modelled
    else
        inner->field_98 = first;          // fst
    if (second == inner->field_98)
        inner->field_9C = first - second;  // fsubrp st(1) as modelled
    else
        inner->field_9C = second;          // the fstp chain stores it back
}
// --- 004133D0 -------------------------------------------------------------
// @lift 004133D0
// @this ebx
// @class clXnContBase
// @branches 7
// @indirect 0
// @extra 0x740 (vector pointer passed by address to 0x00414310)
//
// Submits the +0x750 slot vector to the render context, ret 4 (this at
// [ebp+8]). For every non-null slot whose first byte is non-zero:
//   * publishes the slot at context+0x111BC, and when its +0x90 object is
//     present publishes slot+0x188 at +0x111B8 and the object's +0x10C at
//     +0x111C4 (otherwise +0x111C4 is cleared);
//   * when +0x23C is absent or +0x240 is zero, hands (slot, slot+0x23C) to
//     0x00413010;
//   * publishes +0x23C at +0x111E8, this+0x760 at +0x111EC and the constants
//     0x18 / 0x42 at +0x111F0 / +0x111F4;
//   * fills a 16-float block with the current x87 top (zero on the path the
//     lift models), calls 0x004123C0(matrix, slot+0x38) and
//     0x0041C0D0(context, 1.0f), inserts the slot into the +0x740 vector
//     through 0x00414310 and bumps +0x764.
// The /GS cookie (0xA57ABC) is compiler scaffolding and is elided.
void clXnContBase::SubmitSlots()
{
    XnRenderManager *manager = reinterpret_cast<XnRenderManager *>(g_xnRenderManager);
    XnRenderContext *context = manager->field_4468;
    for (uint32_t *slotIt = reinterpret_cast<uint32_t *>(field_750);
         slotIt != reinterpret_cast<uint32_t *>(field_754); ++slotIt) {
        XnSlotObject *slot = reinterpret_cast<XnSlotObject *>(*slotIt);
        if (slot == nullptr || slot->active_00 == 0)
            continue;
        context->field_111BC = reinterpret_cast<uint32_t>(slot);
        if (slot->field_90 != nullptr) {
            context->field_111B8 = reinterpret_cast<uint32_t>(&slot->field_188);
            context->field_111C4 = slot->field_90->field_10C;
        } else {
            context->field_111C4 = 0;
        }
        if (slot->field_23C == nullptr || slot->field_240 == 0)
            d3d10_resource_effect_registry_00413010(slot, &slot->field_23C);
        context->field_111E8 = reinterpret_cast<uint32_t>(slot->field_23C);
        context->field_111EC = field_760;
        context->field_111F0 = 0x18;
        context->field_111F4 = 0x42;
        float matrix[16];
        for (int i = 0; i < 16; ++i)
            matrix[i] = 0.0f;  // one x87 top stored 16 times; zero on the modelled path
        math_subsystem_004123C0(matrix, slot->field_38);
        fpu_heavy_transform_geometry_0041C0D0(context, 1.0f);
        std_vector_insert_244_00414310(slot, slotIt, &field_740);
        ++field_764;
    }
}
// --- 00876020 -------------------------------------------------------------
// @lift 00876020
// @this edi
// @class clXnContBase
// @branches 5
// @indirect 0
//
// Builds the five owned sub-objects, this in ECX (moved to EDI), no ret.
// Each allocation is operator_new (0x00830CA0) followed by the object's own
// initialiser; a failed allocation stores 0:
//   +0x70  0x218 bytes -> 0x00874BB0 (clXnPost)
//   +0x78  0x4C  bytes -> vtable 0xA142B4, byte +4 = 1, memset(+8, 0, 0x3C)
//   +0x6C  0x654 bytes -> 0x00874FD0 (clXnRigid)
//   +0x74  0x2C  bytes -> vtable 0xA14294, +4..+0x10 = 0, +0x14 = 0.0,
//                         +0x28 = 1.0
//   +0x7C  0xAC  bytes -> 0x00874B20 (clXnDevice, object in ESI)
// The /GS cookie is compiler scaffolding and is elided.
void clXnContBase::BuildSubObjects()
{
    uint32_t block = reinterpret_cast<uint32_t>(operator_new(0x218));
    field_70 = block != 0 ? clXnPost__vtable_init_00874BB0(reinterpret_cast<void *>(block)) : 0;

    block = reinterpret_cast<uint32_t>(operator_new(0x4C));
    if (block != 0) {
        XnBlock4C *small = reinterpret_cast<XnBlock4C *>(block);
        small->vtable_00 = g_vtable_A142B4;
        small->flag_04 = 1;
        guest_memset_008C6F7E(small->payload_08, 0, 0x3C);
    } else {
        block = 0;
    }
    field_78 = block;

    block = reinterpret_cast<uint32_t>(operator_new(0x654));
    field_6C = block != 0 ? clXnRigid__vtable_init_00874FD0(reinterpret_cast<void *>(block)) : 0;

    block = reinterpret_cast<uint32_t>(operator_new(0x2C));
    if (block != 0) {
        XnBlock2C *small = reinterpret_cast<XnBlock2C *>(block);
        small->vtable_00 = g_vtable_A14294;
        small->word_04 = 0;
        small->word_08 = 0;
        small->word_0C = 0;
        small->word_10 = 0;
        small->float_28 = 1.0f;
        small->float_14 = 0.0f;
    } else {
        block = 0;
    }
    field_74 = block;

    block = reinterpret_cast<uint32_t>(operator_new(0xAC));
    if (block != 0) {
        field_7C = clXnDevice__vtable_init_00874B20(reinterpret_cast<void *>(block));
    } else {
        field_7C = 0;
    }
}
// --- 00875C60 -------------------------------------------------------------
// @lift 00875C60
// @this esi
// @class clXnContBase
// @branches 0
// @indirect 0
// @extra 0x4 0xCC 0x254 0x1CC 0x1FC (float accesses are not matched by the field regex; 0x1CC/0x1FC are lea-only)
//
// Reset/constructor body, ret 4 (this at [ebp+8] -> ESI, returned in EAX).
// Zeroes three float runs, constructs two 4 x 0xC arrays with __ArrayConstruct
// (element constructor 0x00431230, destructor 0x00625D90), then zeroes the
// last three floats. The /GS cookie is compiler scaffolding and is elided.
void clXnContBase::ResetTransform()
{
    for (int i = 0; i < 0x12; ++i)
        field_04_run[i] = 0.0f;
    for (int i = 0; i < 0x40; ++i)
        field_CC_run[i] = 0.0f;
    __ArrayConstruct(field_1CC, 0xC, 4, element_construct_00431230, element_destroy_00625D90);
    __ArrayConstruct(field_1FC, 0xC, 4, element_construct_00431230, element_destroy_00625D90);
    for (int i = 0; i < 3; ++i)
        field_254_run[i] = 0.0f;
}
// --- 0087E7C0 -------------------------------------------------------------
// @lift 0087E7C0
// @this edi
// @class clXnContBase
// @branches 4
// @indirect 0
// @extra 0x1C 0x20 0x24 0x554 (float accesses are not matched by the field regex)
//
// Direction accumulator, this in EDI, the 3-float input vector in EDX, no ret
// (tail path calls 0x0087E8B0 twice). The 3-float axis at +0x554 is tested
// component by component (fucomp against zero, jp on unordered):
//   * all three ordered: input is added to +0x1C/+0x20/+0x24;
//   * otherwise: dot = input . axis; unless that compare is unordered the
//     x87 helper 0x00433D20 (axis, local, dot) produces a 3-float vector that
//     is subtracted from the input first;
// then the (adjusted) input is added to +0x1C/+0x20/+0x24 and 0x0087E8B0 is
// called. The helper's contract is not established; the operand order of the
// compares is the lift's model.
void clXnContBase::AccumulateDirection(const float *delta)
{
    bool unordered = false;
    for (int i = 0; i < 3; ++i) {
        float component = field_554[i];
        unordered = unordered || !(component == component);
    }
    float adjusted[3] = {delta[0], delta[1], delta[2]};
    if (!unordered) {
        field_1C += adjusted[0];
        field_20 += adjusted[1];
        field_24 += adjusted[2];
        clxncarrigid__0087E8B0(this);
        return;
    }
    float dot = field_554[0] * adjusted[0] + field_554[1] * adjusted[1] +
                field_554[2] * adjusted[2];
    if (!(dot != dot)) {
        float scaled[3];
        x87_scale_00433D20(field_554, scaled, dot);
        adjusted[0] -= scaled[0];
        adjusted[1] -= scaled[1];
        adjusted[2] -= scaled[2];
    }
    field_1C += adjusted[0];
    field_20 += adjusted[1];
    field_24 += adjusted[2];
    clxncarrigid__0087E8B0(this);
}
// --- 008757F0 -------------------------------------------------------------
// @lift 008757F0
// @this edi
// @class clXnContBase
// @branches 0
// @indirect 0
// @extra 0x0 0x4 0x264 0x2F8 0x38C 0x420 0x4E0 0x6B0 0x6E0 0x724 0x740 0x81C 0x820 0x82C (vtable store at [edi], lea-only destinations and float-only accesses)
//
// Constructor, ret 4 (this at [ebp+8] -> EDI, returned in EAX). Installs the
// vtable 0xA142BC, resets the +0x4 subobject with 0x00875C60, initialises the
// four fpu leaf objects at +0x264/+0x2F8/+0x38C/+0x420 with 0x0061CE60,
// constructs a 4 x 0xC array at +0x6B0 (__ArrayConstruct), initialises the
// scalar/float block, memsets six regions, and finishes with the matrix NaN
// check 0x008386E0 (matrix at +0x740, descriptor 0xA14258, flag 0x97). The
// float stores are collapsed to their final values (zero except the markers
// documented in the header); the /GS cookie is compiler scaffolding.
void clXnContBase::Initialize()
{
    field_00 = reinterpret_cast<uint32_t>(g_vtable_A142BC);
    clXnContBase *sub = reinterpret_cast<clXnContBase *>(reinterpret_cast<uint8_t *>(this) + 4);
    sub->ResetTransform();
    fpu_leaf_0061CE60(&field_264);
    fpu_leaf_0061CE60(&field_2F8);
    fpu_leaf_0061CE60(&field_38C);
    fpu_leaf_0061CE60(&field_420);
    field_4DC = 0;
    field_67C = 0;
    field_680 = 0;
    field_684 = 0;
    field_688 = 0;
    field_68C = 0;
    field_690 = 0;
    field_694 = 0;
    field_698 = 3;
    field_69C = 0;
    field_6A0 = 0;
    field_6A4 = 1;
    field_6A8 = 0;
    field_6AC = 0;
    __ArrayConstruct(&field_6B0, 0xC, 4, element_construct_00431230, element_destroy_00625D90);
    for (int i = 0; i < 0x3A; ++i)
        field_724_run[i] = 0.0f;
    field_724_run[0x00] = 1.0f;  // +0x724
    field_720 = 1;
    field_724_run[0x07] = 1.0f;  // +0x740
    field_724_run[0x0C] = 1.0f;  // +0x754
    field_724_run[0x11] = 1.0f;  // +0x768
    field_724_run[0x16] = 1.0f;  // +0x77C
    field_724_run[0x17] = 1.0f;  // +0x780
    field_724_run[0x1C] = 1.0f;  // +0x794
    field_724_run[0x21] = 1.0f;  // +0x7A8
    field_724_run[0x26] = 1.0f;  // +0x7BC
    field_7C0 = 0;
    field_7C4 = 0;
    field_7C8 = 0;
    field_7CC = 0;
    field_7E4 = 0;
    field_80C = 0;
    field_810 = 0;
    field_814 = 0;
    field_818 = 0;
    field_81C = 0.0f;
    field_820 = 0.0f;
    field_824 = 0;
    field_82C = 0.0f;
    field_828 = 8;
    guest_memset_008C6F7E(&field_04, 0, 0x260);
    guest_memset_008C6F7E(&field_2F8, 0, 0x94);
    guest_memset_008C6F7E(&field_420, 0, 0x94);
    guest_memset_008C6F7E(&field_264, 0, 0x94);
    guest_memset_008C6F7E(&field_4E0, 0, 0x19C);
    guest_memset_008C6F7E(&field_6B0, 0, 0x30);
    for (int i = 0; i < 8; ++i)
        field_6E0_run[i] = 1.0f;
    field_700 = 0;
    field_704 = 0;
    field_708 = 0;
    field_70C = 0;
    field_710 = 0;
    field_714 = 0;
    field_718 = 0;
    field_71C = 0;
    matrix_nan_check_messagebox(&field_740, g_vtable_A14258, 0x97);
}
// --- 0087F4E0 -------------------------------------------------------------
// @lift 0087F4E0
// @this edi
// @class clXnContBase
// @branches 8
// @indirect 0
// @extra 0x64 0x7C (float accesses only, which the checker does not match)
//
// Orientation update, ret 0x10. Arguments: this at [ebp+8], an int at
// [ebp+0xC], a 3-float source vector at [ebp+0x10] (EBX) and a scalar at
// [ebp+0x14]. The body builds a local frame from this (0x0087E740), computes
// two dot products, transforms through the affine matrix at this+0x17C
// (0x00837CA0 twice), takes cross products (0x00412300 twice), pulls a
// camera-space vector through 0x00849D70, and finally accumulates the result
// with 0x0087E7C0. The arithmetic order between the calls is the lift's model
// of the x87 stack; the value roles are LIKELY, not proven.
void clXnContBase::UpdateOrientation(uint32_t a, const float *source, uint32_t b, uint32_t c)
{
    float forward[3];   // [ebp-0x28]
    float cross[3];     // [ebp-0x1C]
    float aux[3];       // [ebp-0x10]
    float scratch[3];   // [ebp-0x34]
    float dot;          // [ebp+0x10]
    (void)a;
    (void)b;
    (void)c;
    xn_forward_vector_0087E740(reinterpret_cast<XnVector3 *>(forward),
                               reinterpret_cast<XnTransform *>(this));
    dot = source[0] * forward[0] + source[1] * forward[1] + source[2] * forward[2];
    float *v = component3_vector_subtract_00410140(reinterpret_cast<uint8_t *>(this) + 4, cross);
    float saved[3] = {v[0], v[1], v[2]};  // [ebp-0x28..-0x20]
    if (dot != dot)
        return;
    v = copy_30h_record(cross, aux);
    float dot2 = v[1] * source[1] + v[0] * source[0] + v[2] * source[2];  // [ebp-4]
    (void)dot2;  // consumed by the x87 chain, whose order is not established
    vec3_transform_affine(aux, saved, reinterpret_cast<uint8_t *>(this) + 0x17C);
    vec3_transform_affine(aux, const_cast<float *>(source), reinterpret_cast<uint8_t *>(this) + 0x17C);
    vec3_cross_wrapper(aux, saved, scratch);
    helper_clProductCamera_00849D70(scratch, reinterpret_cast<void *>(field_7C));
    vec3_cross_wrapper(aux, saved, scratch);
    // The final scalar is a dot product of the two local vectors; the clamp
    // against field_64 and the constant 0xA176E0 follow the lift's order.
    float scale = aux[0] * cross[0] + aux[1] * cross[1] + aux[2] * cross[2];  // [ebp+8]
    if (field_64 != 0.0f) {
        float length2 = source[0] * source[0] + source[1] * source[1] + source[2] * source[2];
        scale = length2 / field_64;
    }
    scale = scale * static_cast<float>(g_xnConstant_A176E0);
    if (scale > 1.0f)
        scale = 1.0f;
    else if (scale < -1.0f)
        scale = -1.0f;
    float delta[3];
    delta[0] = saved[0];
    delta[1] = saved[1];
    delta[2] = saved[2];
    AccumulateDirection(delta);
}
    }
}
