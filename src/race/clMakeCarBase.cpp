// ---------------------------------------------------------------------------
// clMakeCarBase.cpp - clMakeCarBase (RTTI clMakeCarBase, vtable 0x009BE504,
// 75 slots, base xelib::clTaskBase) - cont-kart4 continuation.
// Target: MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// Each function carries its guest VA, the register holding the guest object
// and the measured branch/indirect counts (tools/selfcheck_kart.py checks
// them against lift/<VA>.c).
// ---------------------------------------------------------------------------
#include "mkdx/race/clMakeCarBase.h"
#include "mkdx/crt_compat.h"
#include <cstring>
#include "mkdx/race/clPlayerCar.h"
namespace mkdx {
// Out-of-slice guest callees used by this round.
void clmakecarbase_effect__0066E8F0(void *self, void *edxValue);  // 0x0066E8F0
void clMakeCarBase__helper_00671DC0(void *self, void *eaxValue);  // 0x00671DC0
// 0x008F1C0C - tail thunk: jump through the import slot at 0x00943430
// (partition name thunk_cipow). Modelled as a call to the slot target.
// @lift 008F1C0C
// @branches 0
// @indirect 0
void CipowThunk()
{
    reinterpret_cast<void (*)()>(g_cipowJump)();
}
// 0x00606B80 - returns the address of the literal 'UnKnown!' (0x009B90DC).
// The address is all the body proves; the literal text comes from the
// symbol map.
// @lift 00606B80
// @branches 0
// @indirect 0
const char *UnknownMessage()
{
    return g_msgUnknown;
}
// 0x0064B690 - returns the constant address 0x00A95920 as-is (the symbol
// map places it in a pointer run, so it is modelled as opaque data).
// @lift 0064B690
// @branches 0
// @indirect 0
void *AddressA95920()
{
    return g_data_A95920;
}
// 0x0065E8E0 - getter: returns the dword at +0x2CC.
// @lift 0065E8E0
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 0
uint32_t clMakeCarBase::GetField2CC()
{
    return m_counter_2cc;
}
// 0x0065CE40 - sets bit 0 of the dword at +0x10 of the +0x480 handle and
// returns the handle.
// @lift 0065CE40
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 0
void *clMakeCarBase::EnableConditionFlag()
{
    void *handle = reinterpret_cast<void *>(m_condition_handle);
    *reinterpret_cast<uint32_t *>(static_cast<char *>(handle) + 0x10) |= 1;
    return handle;
}
// 0x0065EFB0 - indexes the pointer table at 0x009BE4CC by the +0x320 index.
// @lift 0065EFB0
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 0
void *clMakeCarBase::GetIndex320TableA()
{
    return g_table_9BE4CC[m_index_320];
}
// 0x0065EFC0 - indexes the pointer table at 0x009BE4E4 by the +0x320 index.
// @lift 0065EFC0
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 0
void *clMakeCarBase::GetIndex320TableB()
{
    return g_table_9BE4E4[m_index_320];
}
// 0x006D66A0 - returns the owner of the +0x1C subobject (this - 0x1C).
// The function is grouped under clMakeCarBase by the call-graph cluster but
// only the pointer adjustment is proven.
// @lift 006D66A0
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 0
clMakeCarBase *clMakeCarBase::OwnerFromSubobject1C()
{
    return reinterpret_cast<clMakeCarBase *>(reinterpret_cast<char *>(this) - 0x1C);
}
// 0x0064DEC0 - deleting destructor wrapper (ret 4): runs the destructor body
// (0x0064DF00), then, when the caller's flag byte is set, decrements the
// live-block counter and frees this through the operator-delete slot at
// 0x00943480.
// @lift 0064DEC0
// @this ecx
// @class clMakeCarBase
// @branches 1
// @indirect 1
clMakeCarBase *clMakeCarBase::Destroy(bool deleteThis)
{
    this->~clMakeCarBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
    }
    return this;
}
// 0x0065E330 - true when the +0x484 handle exists and the state word at its
// +0x24 is 0x2E or 0x4F. The guest passes the object in EAX.
// @lift 0065E330
// @this eax
// @class clMakeCarBase
// @delegated 0x24 (second-level: state word of the object at +0x484)
// @branches 3
// @indirect 0
bool clMakeCarBase::State24Is2EOr4F(clMakeCarBase *self)
{
    void *handle = reinterpret_cast<void *>(self->m_handle_484);
    if (!handle)
        return false;
    uint32_t state = *reinterpret_cast<uint32_t *>(static_cast<char *>(handle) + 0x24);
    return state == 0x2E || state == 0x4F;
}
// 0x0065E350 - true when the +0x484 handle exists and the state word at its
// +0x24 is 0x2F. The guest passes the object in EAX.
// @lift 0065E350
// @this eax
// @class clMakeCarBase
// @delegated 0x24 (second-level: state word of the object at +0x484)
// @branches 2
// @indirect 0
bool clMakeCarBase::State24Is2F(clMakeCarBase *self)
{
    void *handle = reinterpret_cast<void *>(self->m_handle_484);
    if (!handle)
        return false;
    return *reinterpret_cast<uint32_t *>(static_cast<char *>(handle) + 0x24) == 0x2F;
}
// ---------------------------------------------------------------------------
// Out-of-slice guest callees (declared here, named in
// tools/externals-fragment.tsv with their VAs).
// ---------------------------------------------------------------------------
void clMakeCarBase__helper_006427E0(clMakeCarBase *self, uint32_t arg);
// Out-of-slice callee used by 0x0065CA20 (also named in the externals).
bool clMakeCarBase__test_lock_bits(clMakeCarBase *self);
void *thunk_rtdynamiccast_008F1CD2(void *inptr, int32_t vfDelta, void *siClass,
                                   void *targetClass, int32_t isReference);
// 0x0065D660 - range-gated dispatch: for an index in 0x17..0x19 calls
// 0x006427E0(this, arg); EAX carries the +0x85C handle at the call (ret 8).
// @lift 0065D660
// @this ecx
// @class clMakeCarBase
// @branches 2
// @indirect 0
void clMakeCarBase::DispatchIndexRange(uint32_t index, uint32_t arg)
{
    if (index < 0x17)
        return;
    if (index > 0x19)
        return;
    // EAX carries the +0x85C handle into the call (register side channel).
    (void)m_effect_handle;
    clMakeCarBase__helper_006427E0(this, arg);
}
// 0x006601D0 - clears four floats at +0x38C..+0x398 of the object at
// [0x00EAD0B0]+0x4498 when present, decrements the live-block counter and
// frees the guest object passed in ESI; returns it.
// @lift 006601D0
// @this esi
// @class clMakeCarBase
// @branches 1
// @indirect 1
void *clMakeCarBase::ReleaseDemoObject()
{
    uint8_t *obj = static_cast<uint8_t *>(g_gameRoot->raceDemoObject);
    if (obj) {
        *reinterpret_cast<float *>(obj + 0x38C) = 0.0f;
        *reinterpret_cast<float *>(obj + 0x390) = 0.0f;
        *reinterpret_cast<float *>(obj + 0x394) = 0.0f;
        *reinterpret_cast<float *>(obj + 0x398) = 0.0f;
    }
    --g_liveBlockCount;
    reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
    return this;
}
// 0x0064B6E0 - state predicate: true when the +0x810 word matches the 0xE00
// mask or bit 7/6, or when the +0x484 handle's +0x24 state is 0x4F.
// @lift 0064B6E0
// @this ecx
// @class clMakeCarBase
// @delegated 0x24 (second-level: state word of the object at +0x484)
// @branches 5
// @indirect 0
bool clMakeCarBase::IsStateGateOpen()
{
    uint32_t flags = m_u32_810;
    if (flags & 0xE00)
        return true;
    if ((flags >> 7) & 1)
        return true;
    if ((flags >> 6) & 1)
        return true;
    void *handle = reinterpret_cast<void *>(m_handle_484);
    return handle && *reinterpret_cast<uint32_t *>(static_cast<char *>(handle) + 0x24) == 0x4F;
}
// 0x0065CBC0 - when 0x00655410 reports the lock is free, runs
// __RTDynamicCast on the +0x480 handle (source type 0x00AA1BFC, target type
// 0x00AA1F34) and sets byte +0x50 on the result.
// @lift 0065CBC0
// @this ecx
// @class clMakeCarBase
// @extra 0x480 (read through esi after "mov esi, ecx")
// @branches 2
// @indirect 0
void clMakeCarBase::CallDynamicCastMessage()
{
    if (clMakeCarBase__test_lock_bits(this))
        return;
    void *handle = reinterpret_cast<void *>(m_condition_handle);
    void *target = thunk_rtdynamiccast_008F1CD2(handle, 0, g_rtti_AA1BFC, g_rtti_AA1F34, 0);
    if (target)
        *reinterpret_cast<uint8_t *>(static_cast<char *>(target) + 0x50) = 1;
}
// 0x00660120 - resets the six 0/-1 global pairs at 0x00EAEDC0, decrements
// the live-block counter and frees the guest object passed in ESI; returns it.
// @lift 00660120
// @this esi
// @class clMakeCarBase
// @branches 0
// @indirect 1
void *clMakeCarBase::ReleaseGlobalPairTable()
{
    --g_liveBlockCount;
    for (int i = 0; i < 12; i += 2) {
        g_carGlobalPairs[i] = 0;
        g_carGlobalPairs[i + 1] = 0xFFFFFFFFu;
    }
    reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
    return this;
}
// 0x00486990 - copies the vec3 at entry+0xB8 into entry+0xC4 and stores src
// into entry+0xB8; the entry is table + index*0xF8 (ret 4).
// @lift 00486990
// @this eax
// @class clCarTableEntry
// @branches 0
// @indirect 0
void CopyEntryVec3(int index, clCarTableEntry *table, const uint32_t *src)
{
    clCarTableEntry *entry = &table[index];
    entry->m_prev_x = entry->m_x;
    entry->m_prev_y = entry->m_y;
    entry->m_prev_z = entry->m_z;
    entry->m_x = src[0];
    entry->m_y = src[1];
    entry->m_z = src[2];
}
// 0x00672B00 - maps a car id to a table index: 0x49 -> 0x32, 0x4E -> 0x41,
// otherwise the first match in the 0x50-entry table at 0x00996AD0, else 0x50.
// @lift 00672B00
// @branches 4
// @indirect 0
int32_t CarIdToIndex(uint32_t carId)
{
    if (carId == 0x49)
        return 0x32;
    if (carId == 0x4E)
        return 0x41;
    for (int32_t i = 0; i < 0x50; ++i) {
        if (g_carIdTable[i] == carId)
            return i;
    }
    return 0x50;
}
// 0x006495A0 - returns &entries[value % count] with a 20-byte entry stride;
// count = [[[0x00EAEE80]+0x4C]+4]+4, and the lift divides by 0 when the count
// array is null. Guest ECX is the slot table at [0x00EAEE80]+0x4C.
// @lift 006495A0
// @this ecx
// @class clCarSlotTable
// @extra 0x0 (base field: the lift prints rd32((reg)) with no offset)
// @branches 1
// @indirect 0
void *clCarSlotTable::IndexToEntry(const int32_t *value)
{
    clCarSlotTable *table = reinterpret_cast<clCarSlotTable *>(static_cast<char *>(g_carGlobal) + 0x4C);
    void *countArray = table->m_countArray;
    int32_t divisor = 0;
    if (countArray) {
        void *a = *reinterpret_cast<void **>(static_cast<char *>(countArray) + 4);
        divisor = *reinterpret_cast<int32_t *>(static_cast<char *>(a) + 4);
    }
    int32_t remainder = *value % divisor;
    return static_cast<char *>(table->m_entries) + remainder * 20;
}
// 0x00431240 - returns &entries[value % count] (20-byte stride); count is
// [[[this]+4]+4] when [this] is set, else the lift divides by the zeroed ECX.
// @lift 00431240
// @this esi
// @class clCarSlotTable
// @extra 0x0 (base field: the lift prints rd32((reg)) with no offset)
// @branches 1
// @indirect 0
void *clCarSlotTable::EntryForValue(const int32_t *value)
{
    int32_t divisor = 0;
    if (m_countArray) {
        void *a = *reinterpret_cast<void **>(static_cast<char *>(m_countArray) + 4);
        divisor = *reinterpret_cast<int32_t *>(static_cast<char *>(a) + 4);
    }
    int32_t remainder = *value % divisor;
    return static_cast<char *>(m_entries) + remainder * 20;
}
// 0x006581A0 - tests bit (6 % +0xD4) then bit (7 % +0xD4) in the table at
// +0xD0; when both are clear calls 0x00658290 with (this - 0x1C) in EDI (ret 4).
// The quotient is preserved as lifted: 6 and 7 over the divisor.
// @lift 006581A0
// @this esi   (esi = ecx at entry)
// @class clMakeCarBase
// @branches 2
// @indirect 0
void clMakeCarBase::SetTwoBits(uint32_t unused)
{
    (void)unused;
    uint32_t divisor = m_value_d4;
    uint32_t quotient = 6 / divisor;
    uint32_t bit = 1u << (6 % divisor);
    uint32_t *table = reinterpret_cast<uint32_t *>(m_ptr_d0);
    if (table[quotient] & bit)
        return;
    uint32_t quotient2 = 7 / divisor;
    uint32_t bit2 = 1u << (7 % divisor);
    if (table[quotient2] & bit2)
        return;
    clmakecarbase__00658290(reinterpret_cast<char *>(this) - 0x1C);
}
// 0x00838130 - fills a 0x40-byte transform: zeros the floats at +0x04..+0x38
// (in the lifted order), sets +0x3C = 1.0, +0x00 = f0, +0x14 = f1, +0x28 = f2.
// The object identity is unknown; it is modelled as a float array passed in EAX.
// @lift 00838130
// @branches 0
// @indirect 0
void BuildTransform40(float *out, float f0, float f1, float f2)
{
    out[0x38 / 4] = 0.0f;
    out[0x34 / 4] = 0.0f;
    out[0x30 / 4] = 0.0f;
    out[0x2C / 4] = 0.0f;
    out[0x24 / 4] = 0.0f;
    out[0x20 / 4] = 0.0f;
    out[0x1C / 4] = 0.0f;
    out[0x18 / 4] = 0.0f;
    out[0x10 / 4] = 0.0f;
    out[0x0C / 4] = 0.0f;
    out[0x08 / 4] = 0.0f;
    out[0x04 / 4] = 0.0f;
    out[0x3C / 4] = 1.0f;
    out[0x00 / 4] = f0;
    out[0x14 / 4] = f1;
    out[0x28 / 4] = f2;
}
// 0x00655EA0 - when +0xCC exists and +0xC3C is 5: copies the three dwords
// +0x36C/+0x370/+0x374 to +0x378/+0x37C/+0x380, then refills them from
// copy_vec3_from_nested([+0xCC], &local).
// @lift 00655EA0
// @this esi   (esi = ecx at entry)
// @class clMakeCarBase
// @branches 2
// @indirect 0
void clMakeCarBase::RefreshVec3()
{
    if (!m_ptr_cc)
        return;
    if (m_u32_C3C != 5)
        return;
    m_v378 = m_v36C;
    m_v37C = m_v370;
    m_v380 = m_v374;
    uint32_t local[3];
    copy_vec3_from_nested(reinterpret_cast<void *>(m_ptr_cc), local);
    m_v36C = local[0];
    m_v370 = local[1];
    m_v374 = local[2];
}
// 0x00625970 - returns the car-table entry for an id: base 0x00EAED9C plus
// id*17 dwords plus 0x4F0. The id arrives in EAX.
// @lift 00625970
// @this eax
// @branches 0
// @indirect 0
void *GetCarTableEntry(uint32_t id)
{
    return static_cast<char *>(g_carTableBase) + id * 17 * 4 + 0x4F0;
}
// 0x00873EC0 - returns the float at [inner+0x72C], divided by the float at
// [scaleOwner+0x4D4] when that is greater than the double at 0x00A176A0,
// where inner = [object] and scaleOwner = [inner+0x6C]. Object arrives in EAX.
// @lift 00873EC0
// @branches 1
// @indirect 0
float CarScaleRatio(void *object)
{
    void *inner = *reinterpret_cast<void **>(object);
    void *scaleOwner = *reinterpret_cast<void **>(static_cast<char *>(inner) + 0x6C);
    float value = *reinterpret_cast<float *>(static_cast<char *>(inner) + 0x72C);
    float scale = *reinterpret_cast<float *>(static_cast<char *>(scaleOwner) + 0x4D4);
    if (static_cast<double>(scale) > g_double_A176A0)
        value /= scale;
    return value;
}
// 0x0065B840 - index = ([0x00EB8FA8] % 3) % 3; calls vtable slot 0x28 (+0xA0)
// with the float at [[[0x00EAED9C]+0x1DC] + index*72].
// @lift 0065B840
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 1
void clMakeCarBase::CallSlot40()
{
    int32_t index = g_counter_EB8FA8;
    index %= 3;
    index %= 3;
    uint8_t *table = static_cast<uint8_t *>(
        *reinterpret_cast<void **>(static_cast<char *>(g_carTableBase) + 0x1DC));
    float value = *reinterpret_cast<float *>(table + index * 72);
    void **vtable = *reinterpret_cast<void ***>(this);
    void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>(vtable[0x28]);
    fn(this, value);
}
// 0x00668610 - reports whether the +0x848 audio object (or the +0x85C effect
// object through 0x0064B720) reports a non-zero byte at +0x1D after its
// vtable slot 7 (+0x1C) runs. Guest object in ESI.
// @lift 00668610
// @this esi
// @class clMakeCarBase
// @branches 3
// @indirect 2
bool clMakeCarBase::CheckAudioState()
{
    if (m_audio_handle) {
        void *audio = reinterpret_cast<void *>(m_audio_handle);
        void **vtable = *reinterpret_cast<void ***>(audio);
        void *(*fn)(void *) = reinterpret_cast<void *(*)(void *)>(vtable[7]);
        void *result = fn(audio);
        return *reinterpret_cast<uint8_t *>(static_cast<char *>(result) + 0x1D) != 0;
    }
    if (m_effect_handle) {
        if (helper_clItemObsess_0064B720()) {
            void *object = reinterpret_cast<void *>(helper_clItemObsess_0064B720());
            void **vtable = *reinterpret_cast<void ***>(object);
            void *(*fn)(void *) = reinterpret_cast<void *(*)(void *)>(vtable[7]);
            void *result = fn(object);
            return *reinterpret_cast<uint8_t *>(static_cast<char *>(result) + 0x1D) != 0;
        }
    }
    return false;
}
// 0x00656080 - forwards the float argument to vtable slot 13 (+0x34) of the
// +0x848 audio object and of the +0x85C effect object when present (ret 4).
// @lift 00656080
// @this esi   (esi = ecx at entry)
// @class clMakeCarBase
// @branches 2
// @indirect 2
void clMakeCarBase::ForwardFloatToSlots(float value)
{
    if (m_audio_handle) {
        void *audio = reinterpret_cast<void *>(m_audio_handle);
        void **vtable = *reinterpret_cast<void ***>(audio);
        void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>(vtable[13]);
        fn(audio, value);
    }
    if (m_effect_handle) {
        void *effect = reinterpret_cast<void *>(m_effect_handle);
        void **vtable = *reinterpret_cast<void ***>(effect);
        void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>(vtable[13]);
        fn(effect, value);
    }
}
// 0x0067E050 - true when the id in EAX is in 0x2A..0x36 inclusive.
// @lift 0067E050
// @branches 13
// @indirect 0
bool IsIdInRange36(uint32_t id)
{
    return id >= 0x2A && id <= 0x36;
}
// 0x006CF520 - false when +0xC4 is -1; otherwise true only when the float at
// +0xB0 is unordered against 0.0, +0xBC is positive and +0xB4 is unordered.
// @lift 006CF520
// @this ecx
// @class clMakeCarBase
// @extra 0xB0 0xB4 (x87 loads: the checker only measures integer rd/wr)
// @branches 4
// @indirect 0
bool clMakeCarBase::CheckB0BCB4()
{
    if (m_value_c4 == 0xFFFFFFFF)
        return false;
    float first = *reinterpret_cast<float *>(&m_counter_b0);
    if (first == first) // ordered against 0.0
        return false;
    if (static_cast<int32_t>(m_value_bc) <= 0)
        return false;
    float second = *reinterpret_cast<float *>(&m_dwords_0B4[0]);
    return second != second;
}
// 0x006D5820 - returns [ [this+0xF0] + 0x40 ] when the +0x68 object exists
// and its +0x810 word has 0x600 set, else [ [this+0xF0] + 0x3C ].
// @lift 006D5820
// @this ecx
// @class clMakeCarBase
// @branches 2
// @indirect 0
float clMakeCarBase::GetFloatFromF0()
{
    void *owner = reinterpret_cast<void *>(m_ptr_68);
    uint8_t *source = reinterpret_cast<uint8_t *>(m_flag_array_count);
    if (owner && (*reinterpret_cast<uint32_t *>(static_cast<char *>(owner) + 0x810) & 0x600))
        return *reinterpret_cast<float *>(source + 0x40);
    return *reinterpret_cast<float *>(source + 0x3C);
}
// 0x00648B70 - when [this] is non-zero: copies the 0x7C-byte block from the
// global 0x00EAFF00, merges the two float pairs flagged by bits 0/1 of [this],
// writes it back and publishes 0x00EAFF44 into 0x00A5C384. Guest object in ESI.
// @lift 00648B70
// @this esi
// @class clMakeCarBase
// @branches 3
// @indirect 0
void clMakeCarBase::SyncFromGlobal()
{
    if (*reinterpret_cast<uint32_t *>(this) == 0)
        return;
    float local[0x1F];
    clCarActDamageInSky__update(g_object_EAFF00, local);
    uint32_t flags = *reinterpret_cast<uint32_t *>(this);
    if (flags & 1) {
        *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 8) = local[4];
        local[4] = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 4);
    }
    if (flags & 2) {
        *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x10) = local[1];
        local[1] = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0xC);
    }
    clCarActDamageInSky__update(local, g_object_EAFF00);
    g_float_A5C384 = g_float_EAFF44;
}
// 0x0066C380 - slot-free predicate. this arrives in EAX and is used through
// ECX = [EAX]. Fails when +0x9E4 has 0x7C1 clear, or when the +0x810 word has
// bit 2, bit 6, 0x200 or 0x400, or when the +0xD0 -> +4 -> +0xC chain's
// +0x828 byte (flat address 0x828 when the chain is null) has bit 0 clear.
// @lift 0066C380
// @this ecx
// @class clMakeCarBase
// @delegated 0x4 0x828 (second-level: words/bytes of the object reached through +0xD0)
// @branches 6
// @indirect 0
bool clMakeCarBase::IsSlotFree()
{
    if (!(m_counter_9e4 & 0x7C1))
        return false;
    uint32_t flags = m_u32_810;
    if ((flags >> 2) & 1)
        return false;
    if ((flags >> 6) & 1)
        return false;
    if (flags & 0x200)
        return false;
    if (flags & 0x400)
        return false;
    uint32_t *slot = reinterpret_cast<uint32_t *>(m_ptr_d0);
    uint32_t *chain = reinterpret_cast<uint32_t *>(slot[1]);
    uint8_t *object = chain ? reinterpret_cast<uint8_t *>(chain[3])
                           : reinterpret_cast<uint8_t *>(0x828);
    return object[0x828] & 1;
}
// 0x00689E30 - picks the entry at +0x894[+0x8A4] and, when its +0x12C/+0x128
// or +0x124 slot is not 2, passes a parameter block to 0x0068A1E0. Guest
// object in EAX (moved to ESI by the lift).
// @lift 00689E30
// @this eax
// @class clMakeCarBase
// @branches 2
// @indirect 0
void clMakeCarBase::UpdateSlotFromIndex()
{
    uint32_t index = *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(this) + 0x8A4);
    void *entry = *reinterpret_cast<void **>(reinterpret_cast<char *>(this) + 0x894 + index * 4);
    int32_t slot;
    if (*reinterpret_cast<uint32_t *>(static_cast<char *>(entry) + 0x12C) == 1)
        slot = *reinterpret_cast<int32_t *>(static_cast<char *>(entry) + 0x128);
    else
        slot = *reinterpret_cast<int32_t *>(static_cast<char *>(entry) + 0x124);
    if (slot == 2)
        return;
    struct Params {
        int32_t a;
        int32_t b;
        uint16_t c;
        float d;
        float e;
    };
    Params params;
    params.a = 2;
    params.b = 8;
    params.c = 0;
    params.d = 0.0f;
    params.e = g_float_992668;
    helper_clDrawKartObj_0068A1E0(&params);
}
// 0x0065DF70 - forwards the float argument to vtable slot 1 (+0x04) of the
// +0x480, +0x484 and +0x848 objects when present (ret 4). Guest object in ESI.
// @lift 0065DF70
// @this esi
// @class clMakeCarBase
// @branches 2
// @indirect 3
void clMakeCarBase::ForwardFloatToSlot1(float value)
{
    if (m_condition_handle) {
        void *object = reinterpret_cast<void *>(m_condition_handle);
        void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>((*reinterpret_cast<void ***>(object))[1]);
        fn(object, value);
    }
    if (m_handle_484) {
        void *object = reinterpret_cast<void *>(m_handle_484);
        void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>((*reinterpret_cast<void ***>(object))[1]);
        fn(object, value);
    }
    if (m_audio_handle) {
        void *object = reinterpret_cast<void *>(m_audio_handle);
        void (*fn)(void *, float) = reinterpret_cast<void (*)(void *, float)>((*reinterpret_cast<void ***>(object))[1]);
        fn(object, value);
    }
}
// 0x00664220 - false when bit (2 % +0xF0) or bit (0xB % +0xF0) of the +0xEC
// mask is set or when vtable slot 0x20 (+0x80) returns non-zero.
// @lift 00664220
// @this esi   (esi = ecx at entry)
// @class clMakeCarBase
// @branches 2
// @indirect 1
bool clMakeCarBase::HasSlotBits()
{
    uint32_t quotient = 2 / m_flag_array_count;
    uint32_t bit = 1u << (2 % m_flag_array_count);
    uint32_t *mask = reinterpret_cast<uint32_t *>(m_flag_array);
    if (mask[quotient] & bit)
        return false;
    quotient = 0xB / m_flag_array_count;
    bit = 1u << (0xB % m_flag_array_count);
    if (mask[quotient] & bit)
        return false;
    void **vtable = *reinterpret_cast<void ***>(this);
    bool (*fn)(void *) = reinterpret_cast<bool (*)(void *)>(vtable[0x20]);
    return fn(this) == 0;
}
// 0x0076B750 - reads the two bytes at [0x00EAEF50][index*8 + 0x218/0x219],
// scales the first through 0x0076AA20 and the double at 0x00A17738, converts
// it with __ftol2, stores the results at +0xA0/+0xAC/+0x50/+0x51 and dispatches
// the table entry at 0x00A79B28[first byte] with (&+0x50) (ret 4).
// @lift 0076B750
// @this esi
// @class clMakeCarBase
// @branches 0
// @indirect 1
void clMakeCarBase::ApplyIndexedValue(uint32_t index, float value)
{
    uint8_t byte219 = g_byteTable_EAEF50[index * 8 + 0x219];
    uint8_t byte218 = g_byteTable_EAEF50[index * 8 + 0x218];
    float scaled = static_cast<float>(clCarActDamage__vslot5_notify(byte218) * g_double_A17738);
    int32_t converted = __ftol2(scaled);
    *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0xA0) = value;
    m_lap_limit = static_cast<uint32_t>(converted);
    m_b_51 = byte219;
    *reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(this) + 0x50) = byte218;
    void (*fn)(void *, void *) =
        reinterpret_cast<void (*)(void *, void *)>(g_table_A79B28[byte218]);
    fn(this, reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x50));
}
// 0x00660180 - destructor-style release (ret 0): when the float at [this] is
// ordered and the demo object at [[0x00EAD0B0]+0x4498] exists, stores it at
// demo+0x384; then always decrements the live-block counter and frees this
// through [0x00943480], returning this. Guest object in ESI.
// @lift 00660180
// @this esi
// @class clMakeCarBase
// @branches 3
// @indirect 2
void *clMakeCarBase::ReleaseSelfToDemo()
{
    float value = *reinterpret_cast<float *>(this);
    if (value == value) {
        void *demo = g_gameRoot ? g_gameRoot->raceDemoObject : nullptr;
        if (demo) {
            --g_liveBlockCount;
            *reinterpret_cast<float *>(static_cast<char *>(demo) + 0x384) = value;
            reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
            return this;
        }
    }
    --g_liveBlockCount;
    reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
    return this;
}
// 0x00881BB0 - builds a contact transform (0x0087E540) and zeroes nine dwords
// at +0x10/+0x14/+0x18, +0x34/+0x38/+0x3C and +0x4C/+0x50/+0x54. The lift
// round-trips each fldz through a stack local; the net store is 0.0f.
// @lift 00881BB0
// @this esi
// @class clMakeCarBase
// @branches 0
// @indirect 0
void clMakeCarBase::ResetTransformFloats()
{
    car_contact_transform_build_0087E540();
    taskNext = nullptr;
    taskField14 = 0;
    *reinterpret_cast<uint32_t *>(&taskFlags) = 0;
    taskPad34 = 0;
    *reinterpret_cast<uint32_t *>(&field_38) = 0;
    field_3C = 0;
    m_quat_x = 0.0f;
    m_quat_y = 0.0f;
    m_quat_z = 0.0f;
}
// 0x006D57B0 - returns the float at [[+0xF0]+0x18] when the +0x68 object
// exists and its +0x810 word has 0x600 set, else [[+0xF0]+0x14], multiplied
// by [[+0xF8]+4] or by 1.0 when the +0xF8 pointer is null.
// @lift 006D57B0
// @this ecx
// @class clMakeCarBase
// @branches 3
// @indirect 0
float clMakeCarBase::GetScaledValue()
{
    float value;
    void *owner = reinterpret_cast<void *>(m_ptr_68);
    if (owner && (*reinterpret_cast<uint32_t *>(static_cast<char *>(owner) + 0x810) & 0x600))
        value = *reinterpret_cast<float *>(reinterpret_cast<char *>(m_flag_array_count) + 0x18);
    else
        value = *reinterpret_cast<float *>(reinterpret_cast<char *>(m_flag_array_count) + 0x14);
    void *scale = reinterpret_cast<void *>(m_ptr_f8);
    if (scale)
        value *= *reinterpret_cast<float *>(static_cast<char *>(scale) + 4);
    else
        value *= 1.0f;
    return value;
}
// 0x00676BF0 - when +0x0C is set: stores the float argument at +0x310 of
// +0x894[+0x8A4] after 0x00682F80, then stores it at +0x164 of the +0x08
// object when that exists (ret 4). Guest object in EAX (moved to ESI).
// @lift 00676BF0
// @this esi   (esi = eax at entry)
// @class clMakeCarBase
// @branches 2
// @indirect 0
void clMakeCarBase::StoreSubValue(float value)
{
    void *sub = taskPrev;
    if (sub) {
        uint32_t index = *reinterpret_cast<uint32_t *>(static_cast<char *>(sub) + 0x8A4);
        void *entry = *reinterpret_cast<void **>(static_cast<char *>(sub) + 0x894 + index * 4);
        kart_transform_helper_00682F80(entry, value);
        uint32_t index2 = *reinterpret_cast<uint32_t *>(static_cast<char *>(sub) + 0x8A4);
        void *entry2 = *reinterpret_cast<void **>(static_cast<char *>(sub) + 0x894 + index2 * 4);
        *reinterpret_cast<float *>(static_cast<char *>(entry2) + 0x310) = value;
    }
    void *next = reinterpret_cast<void *>(taskState);
    if (next)
        *reinterpret_cast<float *>(static_cast<char *>(next) + 0x164) = value;
}
// 0x006581F0 - returns 0 when +0x818 is ordered against 0.0; otherwise 3 when
// +0x868 is unordered and >= +0x86C, else a switch on the +0x484 handle's
// +0x24 state (0x2E..0x4F): selector table 0x0065826C -> {3, 1, 2}.
// @lift 006581F0
// @this ecx
// @class clMakeCarBase
// @extra 0x818 0x868 0x86C (x87 loads: the checker only measures integer rd/wr)
// @branches 8 (5 conditional jumps + the 3-case jump table)
// @indirect 0
int32_t clMakeCarBase::GetStateFromFloats()
{
    float first = *reinterpret_cast<float *>(m_floats_818);
    if (first == first)
        return 0;
    float b = m_f868;
    float c = m_f86C;
    if (b != b && b >= c)
        return 3;
    void *handle = reinterpret_cast<void *>(m_handle_484);
    if (!handle)
        return 2;
    uint32_t index = *reinterpret_cast<uint32_t *>(static_cast<char *>(handle) + 0x24) - 0x2E;
    if (index > 0x21)
        return 2;
    uint8_t selector = g_byteTable_65826C[index];
    // The guest jumps through g_jumpTable_658260[selector] to three shared returns.
    (void)g_jumpTable_658260[selector];
    switch (selector) {
    case 0:
        return 3;
    case 1:
        return 1;
    default:
        return 2;
    }
}
// 0x0065D070 - calls vtable slot 0x42 (+0x108) with (0x3A, 0).
// @lift 0065D070
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 1
void clMakeCarBase::CallSlot42CaseA()
{
    CallSlot42(0x3A);
}
// 0x0065D080 - calls vtable slot 0x42 (+0x108) with (0x3B, 0).
// @lift 0065D080
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 1
void clMakeCarBase::CallSlot42CaseB()
{
    CallSlot42(0x3B);
}
// 0x0065D090 - calls vtable slot 0x42 (+0x108) with (0x3C, 0).
// @lift 0065D090
// @this ecx
// @class clMakeCarBase
// @branches 0
// @indirect 1
void clMakeCarBase::CallSlot42CaseC()
{
    CallSlot42(0x3C);
}
// Shared body of 0x0065D070/D080/D090: dispatch vtable slot 0x42 with
// (code, 0). No guest VA of its own (the three bodies differ only in code).
void clMakeCarBase::CallSlot42(uint32_t code)
{
    void **vtable = *reinterpret_cast<void ***>(this);
    void (*fn)(void *, uint32_t, uint32_t) =
        reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(vtable[0x42]);
    fn(this, code, 0);
}
// 0x0066F300 - calls 0x0066E8F0 on (other+0x1C) with the +0xF8 object in
// EDX, then 0x00671DC0 on this with other in EAX. Guest this in EDI.
// @lift 0066F300
// @this edi
// @class clMakeCarBase
// @branches 0
// @indirect 0
void clMakeCarBase::CallSubObjects(clMakeCarBase *other)
{
    void *object = reinterpret_cast<void *>(m_ptr_f8);
    clmakecarbase_effect__0066E8F0(reinterpret_cast<char *>(other) + 0x1C, object);
    clMakeCarBase__helper_00671DC0(this, other);
}
// 0x0068D830 - byte at +4 of m_table[m_index_124 or m_index_128] (index
// selected by m_index_12C); guest object in EAX.
// @lift 0068D830
// @this eax
// @class CarEntryIndexView
// @delegated 0x4 (second-level: byte at +4 of the selected table entry)
// @branches 1
// @indirect 0
uint8_t GetTableByte(CarEntryIndexView *view)
{
    uint32_t index;
    if (view->m_index_12C == 0)
        index = view->m_index_124;
    else
        index = view->m_index_128;
    void *entry = reinterpret_cast<void *>(view->m_table[index]);
    return *reinterpret_cast<uint8_t *>(static_cast<char *>(entry) + 4);
}
// 0x00874140 - copies the three dwords at src into +0x554/+0x558/+0x55C of
// the object reached through [[object]+0x6C]; identity unknown.
// @lift 00874140
// @branches 0
// @indirect 0
void CopyTargetVec3(void *object, const uint32_t *src)
{
    uint8_t *inner = *reinterpret_cast<uint8_t **>(object);
    uint8_t *target = *reinterpret_cast<uint8_t **>(inner + 0x6C);
    *reinterpret_cast<uint32_t *>(target + 0x554) = src[0];
    *reinterpret_cast<uint32_t *>(target + 0x558) = src[1];
    *reinterpret_cast<uint32_t *>(target + 0x55C) = src[2];
}
// 0x00658070 - when bit (2 % +0xF0) or bit (0xB % +0xF0) of the +0xEC mask is
// set the divisor becomes the float at 0x00992668; then, when +0x890 exists,
// calls 0x0066EBE0 with (this = +0x890, ecx arg, 1/divisor, value) (ret 0xC).
// @lift 00658070
// @this esi   (esi = eax at entry)
// @class clMakeCarBase
// @extra 0x0 (base field: lea/rd without offset is not measured) 
// @branches 3
// @indirect 0
void clMakeCarBase::DispatchMaskedValue(float divisor, uint32_t b, float value)
{
    uint32_t quotient = 2 / m_flag_array_count;
    uint32_t bit = 1u << (2 % m_flag_array_count);
    uint32_t *mask = reinterpret_cast<uint32_t *>(m_flag_array);
    bool set = (mask[quotient] & bit) != 0;
    if (!set) {
        quotient = 0xB / m_flag_array_count;
        bit = 1u << (0xB % m_flag_array_count);
        set = (mask[quotient] & bit) != 0;
    }
    if (set)
        divisor = g_float_992668;
    void *target = reinterpret_cast<void *>(m_ptr_890);
    if (!target)
        return;
    clPlayerCar__helper_0066EBE0(target, b, 1.0f / divisor, value);
}
// 0x00662D90 - damage-state notification (ret 8): gated by +0xD4 -> [0],
// +0x348 and the first stack arg; forwards to 0x0061EC00 and, for state 5,
// sets +0x1B0 on [+0xD4] -> [0].
// @lift 00662D90
// @this edi   (edi = ecx at entry)
// @class clMakeCarBase
// @branches 8
// @indirect 0
void clMakeCarBase::NotifyDamageState(uint32_t state, float value)
{
    uint32_t *handle = reinterpret_cast<uint32_t *>(m_value_d4);
    if (!handle)
        return;
    if (!handle[0])
        return;
    if (!m_config_348)
        return;
    uint32_t arg = 0;
    if (state == 0 || state == 1 || state == 3) {
        if (m_b_46D == 0)
            arg = 2;
    }
    clRaceCameraBase__member_0061EC00(reinterpret_cast<void *>(handle[0]), state, arg, value);
    if (state != 5)
        return;
    uint32_t *object = reinterpret_cast<uint32_t *>(m_value_d4);
    uint32_t *inner = reinterpret_cast<uint32_t *>(*object);
    inner[0x6C] = 1;
}
namespace {

// One 0x30-byte entry of the table at [0xEAEDA0] (entry n starts at
// g_entryBase_EAEDA0 + n*0x30 + 0x6470). Only the two floats the lift reads
// are named.
struct CarEntrySample {
    uint8_t pad_0000[0x8]; // +0x0000
    float m_value_08;     // +0x0008 rate-like sample
    float m_value_0C;     // +0x000C phase-like sample
};

// Partial view of the effect objects at +0xE8 / +0x2C8 (identity unknown):
// only the float written by 0x006571C0 is named.
struct CarEffectObjectView {
    uint8_t pad_0000[0x134]; // +0x0000
    float m_value_134;      // +0x0134
};

// Byte selector read from 0x0065E658 (0x66 entries, PE .text). State
// (sub-object +0x44, range 3..0x68) indexes it; the value selects one of the
// three targets in the dword table at 0x0065E64C:
//   0 -> 0x0065E632 (return false), 1 -> 0x0065E636 (query slot 22),
//   2 -> 0x0065E648 (return true).
const uint8_t kSlotStateSelector[0x66] = {
    0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x01,
};
// Recovered from cont-kart3: the id selector table.
const uint8_t kIdSelector[0x74] = {
    0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
};
} // namespace
// 0x0065E5F0 - slot-state gate. When the +0xC44 sub-object exists and the
// 0x00EAEE9C global accepts the +0xC48 value, the sub-object's +0x44 state
// (3..0x68) selects a handler through the byte table at 0x0065E658: most
// states return true, states 3, 67, 68 and 75 return false, and states 15 and
// 102 query vtable slot 22 of the sub-object and return its negation.
// @lift 0065E5F0
// @this eax (this arrives in ecx and is moved to eax)
// @class clMakeCarBase
// @branches 7
// @indirect 2
bool clMakeCarBase::CheckCarSlotState()
{
    void *slotObject = reinterpret_cast<void *>(m_u32_C44);
    if (!slotObject)
        return true;
    if (g_object_EAEE9C != 0) {
        clGlobalEAEE9CView *global = reinterpret_cast<clGlobalEAEE9CView *>(g_object_EAEE9C);
        if (!global->Slot12(m_u32_C48))
            return true;
    }
    uint32_t state = *reinterpret_cast<uint32_t *>(static_cast<char *>(slotObject) + 0x44) - 3;
    if (state > 0x65)
        return true;
    switch (kSlotStateSelector[state]) {
    case 0:
        return false;
    case 1:
        return !reinterpret_cast<clCarSlotStateView *>(slotObject)->Slot22();
    default:
        return true;
    }
}
// 0x0067C350 - copies a five-dword anchor from `source` into the +0x1A8 plane
// after resolving one entry of the +0x114 table and asking its vtable slot 3.
// The index is source[0]: -1 selects the +0x124/+0x128 index pair (the +0x128
// one when the +0x12C selector is non-zero), anything else indexes directly.
// The lift has no null check, so a null table or entry still dereferences.
// @lift 0067C350
// @this esi
// @class clMakeCarBase
// @branches 4
// @indirect 1
void clMakeCarBase::SetAnchor5Dword(const uint32_t *source)
{
    uint32_t *entries = reinterpret_cast<uint32_t *>(m_ptr_114);
    if (entries) {
        int32_t index = static_cast<int32_t>(source[0]);
        if (index != -1) {
            entries = reinterpret_cast<uint32_t *>(entries[index]);
        } else if (m_index_12C != 0) {
            entries = reinterpret_cast<uint32_t *>(entries[m_index_128]);
        } else {
            entries = reinterpret_cast<uint32_t *>(entries[m_index_124]);
        }
    }
    if (!reinterpret_cast<clAnchorTarget *>(entries)->Slot3())
        return;
    m_anchor_1A8 = source[0];
    m_anchor_1AC = source[1];
    m_anchor_1B0 = source[2];
    m_anchor_1B4 = source[3];
    m_anchor_1B8 = source[4];
    m_flag_1BC = 1;
}
// 0x008F1550 - gate on a type tag 0x876500, the 0x00EAF507 byte, the
// 0x00EAFA0C id, a zero +0x10 byte and a non-null +0x04 owner whose vtable
// slot 2 must succeed; then forwards the three float arguments as a vec3 to
// 0x008ED120 with the 4CC 'velo' ("velocity"). Returns 0x80000019 when the
// gate fails, else 0x008ED120's result. The guest object arrives in EAX.
// @lift 008F1550
// @this esi (object arrives in eax)
// @class CarSubObjectView
// @branches 6
// @indirect 1
uint32_t ProbeCarSubobjectVelocity(CarSubObjectView *object, float x, float y, float z)
{
    if (object->m_tag != 0x876500)
        return 0x80000019;
    if (g_flag_EAF507 == 0)
        return 0x80000019;
    if (object->m_id != g_id_EAFA0C)
        return 0x80000019;
    if (object->m_flag_10 != 0)
        return 0x80000019;
    if (object->m_owner == 0)
        return 0x80000019;
    if (!reinterpret_cast<clProbeTarget *>(object->m_owner)->Slot2())
        return 0x80000019;
    const float vec[3] = { x, y, z };
    return sub_008ED120(reinterpret_cast<void *>(object->m_owner), vec, 0x6F6C6576); // 'velo'
}
// 0x008F15E0 - identical gate to 0x008F1550; forwards with the 4CC 'pos '
// ("position") instead.
// @lift 008F15E0
// @this esi (object arrives in eax)
// @class CarSubObjectView
// @branches 6
// @indirect 1
uint32_t ProbeCarSubobjectPosition(CarSubObjectView *object, float x, float y, float z)
{
    if (object->m_tag != 0x876500)
        return 0x80000019;
    if (g_flag_EAF507 == 0)
        return 0x80000019;
    if (object->m_id != g_id_EAFA0C)
        return 0x80000019;
    if (object->m_flag_10 != 0)
        return 0x80000019;
    if (object->m_owner == 0)
        return 0x80000019;
    if (!reinterpret_cast<clProbeTarget *>(object->m_owner)->Slot2())
        return 0x80000019;
    const float vec[3] = { x, y, z };
    return sub_008ED120(reinterpret_cast<void *>(object->m_owner), vec, 0x20736F70); // 'pos '
}
// 0x0067DF40 - state classifier. Returns 0, 1, 2 or 4 for the index in EAX;
// ECX is untouched (the anchor callers re-read their +0x12C selector after
// the call). The three non-zero groups are the state sets the callers test.
// @lift 0067DF40
// @branches 30
// @indirect 0
uint32_t sub_0067DF40(uint32_t index)
{
    switch (index) {
    case 1: case 6: case 7: case 0xE: case 0xF: case 0x15: case 0x1F:
    case 0x24: case 0x25: case 0x19:
        return 0;
    case 2: case 8: case 9: case 0x10: case 0x11: case 0x16: case 0x20:
    case 0x26: case 0x27: case 0x1A:
        return 1;
    case 3: case 0xA: case 0xB: case 0x12: case 0x13: case 0x17: case 0x21:
    case 0x28: case 0x29: case 0x1B:
        return 2;
    default:
        return 4;
    }
}
// 0x0067BC10 - anchor message 0x37. Disabled in states 9/0xB; the +0x12C
// selector picks the +0x128 or +0x124 index, which must classify as 4 and
// must not be a car id in 0x2A..0x36; then queues descriptor {0x37, 8, 0,
// 0.0f, [0x00992668]} through SetAnchor5Dword.
// @lift 0067BC10
// @this esi
// @class clMakeCarBase
// @branches 6
// @indirect 0
void clMakeCarBase::QueueAnchorCommand37()
{
    uint32_t state = m_state_1C0;
    if (state == 0xB || state == 9)
        return;
    uint32_t selector = m_index_12C;
    uint32_t index = (selector == 1) ? m_index_128 : m_index_124;
    if (sub_0067DF40(index) != 4)
        return;
    index = (selector == 1) ? m_index_128 : m_index_124;
    if (IsIdInRange36(index))
        return;
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x37;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0.0f;
    descriptor.m_field10 = g_float_992668;
    SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x0067BD40 - anchor message 0x39; same gate as 0x0067BC10.
// @lift 0067BD40
// @this esi
// @class clMakeCarBase
// @branches 6
// @indirect 0
void clMakeCarBase::QueueAnchorCommand39()
{
    uint32_t state = m_state_1C0;
    if (state == 0xB || state == 9)
        return;
    uint32_t selector = m_index_12C;
    uint32_t index = (selector == 1) ? m_index_128 : m_index_124;
    if (sub_0067DF40(index) != 4)
        return;
    index = (selector == 1) ? m_index_128 : m_index_124;
    if (IsIdInRange36(index))
        return;
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x39;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0.0f;
    descriptor.m_field10 = g_float_992668;
    SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x0067BDD0 - anchor message 0x3A. Same gate as 0x0067BC10, plus: the
// +0x1BC anchor-valid flag must be clear. The descriptor comes from
// sub_00677930 and only its code (0x3A) and +0x08 word are overridden.
// @lift 0067BDD0
// @this esi
// @class clMakeCarBase
// @branches 7
// @indirect 0
void clMakeCarBase::QueueAnchorCommand3A()
{
    uint32_t state = m_state_1C0;
    if (state == 0xB || state == 9)
        return;
    uint32_t selector = m_index_12C;
    uint32_t index = (selector == 1) ? m_index_128 : m_index_124;
    if (sub_0067DF40(index) != 4)
        return;
    index = (selector == 1) ? m_index_128 : m_index_124;
    if (IsIdInRange36(index))
        return;
    if (m_flag_1BC != 0)
        return;
    AnchorDescriptor descriptor;
    sub_00677930(&descriptor);
    descriptor.m_code = 0x3A;
    descriptor.m_field8 = 0;
    SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x00689D20 - picks the +0x894 element at index +0x8A4, resolves its
// +0x124/+0x128 anchor by the +0x12C selector and, unless that is 1, fills the
// 0x14-byte descriptor {1, 8, byte, 0.0f, [0x00992668]} and passes it to
// 0x0068A1E0. The byte is [0x9932AC + index], or [0x995620 + [this+0x228]]
// when the index is zero.
// @lift 00689D20
// @this esi (object arrives in eax)
// @class clMakeCarBase
// @extra 0x894 (indexed element access [esi + eax*4 + 0x894])
// @branches 3
// @indirect 0
void clMakeCarBase::DispatchSlotAnchor()
{
    uint32_t index = m_index_8A4;
    uint32_t entry = reinterpret_cast<uint32_t *>(m_ptr_894)[index];
    uint32_t selector = 1;
    uint32_t anchor;
    if (*reinterpret_cast<uint32_t *>(entry + 0x12C) == selector)
        anchor = *reinterpret_cast<uint32_t *>(entry + 0x128);
    else
        anchor = *reinterpret_cast<uint32_t *>(entry + 0x124);
    if (anchor == selector)
        return;
    AnchorDescriptor descriptor;
    descriptor.m_code = selector;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0.0f;
    descriptor.m_field10 = g_float_992668;
    if (index != 0)
        descriptor.m_field8 = g_byteTable_9932AC[index];
    else
        descriptor.m_field8 = g_byteTable_995620[m_ptr_228];
    helper_clDrawKartObj_0068A1E0(&descriptor);
}
// 0x0066E010 - timer/bit-slot update (ret 4, one float argument). When bit
// (6 % [+0xA0]) of the mask at [+0x9C] is set, accumulates the argument into
// the +0xDC float and, once it is >= [0x00990F70], follows the +0 link to
// [[+0xCC]] and compares [0xA17D3C] with [[inner]+0x72C]. If the constant is
// smaller, 0x00658F50 is queried and 0x006696F0 is called with the +0x6D8 block,
// the result, 1 on the stack and the +0x348 byte in CL (EDX = 0xF4).
// @lift 0066E010
// @this esi
// @class clEffectTimerView
// @extra 0x0 0xDC (the [this] read has no +0 offset in the lift text; +0xDC is x87-only)
// @branches 3
// @indirect 0
void UpdateSlotTimer(clEffectTimerView *timer, float delta)
{
    uint32_t quotient = 6 / timer->m_divisor_A0;
    uint32_t remainder = 6 % timer->m_divisor_A0;
    uint32_t mask = 1u << (remainder & 31);
    if ((reinterpret_cast<uint32_t *>(timer->m_array_9C)[quotient] & mask) == 0)
        return;
    timer->m_accum_DC += delta;
    if (!(timer->m_accum_DC >= g_float_990F70))
        return;
    uint32_t link = timer->m_link_00;
    uint32_t inner = *reinterpret_cast<uint32_t *>(link + 0xCC);
    float value = *reinterpret_cast<float *>(*reinterpret_cast<uint32_t *>(inner) + 0x72C);
    if (g_float_A17D3C < value) {
        uint32_t result = sub_00658F50();
        uint32_t ecxArg = (link & ~0xFFu) | *reinterpret_cast<uint8_t *>(link + 0x348);
        sub_006696F0(timer, reinterpret_cast<void *>(link + 0x6D8), result, 1, ecxArg);
    }
}
// 0x00671850 - releases the audio handle at +0x848 (slot 3 with this, then
// slot 0 with 1 and clear), the effect object at +0x85C (slot 3 on its inner
// pointer, then 0x00642870(1) when still present), resets +0x84C to 0x50 and
// +0x850 to 0, and finally: when the +0x484 handle exists and its slot 12
// succeeds, calls slot 6 with this, then slot 0 with 1 and clears it.
// @lift 00671850
// @this esi
// @class clMakeCarBase
// @branches 8
// @indirect 6
void clMakeCarBase::ReleaseAudioHandles()
{
    if (m_audio_handle != 0) {
        reinterpret_cast<clCarHandleView *>(m_audio_handle)->Slot3(this);
        if (m_audio_handle != 0) {
            reinterpret_cast<clCarHandleView *>(m_audio_handle)->Slot0(1);
            m_audio_handle = 0;
        }
    }
    uint32_t effect = m_effect_handle;
    if (effect != 0) {
        uint32_t inner = *reinterpret_cast<uint32_t *>(effect);
        if (inner != 0) {
            reinterpret_cast<clCarHandleView *>(inner)->Slot3(this);
            if (*reinterpret_cast<uint32_t *>(effect) != 0)
                sub_00642870(1);
        }
    }
    m_audio_count = 0x50;
    m_u32_850 = 0;
    uint32_t handle = m_handle_484;
    if (handle == 0)
        return;
    if (!reinterpret_cast<clCarHandleView *>(handle)->Slot12())
        return;
    reinterpret_cast<clCarHandleView *>(m_handle_484)->Slot6(this);
    if (m_handle_484 == 0)
        return;
    reinterpret_cast<clCarHandleView *>(m_handle_484)->Slot0(1);
    m_handle_484 = 0;
}
// 0x00837D20 - out = M * v: 4x4 column-major matrix at EDX (column stride
// 0x10), vec4 at ECX, result at EAX (ret 4). The lift also zeroes the four
// output slots before overwriting them.
// @lift 00837D20
// @this eax
// @class Vec4View
// @extra 0x0 0x4 0x8 0xC (all four writes are x87 wrf32, invisible to the field check)
// @branches 0
// @indirect 0
void TransformVector4(Vec4View *out, const float *matrix, const float *vector)
{
    out->m_x = matrix[4] * vector[1] + matrix[0] * vector[0] + matrix[8] * vector[2] + matrix[12] * vector[3];
    out->m_y = matrix[5] * vector[1] + matrix[1] * vector[0] + matrix[9] * vector[2] + matrix[13] * vector[3];
    out->m_z = matrix[6] * vector[1] + matrix[2] * vector[0] + matrix[10] * vector[2] + matrix[14] * vector[3];
    out->m_w = matrix[7] * vector[1] + matrix[3] * vector[0] + matrix[11] * vector[2] + matrix[15] * vector[3];
}
// 0x0064EA30 - flag-array bit test (ret 4, object on the stack). Calls
// 0x0064EB00, builds a vector from +0x5E8 through the matrix at +0xBD0, takes
// value = [+0xBDC] * [+0x5A8], clears bit (4 % [+0xF0]) of the mask at +0xEC
// and sets it again unless 0x008323A0 (=[[0xEAF4B0]+0xEE8], float argument)
// succeeds. Returns whether the bit is set at the end.
// @lift 0064EA30
// @this ebx (object from [ebp+8])
// @class clMakeCarBase
// @extra 0x5A8 0xBDC (x87-only accesses)
// @branches 1
// @indirect 0
bool TestFlagArrayBit(void *object)
{
    clMakeCarBase *car = reinterpret_cast<clMakeCarBase *>(object);
    sub_0064EB00(car);
    float local;
    sub_00837BC0(&local, reinterpret_cast<void *>(reinterpret_cast<char *>(car) + 0xBD0),
                  reinterpret_cast<void *>(reinterpret_cast<char *>(car) + 0x5E8));
    float value = car->m_fBDC * car->m_f5A8;
    uint32_t quotient = 4 / car->m_flag_array_count;
    uint32_t remainder = 4 % car->m_flag_array_count;
    uint32_t mask = 1u << (remainder & 31);
    reinterpret_cast<uint32_t *>(car->m_flag_array)[quotient] &= ~mask;
    uint32_t inner = *reinterpret_cast<uint32_t *>(static_cast<char *>(g_object_EAF4B0) + 0xEE8);
    if (!sub_008323A0(value, inner))
        reinterpret_cast<uint32_t *>(car->m_flag_array)[quotient] |= mask;
    return (reinterpret_cast<uint32_t *>(car->m_flag_array)[quotient] & mask) != 0;
}
// Out-of-slice callee (0x00641570): float argument on the stack, incoming ECX
// pushed as a second argument, object in EAX (guest object = the caller's EBX).
void sub_00641570(clMakeCarBase *object, uint32_t ecxIn, float value);
// Batch members not reconstructed yet (0x00642B30, 0x00642870) and the
// RTTI-cast helper (0x00642230).
void sub_00642B30(clMakeCarBase *car);
void sub_00642870(uint32_t value);
void *sub_00642230(uint32_t delta, uint32_t sourceType, uint32_t targetType, uint32_t isReference);
// 0x008F1CD2 - thunk around the CRT __RTDynamicCast (argument count follows
// the guest push sequence, so the declaration is variadic).
void *thunk_rtdynamiccast_008F1CD2(void *object, ...);
void sub_00671C30(int32_t carId);
uint32_t sub_008D8570(uint32_t listHead, uint32_t size, void *request);
// Out-of-slice callees used by 0x0066B550.
void sub_008386E0(const char *file, void *context, uint32_t line);
uint32_t sub_00658EB0(uint32_t object);
void sub_005E3EB0(uint32_t context, const float *matrix); // 0x005E3EB0
void sub_008C68A1(uint32_t cookie);                      // 0x008C68A1 stack-cookie check
// Out-of-slice callee used by 0x00642B30.
void sub_00493BB0(uint32_t car, uint32_t value);
// Out-of-slice callees used by 0x006074B0.
float *sub_00837BC0(clMakeCarBase *self, float *out, uint32_t context);
int32_t sub_008F1A20(float value);                       // 0x008F1A20 (__ftol2)
void sub_00421770();
void sub_00849890(uint32_t x, uint32_t y, void *text);
void sub_0040FA40(float *vector);                        // 0x0040FA40 (vector normalize)
void sub_0076A420(uint32_t object, uint32_t code, int32_t value); // 0x0076A420
void sub_0076A1C0(uint32_t index, uint32_t code, uint32_t object, uint32_t target); // 0x0076A1C0
// Out-of-slice callees used by 0x00671F10.
void sub_006CF6B0();
void sub_00672640(clMakeCarBase *self);
uint32_t sub_00749280(uint32_t object);
void sub_0048D0A0(uint32_t a, uint32_t b, uint32_t c);
bool sub_00672750();                                    // 0x00672750
// Out-of-slice constructor used by 0x0065D1B0 (guest ECX/EAX arguments).
uint32_t sub_0063D070(uint32_t ecxArg, uint32_t eaxArg);
// Out-of-slice callees used by 0x006729C0.
void sub_006727E0(clMakeCarBase *self);
void sub_006728F0(clMakeCarBase *self);
// Out-of-slice callee used by 0x00666940.
void sub_00689650(uint32_t value, uint32_t mode);
// Out-of-slice callee used by 0x00662F30.
void sub_008745D0(uint32_t ecxValue, void *matrix, uint32_t value, float scale);
// Out-of-slice callees used by 0x0067B7B0.
bool sub_0067E050(uint32_t value);
uint32_t sub_0067C400(clMakeCarBase *self);             // 0x0067C400 anchor-level query
// Out-of-slice callee used by 0x0066EA50 (vtable slot 0 of 0x00EAEE68).
bool sub_00690760();
// Out-of-slice callees used by 0x006696F0.
uint32_t sub_00690940(uint32_t self, uint32_t arg1, uint32_t arg2);
void sub_005E3D40(uint32_t object, uint32_t context, uint32_t arg1, uint32_t arg2);
void sub_004C1920(const float *matrix, uint32_t object);
// Out-of-slice callees used by 0x00669420.
uint32_t sub_00410E40(uint32_t context, uint32_t arg, uint32_t ecxValue, float value);
void sub_008C69E3(void *object, uint32_t size, uint32_t alignment, uint32_t vtable);
void sub_005E3880(uint32_t block);
bool sub_0065E3B0(clMakeCarBase *self);                  // 0x0065E3B0
// Out-of-slice callees used by 0x006631E0.
bool sub_00405AF0(void *object);
void sub_0040F4E0();
void sub_0065FC30(clMakeCarBase *self);
void sub_0065FC60(clMakeCarBase *self);
// Out-of-slice callees used by 0x0065E460.
void sub_006896F0(uint32_t arg1, uint32_t arg2);
void sub_0065E950(clMakeCarBase *self);
void sub_00682650(uint32_t thisArg, uint32_t arg1, uint32_t arg2, uint32_t arg3);
// Reconstructed in the cont-kart2 slice (0x0064EA30, MAPPING).
bool TestFlagArrayBit(void *object);
// Out-of-slice helpers used by 0x006DEFD0.
void sub_00410140(float *out, uint32_t context, uint32_t arg);
float sub_00849DD0(float *lhs, float *rhs);
// Out-of-slice callees used by 0x00661110.
void *operator_new(uint32_t size);
void sub_0084D210();
void sub_0065E6C0(float value, uint32_t ecxValue, uint32_t eaxValue);
void sub_00656EE0(clMakeCarBase *self, uint32_t context, uint32_t arg1, uint32_t arg2);
// 0x006417F0 - clMakeCarBase vtable slot 12 (vtable +0x30): accumulates an
// angle into the float at +0xC and refreshes the cached cosine term. The
// +0x18 flags word gates the body: bit 1 set means "already updated" and
// skips everything; bit 0 set after the update marks bit 2 (dirty/refresh).
// The nested virtual call is slot 12 of the same object (vtable +0x30) and
// receives the angle plus the incoming ECX/EBX register values as stack
// arguments. When +0x28 is non-null, 0x00641570 is called with the object in
// EAX (the incoming EBX = [ebp+0xC]), ECX and the angle.
// @lift 006417F0
// @this esi
// @class clMakeCarBase
// @extra 0xC (x87-only angle accumulator)
// @branches 3
// @indirect 1
void AccumulateAngle(clMakeCarBase *self, uint32_t ecxIn, float angle, clMakeCarBase *other)
{
    using Slot12Fn = void (*)(clMakeCarBase *, float, uint32_t, clMakeCarBase *);
    if (((self->m_state_flags_18 >> 1) & 1) != 0)
        return;
    void **vtable = *reinterpret_cast<void ***>(self);
    reinterpret_cast<Slot12Fn>(vtable[12])(self, angle, ecxIn, other);
    self->m_angle_0C += angle;
    if (self->field_28 != 0)
        sub_00641570(other, ecxIn, angle);
    if ((self->m_state_flags_18 & 1) != 0)
        self->m_state_flags_18 |= 2;
}
// 0x006427E0 - rebinds the dynamic car object of `self`: the pointer at
// [self] (0) is cast through RTTI (0x00642230 builds the descriptor arguments,
// 0x008F1CD2 is the __RTDynamicCast thunk), the freshly cast object is asked
// to bind `car` through vtable slot 2, and its +0x34/+0x38 linkage fields are
// copied from the second argument. Finally the object is registered in the
// global pair table g_carGlobalPairs at the slot named by car's +0x320 index.
// Guest this arrives in EAX and is moved to EDI; both stack arguments are
// dwords (ret 8).
// @lift 006427E0
// @this eax
// @class clMakeCarBase
// @delegated 0xC (vtable slot 3 offset of the object at [self], not a field)
// @extra 0x320 (car argument field, not the @this object)
// @branches 4
// @indirect 2
void PrepareDynamicCarObject(clMakeCarBase *self, clMakeCarBase *car, void *link)
{
    sub_00642B30(car);
    if (*reinterpret_cast<void **>(self) != nullptr) {
        void *inner = *reinterpret_cast<void **>(self);
        void **vtable = *reinterpret_cast<void ***>(inner);
        reinterpret_cast<void (*)(void *, clMakeCarBase *)>(vtable[3])(inner, car);
        if (*reinterpret_cast<void **>(self) != nullptr)
            sub_00642870(1);
    }
    void *cast = thunk_rtdynamiccast_008F1CD2(
        sub_00642230(0, reinterpret_cast<uint32_t>(&g_typeDescriptor_AA2494),
                     reinterpret_cast<uint32_t>(&g_typeDescriptor_AA24C0), 0));
    *reinterpret_cast<void **>(self) = cast;
    if (cast != nullptr) {
        void *object = cast;
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, clMakeCarBase *)>(vtable[2])(object, car);
        clMakeCarBase *target = *reinterpret_cast<clMakeCarBase **>(self);
        target->field_34 = reinterpret_cast<uint32_t>(link);
        if (link != nullptr)
            target->m_dword_38 = *reinterpret_cast<uint32_t *>(static_cast<char *>(link) + 0x50);
    }
    uint32_t slot = car->m_index_320;
    g_carGlobalPairs[slot * 2] = *reinterpret_cast<uint32_t *>(self);
    g_carGlobalPairs[slot * 2 + 1] = (*reinterpret_cast<clMakeCarBase **>(self))->m_dword_38;
}
// 0x006DEFD0 - one-shot latch check (ret 8, object in EBX from [ebp+8]).
// The +0x216 latch wins immediately (returns true). Otherwise a three-float
// block is sampled through the +0xE4 object's +0x78 subobject (0x00410140),
// blended by 0x00849DD0, scaled by the double at 0x00A17C68 and compared
// against the threshold at 0x00A17C24. When it matches and +0x200 is 4 the
// +0x216 latch is set and the function returns true; every other path
// returns false. The class owning +0x200/+0x216 is not established: they sit
// inside the clMakeCarBase dword planes and are named as aliases only.
// @lift 006DEFD0
// @this ebx
// @class clMakeCarBase
// @branches 3
// @indirect 0
bool CheckLatchThreshold(clMakeCarBase *self, uint32_t arg)
{
    if (self->m_latch_216 != 0)
        return true;
    float block[6];
    sub_00410140(block, self->m_ptr_e4 + 0x78, arg);
    block[3] = 0.0f;
    block[4] = g_float_992668;
    block[5] = 0.0f;
    float scaled = sub_00849DD0(block, block + 3) * static_cast<float>(g_double_A17C68);
    if (scaled == g_float_A17C24 && self->m_state_200 == 4) {
        self->m_latch_216 = 1;
        return true;
    }
    return false;
}
// 0x00661110 - activation path (ret 0, this in ECX). The body is wrapped in
// an SEH __try (handler 0x0090A4CB, frame cookie [0x00A57ABC] ^ ebp); the
// prologue/epilogue is structural and is not reproduced, only the guarded
// body. When the +0x320 index is negative nothing happens. Otherwise a
// 0x190-byte object (vtable 0x00A11958) is allocated into +0xE8, vtable slot
// 24 of the car runs, its result object's +0x64C float is forwarded to
// 0x0065E6C0, and a 0x80/2 message is posted to the object at [[+0xCC]]+0x4E0.
// @lift 00661110
// @this esi
// @class clMakeCarBase
// @branches 2
// @indirect 1
void ActivateSlotEffect(clMakeCarBase *self)
{
    // SEH frame cookie (stored in the __try frame; never re-checked here).
    uint32_t cookie = g_securityCookie_A57ABC ^ reinterpret_cast<uint32_t>(&self);
    (void)cookie;
    if (static_cast<int32_t>(self->m_index_320) < 0)
        return;
    void *object = operator_new(0x190);
    if (object != nullptr) {
        sub_0084D210();
        *reinterpret_cast<uint32_t *>(object) = 0x00A11958u;
    } else {
        object = nullptr;
    }
    self->m_ptr_e8 = reinterpret_cast<uint32_t>(object);
    uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    void **vtable = *reinterpret_cast<void ***>(self);
    reinterpret_cast<void (*)(clMakeCarBase *)>(vtable[24])(self);
    sub_0065E6C0(*reinterpret_cast<float *>(inner + 0x64C), 0, 0);
    uint32_t context = *reinterpret_cast<uint32_t *>(self->m_ptr_cc) + 0x4E0;
    sub_00656EE0(self, context, 0x80, 2);
}
// 0x006580F0 - condition-handle poll (ret 0, this in ESI, selector in EDI).
// For each of the two handles +0x484 then +0x480: selector 1 queries vtable
// slot 7, selector 2 queries slot 8, and a false answer aborts the whole
// function. Then the flag-array bit test, the +0xC3C == 5 gate and the
// [0xEAF4C8] mode bits decide whether +0xD0's vtable slot 3 is called with 0
// (bit 0 set) or with the selector (bit 1 clear).
// @lift 006580F0
// @this esi
// @class clMakeCarBase
// @branches 12
// @indirect 4
void UpdateConditionHandles(clMakeCarBase *self, uint32_t selector)
{
    if (self->m_handle_484 != 0) {
        if (selector == 1 || selector == 2) {
            void *handle = reinterpret_cast<void *>(self->m_handle_484);
            void **vtable = *reinterpret_cast<void ***>(handle);
            uint32_t slot = selector == 1 ? 7 : 8;
            if (!reinterpret_cast<bool (*)(void *)>(vtable[slot])(handle))
                return;
        }
    }
    if (self->m_condition_handle != 0) {
        if (selector == 1 || selector == 2) {
            void *handle = reinterpret_cast<void *>(self->m_condition_handle);
            void **vtable = *reinterpret_cast<void ***>(handle);
            uint32_t slot = selector == 1 ? 7 : 8;
            if (!reinterpret_cast<bool (*)(void *)>(vtable[slot])(handle))
                return;
        }
    }
    if (TestFlagArrayBit(self))
        return;
    if (self->m_u32_C3C != 5)
        return;
    uint8_t mode = g_flags_EAF4C8;
    if ((mode & 1) != 0) {
        void *object = reinterpret_cast<void *>(self->m_ptr_d0);
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, uint32_t)>(vtable[3])(object, 0);
        return;
    }
    if ((mode & 2) != 0)
        return;
    void *object = reinterpret_cast<void *>(self->m_ptr_d0);
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(void *, uint32_t)>(vtable[3])(object, selector);
}
// 0x00671DC0 - car-id resolution and notification (ret 0, guest this in ECX,
// moved to ESI; the source object arrives in EAX). The source object is
// RTTI-cast through [source+0x9C]: vtable slot 3 when bit 25 of [source+0x2C]
// is set, slot 4 otherwise. Slot 3 path: the cast result's +0x484 handle gives
// a car id through g_carIdTable[+0x24]; ids whose (id - 7) selects 0 in the
// 0x74-byte table at 0x00671E74 are notified. Slot 4 path: the cast result's
// +0x48 id, falling back to +0x44. The shared tail calls 0x00671C30(id) and,
// when the car's +0x484 handle has id 0x30, sets bit 0 of its +0x10 flags.
// @lift 00671DC0
// @this esi
// @class clMakeCarBase
// @branches 13
// @indirect 2
void ResolveAndNotifyCarId(clMakeCarBase *self, CarSourceView *source)
{
    int32_t carId;
    if ((source->m_flags_2C & 0x02000000u) != 0) {
        CarCastView *cast = static_cast<CarCastView *>(thunk_rtdynamiccast_008F1CD2(
            reinterpret_cast<void *>(source->m_object_9C), 0, 0x00AA1FA4u, 0x00AA1FC8u, 0, self));
        if (cast == nullptr)
            return;
        void *object = cast;
        void **vtable = *reinterpret_cast<void ***>(object);
        void *innerRaw = reinterpret_cast<void *(*)(void *)>(vtable[3])(object);
        if (innerRaw == nullptr)
            return;
        clMakeCarBase *inner = static_cast<clMakeCarBase *>(innerRaw);
        if (inner->m_handle_484 == 0)
            return;
        CarHandleView *handle = reinterpret_cast<CarHandleView *>(inner->m_handle_484);
        uint32_t index = g_carIdTable[handle->m_id_24];
        uint32_t key = index - 7;
        if (key > 0x73)
            return;
        switch (kIdSelector[key]) {
        case 0:
            carId = static_cast<int32_t>(index);
            break;
        default:
            return;
        }
    } else {
        CarCastView *cast = static_cast<CarCastView *>(thunk_rtdynamiccast_008F1CD2(
            reinterpret_cast<void *>(source->m_object_9C), 0, 0x00AA1FA4u, 0x00AA1FC8u, 0, self));
        if (cast == nullptr)
            return;
        void *object = cast;
        void **vtable = *reinterpret_cast<void ***>(object);
        void *innerRaw = reinterpret_cast<void *(*)(void *)>(vtable[4])(object);
        if (innerRaw == nullptr)
            return;
        CarCastView *inner = static_cast<CarCastView *>(innerRaw);
        carId = inner->m_id_48;
        if (carId == -1)
            carId = inner->m_id_44;
    }
    if (carId == -1)
        return;
    sub_00671C30(carId);
    if (self->m_handle_484 == 0)
        return;
    CarHandleView *handle = reinterpret_cast<CarHandleView *>(self->m_handle_484);
    if (handle->m_id_24 != 0x30)
        return;
    handle->m_flags_10 |= 1;
}
// 0x008ED120 - registers a vec3 request with the global list at 0x00EAFA64
// under the 0x00EABAC8 critical section (acquire/release are called through
// the function pointers at 0x009431C0/0x00943180). The request block is
// {context, size 0x10, arg, x, y, <unwritten>, z}. On success [arg+0x20] is
// incremented and 0 is returned; on failure the section is released and
// 0x80000007 is returned. No single object register is dereferenced with a
// field offset (EAX is reused for the vec3, the request and the arg object),
// so @this names ECX, the argument register that is never dereferenced.
// @lift 008ED120
// @this ecx
// @class clMakeCarBase
// @branches 5
// @indirect 3
uint32_t RegisterVec3WithGlobalList(const float *vec, uint32_t context, uint32_t arg)
{
    struct Request {
        uint32_t context;
        uint32_t size;
        uint32_t arg;
        float x;
        float y;
        uint32_t unwritten;
        float z;
    } request;
    request.context = context;
    request.size = 0x10;
    request.arg = arg;
    request.x = vec[0];
    request.y = vec[1];
    request.z = vec[2];
    // The lift compares the literal address against zero (always taken).
    uint32_t *volatile sectionPtr = &g_criticalSection_EABAC8;
    if (sectionPtr != nullptr)
        reinterpret_cast<void (*)(int32_t, uint32_t)>(g_lockAcquire_9431C0)(
            -1, reinterpret_cast<uint32_t>(&g_criticalSection_EABAC8));
    uint32_t result = sub_008D8570(g_listHead_EAFA64, 0x20, &request);
    if (result != 0) {
        reinterpret_cast<void (*)(uint32_t)>(g_lockRelease_943180)(g_criticalSection_EABAC8);
        return 0x80000007u;
    }
    uint32_t *counter = reinterpret_cast<uint32_t *>(request.arg);
    if (counter != nullptr)
        ++counter[8]; // +0x20
    reinterpret_cast<void (*)(uint32_t)>(g_lockRelease_943180)(g_criticalSection_EABAC8);
    return 0;
}
// 0x0065FE00 - slot timer decay (ret 4, this in ESI). Two flag-array bits
// gate it: bit (0 % [+0xF0]) must be set and bit (3 % [+0xF0]) must be clear.
// When the timer at +0x9F8 is positive the delta is subtracted; if the new
// value decreased below the previous timer and below the threshold at +0x9F4,
// bit 0x8000 of +0x9E4 is cleared and the threshold takes the new value.
// NOTE: the x87 stack order is reconstructed from the lift's sync lines, so
// the exact operand order of the three float compares is uncertain.
// @lift 0065FE00
// @this esi
// @class clMakeCarBase
// @extra 0x9F4 0x9F8 (x87-only accesses)
// @branches 5
// @indirect 0
void DecaySlotTimer(clMakeCarBase *self, float delta)
{
    uint32_t count = self->m_flag_array_count;
    uint32_t quotient = 0 / count;
    uint32_t remainder = 0 % count;
    if ((reinterpret_cast<uint32_t *>(self->m_flag_array)[quotient] & (1u << remainder)) == 0)
        return;
    quotient = 3 / count;
    remainder = 3 % count;
    if ((reinterpret_cast<uint32_t *>(self->m_flag_array)[quotient] & (1u << remainder)) != 0)
        return;
    if (!(self->m_value_9f8 > 0.0f))
        return;
    float previous = self->m_value_9f8;
    float value = previous - delta;
    self->m_value_9f8 = value;
    if (value < previous && value < self->m_value_9f4) {
        self->m_counter_9e4 &= 0xFFFF7FFFu;
        self->m_value_9f4 = value;
    }
}
// 0x0066B550 - effect-matrix application (ret 0x44: target object at [ebp+8],
// a 16-float matrix at [ebp+0xC], one extra float at [ebp+0x40] = matrix[13]).
// The body is SEH-cookied (security cookie at 0x00A57ABC, checked by
// 0x008C68A1); the cookie is compiler boilerplate and is not reproduced.
// 0x008386E0 is a debug-tracking helper identified by its source-file and
// line arguments (it is passed the file name in ESI, the object in EDX and
// the line on the stack). The matrix is copied to a local block, run through
// the target's +0 object (0x00658EB0 then 0x005E3EB0), scaled by 0.1, checked
// twice more, copied into target+0xC, and target+0x5C is mirrored into matrix
// elements 0/5/10 when it is positive. All 0x5C/0xC/0x20/0x34 accesses are
// x87, hence @extra for the named fields.
// @lift 0066B550
// @this edi
// @class clMakeCarBase
// @branches 2
// @indirect 0
void ApplyEffectMatrix(clMakeCarBase *self, EffectTargetView *target, const float *matrix)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&target);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    sub_008386E0(g_str_MakeCarBase_Effect, const_cast<float *>(matrix), 0x4AA);
    if (target != nullptr) {
        uint32_t context = sub_00658EB0(*reinterpret_cast<uint32_t *>(self));
        sub_005E3EB0(context, matrix);
        float scale = matrix[13] + static_cast<float>(g_double_A17740);
        float block[0x10];
        for (uint32_t i = 0; i < 0x10; ++i)
            block[i] = matrix[i];
        block[13] = scale;
        sub_008386E0(g_str_MakeCarBase_Effect, block, 0x4BA);
        sub_008386E0(g_str_clVfx, block, 0x1B0);
        for (uint32_t i = 0; i < 0x10; ++i)
            target->m_matrix_0C[i] = block[i];
        if (target->m_float_5C > 0.0f) {
            target->m_matrix_0C[0] = target->m_float_5C;
            target->m_matrix_0C[5] = target->m_float_5C;
            target->m_matrix_0C[10] = target->m_float_5C;
        }
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x00668BD0 - intrusive refcounted-pointer assignment (ret 4, this in EDI,
// argument pair pointer at [ebp+8]). The new refcount block (+4 of the pair)
// is addref-ed, the assignment is wrapped in an SEH __try (handler
// 0x008F3FF8, cookie 0x00A57ABC; the frame is not reproduced), a guard addref
// protects the store, the old +0x234 pointer is released (vtable slot 1 when
// its count reaches zero), +0x234/+0x230 take the new pair, and the guard
// addref is released in the __finally.
// @lift 00668BD0
// @this edi
// @class clMakeCarBase
// @branches 6
// @indirect 2
void AssignRefCountedPtr(clMakeCarBase *self, RefCountedPair *value)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&value);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    (void)cookie;
    uint32_t ref = value->m_ref;
    uint32_t object = value->m_object;
    if (ref != 0)
        __atomic_fetch_add(reinterpret_cast<uint32_t *>(ref + 8), 1, __ATOMIC_SEQ_CST);
    // __try {
    if (ref != 0)
        __atomic_fetch_add(reinterpret_cast<uint32_t *>(ref + 8), 1, __ATOMIC_SEQ_CST);
    uint32_t old = self->m_ptr_234;
    if (old != 0) {
        if (__atomic_fetch_sub(reinterpret_cast<uint32_t *>(old + 8), 1, __ATOMIC_SEQ_CST) == 1) {
            void *oldObject = reinterpret_cast<void *>(old);
            void **vtable = *reinterpret_cast<void ***>(oldObject);
            reinterpret_cast<void (*)(void *)>(vtable[1])(oldObject);
        }
    }
    self->m_ptr_234 = ref;
    self->m_dwords_230[0] = object;
    // } __finally {
    if (ref != 0) {
        if (__atomic_fetch_sub(reinterpret_cast<uint32_t *>(ref + 8), 1, __ATOMIC_SEQ_CST) == 1) {
            void *refObject = reinterpret_cast<void *>(ref);
            void **vtable = *reinterpret_cast<void ***>(refObject);
            reinterpret_cast<void (*)(void *)>(vtable[1])(refObject);
        }
    }
    // }
}
// 0x00642920 - forwards an angle to the car's inner object and updates its
// +0x34 handle (ret 8: float at [ebp+8], car at [ebp+0xC]; guest this in EAX,
// moved to EDI; ECX is an extra register argument forwarded unchanged).
// After 0x00642B30(car) the angle goes to AccumulateAngle on [self]. The
// handle at [[self]+0x34] is queried through slot 12 of the global at
// 0x00EAEE9C with its +0x50 value; a false answer clears +0x34. When the
// handle is null, [self] slot 15 runs and 0x00642870(handle) follows unless
// [self] changed; when the handle's +0x44 state is 0x2B, [self] slot 14
// returns a float stored at handle+0x2A8.
// @lift 00642920
// @this edi
// @class clMakeCarBase
// @branches 5
// @indirect 3
void ForwardAnglesToCar(clMakeCarBase *self, uint32_t ecxIn, float angle, clMakeCarBase *car)
{
    sub_00642B30(car);
    uint32_t inner = *reinterpret_cast<uint32_t *>(self);
    if (inner == 0)
        return;
    AccumulateAngle(reinterpret_cast<clMakeCarBase *>(inner), ecxIn, angle, car);
    inner = *reinterpret_cast<uint32_t *>(self);
    uint32_t object = *reinterpret_cast<uint32_t *>(inner + 0x34);
    uint32_t argument = *reinterpret_cast<uint32_t *>(object + 0x50);
    uint32_t global = g_object_EAEE9C;
    void **globalVtable = *reinterpret_cast<void ***>(global);
    bool accepted = reinterpret_cast<bool (*)(uint32_t, uint32_t)>(globalVtable[12])(global, argument);
    if (!accepted)
        *reinterpret_cast<uint32_t *>(inner + 0x34) = 0;
    uint32_t handle = *reinterpret_cast<uint32_t *>(inner + 0x34);
    if (handle == 0) {
        uint32_t owner = *reinterpret_cast<uint32_t *>(self);
        void **ownerVtable = *reinterpret_cast<void ***>(owner);
        reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(ownerVtable[15])(owner, car);
        if (*reinterpret_cast<uint32_t *>(self) == handle)
            return;
        sub_00642870(handle);
        return;
    }
    if (*reinterpret_cast<uint32_t *>(handle + 0x44) != 0x2B)
        return;
    uint32_t owner = *reinterpret_cast<uint32_t *>(self);
    void **ownerVtable = *reinterpret_cast<void ***>(owner);
    float value = reinterpret_cast<float (*)(uint32_t)>(ownerVtable[14])(owner);
    *reinterpret_cast<float *>(handle + 0x2A8) = value;
}
// 0x0065E460 - car-slot preparation (ret 0, this in ECX -> ESI, source
// object in EAX). The +0x38C/+0x398 pair comes from the source object or,
// when it is null, from vtable slot 15 of the global at 0x00EAEE90. The
// +0xD0 sub-object's +4 slot yields a value used by 0x006896F0, then
// 0x0065E950 runs, and 0x00682650 is called with the pair plus the +0x898
// chain when it resolves.
// @lift 0065E460
// @this esi
// @class clMakeCarBase
// @delegated 0x4 ([[+0xD0]+4] sub-object slot, not a clMakeCarBase field)
// @branches 5
// @indirect 1
void PrepareCarSlot(clMakeCarBase *self, uint32_t source)
{
    uint32_t pairA = 0;
    uint32_t pairB = 0;
    if (source != 0) {
        pairA = *reinterpret_cast<uint32_t *>(source + 0x38C);
        pairB = *reinterpret_cast<uint32_t *>(source + 0x398);
    } else {
        uint32_t global = g_object_EAEE90;
        void **vtable = *reinterpret_cast<void ***>(global);
        uint32_t result = reinterpret_cast<uint32_t (*)(uint32_t, clMakeCarBase *)>(vtable[15])(global, self);
        if (result != 0) {
            pairB = *reinterpret_cast<uint32_t *>(result + 0x398);
            pairA = *reinterpret_cast<uint32_t *>(result + 0x38C);
        }
    }
    uint32_t slot = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
    uint32_t unused = self->m_field_3A0;
    (void)unused;
    uint32_t value = slot != 0 ? *reinterpret_cast<uint32_t *>(slot + 0xC) : 0;
    sub_006896F0(0, value);
    sub_0065E950(self);
    uint32_t arg2 = self->m_dwords_398[0];
    uint32_t unused38c = self->m_count_38c;
    (void)unused38c;
    uint32_t d0 = self->m_ptr_d0;
    uint32_t chain = *reinterpret_cast<uint32_t *>(d0 + 4);
    chain = chain != 0 ? *reinterpret_cast<uint32_t *>(chain + 0xC) : 0;
    chain = *reinterpret_cast<uint32_t *>(chain + 0x898);
    if (chain != 0)
        sub_00682650(pairA, chain, arg2, pairB);
}
// 0x006631E0 - flag-array head update (ret 0, this in ECX -> ESI). Gate:
// +0xC20 byte set, +0xC21 byte clear, 0x00405AF0(&+0x20) true and bit 3 of
// [0xEAF4C8] clear. Then flag bit (5 % [+0xF0]) of +0xEC must be clear,
// 0x0040F4E0 is posted (DL = 0x80), UpdateConditionHandles runs with selector
// 1, 0x0065FC30 runs, and the rest repeats UpdateConditionHandles' tail:
// handle slot 8 of +0x484/+0x480, the flag bit, +0xC3C == 5 and [0xD0]
// slot 3 with 0 (mode bit 0) or 2 (mode bit 1 clear), followed by 0x0065FC60.
// @lift 006631E0
// @this esi
// @class clMakeCarBase
// @branches 13
// @indirect 3
void UpdateFlagArrayHead(clMakeCarBase *self)
{
    if (self->m_b_c20 == 0)
        return;
    if (self->m_b_c21 != 0)
        return;
    if (!sub_00405AF0(reinterpret_cast<void *>(reinterpret_cast<char *>(self) + 0x20)))
        return;
    if ((g_flags_EAF4C8 & 8) != 0)
        return;
    uint32_t count = self->m_flag_array_count;
    uint32_t quotient = 5 / count;
    uint32_t remainder = 5 % count;
    if ((reinterpret_cast<uint32_t *>(self->m_flag_array)[quotient] & (1u << remainder)) != 0)
        return;
    sub_0040F4E0();
    UpdateConditionHandles(self, 1);
    sub_0065FC30(self);
    bool stop = false;
    if (self->m_handle_484 != 0) {
        void *handle = reinterpret_cast<void *>(self->m_handle_484);
        void **vtable = *reinterpret_cast<void ***>(handle);
        stop = !reinterpret_cast<bool (*)(void *)>(vtable[8])(handle);
    }
    if (!stop && self->m_condition_handle != 0) {
        void *handle = reinterpret_cast<void *>(self->m_condition_handle);
        void **vtable = *reinterpret_cast<void ***>(handle);
        stop = !reinterpret_cast<bool (*)(void *)>(vtable[8])(handle);
    }
    if (!stop)
        stop = TestFlagArrayBit(self);
    if (!stop)
        stop = self->m_u32_C3C != 5;
    if (!stop) {
        uint8_t mode = g_flags_EAF4C8;
        uint32_t value = 0;
        if ((mode & 1) != 0) {
            value = 0;
        } else if ((mode & 2) != 0) {
            stop = true;
        } else {
            value = 2;
        }
        if (!stop) {
            void *object = reinterpret_cast<void *>(self->m_ptr_d0);
            void **vtable = *reinterpret_cast<void ***>(object);
            reinterpret_cast<void (*)(void *, uint32_t)>(vtable[3])(object, value);
        }
    }
    sub_0065FC60(self);
}
// 0x0065B290 - boolean update gate (ret 0, this arrives in ESI). Every test
// must pass for true: +0x48C == 1, +0x9C != 0, +0x814 == 0, flag bit
// (3 % [+0xF0]) of +0xEC clear, +0x810 & 0x40040C clear, vtable slot 6 of the
// +0x848 audio object != 0x29, the |+0x8B0| value (x87, negated when zero)
// != [0x00A17CD8], 0x0065E3B0 false, and +0x348 or +0x465 non-zero.
// @lift 0065B290
// @this esi
// @class clMakeCarBase
// @extra 0x8B0 (x87-only access)
// @branches 12
// @indirect 1
bool CheckCarUpdateGate(clMakeCarBase *self)
{
    if (self->m_counter_48c != 1)
        return false;
    if (self->m_counter_9c == 0)
        return false;
    if (self->m_u32_814 != 0)
        return false;
    uint32_t count = self->m_flag_array_count;
    uint32_t quotient = 3 / count;
    uint32_t remainder = 3 % count;
    if ((reinterpret_cast<uint32_t *>(self->m_flag_array)[quotient] & (1u << remainder)) != 0)
        return false;
    if ((self->m_u32_810 & 0x40040Cu) != 0)
        return false;
    if (self->m_audio_handle != 0) {
        void *handle = reinterpret_cast<void *>(self->m_audio_handle);
        void **vtable = *reinterpret_cast<void ***>(handle);
        if (reinterpret_cast<uint32_t (*)(void *)>(vtable[6])(handle) == 0x29)
            return false;
    }
    float value = self->m_f8B0;
    if (value == 0.0f)
        value = -value;
    if (value == static_cast<float>(g_double_A17CD8))
        return false;
    if (sub_0065E3B0(self))
        return false;
    return self->m_config_348 != 0 || self->m_b_465 != 0;
}
// 0x00669420 - object cleanup (ret 4: the object is the stack argument, not
// ECX; ECX is forwarded to 0x00410E40). SEH-guarded (handler 0x008F73E1,
// cookie 0x00A57ABC; not reproduced). Re-binds +0x120 through 0x00410E40,
// constructs the +0xF0 sub-object (0x008C69E3), releases +0x9C and the +4
// block through g_operatorDelete while decrementing g_liveBlockCount, and
// zeroes the +4 block and +0xA4.
// @lift 00669420
// @this esi
// @class clMakeCarBase
// @branches 3
// @indirect 3
void ReleaseCarObjects(clMakeCarBase *self, uint32_t ecxIn)
{
    uint32_t cookie = g_securityCookie_A57ABC ^ reinterpret_cast<uint32_t>(&self);
    (void)cookie;
    uint32_t saved = sub_00410E40(g_object_EAD0BC, self->m_ptr_120, ecxIn, 0.0f);
    sub_008C69E3(reinterpret_cast<void *>(reinterpret_cast<char *>(self) + 0xF0), 0xC, 4, 0x00625D90u);
    self->m_ptr_120 = saved;
    uint32_t old = self->m_counter_9c;
    if (old != 0) {
        --g_liveBlockCount;
        reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(old);
        self->m_counter_9c = 0;
    }
    self->m_timer_a4 = 0;
    uint32_t block = static_cast<uint32_t>(self->taskType);
    if (block != 0) {
        sub_005E3880(block);
        uint32_t inner = *reinterpret_cast<uint32_t *>(block);
        if (inner != 0) {
            --g_liveBlockCount;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(inner);
        }
        --g_liveBlockCount;
        *reinterpret_cast<uint32_t *>(block) = 0;
        *reinterpret_cast<uint32_t *>(block + 4) = 0;
        *reinterpret_cast<uint32_t *>(block + 8) = 0;
        reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(block);
        self->taskType = 0;
    }
}
// 0x006696F0 - builds an effect object from a 4x4 matrix (ret 0x10: four
// stack arguments; guest this arrives in EDX and is kept in EDI). The two
// 0x008386E0 calls are debug traces (MakeCarBase_Effect.cpp lines 0x18E and
// 0x18F). 0x00690940 creates the object; when it exists, either
// 0x005E3D40 binds the matrix family directly, or the matrix is copied and
// fed through 0x005E3EB0/0x004C1920. Finally the refcounted pointer at
// [[arg1]+0x3C] is assigned through 0x00668BD0 and the new object returned.
// @lift 006696F0
// @this edx
// @class clMakeCarBase
// @branches 3
// @indirect 0
uint32_t BuildEffectFromMatrix(uint32_t self, uint32_t arg2, uint32_t matrix, uint8_t direct)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    sub_008386E0(g_str_MakeCarBase_Effect, reinterpret_cast<void *>(arg2), 0x18E);
    sub_008386E0(g_str_MakeCarBase_Effect, reinterpret_cast<void *>(matrix), 0x18F);
    uint32_t object = sub_00690940(self, arg2, self);
    if (object != 0) {
        if (direct != 0) {
            sub_005E3D40(object, self + 4, arg2, matrix);
        } else if (matrix != 0) {
            float block[0x10];
            memcpy(block, reinterpret_cast<const void *>(matrix), 0x40);
            sub_005E3EB0(arg2, block);
            sub_004C1920(block, object);
        }
        uint32_t *link = *reinterpret_cast<uint32_t **>(self);
        AssignRefCountedPtr(reinterpret_cast<clMakeCarBase *>(self),
                            reinterpret_cast<RefCountedPair *>(link + 0xF));
    }
    sub_008C68A1(cookie ^ frame);
    return object;
}
// 0x0066EA50 - binds three source dwords into a car's +0xCC/+0xD0/+0xD4 and
// lazily creates the +0x74 effect (ret 4; this in ECX is the triple source,
// the argument at [ebp+8] holds the car pointer at +0). SEH-cookied; the
// debug traces are MakeCarBase_Effect.cpp lines 0x18E/0x18F. The effect is
// created by 0x00690940 with code 0x86 and assigned through 0x00668BD0 at
// [[arg]+0x3C]; its +9 byte is set when the slot ends up non-empty.
// @lift 0066EA50
// @this ecx
// @class CarTripleView
// @extra 0x0 (the +0 read has no offset in the lift text)
// @branches 5
// @indirect 0
void BindCarHandles(CarTripleView *self, uint32_t holder)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&holder);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    uint32_t target = *reinterpret_cast<uint32_t *>(holder);
    *reinterpret_cast<uint32_t *>(target + 0xCC) = self->m_field_0;
    *reinterpret_cast<uint32_t *>(target + 0xD0) = self->m_field_4;
    *reinterpret_cast<uint32_t *>(target + 0xD4) = self->m_field_8;
    if (*reinterpret_cast<uint32_t *>(target + 0x74) == 0) {
        uint32_t created = 0;
        uint32_t global = g_object_EAEE68;
        if (global != 0 && !sub_00690760()) {
            uint32_t saved = *reinterpret_cast<uint32_t *>(holder);
            uint32_t inner = *reinterpret_cast<uint32_t *>(saved);
            uint8_t byte348 = *reinterpret_cast<uint8_t *>(inner + 0x348);
            uint32_t context = inner + 0x6D8;
            sub_008386E0(g_str_MakeCarBase_Effect, reinterpret_cast<void *>(context), 0x18E);
            sub_008386E0(g_str_MakeCarBase_Effect, nullptr, 0x18F);
            created = sub_00690940(0x86, context, saved);
            (void)byte348;
            if (created != 0) {
                uint32_t *link = *reinterpret_cast<uint32_t **>(saved);
                AssignRefCountedPtr(reinterpret_cast<clMakeCarBase *>(saved),
                                    reinterpret_cast<RefCountedPair *>(link + 0xF));
            }
        }
        *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(holder) + 0x74) = created;
    }
    uint32_t object = *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(holder) + 0x74);
    if (object != 0)
        *reinterpret_cast<uint8_t *>(object + 9) = 1;
    sub_008C68A1(cookie ^ frame);
}
// 0x0067B7B0 - queues an anchor message derived from the car state (ret 0,
// guest this in EAX -> ESI). States 3 and 0xB skip everything. The anchor
// index is +0x128 when +0x12C == 1, else +0x124; 0x0067E050 must accept both
// it and the +0x1A8 anchor. The descriptor is the shared 0x14-byte anchor
// record; its code is 0x14 by default and 0x15/0x16/0x17 for the 0x0067DF40
// classes 0/1/2. The target is the +0x1A8 anchor when +0x1BC is set, else the
// car itself; 0x0067C400 runs before the classification.
// @lift 0067B7B0
// @this esi
// @class clMakeCarBase
// @branches 9
// @indirect 0
void QueueAnchorFromState(clMakeCarBase *self)
{
    uint32_t state = self->m_state_1C0;
    if (state == 0xB || state == 3)
        return;
    uint32_t index = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
    if (sub_0067E050(index))
        return;
    if (sub_0067E050(self->m_anchor_1A8))
        return;
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x14;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0;
    descriptor.m_field10 = *reinterpret_cast<uint32_t *>(&g_float_992668);
    clMakeCarBase *selected = self->m_flag_1BC != 0
        ? reinterpret_cast<clMakeCarBase *>(self->m_anchor_1A8)
        : self;
    sub_0067C400(selected);
    switch (sub_0067DF40(reinterpret_cast<uint32_t>(selected))) {
    case 0:
        descriptor.m_code = 0x15;
        break;
    case 1:
        descriptor.m_code = 0x16;
        break;
    case 2:
        descriptor.m_code = 0x17;
        break;
    default:
        break;
    }
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x00662F30 - matrix sampling helper (ret 4, guest this in EAX, scalar
// output pointer in ESI, vec3 output pointer as the stack argument). The
// three dwords at +0x618/+0x61C/+0x620 seed a 0xA8-byte local block that
// 0x008745D0 processes; when the block's +4 sample differs from the double at
// 0x00A17F38 the function derives (block+0xA0 - [0xA177D8]) - block+4, stores
// it normalized (-0 becomes 0) through ESI, and copies block+0x18..0x20 to the
// vec3. NOTE: the x87 stack order is reconstructed from the lift's sync lines.
// @lift 00662F30
// @this eax
// @class clMakeCarBase
// @branches 2
// @indirect 0
void SampleMatrixDelta(clMakeCarBase *self, float *scalarOut, float *vectorOut)
{
    struct MatrixBlock {
        float m[0x2A];
    } block;
    *scalarOut = 0.0f;
    sub_008745D0(0, &block, self->m_a_618, g_float_A8CFE4);
    (void)self->m_b_61C;
    (void)self->m_c_620;
    float sample = block.m[1];
    if (static_cast<double>(sample) != g_double_A17F38) {
        float value = static_cast<float>((static_cast<double>(block.m[0x28]) - g_double_A177D8)) - sample;
        *scalarOut = value;
        if (value == 0.0f)
            *scalarOut = 0.0f;
        vectorOut[0] = block.m[6];
        vectorOut[1] = block.m[7];
        vectorOut[2] = block.m[8];
    }
}
// 0x00666940 - inverted flag-array head update (ret 0, this in ECX -> ESI).
// The +0xC20 gate is inverted relative to 0x006631E0: when it is set nothing
// runs. When +0xC21 is set, 0x00689650 is called with the +0x898-chain value
// and mode 2. Otherwise the same 0x00405AF0 / [0xEAF4C8] bit 3 / flag bit
// (5 % [+0xF0]) / +0x484 / +0x480 slot 8 / flag bit / +0xC3C == 5 chain as
// 0x006631E0, ending in slot 3 of +0xD0 (0 for mode bit 0, 2 for mode bit 1
// clear) and 0x0065FC60.
// @lift 00666940
// @this esi
// @class clMakeCarBase
// @branches 14
// @indirect 4
void UpdateFlagArrayHeadInverted(clMakeCarBase *self)
{
    if (self->m_b_c20 != 0)
        return;
    if (self->m_b_c21 != 0) {
        uint32_t value = *reinterpret_cast<uint32_t *>(
            *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4) + 0xC);
        if (value == 0)
            return;
        sub_00689650(value, 2);
        return;
    }
    if (!sub_00405AF0(reinterpret_cast<void *>(reinterpret_cast<char *>(self) + 0x20)))
        return;
    if ((g_flags_EAF4C8 & 8) != 0)
        return;
    uint32_t count = self->m_flag_array_count;
    uint32_t quotient = 5 / count;
    uint32_t remainder = 5 % count;
    if ((reinterpret_cast<uint32_t *>(self->m_flag_array)[quotient] & (1u << remainder)) != 0)
        return;
    bool stop = false;
    if (self->m_handle_484 != 0) {
        void *handle = reinterpret_cast<void *>(self->m_handle_484);
        void **vtable = *reinterpret_cast<void ***>(handle);
        stop = !reinterpret_cast<bool (*)(void *)>(vtable[8])(handle);
    }
    if (!stop && self->m_condition_handle != 0) {
        void *handle = reinterpret_cast<void *>(self->m_condition_handle);
        void **vtable = *reinterpret_cast<void ***>(handle);
        stop = !reinterpret_cast<bool (*)(void *)>(vtable[8])(handle);
    }
    if (!stop)
        stop = TestFlagArrayBit(self);
    if (!stop)
        stop = self->m_u32_C3C != 5;
    if (!stop) {
        uint8_t mode = g_flags_EAF4C8;
        uint32_t value = 2;
        if ((mode & 1) != 0)
            value = 0;
        else if ((mode & 2) != 0)
            stop = true;
        if (!stop) {
            void *object = reinterpret_cast<void *>(self->m_ptr_d0);
            void **vtable = *reinterpret_cast<void ***>(object);
            reinterpret_cast<void (*)(void *, uint32_t)>(vtable[3])(object, value);
        }
    }
    sub_0065FC60(self);
}
// 0x006729C0 - maintains the four 8-byte slot pairs at +0xC54 (ret 0;
// guest this in ESI, the new object in EDI). A pair is free when its id is 0
// and matches when the id is equal and the stored object equals [new+0x50].
// A free slot gets the new pair, every occupied pair is then validated
// through slot 12 of the 0x00EAEE9C global (a false answer clears the pair to
// 0/-1) and 0x006728F0 runs. When all four slots are taken the oldest pair is
// released through its vtable +0x94, the ring shifts down, the new pair lands
// in slot 3 and 0x006727E0 runs.
// @lift 006729C0
// @this esi
// @class clMakeCarBase
// @branches 7
// @indirect 2
void MaintainSlotPairs(clMakeCarBase *self, uint32_t object)
{
    sub_006727E0(self);
    uint32_t index = 0;
    for (;;) {
        uint32_t id = self->m_dwords_C54[index * 2];
        if (id == 0)
            break;
        if (id == object &&
            self->m_dwords_C54[index * 2 + 1] == *reinterpret_cast<uint32_t *>(object + 0x50))
            return;
        ++index;
        if (index >= 4)
            break;
    }
    if (index < 4) {
        self->m_dwords_C54[index * 2] = object;
        self->m_dwords_C54[index * 2 + 1] = *reinterpret_cast<uint32_t *>(object + 0x50);
        for (uint32_t i = 0; i < 4; ++i) {
            if (self->m_dwords_C54[i * 2] == 0)
                continue;
            uint32_t slotObject = self->m_dwords_C54[i * 2 + 1];
            uint32_t global = g_object_EAEE9C;
            void **vtable = *reinterpret_cast<void ***>(global);
            if (!reinterpret_cast<bool (*)(uint32_t, uint32_t)>(vtable[12])(global, slotObject)) {
                self->m_dwords_C54[i * 2] = 0;
                self->m_dwords_C54[i * 2 + 1] = 0xFFFFFFFFu;
            }
        }
        sub_006728F0(self);
        return;
    }
    uint32_t oldest = self->m_pair0_id;
    void **vtable = *reinterpret_cast<void ***>(oldest);
    reinterpret_cast<void (*)(uint32_t)>(vtable[37])(oldest);
    self->m_pair0_id = self->m_pair1_id;
    self->m_pair0_obj = self->m_pair1_obj;
    self->m_pair1_id = self->m_pair2_id;
    self->m_pair1_obj = self->m_pair2_obj;
    self->m_pair2_id = self->m_pair3_id;
    self->m_pair2_obj = self->m_pair3_obj;
    self->m_pair3_id = object;
    self->m_pair3_obj = *reinterpret_cast<uint32_t *>(object + 0x50);
    sub_006727E0(self);
}
// 0x00649790 - linear probe over the slot table at [0x00EAEE80]+0x4C
// (ret 8: float value at [ebp+8], start index at [ebp+0xC]; the incoming EDX
// is an extra register offset). The count is [[table+0]+4]+4; each step
// advances the probe by (offset + count + probe) % count and compares the
// float at entries[probe % count] + 4 (0x14-byte stride). A hit returns the
// probe, exhaustion returns the start index.
// @lift 00649790
// @this eax
// @class clCarSlotTable
// @delegated 0x4C (the slot table lives at [0x00EAEE80]+0x4C, not on the @this object)
// @extra 0x0 (base field: the lift prints rd32((reg)) with no offset)
// @branches 5
// @indirect 0
uint32_t FindSlotByValue(float value, uint32_t start, uint32_t offset)
{
    clCarSlotTable *table = reinterpret_cast<clCarSlotTable *>(static_cast<char *>(g_carGlobal) + 0x4C);
    uint32_t head = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(table->m_countArray));
    int32_t count = 0;
    if (head != 0)
        count = *reinterpret_cast<int32_t *>(*reinterpret_cast<uint32_t *>(head + 4) + 4);
    if (count <= 1)
        return start;
    uint32_t probe = start;
    for (uint32_t i = 1; i < static_cast<uint32_t>(count); ++i) {
        probe = (offset + static_cast<uint32_t>(count) + probe) % static_cast<uint32_t>(count);
        uint32_t entry = probe % static_cast<uint32_t>(count);
        float candidate = *reinterpret_cast<float *>(
            static_cast<char *>(table->m_entries) + entry * 0x14 + 4);
        if (candidate == value)
            return probe;
    }
    return start;
}
// 0x0066F1C0 - chained slot update (ret 4, this in ECX -> ESI, float at
// [ebp+8]). Four bit gates on the +0xD0 mask array (bits 6, 7, 2 and 0xB
// modulo +0xD4) must all be clear. The +0x2AC sub-object must then pass a
// series of state checks (its +0x88 byte, a mask at +0x2C, +0x17C lanes and a
// four-dword search against +0x98); the owner object at ESI-0x1C runs vtable
// slot 27 with (float, edi), and on success the +0x15C..+0x168 dwords are
// rotated.
// @lift 0066F1C0
// @this esi
// @class clMakeCarBase
// @delegated 0xFFFFFFE4 (the [esi-0x1C] owner object, reached by a negative offset)
// @branches 11
// @indirect 1
void UpdateSlotChain(clMakeCarBase *self, float value)
{
    uint32_t divisor = self->m_value_d4;
    uint32_t mask = self->m_ptr_d0;
    for (uint32_t i = 0; i < 4; ++i) {
        static const uint32_t kBits[4] = {6, 7, 2, 0xB};
        uint32_t quotient = kBits[i] / divisor;
        uint32_t remainder = kBits[i] % divisor;
        if ((reinterpret_cast<uint32_t *>(mask)[quotient] & (1u << remainder)) != 0)
            return;
    }
    uint32_t object = self->m_ptr_2AC;
    if (*reinterpret_cast<uint8_t *>(object + 0x88) == 0)
        return;
    uint32_t edi = object + 0x88;
    uint32_t edx = *reinterpret_cast<uint32_t *>(edi + 0x2C);
    if ((edx & 0x4000000u) != 0)
        return;
    uint32_t eax = *reinterpret_cast<uint32_t *>(object + 0x17C) & edx;
    if ((eax & 0xFF0000u) == 0)
        return;
    if ((eax & 0xFFu) == 0)
        return;
    uint32_t wanted = *reinterpret_cast<uint32_t *>(edi + 0x98);
    uint32_t cursor = object + 0x15C;
    for (uint32_t i = 0; i < 4; ++i) {
        if (*reinterpret_cast<uint32_t *>(cursor) == wanted)
            return;
        cursor += 4;
    }
    uint32_t owner = *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(self) - 0x1C);
    void **vtable = *reinterpret_cast<void ***>(owner);
    if (!reinterpret_cast<bool (*)(uint32_t, float, uint32_t)>(vtable[27])(owner, value, edi))
        return;
    uint32_t object2 = self->m_ptr_2AC;
    uint32_t first = *reinterpret_cast<uint32_t *>(object2 + 0x15C);
    uint32_t second = *reinterpret_cast<uint32_t *>(object2 + 0x160);
    uint32_t third = *reinterpret_cast<uint32_t *>(object2 + 0x164);
    uint32_t source = *reinterpret_cast<uint32_t *>(edi + 0x98);
    *reinterpret_cast<uint32_t *>(object2 + 0x160) = first;
    *reinterpret_cast<uint32_t *>(object2 + 0x164) = second;
    *reinterpret_cast<uint32_t *>(object2 + 0x168) = third;
    *reinterpret_cast<uint32_t *>(object2 + 0x15C) = source;
}
// 0x006727E0 - validates, compacts and sorts the four 8-byte slot pairs at
// +0xC54 (ret 4, object at [ebp+8] -> EBX). Every non-empty pair is checked
// through slot 12 of the 0x00EAEE9C global and cleared to {0, -1} on failure;
// empty pairs are then compacted by shifting the tail down; finally the pairs
// are bubble-sorted by their object pointer (ascending).
// @lift 006727E0
// @this ebx
// @class clMakeCarBase
// @extra 0x0C54 0x0C58 0x0C5C 0x0C60 0x0C64 0x0C68 0x0C6C 0x0C70 (pair array reached through a base pointer / ECX, not @this+offset in the lift)
// @branches 12
// @indirect 1
void SortSlotPairs(clMakeCarBase *self)
{
    uint32_t *pairs = reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(self) + 0xC54);
    for (uint32_t i = 0; i < 4; ++i) {
        if (pairs[i * 2] == 0)
            continue;
        uint32_t global = g_object_EAEE9C;
        void **vtable = *reinterpret_cast<void ***>(global);
        if (!reinterpret_cast<bool (*)(uint32_t, uint32_t)>(vtable[12])(global, pairs[i * 2 + 1])) {
            pairs[i * 2] = 0;
            pairs[i * 2 + 1] = 0xFFFFFFFFu;
        }
    }
    for (uint32_t i = 0; i < 3; ++i) {
        if (pairs[i * 2] != 0)
            continue;
        uint32_t moveCount = (3 - i) * 2;
        for (uint32_t k = 0; k < moveCount; ++k)
            pairs[i * 2 + k] = pairs[(i + 1) * 2 + k];
        self->m_pair3_id = 0;
        self->m_pair3_obj = 0xFFFFFFFFu;
    }
    // Bubble sort by object pointer (ascending); the outer index runs 1..3
    // with a decreasing inner length, exactly as lifted.
    uint32_t outer = 1;
    uint32_t *current = pairs;
    uint32_t rounds = 3;
    do {
        if (*current == 0)
            break;
        if (outer >= 4)
            break;
        uint32_t inner = 4 - outer;
        uint32_t *next = current + 2;
        do {
            if (*next == 0)
                continue;
            if (current[1] <= next[1])
                continue;
            uint32_t idA = current[0];
            uint32_t objA = current[1];
            uint32_t idB = next[0];
            uint32_t objB = next[1];
            next[0] = idA;
            next[1] = objA;
            current[0] = idB;
            current[1] = objB;
        } while (--inner);
        ++outer;
        current += 2;
        --rounds;
    } while (rounds);
}
// 0x0067B890 - second anchor queue variant (ret 4, guest this in EAX -> ESI,
// float argument at [ebp+8]). States 0xA/0xB skip it. The anchor index is
// +0x128 when +0x12C == 1, else +0x124; 0x0067E050 gates it only while the
// global byte at 0x00EB739D is clear. The descriptor starts as
// {0x18, 8, 1, 0.0, [0x992668]} and 0x0067DF40's class 0/1/2 maps the code to
// 0x19/0x1A/0x1B; when +0x1BC is set the code is re-derived from the +0x1A8
// anchor (reset to 0x18 for anchor 0 or 4/5). The float lands at +0x2FC and
// the descriptor goes through SetAnchor5Dword.
// @lift 0067B890
// @this esi
// @class clMakeCarBase
// @extra 0x2FC (x87-only store)
// @branches 16
// @indirect 0
void QueueAnchorFromState2(clMakeCarBase *self, float value)
{
    uint32_t state = self->m_state_1C0;
    if (state == 0xB || state == 0xA)
        return;
    uint32_t index = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
    if (g_flag_EB739D == 0) {
        if (sub_0067E050(index))
            return;
    }
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x18;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 1;
    descriptor.m_fieldC = 0;
    descriptor.m_field10 = *reinterpret_cast<uint32_t *>(&g_float_992668);
    switch (sub_0067DF40(index)) {
    case 0:
        descriptor.m_code = 0x19;
        break;
    case 1:
        descriptor.m_code = 0x1A;
        break;
    case 2:
        descriptor.m_code = 0x1B;
        break;
    default:
        break;
    }
    if (self->m_flag_1BC != 0) {
        uint32_t anchor = self->m_anchor_1A8;
        if (anchor == 0 || anchor - 4 <= 1)
            descriptor.m_code = 0x18;
    }
    if (self->m_flag_1BC != 0) {
        switch (sub_0067DF40(self->m_anchor_1A8)) {
        case 0:
            descriptor.m_code = 0x19;
            break;
        case 1:
            descriptor.m_code = 0x1A;
            break;
        case 2:
            descriptor.m_code = 0x1B;
            break;
        default:
            break;
        }
    }
    self->m_f2FC = value;
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x00648DA0 - one step of a three-channel smoothing state (ret 0x10; this
// in ECX, three float inputs on the stack plus a mode dword, and the byte to
// store at +0x1C arrives in DL). Channel 0 moves toward 1 by the +0x10 rate,
// channel 1 integrates the difference to channel 0, channel 2 collapses to
// its difference with +0xC. The state is then committed (+0x18 mode, +0xC
// cleared, +0x1C byte, +0x1D = 1).
// NOTE: the x87 stack order of the three compare/keep sequences is not
// established from the lift's sync lines; the arithmetic above follows the
// flat operand model and the final stores, which the lift does fix.
// @lift 00648DA0
// @this ecx
// @class CarLerpState
// @extra 0x0 0x4 0x8 0xC 0x10 (x87-only float channels)
// @branches 3
// @indirect 0
void StepSmoothing(CarLerpState *self, float in0, float in1, float in2, uint32_t mode, uint32_t edxIn)
{
    (void)in0;
    (void)in1;
    (void)in2;
    float rate = self->m_rate_10;
    float v0 = (self->m_value_00 - 1.0f) * rate + 1.0f;
    self->m_value_00 = v0;
    float v1 = v0 + (self->m_value_04 - v0) * rate;
    self->m_value_04 = v1;
    float v2 = self->m_value_08 - self->m_value_0C;
    self->m_value_08 = v2;
    self->m_mode_18 = mode;
    self->m_value_0C = 0.0f;
    self->m_flag_1C = static_cast<uint8_t>(edxIn);
    self->m_flag_1D = 1;
}
// 0x0065D1B0 - recreates the audio/effect handles (ret 8, this in ECX ->
// EBX; two stack arguments). +0x848 and +0x484 are released through vtable
// slot 3 and then slot 0 with argument 1, and cleared; the +0x85C object is
// released the same way with a 0x00642870(1) follow-up. A fresh 0x318-byte
// object is built by 0x0063D070 (ECX = [ebp+8], EAX = [ebp+0xC]) into +0x484
// and its vtable slot 5 runs with the car as argument. SEH-cookied (handler
// 0x008F9B4B); the frame is not reproduced.
// @lift 0065D1B0
// @this ebx
// @class clMakeCarBase
// @branches 8
// @indirect 6
void RecreateAudioHandle(clMakeCarBase *self, uint32_t arg1, uint32_t arg2)
{
    uint32_t cookie = g_securityCookie_A57ABC ^ reinterpret_cast<uint32_t>(&self);
    (void)cookie;
    if (self->m_audio_handle != 0) {
        void *handle = reinterpret_cast<void *>(self->m_audio_handle);
        void **vtable = *reinterpret_cast<void ***>(handle);
        reinterpret_cast<void (*)(void *, clMakeCarBase *)>(vtable[3])(handle, self);
        if (self->m_audio_handle != 0)
            reinterpret_cast<void (*)(void *, uint32_t)>(vtable[0])(handle, 1);
        self->m_audio_handle = 0;
    }
    if (self->m_handle_484 != 0) {
        void *handle = reinterpret_cast<void *>(self->m_handle_484);
        void **vtable = *reinterpret_cast<void ***>(handle);
        reinterpret_cast<void (*)(void *, clMakeCarBase *)>(vtable[6])(handle, self);
        if (self->m_handle_484 != 0)
            reinterpret_cast<void (*)(void *, uint32_t)>(vtable[0])(handle, 1);
        self->m_handle_484 = 0;
    }
    uint32_t effect = self->m_effect_handle;
    if (effect != 0) {
        uint32_t inner = *reinterpret_cast<uint32_t *>(effect);
        if (inner != 0) {
            void **vtable = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable[3])(inner, self);
            if (*reinterpret_cast<uint32_t *>(effect) != 0)
                sub_00642870(1);
        }
    }
    uint32_t object = reinterpret_cast<uint32_t>(operator_new(0x318));
    if (object != 0)
        object = sub_0063D070(arg1, arg2);
    else
        object = 0;
    self->m_handle_484 = object;
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable[5])(object, self);
}
// 0x0067BAF0 - third anchor queue variant (ret 8: car at [ebp+8], flag byte
// at [ebp+0xC]). The +0x138 object must exist and state +0x1C0 must not be
// 0xB. For a zero flag byte the +0x124/+0x128 index must pass 0x0067E050 and
// the resolved +0xC44 object must not accept vtable slot 23. The descriptor
// {0x1E, 8, 0, 0.0, [0x992668]} is mapped to 0x1F/0x20/0x21 for 0x0067DF40
// class 0/1/2 and sent through SetAnchor5Dword.
// @lift 0067BAF0
// @this ebx
// @class clMakeCarBase
// @branches 12
// @indirect 1
void QueueAnchorFromState3(clMakeCarBase *self, uint8_t flag)
{
    uint32_t object = self->m_ptr_138;
    if (object == 0)
        return;
    if (!sub_00672750())
        object = 0;
    else
        object = *reinterpret_cast<uint32_t *>(object + 0xC44);
    if (self->m_state_1C0 == 0xB)
        return;
    if (flag == 0) {
        uint32_t index = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
        if (sub_0067E050(index))
            return;
        if (object != 0) {
            void **vtable = *reinterpret_cast<void ***>(object);
            if (reinterpret_cast<bool (*)(uint32_t)>(vtable[23])(object))
                return;
        }
    }
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x1E;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0;
    descriptor.m_field10 = *reinterpret_cast<uint32_t *>(&g_float_992668);
    uint32_t index = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
    switch (sub_0067DF40(index)) {
    case 0:
        descriptor.m_code = 0x1F;
        break;
    case 1:
        descriptor.m_code = 0x20;
        break;
    case 2:
        descriptor.m_code = 0x21;
        break;
    default:
        break;
    }
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
}
// 0x00655F10 - refresh of the track/segment state (ret 0, this in ECX ->
// ESI). Requires the +0xCC object and +0xC3C == 5. The previous +0x354 vec3
// is saved to +0x360, the vec3 is re-read from +0xCC (0x00430150), +0x9C is
// moved to +0xA0 and both +0x9C and +0xBF4 are cleared. Slot 28 of +0xCC
// yields a sub-object whose four float fields (+0x128/+0x134/+0x140/+0x14C)
// are NaN-tested: each NaN increments +0x9C and ORs the matching mask
// (+0x114/+0x118/+0x11C/+0x120) into +0xBF4. The slot is loaded but never
// called, so there is no indirect call in this body.
// @lift 00655F10
// @this esi
// @class clMakeCarBase
// @branches 7
// @indirect 0
void RefreshCarTrackState(clMakeCarBase *self)
{
    if (self->m_ptr_cc == 0)
        return;
    if (self->m_u32_C3C != 5)
        return;
    self->m_floats_360[0] = self->m_float_354;
    self->m_float_364 = self->m_float_358;
    self->m_float_368 = self->m_float_35c;
    float local[3];
    copy_vec3_from_nested(reinterpret_cast<void *>(self->m_ptr_cc), local);
    self->m_float_354 = local[0];
    self->m_float_358 = local[1];
    self->m_float_35c = local[2];
    self->m_counter_a0 = self->m_counter_9c;
    self->m_counter_9c = 0;
    self->m_u32_BF4 = 0;
    if (self->m_ptr_cc == 0)
        return;
    uint32_t object = self->m_ptr_cc;
    void **vtable = *reinterpret_cast<void ***>(object);
    uint32_t inner = reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[28])(object);
    // fucomp + jnp: the body runs when the compared float is unordered (NaN).
    float value = *reinterpret_cast<float *>(inner + 0x128);
    if (!(value == value)) {
        self->m_counter_9c += 1;
        self->m_u32_BF4 |= *reinterpret_cast<uint32_t *>(inner + 0x114);
    }
    value = *reinterpret_cast<float *>(inner + 0x134);
    if (!(value == value)) {
        self->m_counter_9c += 1;
        self->m_u32_BF4 |= *reinterpret_cast<uint32_t *>(inner + 0x118);
    }
    value = *reinterpret_cast<float *>(inner + 0x140);
    if (!(value == value)) {
        self->m_counter_9c += 1;
        self->m_u32_BF4 |= *reinterpret_cast<uint32_t *>(inner + 0x11C);
    }
    value = *reinterpret_cast<float *>(inner + 0x14C);
    if (!(value == value)) {
        self->m_counter_9c += 1;
        self->m_u32_BF4 |= *reinterpret_cast<uint32_t *>(inner + 0x120);
    }
}
// 0x00642B30 - unregisters a car from the global pair table (ret 4; the
// holder object arrives in EAX -> EDI, the car is the stack argument ->
// EBX). When the holder's pointer equals the pair at g_carGlobalPairs
// [car->+0x320] the function returns early (nothing to do) unless the +0x38
// link disagrees. A stale entry found elsewhere in the six pairs is released
// through its vtable slot 15. The holder is then rebound to the slot, the
// slot's +0x34 object is queried through slot 12 of 0x00EAEE9C (cleared on
// refusal), and either the RTTI-cast object's slot 108 runs with a
// 0x00493BB0(+0x44) follow-up, or slot 15 runs with 0x00642870(0).
// @lift 00642B30
// @this ebx
// @class clMakeCarBase
// @branches 13
// @indirect 5
void UnregisterCarSlot(clMakeCarBase *holderObject, clMakeCarBase *car)
{
    uint32_t index = car->m_index_320;
    uint32_t *slot = &g_carGlobalPairs[index * 2];
    uint32_t object = *reinterpret_cast<uint32_t *>(holderObject);
    if (object == slot[0]) {
        if (object == 0)
            return;
        if (*reinterpret_cast<uint32_t *>(object + 0x38) == slot[1])
            return;
    }
    if (object != 0) {
        for (uint32_t i = 0; i < 6; ++i) {
            if (i == index)
                continue;
            if (object != g_carGlobalPairs[i * 2])
                continue;
            if (*reinterpret_cast<uint32_t *>(object + 0x38) == g_carGlobalPairs[i * 2 + 1]) {
                void **vtable = *reinterpret_cast<void ***>(object);
                reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable[15])(object, car);
                break;
            }
        }
    }
    *reinterpret_cast<uint32_t *>(holderObject) = slot[0];
    if (slot[0] == 0)
        return;
    uint32_t registry = slot[0];
    uint32_t sub = *reinterpret_cast<uint32_t *>(registry + 0x34);
    uint32_t argument = *reinterpret_cast<uint32_t *>(sub + 0x50);
    uint32_t global = g_object_EAEE9C;
    void **globalVtable = *reinterpret_cast<void ***>(global);
    if (!reinterpret_cast<bool (*)(uint32_t, uint32_t)>(globalVtable[12])(global, argument))
        *reinterpret_cast<uint32_t *>(registry + 0x34) = 0;
    sub = *reinterpret_cast<uint32_t *>(registry + 0x34);
    uint32_t holder = *reinterpret_cast<uint32_t *>(holderObject);
    void **holderVtable = *reinterpret_cast<void ***>(holder);
    if (sub != 0) {
        reinterpret_cast<void (*)(uint32_t)>(holderVtable[16])(holder);
        uint32_t cast = reinterpret_cast<uint32_t>(thunk_rtdynamiccast_008F1CD2(
            reinterpret_cast<void *>(sub), 0, 0x00AA24E0u, 0x00AA24FCu, 0));
        void **castVtable = *reinterpret_cast<void ***>(cast);
        reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(castVtable[108])(cast, car);
        if (g_object_EC2A3C != 0)
            sub_00493BB0(reinterpret_cast<uint32_t>(car), *reinterpret_cast<uint32_t *>(sub + 0x44));
    } else {
        reinterpret_cast<void (*)(uint32_t)>(holderVtable[15])(holder);
        if (*reinterpret_cast<uint32_t *>(holderObject) != 0)
            sub_00642870(0);
    }
}
// 0x0066E8F0 - alternative handle binding (ret 0; triple source in ECX,
// holder in EDX -> ESI). The triple is copied into the holder object's
// +0xCC/+0xD0/+0xD4. The code count is 1, or 2 when [0xEB90A8] is set and the
// holder's +0x9E4 gate is non-zero. For each code from the local table
// {0x1A, 0x1B, 0x8A, 0x86}: if [holder + code*4 + 8] is empty, an effect is
// created (debug traces at MakeCarBase_Effect.cpp 0x18E/0x18F, 0x00690760
// gate, 0x00690940(table[selector], inner+0x6D8, table[0])), assigned at
// [holder]+0x3C through 0x00668BD0, stored back and marked at +9.
// @lift 0066E8F0
// @this ecx
// @class CarTripleView
// @extra 0x0 (the +0 read has no offset in the lift text)
// @branches 9
// @indirect 0
void BindCarHandlesAlt(CarTripleView *self, uint32_t holder)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&holder);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    uint32_t target = *reinterpret_cast<uint32_t *>(holder);
    *reinterpret_cast<uint32_t *>(target + 0xCC) = self->m_field_0;
    *reinterpret_cast<uint32_t *>(target + 0xD0) = self->m_field_4;
    *reinterpret_cast<uint32_t *>(target + 0xD4) = self->m_field_8;
    uint32_t codes[4] = {0x1A, 0x1B, 0x8A, 0x86};
    uint32_t count = 1;
    if (g_flag_EB90A8 != 0) {
        uint32_t inner = *reinterpret_cast<uint32_t *>(holder);
        uint32_t gate = *reinterpret_cast<uint32_t *>(inner);
        if (*reinterpret_cast<uint32_t *>(gate + 0x9E4) != 0)
            count = 2;
    }
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t code = codes[i];
        uint32_t *slot = reinterpret_cast<uint32_t *>(
            *reinterpret_cast<uint32_t *>(holder) + code * 4 + 8);
        if (*slot != 0)
            continue;
        uint32_t global = g_object_EAEE68;
        uint32_t object = 0;
        if (global != 0 && !sub_00690760()) {
            uint32_t inner = *reinterpret_cast<uint32_t *>(holder);
            uint8_t byte348 = *reinterpret_cast<uint8_t *>(inner + 0x348);
            uint32_t context = inner + 0x6D8;
            sub_008386E0(g_str_MakeCarBase_Effect, reinterpret_cast<void *>(context), 0x18E);
            sub_008386E0(g_str_MakeCarBase_Effect, nullptr, 0x18F);
            object = sub_00690940(codes[count], context, codes[0]);
            (void)byte348;
            if (object != 0) {
                uint32_t *link = *reinterpret_cast<uint32_t **>(holder);
                AssignRefCountedPtr(reinterpret_cast<clMakeCarBase *>(holder),
                                    reinterpret_cast<RefCountedPair *>(link + 0xF));
            }
        }
        uint32_t inner = *reinterpret_cast<uint32_t *>(holder);
        *reinterpret_cast<uint32_t *>(inner + code * 4 + 8) = object;
        uint32_t check = *reinterpret_cast<uint32_t *>(
            *reinterpret_cast<uint32_t *>(holder) + code * 4 + 8);
        if (check != 0)
            *reinterpret_cast<uint8_t *>(check + 9) = 1;
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x00671F10 - +0xC44 state machine step (ret 0, guest this in EAX -> ESI).
// The +0x810 flag mask 0x4000100 gates a cleanup path that can be bypassed
// when bit 0x800 is set and the +0xC40 object's +0xC4 value is 0x61. The
// middle section (only when [0xEC2A3C] exists and [0xEAEE80]'s slot 6 is not
// 8) dispatches on [0xEB8F88] through the byte table at 0x0067206C
// ({0,0,2,1,1,2,1,2,1} -> targets 0x671FB8/0x671FC8/0x67200B) and ends with
// 0x0048D0A0 on the +0xC44 object. The tail calls slots 34 and 17 of +0xC44,
// maintains its slot pairs and returns true.
// @lift 00671F10
// @this esi
// @class clMakeCarBase
// @branches 20
// @indirect 4
bool CheckC44State(clMakeCarBase *self)
{
    if (!sub_00672750())
        return false;
    uint32_t sub = self->m_u32_C44;
    void **subVtable = *reinterpret_cast<void ***>(sub);
    if (!reinterpret_cast<bool (*)(uint32_t)>(subVtable[21])(sub))
        return false;
    if (self->m_flag_C38 != 0)
        return false;
    uint32_t flags = self->m_u32_810;
    if ((flags & 0x4000100u) != 0) {
        uint32_t object = self->m_ptr_c40;
        if (object == 0)
            return false;
        if ((flags & 0x800u) == 0 || *reinterpret_cast<uint32_t *>(object + 0xC4) != 0x61) {
            sub_006CF6B0();
            sub_00672640(self);
            self->m_u32_810 &= 0xFFFFEFFFu;
            return false;
        }
    }
    if (g_object_EC2A3C != 0 &&
        !(g_carGlobal != 0 && sub_00749280(reinterpret_cast<uint32_t>(g_carGlobal)) == 8)) {
        uint32_t context = reinterpret_cast<uint32_t>(g_carGlobal);
        uint32_t index = g_u32_EB8F88;
        bool skipCleanup = false;
        switch (index) {
        case 0:
        case 1:
            if (context != 0 && sub_00749280(context) != 6)
                skipCleanup = true;
            break;
        case 3:
        case 4:
        case 6:
        case 8:
            for (uint32_t i = 0; i < 8 && !skipCleanup; ++i) {
                uint32_t manager = g_object_EAEE90;
                void **vtable = *reinterpret_cast<void ***>(manager);
                uint32_t object = reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[6])(manager);
                if (object == 0)
                    continue;
                uint32_t count = *reinterpret_cast<uint32_t *>(object + 0xF0);
                uint32_t quotient = 2 / count;
                uint32_t remainder = 2 % count;
                if ((reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(object + 0xEC))[quotient] &
                     (1u << remainder)) != 0)
                    skipCleanup = true;
            }
            break;
        default:
            break;
        }
        if (!skipCleanup) {
            uint32_t c44 = self->m_u32_C44;
            sub_0048D0A0(g_object_EC2A3C, self->m_index_320,
                          *reinterpret_cast<uint32_t *>(c44 + 0x44));
        }
    }
    uint32_t c44 = self->m_u32_C44;
    if (*reinterpret_cast<uint32_t *>(c44 + 0x44) != 0xB) {
        void **vtable = *reinterpret_cast<void ***>(c44);
        reinterpret_cast<void (*)(uint32_t, uint32_t, uint32_t)>(vtable[34])(c44, 1, 0);
    }
    c44 = self->m_u32_C44;
    void **vtable = *reinterpret_cast<void ***>(c44);
    reinterpret_cast<void (*)(uint32_t)>(vtable[17])(c44);
    MaintainSlotPairs(reinterpret_cast<clMakeCarBase *>(c44),
                     reinterpret_cast<uint32_t>(c44));
    return true;
}
// 0x0065CA20 - +0x490 state update (ret 0, this in ECX -> ESI). When
// 0x00655410 accepts nothing runs. The current +0x490 value is classified
// against the state sets {0xF,0x10,0x11,0x12,0x14} and {0x13,0x14,0x15};
// with [0xEB90A8] clear (or the classification false) the 0x12-entry state
// table is searched for 0x11 and +0x490 becomes 0x11 unless +0x48C already
// is. Then the +0x848 object's +0x18 flags get bit 0, the +0x85C object is
// released, and a +0x484 object in state 0x37 is released through slots 6
// and 0 and cleared. SEH-cookied; the frame is not reproduced.
// @lift 0065CA20
// @this esi
// @class clMakeCarBase
// @branches 23
// @indirect 3
void UpdateState490(clMakeCarBase *self)
{
    static const uint32_t kStates[0x12] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D, 0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C,
    };
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    if (clMakeCarBase__test_lock_bits(self))
        return;
    uint32_t state = self->m_capacity_490;
    const uint32_t target = 0x11;
    bool proceed;
    if (state == 0xF || state == 0x10 || state == 0x11 || state == 0x12 ||
        state == 0x14 || state == 0x15) {
        proceed = state == 0x13 || state == 0x14 || state == 0x15;
    } else if (state == 0x13) {
        proceed = true;
    } else {
        proceed = false;
    }
    bool skipStore = false;
    if (g_flag_EB90A8 != 0 && proceed) {
        skipStore = true;
    } else {
        for (uint32_t i = 0; i < 0x12; ++i) {
            if (kStates[i] == target) {
                skipStore = true;
                break;
            }
        }
    }
    if (!skipStore) {
        if (self->m_counter_48c == target)
            goto tail;
        self->m_capacity_490 = target;
    }
tail:
    uint32_t audio = self->m_audio_handle;
    if (audio != 0)
        *reinterpret_cast<uint32_t *>(audio + 0x18) |= 1;
    {
        uint32_t effect = self->m_effect_handle;
        if (effect != 0) {
            uint32_t inner = *reinterpret_cast<uint32_t *>(effect);
            if (inner != 0) {
                void **vtable = *reinterpret_cast<void ***>(inner);
                reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable[3])(inner, self);
                if (*reinterpret_cast<uint32_t *>(effect) != 0)
                    sub_00642870(1);
            }
        }
    }
    {
        uint32_t handle = self->m_handle_484;
        if (handle != 0 && *reinterpret_cast<uint32_t *>(handle + 0x24) == 0x37) {
            void **vtable = *reinterpret_cast<void ***>(handle);
            reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable[6])(handle, self);
            handle = self->m_handle_484;
            if (handle != 0) {
                vtable = *reinterpret_cast<void ***>(handle);
                reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable[0])(handle, 1);
                self->m_handle_484 = 0;
            }
        }
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x0065B360 - +0x490 state head update (ret 4, this in ECX -> ESI, byte arg
// at [ebp+8]). Requires CheckCarUpdateGate. When +0x348 is set and +0x810 bit
// 0x1000000 is clear, flag bits (2 % [+0xF0]) and (0xB % [+0xF0]) gate a
// counter bump on [0x00EAEEB8]+0x270 (< 0xFF), mirrored into the
// [0x00EAEE5C] object's +0x270 with a +0x3B0 bump when the byte argument is
// non-zero. Then the same +0x490 state classification as 0x0065CA20 (with
// target 1) runs; finally [[+0xD0]+4]+8 is queued through 0x0067B7B0 and
// [[+0xD0]+4]+0xC through UpdateSlotFromIndex. SEH-cookied.
// @lift 0065B360
// @this esi
// @class clMakeCarBase
// @delegated 0x4 ([[+0xD0]+4] sub-object, not a clMakeCarBase field)
// @branches 24
// @indirect 0
void UpdateState490Head(clMakeCarBase *self, uint8_t flag)
{
    static const uint32_t kStates[0x12] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D, 0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C,
    };
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    if (!CheckCarUpdateGate(self))
        return;
    if (self->m_config_348 != 0 && (self->m_u32_810 & 0x1000000u) == 0) {
        uint32_t count = self->m_flag_array_count;
        uint32_t q1 = 2 / count;
        uint32_t r1 = 2 % count;
        uint32_t q2 = 0xB / count;
        uint32_t r2 = 0xB % count;
        uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
        if ((array[q1] & (1u << r1)) == 0 && (array[q2] & (1u << r2)) == 0) {
            uint32_t counter = g_object_EAEEB8;
            uint32_t value = *reinterpret_cast<uint32_t *>(counter + 0x270);
            if (value < 0xFF)
                *reinterpret_cast<uint32_t *>(counter + 0x270) = value + 1;
            if (flag != 0) {
                uint32_t context = g_object_EAEE5C;
                *reinterpret_cast<uint32_t *>(context + 0x270) =
                    *reinterpret_cast<uint32_t *>(counter + 0x270);
                uint32_t contextValue = *reinterpret_cast<uint32_t *>(context + 0x3B0);
                if (contextValue < 0xFF)
                    *reinterpret_cast<uint32_t *>(context + 0x3B0) = contextValue + 1;
            }
        }
    }
    uint32_t state = self->m_capacity_490;
    bool proceed;
    if (state == 0xF || state == 0x10 || state == 0x11 || state == 0x12 ||
        state == 0x14 || state == 0x15) {
        proceed = state == 0x13 || state == 0x14 || state == 0x15;
    } else if (state == 0x13) {
        proceed = true;
    } else {
        proceed = false;
    }
    bool skipStore = false;
    if (g_flag_EB90A8 != 0 && proceed) {
        skipStore = true;
    } else {
        for (uint32_t i = 0; i < 0x12; ++i) {
            if (kStates[i] == 1) {
                skipStore = true;
                break;
            }
        }
    }
    if (!skipStore && self->m_counter_48c != 1)
        self->m_capacity_490 = 1;
    uint32_t inner = self->m_ptr_d0;
    uint32_t object = *reinterpret_cast<uint32_t *>(inner + 4);
    if (object != 0) {
        QueueAnchorFromState(reinterpret_cast<clMakeCarBase *>(object + 8));
        reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(inner + 4) + 0xC)
            ->UpdateSlotFromIndex();
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x0065B8A0 - car physics/effect integration (ret 4; this in ECX -> EBX,
// float at [ebp+8]). The car index is [0xEB8FA8] % 3; it selects entries in
// three tables (0x2030-byte, 0x19C-byte and 72-byte strides at
// [0xEAEDA0]/[0xEAED9C]+0x1DC and through +0x38C). Two float ratios feed the
// smoothing state at +0x860 through 0x00648DA0 (StepSmoothing). The +0xD0
// sub-object chain is queued (0x0067BAF0) and dispatched (DispatchSlotAnchor),
// a normalized +0x760 vector scaled by +0x40 is integrated into +0x7E8..0x7F0,
// +0xAC0 becomes 4, and 0x0076A420/0x0076A1C0 post the +0xB08/+0xB70 blocks.
// NOTE: the x87 stack order of the ratio chain is reconstructed from the
// lift's sync lines.
// @lift 0065B8A0
// @this ebx
// @class clMakeCarBase
// @delegated 0x4 ([[+0xD0]+4] sub-object, not a clMakeCarBase field)
// @extra 0x860 (smoothing state reached by lea only)
// @branches 4
// @indirect 0
void UpdateCarPhysics(clMakeCarBase *self, float delta)
{
    uint32_t index = static_cast<uint32_t>(g_counter_EB8FA8) % 3;
    uint32_t tableBase = g_entryBase_EAEDA0;
    char *entryA = reinterpret_cast<char *>(tableBase) + index * 0x2030;
    uint32_t carIndex = self->m_count_38c;
    char *entryB = reinterpret_cast<char *>(carIndex + (index * 5) * 4) + tableBase; // 0x14-byte stride
    uint32_t tableBase2 = reinterpret_cast<uint32_t>(g_carTableBase);
    char *entryC = reinterpret_cast<char *>(
        *reinterpret_cast<uint32_t *>(tableBase2 + 0x1DC) + (index * 9) * 8);
    float valueA = *reinterpret_cast<float *>(entryA + 0xCC) *
                   *reinterpret_cast<float *>(entryC + 0x18) /
                   *reinterpret_cast<float *>(entryB + 0xCC);
    float ratio = *reinterpret_cast<float *>(entryA + 0xC8) /
                  *reinterpret_cast<float *>(entryB + 0xC8);
    float inverse = 1.0f / ratio;
    float scaled = inverse * *reinterpret_cast<float *>(entryC + 0x1C);
    uint32_t count = self->m_flag_array_count;
    uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
    bool flag = ((array[2 / count] & (1u << (2 % count))) == 0) &&
                ((array[0xB / count] & (1u << (0xB % count))) == 0);
    StepSmoothing(reinterpret_cast<CarLerpState *>(reinterpret_cast<char *>(self) + 0x860),
                  valueA, scaled, delta, 0, flag ? 1 : 0);
    uint32_t inner = self->m_ptr_d0;
    uint32_t object = *reinterpret_cast<uint32_t *>(inner + 4);
    if (object != 0) {
        QueueAnchorFromState3(reinterpret_cast<clMakeCarBase *>(object + 8), 1);
        reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(inner + 4) + 0xC)
            ->DispatchSlotAnchor();
    }
    uint32_t effect = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    float vector[3];
    vector[0] = *reinterpret_cast<float *>(effect + 0x760);
    vector[1] = *reinterpret_cast<float *>(effect + 0x764);
    vector[2] = *reinterpret_cast<float *>(effect + 0x768);
    sub_0040FA40(vector);
    float scale = *reinterpret_cast<float *>(entryC + 0x40);
    *reinterpret_cast<float *>(effect + 0x7E8) += vector[0] * scale;
    *reinterpret_cast<float *>(effect + 0x7EC) += vector[1] * scale;
    *reinterpret_cast<float *>(effect + 0x7F0) += vector[2] * scale;
    self->m_u32_AC0 = 4;
    if (self->m_config_348 != 0)
        sub_0076A420(reinterpret_cast<uint32_t>(self) + 0xB08, 0x51, -1);
    sub_0076A1C0(self->m_count_38c, 5, reinterpret_cast<uint32_t>(self) + 0xB08,
                 reinterpret_cast<uint32_t>(self) + 0xB70);
}
// 0x006074B0 - projects and draws a car position text (this at [ebp+8] in
// ECX; a float pointer at [ebp+0xC], two dwords at [ebp+0x10]/[ebp+0x14]).
// 0x00837BC0 returns a vec3 that is range-checked against [0x992668] and 1.0
// (the third and fourth compare operands come from the lingering x87 stack
// and are NOT established; they are written as the same limit here). Two
// scalars are converted to int (__ftol2), scaled by [0xA79B1C]/[0xA79B20] and
// [0xA177D8], the text is formatted into the 0xEC5598 buffer through
// [0x943394], offset by the position conversions, and drawn through
// 0x00421770/0x00849890. Returns true.
// NOTE: the x87 stack order of the compare chain is reconstructed from the
// lift's sync lines.
// @lift 006074B0
// @this ecx
// @class clMakeCarBase
// @branches 6
// @indirect 1
bool DrawCarPositionText(clMakeCarBase *self, float *position, uint32_t format,
                         uint32_t *formatArgs)
{
    uint32_t context = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint32_t>(g_object_EAF4B0) + 0xEE8) + 0xF4;
    float local[8];
    float *result = sub_00837BC0(self, local, context);
    float x = result[0];
    float y = result[1];
    float z = result[2];
    float limit = g_float_992668;
    if (x < limit)
        return false;
    if (1.0f < x)
        return false;
    if (y < limit)
        return false;
    if (z < limit)
        return false;
    if (0.0f < z)
        return false;
    if (z == 0.0f)
        return false;
    int32_t scaledX = sub_008F1A20(
        (x + y) * static_cast<float>(g_int_A79B1C) * g_double_A177D8);
    int32_t scaledY = sub_008F1A20(
        (z - x) * static_cast<float>(g_int_A79B20) * g_double_A177D8);
    void *formatFn = reinterpret_cast<void *>(g_vsnprintf_943394);
    reinterpret_cast<void (*)(void *, uint32_t, uint32_t, uint32_t *)>(formatFn)(
        g_buffer_EC5598, 0x200, format, formatArgs);
    int32_t textX = scaledX + sub_008F1A20(position[0]);
    int32_t textY = scaledY + sub_008F1A20(position[1]);
    sub_00421770();
    sub_00849890(static_cast<uint32_t>(textX), static_cast<uint32_t>(textY), g_buffer_EC5598);
    return true;
}
float sub_0068D860(clMakeCarBase *self);
bool sub_0068D830(clMakeCarBase *self);
// 0x0067B330 - queues one anchor command selected by the stack argument
// (ret 4, guest this in EAX -> ESI). State 0xB returns false. The anchor
// index is +0x128 when +0x12C == 1, else +0x124, and is mapped through the
// shared 14-entry selector {0,5,5,5,1,2,5,5,5,5,5,5,3,4} (index > 0xD is
// class 5). Commands 0/1/2 assign descriptor codes from their own tables;
// classes 3/4 additionally run 0x0068D860/0x0068D830 before sending. Every
// path sends the 0x14-byte anchor descriptor through SetAnchor5Dword and
// returns true.
// @lift 0067B330
// @this esi
// @class clMakeCarBase
// @branches 29
// @indirect 0
bool QueueAnchorFromIndex(clMakeCarBase *self, uint32_t command)
{
    static const uint8_t kAnchorSelector[0xE] = {
        0, 5, 5, 5, 1, 2, 5, 5, 5, 5, 5, 5, 3, 4,
    };
    if (self->m_state_1C0 == 0xB)
        return false;
    uint32_t index = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
    uint32_t anchorClass = index <= 0xD ? kAnchorSelector[index] : 5;
    AnchorDescriptor descriptor;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0;
    descriptor.m_field10 = *reinterpret_cast<uint32_t *>(&g_float_992668);
    uint32_t code;
    bool advanced = false;
    switch (command) {
    case 0:
        code = 2;
        switch (anchorClass) {
        case 1: code = 8; break;
        case 2: code = 9; break;
        case 3: code = 0x10; advanced = true; break;
        case 4: code = 0x11; advanced = true; break;
        case 5: descriptor.m_field8 = 1; break;
        default: break;
        }
        break;
    case 1:
        code = 1;
        switch (anchorClass) {
        case 1: code = 6; break;
        case 2: code = 7; break;
        case 3: code = 0xE; advanced = true; break;
        case 4: code = 0xF; advanced = true; break;
        case 5: descriptor.m_field8 = 1; break;
        default: break;
        }
        break;
    default:
        code = 3;
        switch (anchorClass) {
        case 1: code = 0xA; break;
        case 2: code = 8; break;
        case 3: code = 0x12; advanced = true; break;
        case 4: code = 0x13; advanced = true; break;
        case 5: descriptor.m_field8 = 1; break;
        default: break;
        }
        break;
    }
    descriptor.m_code = code;
    if (advanced) {
        descriptor.m_fieldC = static_cast<uint32_t>(sub_0068D860(self));
        bool ok = sub_0068D830(self);
        if (ok)
            *reinterpret_cast<uint8_t *>(&descriptor.m_field8 + 1) = 1;
    }
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
    return true;
}
// Out-of-slice callees of this continuation (named in
// tools/externals-fragment.tsv unless already mapped).
void sub_0084D3F0(uint32_t object, const float *matrix); // 0x0084D3F0
void sub_008386E0(const char *file, const float *matrix, uint32_t line); // 0x008386E0
void sub_00837A60(float *out, const float *matrix);      // 0x00837A60 (out in EAX, matrix in ECX)
void sub_00849D50(float *out, const float *vector);      // 0x00849D50 (out in EDX, vector pushed)
void sub_0076E820(float *out, uint32_t target, float a, float b, float c); // 0x0076E820 (out in EAX)
void sub_00741350(uint32_t object, uint32_t value);      // 0x00741350
float sub_008330B0(float a, float b);                    // 0x008330B0 (cdecl, two stack floats)
void sub_006CEB80(uint32_t object, uint32_t ecxArg, uint32_t stackArg); // 0x006CEB80
void sub_006CFD10(uint32_t object, uint32_t ecxArg, uint32_t stackArg); // 0x006CFD10 (object in EDX)
uint32_t sub_00832FB0(uint32_t value);                   // 0x00832FB0 (argument in EAX)
void RefreshSlotsFromNames(clMakeCarBase *self);         // 0x0065E950 (reconstructed in cont-kart3)
void sub_006896F0(uint32_t object, uint32_t arg1, uint32_t arg2); // 0x006896F0
uint32_t sub_00431990(uint32_t object, uint32_t arg, uint32_t id, int32_t c, uint32_t d); // 0x00431990
uint32_t FindSlotByValue(float value, uint32_t start, uint32_t offset); // 0x00649790 (reconstructed in cont-kart3)
void StepSmoothing(CarLerpState *self, float in0, float in1, float in2, uint32_t mode, uint32_t edxIn); // 0x00648DA0 (reconstructed in cont-kart3)
void QueueAnchorFromState3(clMakeCarBase *self, uint8_t flag); // 0x0067BAF0 (reconstructed in cont-kart3)
void DecaySlotTimer(clMakeCarBase *self, float delta);   // 0x0065FE00 (reconstructed in cont-kart3)
void SortSlotPairs(clMakeCarBase *self);                 // 0x006727E0 (reconstructed in cont-kart3)
void sub_006CF1B0(uint32_t object);                      // 0x006CF1B0
void sub_00412300(float *out, const float *a, const float *b); // 0x00412300 (vec3 cross wrapper)
float sub_008F1BD6(float value);                         // 0x008F1BD6 (_CIacos)
void sub_006441D0(float *out, uint32_t source);          // 0x006441D0
void *sub_008F1CD2(uint32_t object, uint32_t, void *sourceType, void *targetType, uint32_t); // 0x008F1CD2
void sub_00837CA0(uint32_t rotation, const float *a, const float *b); // 0x00837CA0
void sub_00833030(float value);                          // 0x00833030
uint32_t sub_00690940(uint32_t code, uint32_t object, uint32_t arg); // 0x00690940
bool sub_0048A7D0(uint32_t *value);                      // 0x0048A7D0
void sub_00671EF0(clMakeCarBase *self, uint32_t value);  // 0x00671EF0
void sub_0064B370(uint32_t object, void *out);           // 0x0064B370
void sub_00494130(uint32_t object, clMakeCarBase *self); // 0x00494130
void sub_006A9DA0(clMakeCarBase *self, const void *block); // 0x006A9DA0
void sub_006CECD0(uint32_t object, uint32_t value);      // 0x006CECD0
bool sub_00690760(uint32_t object);                      // 0x00690760
void sub_00494D50(uint32_t object, clMakeCarBase *self); // 0x00494D50
void sub_006429B0(clMakeCarBase *self, uint32_t object); // 0x006429B0
void sub_00873BF0(const float *a, const float *b, float *out); // 0x00873BF0
void sub_00874130(const float *a, const float *b, float *out); // 0x00874130
bool sub_0061A680(clMakeCarBase *self);                  // 0x0061A680
uint32_t sub_0066EEA0(void *out, void *thisBlock, const void *source, float value); // 0x0066EEA0
void sub_0066EFA0(void *out, uint32_t input);            // 0x0066EFA0
uint32_t sub_00837340(uint32_t object, const void *block); // 0x00837340
uint32_t sub_004188E0(float *out, uint32_t source, const float *matrix); // 0x004188E0
void sub_00410180(const void *block);                    // 0x00410180
void sub_0041D9C0(void *block);                          // 0x0041D9C0
void sub_00410C70(uint32_t self, void *out);             // 0x00410C70
uint32_t sub_006696C0(uint32_t object, const float *matrix, uint32_t code); // 0x006696C0
bool sub_0068A260(uint32_t object, float *a, float *b, float *c); // 0x0068A260
uint32_t sub_0040F9C0(float *out, const float *a, const float *b, float value); // 0x0040F9C0
uint32_t sub_0040F960(float *out, const void *source);     // 0x0040F960
void sub_00410140(const float *a, const float *b, const float *c); // 0x00410140
float sub_0040FA00();                                    // 0x0040FA00 (returns in st0)
uint32_t sub_006CB250(uint32_t object);                      // 0x006CB250 (object in ESI)
uint32_t sub_00433D40(uint32_t out, uint32_t table, const float *vector); // 0x00433D40
uint32_t sub_00433D20(uint32_t value);                   // 0x00433D20
void sub_004C1920(uint32_t object, const float *matrix); // 0x004C1920
void sub_0065F250(clMakeCarBase *self);                 // 0x0065F250
void sub_008388D0(const char *file, const float *matrix, uint32_t line, float value); // 0x008388D0
void sub_0065527B();                                    // 0x0065527B (covered extent continuation)
void sub_00642B30(uint32_t object, clMakeCarBase *car);  // 0x00642B30 (reconstructed in cont-kart3)
bool IsSlotFree(CarEffectObject *self);                  // 0x0066C380
uint32_t CreateEffectInstance(CarEffectObject *self, uint32_t code); // 0x00669830 (returns in AL)
void clVfx_destroy_instance(uint32_t instance);          // 0x004C1AE0
bool clVfx_is_alive(uint32_t instance);                  // 0x004C1B30
uint32_t AttachEffect(CarEffectObject *self, uint32_t block, uint32_t code, uint32_t ecxArg); // 0x006696F0
void sub_0065E8F0(clMakeCarBase *self, uint32_t value);   // 0x0065E8F0
uint32_t sub_00837FE0(float angle, uint32_t a, uint32_t b, uint32_t c); // 0x00837FE0
float sub_008F1BDC(float a, float b);                    // 0x008F1BDC (_CIatan2)
uint32_t sub_00838050(float angle);                      // 0x00838050
void sub_008379F0(const float *a, const float *b);       // 0x008379F0
void sub_00837AF0(const float *a, const float *b);       // 0x00837AF0
void sub_00849C90(const float *a, const float *b);       // 0x00849C90
float sub_00649530(uint32_t object, const float *vector); // 0x00649530
void sub_00874160(const float *a, const float *b, float *out); // 0x00874160
void sub_0087E2D0(uint32_t object, float *matrix);       // 0x0087E2D0
uint32_t sub_00749280(uint32_t value);                   // 0x00749280
void sub_006CF6B0(clMakeCarBase *self);                  // 0x006CF6B0
void sub_006CF590(clMakeCarBase *self);                  // 0x006CF590
void sub_0065FEA0(clMakeCarBase *self, uint32_t value);  // 0x0065FEA0
uint32_t sub_00671B60(uint32_t value);                   // 0x00671B60
bool sub_006CF450(clMakeCarBase *self);                  // 0x006CF450
uint32_t sub_00672730(clMakeCarBase *self);              // 0x00672730
void sub_006CF730(uint32_t value, uint32_t mode);        // 0x006CF730
void sub_004122B0(const float *a, const float *b, float *out); // 0x004122B0
void sub_008745D0(uint32_t ecxValue, float *matrix, uint32_t value, float scale); // 0x008745D0
void sub_0065156F();                                    // 0x0065156F
float sub_008F1C06(float value);                         // 0x008F1C06 (import thunk, float)
void sub_004887B0(uint32_t value);                       // 0x004887B0
void sub_00838840(const char *file, const void *block, uint32_t line); // 0x00838840
void sub_00648CE0(uint32_t object, uint32_t code, const float *vector); // 0x00648CE0
void sub_00648D60(uint32_t object);                      // 0x00648D60
void sub_0076A540(uint32_t object, uint32_t value);      // 0x0076A540
bool sub_00649140(clMakeCarBase *self);                  // 0x00649140
bool sub_00649160(clMakeCarBase *self);                  // 0x00649160
void sub_006383A0(float *out, uint32_t source);          // 0x006383A0
void sub_0067B9B0(uint32_t *out, uint32_t value);        // 0x0067B9B0
void sub_0067BC10(uint32_t object);                      // 0x0067BC10
void sub_0067C0D0(uint32_t object, const float *vector); // 0x0067C0D0
void sub_0067C020(uint32_t object, uint32_t value);      // 0x0067C020
void sub_0067B6F0(uint32_t object);                      // 0x0067B6F0
bool sub_004952C0();                                    // 0x004952C0
uint32_t sub_004952E0(uint32_t value);                   // 0x004952E0
float CipowThunk(float value);                         // 0x008F1C0C (import thunk, float overload)
void sub_0061EC60(uint32_t object, float value);         // 0x0061EC60
uint32_t sub_00658EB0(clMakeCarBase *self);              // 0x00658EB0
void sub_0061CEE0(uint32_t a, float f0, float f1, float f2, float f3, float f4, uint32_t b, uint32_t c); // 0x0061CEE0
void sub_00838130(float *out, float f0, float f1, float f2); // 0x00838130 (BuildTransform40)
// 0x006571C0 - re-bases the two effect objects at +0xE8 and +0x2C8 onto the
// car's current 4x4 matrix, one block per object (ret 4, car at [ebp+8]).
// Per object: the 0x30-byte entry selected by +0x390 supplies a rate and a
// phase float; the rate is offset by the double at 0xA176D0, scaled by the
// object's +0x2D4/+0x2D8 timer and +0xBFC, and stored at effect+0x134 after a
// second scaling by +0x5BC and +0xC0C. A three-float basis {0, rate*+0x5BC*
// [0xA17F60]+[0xA17F58], phase} is transformed (0x00837BC0) against the
// matrix at +0x640; the matrix is copied and its translation column replaced
// by the result, traced (0x008386E0) and handed to 0x0084D3F0 with the effect
// object. The two blocks swap which of the two 3-float buffers is the matrix
// and which is the output.
// @lift 006571C0
// @this ebx
// @class clMakeCarBase
// @extra 0x2D4 0x2D8 0x55C 0xBFC 0xC0C 0x640 (x87-only floats + lea-only matrix)
// @branches 2
// @indirect 0
void UpdateEffectTransforms(clMakeCarBase *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    CarEntrySample *entry = reinterpret_cast<CarEntrySample *>(
        reinterpret_cast<char *>(g_entryBase_EAEDA0) + self->m_u32_390 * 0x30 + 0x6470);
    float basisA[3]; // [ebp-0x60]: matrix of the first block, output of the second
    float basisB[3]; // [ebp-0x6C]: output of the first block, matrix of the second
    float transform[16];

    float phase = entry->m_value_0C;
    if (self->m_ptr_e8 != 0) {
        float delta = entry->m_value_08 - static_cast<float>(g_double_A176D0);
        float scaled = delta * self->m_timer_2d4 * self->m_f32_BFC;
        reinterpret_cast<CarEffectObjectView *>(self->m_ptr_e8)->m_value_134 =
            (self->m_timer_2d4 + scaled) * self->m_floats_55C[0x18] * self->m_f32_C0C;
        basisA[0] = 0.0f;
        basisA[1] = static_cast<float>(scaled * self->m_floats_55C[0x18] * g_double_A17F60 + g_double_A17F58);
        basisA[2] = phase;
        sub_00837BC0(basisB, basisA, self->m_matrix_640);
        std::memcpy(transform, self->m_matrix_640, sizeof(transform));
        transform[12] = basisB[0];
        transform[13] = basisB[1];
        transform[14] = basisB[2];
        sub_008386E0(g_str_9BE4A0, transform, 0x149B);
        sub_0084D3F0(self->m_ptr_e8, transform);
    }
    if (self->m_counter_2c8 != 0) {
        float delta = entry->m_value_08 - static_cast<float>(g_double_A176D0);
        float scaled = delta * self->m_timer_2d8 * self->m_f32_BFC;
        reinterpret_cast<CarEffectObjectView *>(self->m_counter_2c8)->m_value_134 =
            (self->m_timer_2d8 + scaled) * self->m_floats_55C[0x18] * self->m_f32_C0C;
        basisB[0] = 0.0f;
        basisB[1] = static_cast<float>(scaled * self->m_floats_55C[0x18] * g_double_A17F60 + g_double_A17F58);
        basisB[2] = phase;
        sub_00837BC0(basisA, basisB, self->m_matrix_640);
        std::memcpy(transform, self->m_matrix_640, sizeof(transform));
        transform[12] = basisA[0];
        transform[13] = basisA[1];
        transform[14] = basisA[2];
        sub_008386E0(g_str_9BE4A0, transform, 0x14B3);
        sub_0084D3F0(self->m_counter_2c8, transform);
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x0067B590 - queues the 0x3E anchor command (ret 4; this in ECX -> ESI,
// index in EAX, one stack argument forwarded to 0x0076A420).
// State +0x1C0 == 0xB returns false. The 0x14-byte descriptor is
// {0x3E, 8, word 0, 0.0, [0x992668]}; index 0..0xA selects the descriptor code
// through the jump table at 0x67B6A4 (0->0x2A, 1/2->0x2B, 3->0x2D, 4->0x2E,
// 5->0x34, 6->0x30, 7->0x2C, 8->0x2A, 9->0x2F, 0xA->0x67C400(this)); index
// > 0xA keeps 0x3E. When the code differs from +0x128/+0x124 (selected by
// +0x12C == 1) and slot 17 of [0xEAEE90] accepts, descriptor+4 becomes 0.
// Then the index selects a 0x76A420(arg, code, -1) post through the byte
// table at 0x67B6E4 and the target table at 0x67B6D0: 0/8 -> 0x63, 1/2 ->
// 0x64, 5 -> 0x62, 9 -> 0x5D. SetAnchor5Dword sends the descriptor.
// @lift 0067B590
// @this esi
// @class clMakeCarBase
// @branches 26
// @indirect 1
bool QueueAnchorCommand3E(clMakeCarBase *self, uint32_t object, uint32_t index)
{
    if (self->m_state_1C0 == 0xB)
        return false;
    AnchorDescriptor descriptor;
    descriptor.m_code = 0x3E;
    descriptor.m_field4 = 8;
    descriptor.m_field8 = 0;
    descriptor.m_fieldC = 0;
    descriptor.m_field10 = *reinterpret_cast<uint32_t *>(&g_float_992668);
    uint32_t code = 0x3E;
    switch (index) {
    case 0: case 8: code = 0x2A; break;
    case 1: case 2: code = 0x2B; break;
    case 3: code = 0x2D; break;
    case 4: code = 0x2E; break;
    case 5: code = 0x34; break;
    case 6: code = 0x30; break;
    case 7: code = 0x2C; break;
    case 9: code = 0x2F; break;
    case 0xA: code = sub_0067C400(self); break;
    default: break;
    }
    descriptor.m_code = code;
    uint32_t anchorIndex = self->m_index_12C == 1 ? self->m_index_128 : self->m_index_124;
    if (code != anchorIndex) {
        void *object = reinterpret_cast<void *>(g_object_EAEE90);
        if (object != nullptr) {
            void **vtable = *reinterpret_cast<void ***>(object);
            if (reinterpret_cast<bool (*)(void *)>(vtable[17])(object))
                descriptor.m_field4 = 0;
        }
    }
    switch (index) {
    case 0: case 8: sub_0076A420(object, 0x63, -1); break;
    case 1: case 2: sub_0076A420(object, 0x64, -1); break;
    case 5: sub_0076A420(object, 0x62, -1); break;
    case 9: sub_0076A420(object, 0x5D, -1); break;
    default: break;
    }
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
    return true;
}
// 0x0066E160 - randomized effect-offset update (ret 4; object in EDI, delta
// float at [ebp+8]). The object's +0xA8/+0xAC must both be 7. The car at
// [object] supplies a vec3 (+0x36C) and a matrix (+0x5E8); the matrix
// transforms a {0, 0, [0x98BE38]} vector (0x00837A60 then 0x00849D50) which is
// added to the car vec3. The delta accumulates in +0xB8; below the threshold
// [0xA176E0] nothing else happens. Otherwise four rand() calls (0x9434D0)
// give `% 10` samples that jitter the vector and two radius floats, a ripple is
// posted to [[0xEAEE84]+0x38]+0x2554 through 0x0076E820 when that object
// exists, the +0x348 config byte releases 0x741350([0xEAEE84], 1), and the
// accumulator is reset to rand()%2.
// @lift 0066E160
// @this edi
// @class CarEffectState
// @extra 0x0 0xB8 (pointer at +0 and the x87-only accumulator)
// @branches 7
// @indirect 5
void UpdateEffectOffset(CarEffectState *state, float delta)
{
    if (state->m_mode_A8 != 7 || state->m_mode_AC != 7)
        return;
    clMakeCarBase *car = state->m_car;
    float vecOffset[3] = {0.0f, 0.0f, g_float_98BE38};
    float vecAccum[3] = {car->m_floats_360[3], car->m_floats_360[4], car->m_floats_360[5]}; // +0x36C..+0x374
    float matrixBlock[0x11];
    float vecOut[3];
    sub_00837A60(matrixBlock, &car->m_floats_55C[0x23]); // +0x5E8 matrix
    sub_00849D50(vecOut, vecOffset);
    vecAccum[0] += vecOut[0]; // the lift also copies vecOut back over vecOffset (dead)
    vecAccum[1] += vecOut[1];
    vecAccum[2] += vecOut[2];
    state->m_accum_B8 += delta;
    if (state->m_accum_B8 < static_cast<float>(g_double_A176E0))
        return;
    uint32_t random = reinterpret_cast<uint32_t (*)()>(g_rand_9434D0)();
    float radiusA = static_cast<float>(static_cast<int32_t>(random) % 10) * static_cast<float>(g_double_A17CD8)
        + static_cast<float>(g_double_A177D8);
    random = reinterpret_cast<uint32_t (*)()>(g_rand_9434D0)();
    float radiusB = static_cast<float>(static_cast<int32_t>(random) % 10) * static_cast<float>(g_double_A17CD8)
        + static_cast<float>(g_double_A17F10);
    random = reinterpret_cast<uint32_t (*)()>(g_rand_9434D0)();
    vecAccum[0] += static_cast<float>(static_cast<int32_t>(random) % 10) * static_cast<float>(g_double_A17740)
        - static_cast<float>(g_double_A177D8);
    random = reinterpret_cast<uint32_t (*)()>(g_rand_9434D0)();
    vecAccum[2] += static_cast<float>(static_cast<int32_t>(random) % 10) * static_cast<float>(g_double_A17740)
        - static_cast<float>(g_double_A177D8);
    uint32_t holder = g_object_EAEE84;
    uint32_t target = *reinterpret_cast<uint32_t *>(
        *reinterpret_cast<uint32_t *>(holder + 0x38) + 0x2554);
    if (target != 0)
        sub_0076E820(vecAccum, target, radiusA, radiusB, g_float_98C118);
    if (car->m_config_348 != 0 && g_object_EAEE84 != 0)
        sub_00741350(g_object_EAEE84, 1);
    random = reinterpret_cast<uint32_t (*)()>(g_rand_9434D0)();
    state->m_accum_B8 = static_cast<float>(static_cast<int32_t>(random) % 2);
}
// 0x0064A3D0 - spring/oscillator step over the state at ESI, gated by the car
// in ECX. Velocity +0x18 is integrated into position +0xC and decremented by
// [0xA17D10]; a positive position clears the active flag and returns. The
// position is then re-seeded with the velocity. With the flag clear (or a NaN
// velocity) the velocity is copied to +8/+0x10 and the flag cleared. A set
// flag proceeds only when the car's +0x9C is >= 2, +0x810 & 0x600 is clear and
// the +0x72C float of the object at [+0xCC] is greater than [0xA17C24]: the
// ratio (raw - [0xA179A0]) / [0xA17738] is clamped and multiplied by
// 0x008330B0([0x99318C], [0x94678C]) into +0x18, and +8/+0x10 are zeroed.
// @lift 0064A3D0
// @this esi
// @class CarSpringState
// @extra 0x0 0x8 0xC 0x10 0x18 (byte flag at +0 and x87-only floats)
// @branches 8
// @indirect 0
void UpdateSpringState(CarSpringState *state, clMakeCarBase *car)
{
    state->m_value_0C += state->m_value_18;
    state->m_value_18 -= static_cast<float>(g_double_A17D10);
    if (0.0f < state->m_value_0C) {
        state->m_active = 0;
        return;
    }
    state->m_value_0C = state->m_value_18;
    if (state->m_active == 0 || state->m_value_18 != state->m_value_18) {
        state->m_value_08 = state->m_value_18;
        state->m_active = 0;
        state->m_value_10 = state->m_value_18;
        return;
    }
    if (static_cast<int32_t>(car->m_counter_9c) >= 2 && (car->m_u32_810 & 0x600) == 0) {
        uint32_t inner = *reinterpret_cast<uint32_t *>(car->m_ptr_cc);
        float raw = *reinterpret_cast<float *>(inner + 0x72C);
        if (raw > g_float_A17C24) {
            // x87 clamp transcribed as {0, 1, raw}; the exact operand order is
            // not established (the lift compares equality against 0 and 1).
            float ratio = (raw - static_cast<float>(g_double_A179A0)) / static_cast<float>(g_double_A17738);
            float clamped = ratio < 0.0f ? 0.0f : (ratio > 1.0f ? 1.0f : ratio);
            state->m_active = 0;
            state->m_value_18 = sub_008330B0(g_float_99318C, g_float_94678C) * clamped;
            state->m_value_08 = 0.0f;
            state->m_value_10 = 0.0f;
            return;
        }
    }
    state->m_value_08 = state->m_value_18;
    state->m_active = 0;
    state->m_value_10 = state->m_value_18;
}
// 0x00663000 - condition timer update (ret 4, this in ECX -> ESI, float at
// [ebp+8]). The carried value is the smaller of the argument and [0xA8CFE4]
// (10.0; x87 operand order not established, the lift model reads a min).
// When [0xEAEEA0] and the +0x348 config byte are set and the flag-array bits
// 2%[+0xF0] and 0xB%[+0xF0] are clear, the +0xC4D byte is consumed: with a
// previous byte set, or when the +0xC50 countdown exceeds the carried value,
// the countdown either subtracts the value (and sets the [0xEAEEA0] state to
// 0xD) or reloads to 60.0 - value; otherwise the countdown is cleared and a
// 0xD state of [0xEAEEA0] is reset to 0. Finally the value is forwarded to
// vtable slot 13 of the +0x848 audio object and of [+0x85C], then the car's
// own slot 76 runs.
// @lift 00663000
// @this esi
// @class clMakeCarBase
// @extra 0xC50 (x87-only countdown)
// @branches 11
// @indirect 4
void UpdateConditionTimer(clMakeCarBase *self, float arg)
{
    float carried = arg < g_float_A8CFE4 ? arg : g_float_A8CFE4;
    if (g_object_EAEEA0 != 0 && self->m_config_348 != 0) {
        uint32_t *flags = reinterpret_cast<uint32_t *>(self->m_flag_array);
        uint32_t index = 2 / self->m_flag_array_count;
        uint32_t mask = 1u << (2 % self->m_flag_array_count);
        if ((flags[index] & mask) == 0) {
            index = 0xB / self->m_flag_array_count;
            mask = 1u << (0xB % self->m_flag_array_count);
            if ((flags[index] & mask) == 0) {
                uint8_t old = self->m_flag_C4D;
                self->m_flag_C4D = 0;
                if (old != 0 || self->m_f32_C50 > carried) {
                    if (self->m_f32_C50 > carried) {
                        *reinterpret_cast<uint32_t *>(g_object_EAEEA0) = 0xD;
                        self->m_f32_C50 -= carried;
                    } else {
                        self->m_f32_C50 = g_float_992374 - carried;
                    }
                } else {
                    self->m_f32_C50 = 0.0f;
                    if (*reinterpret_cast<uint32_t *>(g_object_EAEEA0) == 0xD)
                        *reinterpret_cast<uint32_t *>(g_object_EAEEA0) = 0;
                }
            }
        }
    }
    if (self->m_audio_handle != 0) {
        void *object = reinterpret_cast<void *>(self->m_audio_handle);
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, float, clMakeCarBase *)>(vtable[13])(object, carried, self);
    }
    uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_effect_handle);
    if (inner != 0) {
        void **vtable = *reinterpret_cast<void ***>(inner);
        reinterpret_cast<void (*)(uint32_t, float, clMakeCarBase *)>(vtable[13])(inner, carried, self);
    }
    void **vtable = *reinterpret_cast<void ***>(self);
    reinterpret_cast<void (*)(clMakeCarBase *)>(vtable[76])(self);
}
// 0x00664280 - car slot-table registration (this in ECX -> ESI). When the
// +0x9E8 counter is positive, the [0xEB8F88] selector picks one of the two
// three-id tables (0x9DDBE4 for 4/6, 0x9DDBD8 otherwise) indexed by the
// clamped counter-1, and a valid id (+ != -1) is inserted into the 10-entry
// table at [0xEAEE5C]+0x2F0 (stride 0x10, id at +0, flags 1/0/0) after
// 0x006CEB80(+0xC40 object, 0x10, 1). For selector 3/8 a car is fetched from
// [0xEAEE90] slot 15, its +0x3A0 maximized into self's +0x3A0 when slot 30
// accepts, and an entry is registered in the +0xC40 table (id 0x69, flags
// 1/1/0xF at +4..+0x10, counter +0x94 incremented, 0x006CFD10 on +0xCC).
// A unique random id (0x00832FB0(2)+1 against the 0xA8E528 table) is assigned
// at [owner+0x320] when the owner's slot 30 accepts. The [0xEAEE5C] table is
// updated again for a non-zero +0x348 config, then 0x006896F0(+0x3A0,
// [[+0xD0]+4]+0xC, 0) runs, the name slots are refreshed and +0x39C is
// published to [0xEB8FA0].
// @lift 00664280
// @this esi
// @class clMakeCarBase
// @branches 26
// @indirect 3
void UpdateCarSlotRegistration(clMakeCarBase *self)
{
    if (static_cast<int32_t>(self->m_counter_9e8) > 0) {
        const int32_t *ids = g_u32_EB8F88 == 4 || g_u32_EB8F88 == 6
            ? reinterpret_cast<const int32_t *>(0x009DDBE4)
            : reinterpret_cast<const int32_t *>(0x009DDBD8);
        int32_t index = static_cast<int32_t>(self->m_counter_9e8) - 1;
        if (index < 0)
            index = 0;
        else if (index > 2)
            index = 2;
        int32_t id = ids[index];
        if (id != -1) {
            sub_006CEB80(self->m_ptr_c40, 0x10, 1);
            if (self->m_config_348 != 0) {
                uint32_t holder = g_object_EAEE5C;
                uint32_t *entry = nullptr;
                uint32_t *cursor = reinterpret_cast<uint32_t *>(holder + 0x2F0);
                for (uint32_t i = 0; i < 0xA; i++, cursor += 4) {
                    if (*cursor == 0xFFFFFFFF) {
                        entry = cursor;
                        break;
                    }
                }
                if (entry != nullptr) {
                    *entry = static_cast<uint32_t>(id);
                    entry[1] = 1;
                    entry[2] = 0;
                    entry[3] = 0;
                }
            }
        }
    }
    if (g_u32_EB8F88 == 3 || g_u32_EB8F88 == 8) {
        uint32_t manager = g_object_EAEE90;
        void **managerVtable = *reinterpret_cast<void ***>(manager);
        uint32_t car = reinterpret_cast<uint32_t (*)(void *, clMakeCarBase *)>(managerVtable[15])(
            reinterpret_cast<void *>(manager), self);
        if (car != 0) {
            void **carVtable = *reinterpret_cast<void ***>(car);
            if (reinterpret_cast<bool (*)(uint32_t)>(carVtable[30])(car)) {
                uint32_t other = *reinterpret_cast<uint32_t *>(car + 0x3A0);
                uint32_t value = self->m_field_3A0;
                if (static_cast<int32_t>(value) < static_cast<int32_t>(other))
                    value = other;
                self->m_field_3A0 = value;
            }
        }
        uint32_t table = self->m_ptr_c40;
        uint32_t *entry = nullptr;
        uint32_t entryIndex = 0;
        uint32_t *cursor = reinterpret_cast<uint32_t *>(table + 4);
        for (; entryIndex < 9; entryIndex++, cursor += 4) {
            if (*cursor == 0xFFFFFFFF) {
                entry = cursor;
                break;
            }
        }
        if (entry != nullptr) {
            uint32_t *target = reinterpret_cast<uint32_t *>(table + (entryIndex << 4));
            target[1] = 0x69;
            target[2] = 1;
            target[3] = 1;
            target[4] = 0xF;
            *reinterpret_cast<uint32_t *>(table + 0x94) += 1;
            sub_006CFD10(table + 0xCC, 0xF, g_u32_EB8F88);
        }
        uint32_t owner = *reinterpret_cast<uint32_t *>(table);
        void **ownerVtable = *reinterpret_cast<void ***>(owner);
        if (reinterpret_cast<bool (*)(uint32_t)>(ownerVtable[30])(owner)) {
            uint32_t index = *reinterpret_cast<uint32_t *>(owner + 0x320);
            for (;;) {
                uint32_t candidate = sub_00832FB0(2) + 1;
                uint32_t i = 0;
                for (; i < 8; i++) {
                    if (i == index)
                        continue;
                    if (reinterpret_cast<uint32_t *>(0x00A8E528)[i] == candidate)
                        break;
                }
                if (i != 8)
                    continue;
                reinterpret_cast<uint32_t *>(0x00A8E528)[index] = candidate;
                break;
            }
        }
    }
    if (self->m_config_348 != 0) {
        uint32_t holder = g_object_EAEE5C;
        uint32_t *entry = nullptr;
        uint32_t *cursor = reinterpret_cast<uint32_t *>(holder + 0x2F0);
        for (uint32_t i = 0; i < 0xA; i++, cursor += 4) {
            if (*cursor == 0xFFFFFFFF) {
                entry = cursor;
                break;
            }
        }
        if (entry != nullptr) {
            *entry = 0x69;
            entry[1] = 1;
            entry[2] = 0;
            entry[3] = 0;
        }
    }
    uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
    object = *reinterpret_cast<uint32_t *>(object + 4);
    uint32_t value = object != 0 ? *reinterpret_cast<uint32_t *>(object + 0xC) : 0;
    sub_006896F0(self->m_field_3A0, value, 0);
    RefreshSlotsFromNames(self);
    if (self->m_config_348 != 0)
        g_u32_EB8FA0 = self->m_v39C;
}
// 0x00649270 - line-point update of a car (ret 4; record in EDI, slot id at
// [ebp+8]). The slot table is reached through [0xEAEE80]+0x4C. A non-empty
// table head is queried through 0x00431990(object, id, arg, -0x1E, 5) and the
// answer replaces the record id. With the +0x2C byte clear, an entry of the
// 0x14-stride table is copied into +8/+0xC/+0x10 and, when [0xA17F80] is
// greater than +0xC, two probes (0x00649790 with offset 1 and -1) locate the
// neighbouring 0x28-stride entries; their delta is stored and normalized by
// 0x0040FA40. Otherwise +0x14..+0x1C get the tangent {+0x10, +0xC, -+8}.
// Finally the +0x24 word of the current entry is copied to +4 and the
// +0x20/+0x24 array is scanned from +0x28, advancing by 0xC-byte records
// (wrapping) while the compared time stays on the same side of the id.
// @lift 00649270
// @this edi
// @class CarLinePoint
// @extra 0x0 0x8 0xC 0x10 0x14 0x18 0x1C (id at +0 and floats reached through ESI / x87)
// @branches 13
// @indirect 0
void SetLinePoint(CarLinePoint *point, uint32_t arg)
{
    uint32_t chain = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carGlobal) + 0x4C);
    uint32_t object = *reinterpret_cast<uint32_t *>(chain);
    uint32_t id = point->m_id;
    if (object != 0)
        object = sub_00431990(object, arg, id, -0x1E, 5);
    point->m_id = object;
    if (point->m_flag_2C == 0) {
        uint32_t count = 0;
        uint32_t head = *reinterpret_cast<uint32_t *>(chain);
        if (head != 0) {
            uint32_t block = *reinterpret_cast<uint32_t *>(head + 4);
            count = *reinterpret_cast<uint32_t *>(block + 4);
        }
        int32_t index = static_cast<int32_t>(point->m_id) % static_cast<int32_t>(count);
        uint32_t table = *reinterpret_cast<uint32_t *>(chain + 4);
        uint32_t entry = table + static_cast<uint32_t>(index) * 0x14;
        point->m_point_8 = *reinterpret_cast<float *>(entry);
        point->m_point_C = *reinterpret_cast<float *>(entry + 4);
        point->m_point_10 = *reinterpret_cast<float *>(entry + 8);
        if (g_float_A17F80 > point->m_point_C) {
            uint32_t probe = FindSlotByValue(g_float_A17F80, point->m_id, 1);
            uint32_t next = *reinterpret_cast<uint32_t *>(chain);
            uint32_t entryA = 0;
            uint32_t entryB = 0;
            if (next != 0) {
                uint32_t probeB = FindSlotByValue(g_float_A17F80, point->m_id, 0xFFFFFFFF);
                uint32_t block = *reinterpret_cast<uint32_t *>(next + 4);
                uint32_t base = *reinterpret_cast<uint32_t *>(block);
                entryB = base + probeB * 0x28;
                entryA = base + probe * 0x28;
            }
            float deltaY = *reinterpret_cast<float *>(entryA + 4) - *reinterpret_cast<float *>(entryB + 4);
            point->m_point_8 = *reinterpret_cast<float *>(entryA) - *reinterpret_cast<float *>(entryB);
            point->m_point_C = 0.0f;
            point->m_point_10 = deltaY;
            sub_0040FA40(&point->m_point_8);
        } else {
            float value = point->m_point_C;
            float negX = -point->m_point_8;
            point->m_tangent_14 = point->m_point_10;
            point->m_tangent_18 = value;
            point->m_tangent_1C = negX;
        }
    }
    uint32_t next = *reinterpret_cast<uint32_t *>(chain);
    uint32_t entry = 0;
    if (next != 0) {
        uint32_t block = *reinterpret_cast<uint32_t *>(next + 4);
        uint32_t base = *reinterpret_cast<uint32_t *>(block);
        entry = base + point->m_id * 0x28;
    }
    uint16_t word = *reinterpret_cast<uint16_t *>(entry + 0x24);
    if (word != 0)
        point->m_field_4 = word;
    uint32_t count = point->m_count_24;
    uint32_t iteration = 1;
    if (count > 1) {
        uint32_t limit = point->m_array_20 + count * 0xC - 0xC;
        uint32_t cursor = point->m_cursor_28;
        do {
            if (limit > cursor) {
                int32_t value = sub_008F1A20(*reinterpret_cast<float *>(cursor + 0xC));
                if (value > static_cast<int32_t>(point->m_id))
                    break;
                cursor += 0xC;
            } else {
                int32_t value = sub_008F1A20(*reinterpret_cast<float *>(cursor));
                if (static_cast<int32_t>(point->m_id) >= value)
                    break;
                cursor = point->m_array_20;
            }
            point->m_cursor_28 = cursor;
            iteration++;
        } while (iteration < count);
    }
}
// 0x0065BD30 - physics smoothing variant (this in ECX -> EBX, no stack
// arguments; symbol map: table_dispatch_0065BD30). Mirrors 0x0065B8A0 with a
// different table slice: the [0xEB8FA8]%3 index selects the 0x2030-byte entry
// at [0xEAEDA0] and the 0x19C-byte entry at [+0x38C]+index*0x14; a 72-byte
// entry of [0xEAED9C]+0x1DC is indexed by (index+9) (the lift re-derives the
// modulo three times through magic multiplies; for the non-negative frame
// counter every copy equals index). Two ratios feed StepSmoothing(+0x860)
// with mode 3 and the flag-array bits 2%/+0xB% as the EDX argument. The
// normalized +0x760 vector of [[+0xCC]] scaled by [entryC+0x40] accumulates
// into its +0x7E8..+0x7F0, +0xAC0 becomes 1, the +0xD0 slot-4 chain queues
// 0x67BAF0([+4]+8, 0) and dispatches 0x689D20([+4]+0xC), then 0x0076A420
// (+0xB08, 0x51, -1) and 0x0076A1C0(+0x38C, 4, +0xB08, +0xB70) run.
// @lift 0065BD30
// @this ebx
// @class clMakeCarBase
// @extra 0x860 0xB08 0xB70 (lea-only fields)
// @branches 8
// @indirect 0
void UpdateCarSmoothing(clMakeCarBase *self)
{
    uint32_t index = static_cast<uint32_t>(g_counter_EB8FA8) % 3;
    char *entryA = reinterpret_cast<char *>(g_entryBase_EAEDA0) + index * 0x2030;
    char *entryB = reinterpret_cast<char *>(g_entryBase_EAEDA0)
        + (self->m_count_38c + index * 0x14) * 0x19C;
    char *entryC = reinterpret_cast<char *>(
        *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carTableBase) + 0x1DC) + (index + 9) * 72);
    float valueA = *reinterpret_cast<float *>(entryA + 0xCC) *
                   *reinterpret_cast<float *>(entryC + 0x18) /
                   *reinterpret_cast<float *>(entryB + 0xCC);
    float ratio = *reinterpret_cast<float *>(entryA + 0xC8) /
                  *reinterpret_cast<float *>(entryB + 0xC8);
    float inverse = 1.0f / ratio;
    float scaled = inverse * *reinterpret_cast<float *>(entryC + 0x1C);
    float sampled = *reinterpret_cast<float *>(entryC + (index + 9) * 4);
    uint32_t count = self->m_flag_array_count;
    uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t flag = ((array[2 / count] & (1u << (2 % count))) == 0) &&
                    ((array[0xB / count] & (1u << (0xB % count))) == 0) ? 1 : 0;
    StepSmoothing(reinterpret_cast<CarLerpState *>(reinterpret_cast<char *>(self) + 0x860),
                  valueA, scaled, sampled, 3, flag);
    uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(object);
    float vector[3] = {
        *reinterpret_cast<float *>(inner + 0x760),
        *reinterpret_cast<float *>(inner + 0x764),
        *reinterpret_cast<float *>(inner + 0x768),
    };
    sub_0040FA40(vector);
    float scale = *reinterpret_cast<float *>(entryC + 0x40);
    *reinterpret_cast<float *>(inner + 0x7E8) += vector[0] * scale;
    *reinterpret_cast<float *>(inner + 0x7EC) += vector[1] * scale;
    *reinterpret_cast<float *>(inner + 0x7F0) += vector[2] * scale;
    uint32_t holder = self->m_ptr_d0;
    if (*reinterpret_cast<uint32_t *>(holder + 4) != 0) {
        QueueAnchorFromState3(
            reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(holder + 4) + 8), 0);
        reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(holder + 4) + 0xC)
            ->DispatchSlotAnchor();
    }
    uint32_t slot = reinterpret_cast<uint32_t>(self) + 0xB08;
    self->m_u32_AC0 = 1;
    sub_0076A420(slot, 0x51, -1);
    sub_0076A1C0(self->m_count_38c, 4, slot, reinterpret_cast<uint32_t>(self) + 0xB70);
}
// 0x0065BAC0 - indexed variant of 0x0065BD30 (ret 4: index at [ebp+8], this in
// ECX -> EBX). The same table-index math, except the third modulo copy becomes
// index + 3*arg and the 72-byte [0xEAED9C]+0x1DC entry is indexed by that,
// with the sampled float at entryC + (index+3*arg)*4. +0xAC0 becomes 5, the
// +0xD0 slot-4 chain queues 0x67BAF0([+4]+8, 1) then dispatches
// 0x689D20([+4]+0xC), and the tail posts 0x76A420(+0xB08, 0x51, -1) and
// 0x76A1C0(+0x38C, 4, +0xB08, +0xB70).
// @lift 0065BAC0
// @this ebx
// @class clMakeCarBase
// @extra 0x860 0xB08 0xB70 (lea-only fields)
// @branches 8
// @indirect 0
void UpdateCarSmoothingIndexed(clMakeCarBase *self, uint32_t arg)
{
    uint32_t index = static_cast<uint32_t>(g_counter_EB8FA8) % 3;
    char *entryA = reinterpret_cast<char *>(g_entryBase_EAEDA0) + index * 0x2030;
    char *entryB = reinterpret_cast<char *>(g_entryBase_EAEDA0)
        + (self->m_count_38c + index * 0x14) * 0x19C;
    uint32_t slot = index + 3 * arg;
    char *entryC = reinterpret_cast<char *>(
        *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carTableBase) + 0x1DC) + slot * 72);
    float valueA = *reinterpret_cast<float *>(entryA + 0xCC) *
                   *reinterpret_cast<float *>(entryC + 0x18) /
                   *reinterpret_cast<float *>(entryB + 0xCC);
    float ratio = *reinterpret_cast<float *>(entryA + 0xC8) /
                  *reinterpret_cast<float *>(entryB + 0xC8);
    float inverse = 1.0f / ratio;
    float scaled = inverse * *reinterpret_cast<float *>(entryC + 0x1C);
    float sampled = *reinterpret_cast<float *>(entryC + slot * 4);
    uint32_t count = self->m_flag_array_count;
    uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t flag = ((array[2 / count] & (1u << (2 % count))) == 0) &&
                    ((array[0xB / count] & (1u << (0xB % count))) == 0) ? 1 : 0;
    StepSmoothing(reinterpret_cast<CarLerpState *>(reinterpret_cast<char *>(self) + 0x860),
                  valueA, scaled, sampled, arg, flag);
    uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(object);
    float vector[3] = {
        *reinterpret_cast<float *>(inner + 0x760),
        *reinterpret_cast<float *>(inner + 0x764),
        *reinterpret_cast<float *>(inner + 0x768),
    };
    sub_0040FA40(vector);
    float scale = *reinterpret_cast<float *>(entryC + 0x40);
    *reinterpret_cast<float *>(inner + 0x7E8) += vector[0] * scale;
    *reinterpret_cast<float *>(inner + 0x7EC) += vector[1] * scale;
    *reinterpret_cast<float *>(inner + 0x7F0) += vector[2] * scale;
    uint32_t holder = self->m_ptr_d0;
    if (*reinterpret_cast<uint32_t *>(holder + 4) != 0) {
        QueueAnchorFromState3(
            reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(holder + 4) + 8), 1);
        reinterpret_cast<clMakeCarBase *>(*reinterpret_cast<uint32_t *>(holder + 4) + 0xC)
            ->DispatchSlotAnchor();
    }
    uint32_t tail = reinterpret_cast<uint32_t>(self) + 0xB08;
    self->m_u32_AC0 = 5;
    sub_0076A420(tail, 0x51, -1);
    sub_0076A1C0(self->m_count_38c, 4, tail, reinterpret_cast<uint32_t>(self) + 0xB70);
}
namespace {

// Slot entry resolution shared by two switch cases of 0x00671970:
// [+0x114] is a table indexed by +0x128 (selector non-zero) or +0x124.
uint32_t ResolveSlotEntry(uint32_t object, uint32_t selector)
{
    uint32_t table = *reinterpret_cast<uint32_t *>(object + 0x114);
    if (table == 0)
        return 0;
    uint32_t index = selector == 0 ? *reinterpret_cast<uint32_t *>(object + 0x124)
                                  : *reinterpret_cast<uint32_t *>(object + 0x128);
    return *reinterpret_cast<uint32_t *>(table + index * 4);
}

} // namespace
// 0x00671970 - per-frame slot-state update (ret 4; object in EAX -> ESI,
// delta float at [ebp+8]). Two countdowns decay by the delta: +0xC7C
// (clamped at zero) and +0x9F4 (when it goes below zero the 0x8000 bit of
// +0x9E4 is cleared). DecaySlotTimer(self, delta), SortSlotPairs(self) and a
// 0x672750 query follow; a false query returns. The +0xC44 sub-object's slot
// 21 must accept. The +0xD0 chain gives an object whose +0x12C selector picks
// +0x128 or +0x124, and that anchor index minus 0x2A (0..5) switches through
// the table at 0x671B40: two cases load [0x98C118], two load [0xA8CFE4],
// two call slot 14 of the [+0x114] entry and scale it by [0xA177E8] /
// [0xA177F0]. The compared value only filters NaN (the lift has no ordered
// test): on an ordered result 0x6CF1B0(+0xC40) runs and +0x830 resets to
// [0x992668]. +0x830 accumulates the delta first.
// NOTE: the x87 compare order of the two decay blocks is not established; the
// readings follow the accepted DecaySlotTimer reconstruction.
// @lift 00671970
// @this esi
// @class clMakeCarBase
// @extra 0x830 0xC7C 0x9F4 (x87-only fields)
// @branches 19
// @indirect 3
void UpdateCarSlotState(clMakeCarBase *self, float delta)
{
    if (self->m_f32_C7C > 0.0f) {
        float value = self->m_f32_C7C - delta;
        self->m_f32_C7C = value < 0.0f ? 0.0f : value;
    }
    if (self->m_value_9f4 > 0.0f) {
        float previous = self->m_value_9f4;
        float value = previous - delta;
        self->m_value_9f4 = value;
        if (value < previous) {
            self->m_counter_9e4 &= 0xFFFF7FFFu;
            self->m_value_9f4 = value < 0.0f ? 0.0f : value;
        }
    }
    DecaySlotTimer(self, delta);
    SortSlotPairs(self);
    if (!sub_00672750())
        return;
    uint32_t stateObject = self->m_u32_C44;
    void **stateVtable = *reinterpret_cast<void ***>(stateObject);
    if (!reinterpret_cast<bool (*)(uint32_t)>(stateVtable[21])(stateObject))
        return;
    uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
    chain = *reinterpret_cast<uint32_t *>(chain + 4);
    uint32_t object = chain != 0 ? *reinterpret_cast<uint32_t *>(chain + 8) : 0;
    if (self->m_f32_830 == self->m_f32_830)
        self->m_f32_830 += delta;
    uint32_t selector = *reinterpret_cast<uint32_t *>(object + 0x12C);
    uint32_t anchorIndex = selector == 1 ? *reinterpret_cast<uint32_t *>(object + 0x128)
                                        : *reinterpret_cast<uint32_t *>(object + 0x124);
    double compared;
    switch (anchorIndex - 0x2A) {
    case 0:
    case 1:
        compared = g_float_98C118;
        break;
    case 2: {
        uint32_t entry = ResolveSlotEntry(object, selector);
        uint32_t owner = *reinterpret_cast<uint32_t *>(entry);
        compared = reinterpret_cast<float (*)(uint32_t)>(*reinterpret_cast<uint32_t *>(owner + 0x38))(owner)
            * g_double_A177E8;
        break;
    }
    case 3:
    case 4:
        compared = g_float_A8CFE4;
        break;
    case 5: {
        uint32_t entry = ResolveSlotEntry(object, selector);
        uint32_t owner = *reinterpret_cast<uint32_t *>(entry);
        compared = reinterpret_cast<float (*)(uint32_t)>(*reinterpret_cast<uint32_t *>(owner + 0x38))(owner)
            * g_double_A177F0;
        break;
    }
    default:
        return;
    }
    if (compared != compared || self->m_f32_830 != self->m_f32_830)
        return;
    sub_006CF1B0(self->m_ptr_c40);
    self->m_f32_830 = g_float_992668;
}
// 0x00655480 - signed heading angle between two XZ vectors, wrapped around
// the previous angle (ret 4; car in EDI, previous angle at [ebp+8]). The
// car's +0xCC chain gives a target whose +0x1DC/+0x1E4 floats form the first
// vector (y forced to 0), and the +0x3A4 object's +8/+0x10 form the second
// (y forced to 0); both are normalized (0x0040FA40), the dot product is
// clamped to [-1, 1] ([0x992668] = -1.0, fld1 = 1.0), the angle is
// acos(dot) (0x008F1BD6 = _CIacos), and its sign follows the cross product
// (0x00412300) - the lift negates only when the compared component is NaN,
// so the sign selection is transcribed as-is. The angle is added to the
// previous one and reflected at the +-pi/2 bounds ([0xA18208]/-[0xA17D20]).
// A NaN intermediate reports through [0x9434CC] (file 0x9BE4A0, line 0xF2C,
// format 0xA102E0) and [0x943658] (0, buffer, 0xA10334, 0x41000).
// NOTE: the x87 stack flow of this function is the least established in the
// batch; the vector, dot and acos parts follow the operand comments, the
// wrap and sign parts are marked uncertain.
// @lift 00655480
// @this edi
// @class clMakeCarBase
// @branches 6
// @indirect 2
float WrapCarAngle(clMakeCarBase *self, float delta)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self) & 0xFFFFFFF8u;
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    char buffer[0x400];
    uint32_t block = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(block);
    uint32_t target = *reinterpret_cast<uint32_t *>(inner + 0x6C);
    float vectorA[3] = {
        *reinterpret_cast<float *>(target + 0x1DC),
        0.0f,
        *reinterpret_cast<float *>(target + 0x1E4),
    };
    sub_0040FA40(vectorA);
    uint32_t source = self->m_ptr_3A4;
    float vectorB[3] = {
        *reinterpret_cast<float *>(source + 8),
        0.0f,
        *reinterpret_cast<float *>(source + 0x10),
    };
    sub_0040FA40(vectorB);
    float dot = vectorA[0] * vectorB[0] + vectorA[1] * vectorB[1] + vectorA[2] * vectorB[2];
    float clamped = dot < g_float_992668 ? g_float_992668 : (dot > 1.0f ? 1.0f : dot);
    float angle = sub_008F1BD6(clamped);
    float cross[3];
    sub_00412300(cross, vectorA, vectorB);
    if (cross[1] != cross[1])
        angle = -angle;
    float wrapped = delta + angle;
    if (wrapped < g_double_A18208)
        wrapped = static_cast<float>(g_double_A18208) - wrapped;
    else if (wrapped > g_double_A17D20)
        wrapped = static_cast<float>(g_double_A17D20) - wrapped;
    if (wrapped != wrapped) {
        reinterpret_cast<void (*)(char *, const char *, const char *, int)>(g_fn_9434CC)(
            buffer, g_str_A102E0, g_str_9BE4A0, 0xF2C);
        reinterpret_cast<void (*)(int, char *, const char *, int)>(g_fn_943658)(
            0, buffer, g_str_A10334, 0x41000);
        sub_008C68A1(cookie ^ frame);
        return delta;
    }
    sub_008C68A1(cookie ^ frame);
    return wrapped;
}
// 0x0066BE50 - effect-matrix update (ret 0x84; this in ECX -> EDI, effect
// object at [ebp+8], a 0x80-byte argument block at [ebp+0xC]). When this is
// not -1, the car at [effect] has its +0x348 config byte set and +0x810 clear
// of 0x600, a source block is built through 0x0066EEA0/0x0066EFA0 and
// 0x005E3EB0 against the car's +0x5E8 matrix, traced (0x008386E0, file
// 0x9BE9E8, line 0x5B7) and handed to 0x00410C70. The car's +0x868/+0x86C
// then gate the matrix body: it runs only when +0x868 is zero or NaN and not
// below +0x86C, with +0x814 zero, +0x48C not 1, +0x9C >= 2 and +0x878 == 6.
// [car+0xD0]+4 -> +0xC supplies a 16-dword matrix at +0x94, two blocks are
// transformed by 0x00837340/0x004188E0 into the effect's +0x1AC and +0x1EC
// matrices, the translation column is replaced by {0, 0, [0xA177AC]} and both
// matrices are rotated again. For +0x878 == 6 the two handle slots are
// created through 0x006696C0 when empty. The other path releases the handles
// (setting a bit in their slot table and clearing the mark byte).
// @lift 0066BE50
// @this edi
// @class CarHandleObject
// @extra 0x0 (handle object base field read without an offset)
// @branches 18
// @indirect 0
void UpdateCarEffectMatrices(uint32_t self, CarEffectMatrices *effect, const void *args)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    float matrix[0x10];
    uint8_t scratch[0x80];
    float sample[0x10];
    if (self != 0xFFFFFFFF) {
        clMakeCarBase *car = effect->m_car;
        if (car->m_config_348 != 0 && (car->m_u32_810 & 0x600) == 0) {
            uint32_t temp = sub_0066EEA0(scratch,
                                         const_cast<void *>(reinterpret_cast<const void *>(
                                             reinterpret_cast<const char *>(args) + 0x40)),
                                         args, g_float_98BCBC);
            sub_0066EFA0(matrix, temp);
            matrix[13] = g_float_94677C; // [ebp-0x18] before the trace
            sub_005E3EB0(reinterpret_cast<uint32_t>(car) + 0x5E8, matrix);
            sub_008386E0(g_str_MakeCarBase_Effect, matrix, 0x5B7);
            sub_00410C70(self, &matrix[12]); // [ebp-0x1C] translation slot
        }
    }
    clMakeCarBase *car = effect->m_car;
    float value868 = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(car) + 0x868);
    float value86C = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(car) + 0x86C);
    if ((value868 == 0.0f || value868 != value868) &&
        (value868 >= value86C || value868 != value868)) {
        uint32_t value814 = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(car) + 0x814);
        uint32_t value48C = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(car) + 0x48C);
        uint32_t value9C = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(car) + 0x9C);
        uint32_t value878 = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(car) + 0x878);
        if (value814 == 0 && value48C != 1 && static_cast<int32_t>(value9C) >= 2 && value878 == 6) {
            uint32_t block = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(car) + 0xD0);
            block = *reinterpret_cast<uint32_t *>(block + 4);
            block = block != 0 ? *reinterpret_cast<uint32_t *>(block + 0xC) : 0;
            std::memcpy(matrix, reinterpret_cast<void *>(block + 0x94), sizeof(matrix));
            uint32_t source = sub_00837340(reinterpret_cast<uint32_t>(car) + 0x6D8, scratch);
            uint32_t out = sub_004188E0(sample, source, matrix);
            std::memcpy(effect->m_matrix_1AC, reinterpret_cast<void *>(out), sizeof(effect->m_matrix_1AC));
            std::memcpy(matrix, reinterpret_cast<void *>(block + 0xD4), sizeof(matrix));
            source = sub_00837340(reinterpret_cast<uint32_t>(car) + 0x6D8,
                                  reinterpret_cast<const void *>(reinterpret_cast<char *>(scratch) + 0x58));
            out = sub_004188E0(reinterpret_cast<float *>(scratch), source, matrix);
            std::memcpy(effect->m_matrix_1EC, reinterpret_cast<void *>(out), sizeof(effect->m_matrix_1EC));
            sub_00410180(matrix);
            sub_0041D9C0(matrix);
            matrix[12] = 0.0f;
            matrix[13] = 0.0f;
            matrix[14] = g_float_A177AC;
            out = sub_004188E0(sample, reinterpret_cast<uint32_t>(effect->m_matrix_1AC), matrix);
            std::memcpy(effect->m_matrix_1AC, reinterpret_cast<void *>(out), sizeof(effect->m_matrix_1AC));
            out = sub_004188E0(sample, reinterpret_cast<uint32_t>(effect->m_matrix_1EC), matrix);
            std::memcpy(effect->m_matrix_1EC, reinterpret_cast<void *>(out), sizeof(effect->m_matrix_1EC));
            if (value878 == 6) {
                if (effect->m_handle_1A4 == 0) {
                    effect->m_handle_1A4 = sub_006696C0(reinterpret_cast<uint32_t>(effect),
                                                        effect->m_matrix_1AC, 0x1F);
                    reinterpret_cast<CarHandleObject *>(effect->m_handle_1A4)->m_mark_9 = 1;
                }
                if (effect->m_handle_1A8 == 0) {
                    effect->m_handle_1A8 = sub_006696C0(reinterpret_cast<uint32_t>(effect),
                                                        effect->m_matrix_1EC, 0x1F);
                    reinterpret_cast<CarHandleObject *>(effect->m_handle_1A8)->m_mark_9 = 1;
                }
            }
            sub_008C68A1(cookie ^ frame);
            return;
        }
    }
    CarHandleObject *handle = reinterpret_cast<CarHandleObject *>(effect->m_handle_1A4);
    if (handle != nullptr) {
        uint32_t object = handle->m_object_0;
        uint32_t table = *reinterpret_cast<uint32_t *>(object + 0x48);
        uint32_t count = *reinterpret_cast<uint32_t *>(object + 0x4C);
        uint32_t index = 3 / count;
        uint32_t mask = 1u << (3 % count);
        *reinterpret_cast<uint32_t *>(table + index * 4) |= mask;
        if (handle->m_flag_8 != 0) {
            uint32_t owner = *reinterpret_cast<uint32_t *>(object);
            owner = *reinterpret_cast<uint32_t *>(owner + 0xC0);
            *reinterpret_cast<uint32_t *>(owner + 0x130) |= 1;
        }
        handle->m_mark_9 = 0;
        effect->m_handle_1A4 = 0;
    }
    handle = reinterpret_cast<CarHandleObject *>(effect->m_handle_1A8);
    if (handle != nullptr) {
        uint32_t object = handle->m_object_0;
        uint32_t table = *reinterpret_cast<uint32_t *>(object + 0x48);
        uint32_t count = *reinterpret_cast<uint32_t *>(object + 0x4C);
        uint32_t index = 3 / count;
        uint32_t mask = 1u << (3 % count);
        *reinterpret_cast<uint32_t *>(table + index * 4) |= mask;
        if (handle->m_flag_8 != 0) {
            uint32_t owner = *reinterpret_cast<uint32_t *>(object);
            owner = *reinterpret_cast<uint32_t *>(owner + 0xC0);
            *reinterpret_cast<uint32_t *>(owner + 0x130) |= 1;
        }
        handle->m_mark_9 = 0;
        effect->m_handle_1A8 = 0;
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x00660CBC - shared tail of a clPlayerCar method (catalog: covered - the
// extent starts mid-function). EBX = this, EAX = first argument, EDI = second
// argument and a live x87 st0 are inherited from the caller; the epilogue
// restores the caller's SEH chain and pops its frame (ret 8).
// +0xCE4 receives the first argument. With the +0x348 config byte set, the
// blocks at +0x890/+0x894/+0x898 are replaced: an old block different from the
// second argument is deleted (live-block counter, [0x943480]) and replaced,
// then a fresh 0x10-byte block is allocated ([0x943374]), initialised and
// stored; the carried float is written to [[0xEAD0B0]+0x4498]+0x384 or
// +0x38C..+0x398 when the compare is ordered and the targets are not the
// argument. A 0x20-byte block is initialised field by field and, when
// [0xEAEE64] equals the argument, a 0x28-byte block is built through
// 0x006CB250. +0xCEC receives [0xEAEE64]. The tail stores the second argument
// at +0xD28, sets +0xD2C, calls vtable slot 71 with ([0x991618]) when +0xD60
// is not positive, and clears the low byte of +0x46C. Allocation failures are
// reported through [0x9434CC] and [0x943658] with the buffer at 0xEAB8A0.
// NOTE: the exact stack-cookie operand belongs to the missing prologue.
// @lift 00660CBC
// @this ebx
// @class clPlayerCar
// @branches 14
// @indirect 20
void ReplaceCarHandleBlocks(clPlayerCar *self, uint32_t first, uint32_t second, float carried)
{
    self->m_pNetGameInput = first;
    if (self->m_config_348 != 0) {
        if (self->m_ptr_890 != second) {
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(self->m_ptr_890);
            self->m_ptr_890 = second;
        }
        g_liveBlockCount += 1;
        uint32_t block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x10);
        if (block != second) {
            *reinterpret_cast<uint32_t *>(block + 0xC) = second;
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<float *>(block + 8) = 1.0f;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(second, second);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x10, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                second, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_890 = block;
        uint32_t old = self->m_ptr_894;
        if (old != second) {
            float oldValue = *reinterpret_cast<float *>(old);
            if (!(carried != carried || oldValue != oldValue)) {
                uint32_t holder = reinterpret_cast<uint32_t>(g_object_EAD0B0);
                if (holder != second) {
                    uint32_t target = *reinterpret_cast<uint32_t *>(holder + 0x4498);
                    if (target != second)
                        *reinterpret_cast<float *>(target + 0x384) = carried;
                }
            }
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(old);
            self->m_ptr_894 = second;
        }
        g_liveBlockCount += 1;
        block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x10);
        if (block != second) {
            *reinterpret_cast<uint32_t *>(block + 0xC) = second;
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<float *>(block + 8) = 1.0f;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(second, second);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x10, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                second, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_894 = block;
        old = self->m_ptr_898;
        if (old != second) {
            uint32_t holder = reinterpret_cast<uint32_t>(g_object_EAD0B0);
            if (holder != second) {
                uint32_t target = *reinterpret_cast<uint32_t *>(holder + 0x4498);
                if (target != second) {
                    *reinterpret_cast<float *>(target + 0x38C) = carried;
                    *reinterpret_cast<float *>(target + 0x390) = carried;
                    *reinterpret_cast<float *>(target + 0x394) = carried;
                    *reinterpret_cast<float *>(target + 0x398) = carried;
                }
            }
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(old);
            self->m_ptr_898 = second;
        }
        g_liveBlockCount += 1;
        block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x20);
        if (block != second) {
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x1C) = second;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<uint32_t *>(block + 8) = 0;
            *reinterpret_cast<uint32_t *>(block + 0xC) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x10) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x14) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x18) = 0;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(second, second);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x20, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                second, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_898 = block;
        if (g_object_EAEE64 == second) {
            g_liveBlockCount += 1;
            uint32_t next = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x28);
            if (next != second) {
                next = sub_006CB250(next); // the 0x28-byte object is passed in ESI
            } else {
                reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(second, second);
                reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                    g_str_EAB8A0, g_str_A10178, 0x28, static_cast<uint32_t>(g_liveBlockCount));
                reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                    second, g_str_EAB8A0, g_str_A10168, 0x51000);
                next = 0;
            }
            g_object_EAEE64 = next;
            second = 0;
        }
        self->m_pObject0CEC = g_object_EAEE64;
    }
    self->m_n0D28 = second;
    self->m_b0D2C = 1;
    if (self->m_n0D60 <= 0) {
        void **vtable = *reinterpret_cast<void ***>(self);
        self->m_n0D60 = second;
        reinterpret_cast<void (*)(clPlayerCar *, uint32_t, float)>(vtable[71])(
            self, second, g_float_991618);
    }
    self->m_flags_46c &= 0xFF00;
    sub_008C68A1(reinterpret_cast<uint32_t>(&self));
}
// 0x0064EB00 - contact/normal update (this in ESI, no stack arguments). The
// +0xBDC float gates the body (it runs unless it is negative; the x87 compare
// only distinguishes the C0 case), then the +0xD0 chain must give
// [[+0xD0]+4] with +0xC and +8 set. A 0x68A260 query fills two float triples;
// [0xD0]+4 -> +8 -> +0x108 -> [0] -> [0] slot 30 fills a third. The block then
// computes six derived floats (rate on +0x18, +-radius around the sample) and
// clamps them into four values with the ordered compares: two max and two min.
// 0x40F9C0/0x40F960 build the contact vector written to +0xBD0/+0xBD4/+0xBD8,
// 0x410140/0x40FA00 rebuild its length and +0xBDC receives length *
// [0xA17AE8]. SEH-cookied (cookie 0xA57ABC).
// NOTE: the x87 operand order of the compare chains is not established; the
// min/max readings follow the C0/C3 tests the lift prints.
// @lift 0064EB00
// @this esi
// @class clMakeCarBase
// @extra 0xBDC (x87-only contact length)
// @branches 15
// @indirect 1
void UpdateCarContactVector(clMakeCarBase *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    if (0.0f > self->m_fBDC)
        goto pop_and_exit;
    if (self->m_ptr_d0 == 0)
        goto pop_and_exit;
    {
        uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
        inner = *reinterpret_cast<uint32_t *>(inner + 4);
        if (inner == 0 || *reinterpret_cast<uint32_t *>(inner + 0xC) == 0
            || *reinterpret_cast<uint32_t *>(inner + 8) == 0)
            goto pop_and_exit;
        float value20 = 0.0f;
        float value24 = 0.0f;
        float value28 = 0.0f;
        float value08 = 0.0f;
        float value0C = 0.0f;
        float value10 = 0.0f;
        if (!sub_0068A260(*reinterpret_cast<uint32_t *>(inner + 0xC), &value28, &value10, &value10))
            goto pop_and_exit;
        float value14 = 0.0f;
        float value18 = 0.0f;
        float value1C = 0.0f;
        uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
        chain = *reinterpret_cast<uint32_t *>(chain + 4);
        chain = chain != 0 ? *reinterpret_cast<uint32_t *>(chain + 8) : 0;
        chain = *reinterpret_cast<uint32_t *>(chain + 0x108);
        uint32_t owner = *reinterpret_cast<uint32_t *>(chain);
        owner = *reinterpret_cast<uint32_t *>(owner);
        float value50;
        if (!reinterpret_cast<bool (*)(uint32_t, uint32_t, float *, float *)>(
                *reinterpret_cast<uint32_t *>(owner + 0x78))(owner, 0, &value1C, &value50))
            goto pop_and_exit;
        float scaled18 = value18 * static_cast<float>(g_double_A179A8);
        float m58 = scaled18 - value50;
        float m54 = value14 - value50;
        float m4C = value1C + value50;
        float m48 = scaled18 + value50;
        float m44 = value14 + value50;
        float maxA = m4C > value10 ? m4C : value10;   // [ebp-0x34]
        float maxB = m48 > value0C ? m48 : value0C;   // [ebp-0x3C]
        float minA = m44 < value08 ? m44 : value08;   // [ebp-0x2C]
        float minB = m54 < value20 ? m54 : value20;   // [ebp-0x38]
        (void)value24;
        (void)m58;
        (void)maxB;
        (void)minB;
        float out[4];
        sub_0040F9C0(out, &maxA, &minA, g_float_98BCBC);
        uint32_t result = sub_0040F960(out, 0);
        uint32_t *vector = reinterpret_cast<uint32_t *>(result);
        self->m_x_BD0 = vector[0];
        self->m_y_BD4 = vector[1];
        self->m_z_BD8 = vector[2];
        sub_00410140(out, &maxB, &minA);
        self->m_fBDC = sub_0040FA00() * static_cast<float>(g_double_A17AE8);
    }
pop_and_exit:
    sub_008C68A1(cookie ^ frame);
}
// 0x0066C3E0 - slot effect update of the clMakeCarBase_Effect sub-object (ret
// 4; object at [ebp+8] in EBX, its +0 dword is the clMakeCarBase in EDI). The
// +0xD0 chain gives a block base (+0x84C), 0x0066C380 classifies the slot and
// the +0x9E4 bits {0x100, 0x200} select mode 2 or 1. A mode change updates
// +0xD8, creates the 0x19 effect (0x669830), drops the old clVfx instance
// (0x4C1AE0) and attaches one effect per mode (0x6696F0 with code 0xB5/0xB4/
// 0xB3), then maintains bit 8%[+0xA0] of the +0x9C mask. The two entries at
// [object+8+code*4] for codes 0x1A/0x1B are then walked: a live instance is
// re-created, a dead one is rebuilt from the +0xCC/+0xD0/+0xD4 angles
// (0x837FE0 rotation, atan2 0x8F1BDC, 0x838050, 0x5E3EB0) into the +0xD0
// matrix target. SEH-cookied (cookie 0xA57ABC).
// NOTE: the matrix plumbing reuses overlapping stack slots; the named blocks
// here are separate locals and the exact aliasing is not established.
// @lift 0066C3E0
// @this ebx
// @class CarEffectObject
// @branches 21
// @indirect 1
void UpdateEffectSlot(CarEffectObject *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self) & 0xFFFFFFF8u;
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    clMakeCarBase *car = *reinterpret_cast<clMakeCarBase **>(self);
    uint32_t chain = *reinterpret_cast<uint32_t *>(car->m_ptr_d0);
    chain = *reinterpret_cast<uint32_t *>(chain + 4);
    chain = chain != 0 ? *reinterpret_cast<uint32_t *>(chain + 0xC) : 0;
    uint32_t block = chain + 0x84C;
    bool accepted = IsSlotFree(self);
    uint32_t mode = 0;
    if (accepted) {
        uint32_t flags = car->m_counter_9e4;
        mode = (flags & 0x100) != 0 ? 2 : ((flags & 0x200) | 0x100) >> 8;
    }
    if (mode != self->m_state_D8) {
        self->m_state_D8 = mode;
        uint32_t mark = CreateEffectInstance(self, 0x19);
        if (self->m_instance_78 != 0) {
            clVfx_destroy_instance(self->m_instance_78);
            self->m_instance_78 = 0;
        }
        bool skipMask = false;
        uint32_t handle;
        switch (self->m_state_D8) {
        case 1:
            CreateEffectInstance(self, 0x19);
            handle = AttachEffect(self, block, 0xB5, car->m_config_348);
            self->m_handle_6C = handle;
            if (handle == 0)
                skipMask = true;
            else
                *reinterpret_cast<uint8_t *>(handle + 9) = 1;
            break;
        case 2:
            CreateEffectInstance(self, 0x19);
            handle = AttachEffect(self, block, 0xB4, car->m_config_348);
            self->m_handle_6C = handle;
            if (handle == 0)
                skipMask = true;
            else
                *reinterpret_cast<uint8_t *>(handle + 9) = 1;
            break;
        case 3:
            CreateEffectInstance(self, 0x19);
            handle = AttachEffect(self, block, 0xB3, car->m_config_348);
            self->m_handle_6C = handle;
            if (handle == 0)
                skipMask = true;
            else
                *reinterpret_cast<uint8_t *>(handle + 9) = 1;
            break;
        default:
            skipMask = mark == 0;
            break;
        }
        if (!skipMask) {
            uint32_t quotient = 8 / self->m_maskCount_A0;
            uint32_t bit = 1u << (8 % self->m_maskCount_A0);
            uint32_t *array = reinterpret_cast<uint32_t *>(self->m_mask_9C);
            if (accepted)
                array[quotient] |= bit;
            else
                array[quotient] &= ~bit;
        }
    }
    static const uint32_t kEffectCodes[2] = {0x1A, 0x1B};
    for (uint32_t i = 0; i < 2; i++) {
        uint32_t code = kEffectCodes[i];
        uint32_t instance = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(self) + 8 + code * 4);
        if (instance == 0)
            continue;
        if (clVfx_is_alive(instance)) {
            CreateEffectInstance(self, code);
            continue;
        }
        float matrixA[0x10];
        float matrixB[0x10];
        float matrixC[0x10];
        uint32_t rotation = sub_00837FE0(g_float_A18158, self->m_angle_CC,
                                         self->m_angle_D0, self->m_angle_D4);
        std::memcpy(matrixC, reinterpret_cast<void *>(rotation), sizeof(matrixC));
        float angle = sub_008F1BDC(static_cast<float>(self->m_angle_CC),
                                   static_cast<float>(self->m_angle_D4));
        uint32_t basis = sub_00838050(angle);
        sub_005E3EB0(basis, matrixA);
        uint32_t quotient = 8 / self->m_maskCount_A0;
        uint32_t bit = 1u << (8 % self->m_maskCount_A0);
        if ((reinterpret_cast<uint32_t *>(self->m_mask_9C)[quotient] & bit) != 0) {
            std::memcpy(matrixB, reinterpret_cast<void *>(block), sizeof(matrixB));
        } else {
            uint32_t holder = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint32_t>(car) + 0xD0);
            uint32_t inner = 0;
            if (holder != 0 && *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<uint32_t>(car) + 0xC3C) == 5) {
                sub_0065E8F0(car, 1);
                uint32_t slot = *reinterpret_cast<uint32_t *>(holder + 4);
                slot = *reinterpret_cast<uint32_t *>(slot + 0xC);
                uint32_t index = *reinterpret_cast<uint32_t *>(slot + 0x8A4);
                uint32_t entry = *reinterpret_cast<uint32_t *>(slot + index * 4 + 0x894);
                entry = *reinterpret_cast<uint32_t *>(entry + 0x108);
                entry = *reinterpret_cast<uint32_t *>(entry);
                if (entry != 0) {
                    void **vtable = *reinterpret_cast<void ***>(entry);
                    inner = reinterpret_cast<uint32_t (*)(uint32_t, uint32_t)>(
                        vtable[28])(entry, block);
                }
            }
            std::memcpy(matrixB, reinterpret_cast<void *>(inner), sizeof(matrixB));
            sub_005E3EB0(reinterpret_cast<uint32_t>(car) + 0x5E8, matrixB);
            sub_008379F0(matrixA, matrixC);
            sub_008386E0(g_str_MakeCarBase_Effect, matrixC, 0x6B5);
            sub_008386E0(g_str_clVfx, matrixC, 0x1B0);
            std::memcpy(reinterpret_cast<void *>(block + 0xC), matrixC, sizeof(matrixC));
            float mirror = *reinterpret_cast<float *>(block + 0x5C);
            if (!(mirror != mirror)) {
                *reinterpret_cast<float *>(block + 0xC) = mirror;
                *reinterpret_cast<float *>(block + 0x20) = mirror;
                *reinterpret_cast<float *>(block + 0x34) = mirror;
            }
        }
    }
    sub_008C68A1(cookie ^ frame);
}
// 0x006560C0 - effect transform update (ret 4; this in ECX -> EBX, delta at
// [ebp+8]). Requires the +0x348 config byte and a clear +0x340 flag. The
// +0xD4 object and the +0xD0 chain are refreshed: +0x874 is set, bit 2 of
// [[+0xD0]+4]+0x10 is cleared, and [+0xD4]->+0x2C5 is cleared. With +0x46D
// set and the state object's +0x1AC not 5, the +0x5E8 matrix is copied out,
// +0x874 is cleared, bit 2 is set, and state 4 is installed (+0x1B4/+0x1B8
// zeroed, +0x1F0 cleared, +0x2C4 cleared, 0x61EC60). A +0xB7C flag short
// cuts to the shared tail with the +0xB80 matrix. Otherwise the +0x6C0/
// +0x6C4/+0x6C8 triple is compared with 1.0: NaN takes the triple as-is,
// bit 0 of +0x558 takes the reciprocals of +0x518/+0x52C/+0x540, and the
// remaining case skips. A positive first scale builds a transform through
// 0x838130 + 0x4188E0. When [0xEAED9C]+0x6F9C is 1 the transform is rebuilt
// through 0x837AF0 / 0x658EB0 / 0x838130 / 0x4188E0 and traced. The shared
// tail multiplies the +0x5E8 matrix by the accumulated transform, samples
// the +0x38C entry of the table at 0xA91870, maintains flag bits 2% and
// 0xB% of the +0xEC array, blends the +0x730/+0x72C values of the +0xCC
// chain into the +0x6C object and calls 0x61CEE0 with the resulting floats.
// @lift 006560C0
// @this ebx
// @class clMakeCarBase
// @extra 0x518 0x52C 0x540 0x6B0 0x6B4 0x6B8 0x55C 0xB80 (x87-only fields and lea-only matrix bases)
// @branches 15
// @indirect 0
void UpdateCarEffectTransform(clMakeCarBase *self, float delta)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self) & 0xFFFFFFF8u;
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    if (self->m_config_348 == 0 || self->m_flag_340 != 0) {
        sub_008C68A1(cookie ^ frame);
        return;
    }
    float matrix[0x10];
    float scale[3];
    uint32_t stateObject = *reinterpret_cast<uint32_t *>(self->m_value_d4);
    stateObject = *reinterpret_cast<uint32_t *>(stateObject);
    uint32_t holder = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
    self->m_flag_874 = 1;
    holder = *reinterpret_cast<uint32_t *>(holder + 4);
    *reinterpret_cast<uint32_t *>(holder + 0x10) &= 0xFFFFFFFB;
    *reinterpret_cast<uint8_t *>(stateObject + 0x2C5) = 0;
    if (self->m_b_46D != 0 && *reinterpret_cast<uint32_t *>(stateObject + 0x1AC) != 5) {
        std::memcpy(matrix, &self->m_floats_55C[0x23], sizeof(matrix)); // +0x5E8
        self->m_flag_874 = 0;
        *reinterpret_cast<uint32_t *>(holder + 0x10) |= 4;
        if (*reinterpret_cast<uint32_t *>(stateObject + 0x1AC) != 4) {
            *reinterpret_cast<uint32_t *>(stateObject + 0x1B4) = 0;
            *reinterpret_cast<uint32_t *>(stateObject + 0x1B8) = 0;
            *reinterpret_cast<uint32_t *>(stateObject + 0x1AC) = 4;
            *reinterpret_cast<uint32_t *>(stateObject + 0x1F0) = 0;
            *reinterpret_cast<uint8_t *>(stateObject + 0x2C4) = 0;
            sub_0061EC60(stateObject, 0.0f);
        }
        *reinterpret_cast<uint8_t *>(stateObject + 0x2C5) = 1;
    } else if (self->m_flag_B7C != 0) {
        std::memcpy(matrix, &self->m_floats_B80[0], sizeof(matrix));
    } else {
        scale[0] = self->m_gear_ratio_518;
        scale[1] = self->m_gear_ratio_52c;
        scale[2] = self->m_gear_ratio_540;
        bool useTriple = false;
        if (!(self->m_ratio_6c0 == self->m_ratio_6c0)
            || !(self->m_ratio_6c4 == self->m_ratio_6c4)
            || !(self->m_ratio_6c8 == self->m_ratio_6c8)) {
            scale[0] = *reinterpret_cast<float *>(&self->m_ratio_6c0);
            scale[1] = *reinterpret_cast<float *>(&self->m_ratio_6c4);
            scale[2] = *reinterpret_cast<float *>(&self->m_ratio_6c8);
        } else if ((self->m_flags_558 & 1) != 0) {
            scale[0] = 1.0f / self->m_gear_ratio_518;
            scale[1] = 1.0f / self->m_gear_ratio_52c;
            scale[2] = 1.0f / self->m_gear_ratio_540;
            useTriple = true;
        } else {
            useTriple = true; // skips the 0x838130 block
        }
        if (scale[0] > 0.0f) {
            float args[3];
            args[0] = scale[0];
            args[1] = scale[1];
            args[2] = scale[2];
            sub_00838130(reinterpret_cast<float *>(matrix), args[0], args[1], args[2]);
            sub_004188E0(matrix, 0, matrix);
        }
        (void)useTriple;
        if (*reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carTableBase) + 0x6F9C) == 1) {
            sub_00837AF0(scale, matrix);
            uint32_t source = sub_00658EB0(self);
            float args[3];
            args[0] = *reinterpret_cast<float *>(&scale[0]);
            args[1] = *reinterpret_cast<float *>(&scale[1]);
            args[2] = *reinterpret_cast<float *>(&scale[2]);
            sub_00838130(reinterpret_cast<float *>(matrix), args[0], args[1], args[2]);
            sub_004188E0(matrix, source, matrix);
            *reinterpret_cast<float *>(&matrix[0xC]) = self->m_floats_55C[0x55];  // +0x6B0
            *reinterpret_cast<float *>(&matrix[0xD]) = self->m_floats_55C[0x56];  // +0x6B4
            *reinterpret_cast<float *>(&matrix[0xE]) = self->m_floats_55C[0x57];  // +0x6B8
            sub_008386E0(g_str_9BE4A0, matrix, 0x1144);
        }
    }
    float carMatrix[0x10];
    std::memcpy(carMatrix, &self->m_floats_55C[0x23], sizeof(carMatrix)); // +0x5E8
    sub_00849C90(matrix, carMatrix);
    float value2C;
    float value24;
    {
        float *sample = reinterpret_cast<float *>(matrix);
        float m0 = sample[0] * 0.0f + sample[1];
        float m1 = 0.0f * sample[2];
        value2C = m0 + m1;
    }
    sub_00849C90(matrix, carMatrix);
    {
        float *sample = reinterpret_cast<float *>(matrix);
        float m0 = sample[0] * 0.0f + sample[1];
        float m1 = sample[2] * 0.0f;
        value24 = m0 + m1;
    }
    float tableValue = *reinterpret_cast<float *>(0x00A91870 + self->m_count_38c * 4);
    uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t count = self->m_flag_array_count;
    bool flag = ((array[2 / count] & (1u << (2 % count))) == 0) &&
                ((array[0xB / count] & (1u << (0xB % count))) == 0);
    uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    float angle730 = *reinterpret_cast<float *>(chain + 0x730);
    uint32_t inner = *reinterpret_cast<uint32_t *>(chain + 0x6C);
    float angle72C = *reinterpret_cast<float *>(chain + 0x72C);
    if (*reinterpret_cast<float *>(inner + 0x4D4) > 0.0f)
        angle72C = angle72C / *reinterpret_cast<float *>(inner + 0x4D4);
    sub_0061CEE0(0, angle72C, tableValue, value24, value2C, angle730, flag ? 1 : 0, delta);
    sub_008C68A1(cookie ^ frame);
}
// 0x00657590 - slot transform update (ret 4; car at [ebp+8] -> EBX). Posts
// 0x76A1C0(+0x38C, 0x11, +0xB08, +0xB70), selects a code 4/6/8/0xA from
// [+0x3A4]+4-3 through the table at 0x657A54, samples [[+0xCC]] into a vec3
// (0x430150) and asks 0x649530 for a float. The slot entry for the code is
// found in the [0xEAEE80]+0x4C table (0x430AE0 with the code) and read at
// 0x14 stride. A matrix is built from the sampled block: 0x40F960/0x40F9C0,
// cross 0x4122B0 with {0,0,1}, 0x8745D0, 0x874160, 0x410140 and traced via
// 0x8386E0 twice. 0x87E2D0 fills the +0xD0 target and the result is copied to
// +0x800/+0x804/+0x808, then to +0x354/+0x358/+0x35C and +0x36C/+0x370/
// +0x374. The +0x484 and +0x848 handle slots receive the +0x1BC block, the
// flag bit 0xA%[+0xF0] is set, +0x328 receives the slot object, the car's
// slot 0xB8 runs, +0xD4 -> +0x1C8 is set to 2 and [[+0xCC]]+0x6C -> +0x560 is
// zeroed. SEH-cookied (cookie 0xA57ABC).
// NOTE: the vector/matrix blocks reuse overlapping stack slots; the named
// locals are separate and the exact aliasing is not established.
// @lift 00657590
// @this ebx
// @class clMakeCarBase
// @branches 13
// @indirect 3
void UpdateCarSlotTransform(clMakeCarBase *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self) & 0xFFFFFFF8u;
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    sub_0076A1C0(self->m_count_38c, 0x11, reinterpret_cast<uint32_t>(self) + 0xB08,
                 reinterpret_cast<uint32_t>(self) + 0xB70);
    uint32_t slotObject = self->m_ptr_3A4;
    uint32_t selector = *reinterpret_cast<uint32_t *>(slotObject + 4);
    uint32_t code = 4;
    switch (selector - 3) {
    case 2: code = 6; break;
    case 4: code = 8; break;
    case 6: code = 0xA; break;
    default: break;
    }
    float sample[4];
    copy_vec3_from_nested(reinterpret_cast<void *>(*reinterpret_cast<uint32_t *>(self->m_ptr_cc)), sample);
    float angle = sub_00649530(slotObject, sample);
    uint32_t table = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carGlobal) + 0x4C);
    uint32_t index = 0;
    FindCarRecordById(reinterpret_cast<void *>(table), code, &index);
    uint32_t record = *reinterpret_cast<uint32_t *>(table);
    if (record != 0) {
        uint32_t base = *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(record + 4));
        record = base + (code * 5 + 5) * 8;
    } else {
        record = 0;
    }
    uint32_t count = 0;
    if (record != 0)
        count = *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(record + 4) + 4);
    int32_t slotIndex = static_cast<int32_t>(code) % static_cast<int32_t>(count);
    uint32_t entry = *reinterpret_cast<uint32_t *>(table + 4) + slotIndex * 0x14;
    float entryX = *reinterpret_cast<float *>(entry);
    float entryY = *reinterpret_cast<float *>(entry + 4);
    float entryZ = *reinterpret_cast<float *>(entry + 8);
    float vectorA[3];
    float vectorB[3];
    float matrix[0x11];
    vectorA[0] = -entryY;
    vectorA[1] = entryZ;
    vectorA[2] = entryX;
    float* source = reinterpret_cast<float *>(0);
    vectorB[0] = *reinterpret_cast<float *>(source);
    vectorB[1] = *reinterpret_cast<float *>(source + 8);
    vectorB[2] = *reinterpret_cast<float *>(source + 4);
    sub_0040F960(vectorA, vectorB);
    sub_0040F9C0(vectorA, matrix, vectorB, angle); // 4th float from the stack slot
    float value = angle > 0.0f ? g_float_990F70 : g_float_A182AC;
    sub_0040F960(matrix, &value);
    float axis[3] = {0.0f, 0.0f, 1.0f};
    sub_004122B0(axis, matrix, vectorA);
    std::memcpy(matrix, vectorA, sizeof(axis));
    sub_0040FA40(vectorA);
    sub_00410140(vectorA, vectorB, matrix);
    sub_00874160(vectorA, vectorB, matrix);
    sub_008745D0(0, matrix, 0, g_float_993134);
    float localCompare = matrix[5];
    // 0x6577B7 compares with g_double_A17F38; only the unordered result branches.
    if (localCompare != localCompare) {
        vectorB[0] = matrix[4];
        vectorB[1] = matrix[5];
        vectorB[2] = matrix[6];
    } else {
        entryZ = matrix[6];
    }
    sub_008386E0(g_str_9BE4A0, matrix, 0x1534);
    sub_0087E2D0(*reinterpret_cast<uint32_t *>(self->m_ptr_cc), matrix);
    uint32_t target = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    *reinterpret_cast<uint32_t *>(target + 0x800) = *reinterpret_cast<uint32_t *>(&matrix[0]);
    *reinterpret_cast<uint32_t *>(target + 0x804) = *reinterpret_cast<uint32_t *>(&matrix[1]);
    *reinterpret_cast<uint32_t *>(target + 0x808) = *reinterpret_cast<uint32_t *>(&matrix[2]);
    uint32_t valueX = *reinterpret_cast<uint32_t *>(&matrix[4]);
    uint32_t valueY = *reinterpret_cast<uint32_t *>(&matrix[5]);
    self->m_float_354 = valueX;
    self->m_float_358 = valueY;
    self->m_float_35c = static_cast<float>(entryZ);
    self->m_v36C = valueX;
    self->m_v370 = valueY;
    self->m_v374 = static_cast<uint32_t>(entryZ);
    uint32_t handle = self->m_handle_484;
    if (handle != 0) {
        uint32_t block = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
        block = *reinterpret_cast<uint32_t *>(block);
        block = *reinterpret_cast<uint32_t *>(block + 0x6C);
        void **vtable = *reinterpret_cast<void ***>(handle);
        reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable[9])(handle, block + 0x1BC);
    }
    uint32_t block = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    block = *reinterpret_cast<uint32_t *>(block);
    block = *reinterpret_cast<uint32_t *>(block + 0x6C) + 0x1BC;
    sub_008386E0(g_str_9BE4A0, reinterpret_cast<float *>(block), 0x153C);
    handle = self->m_audio_handle;
    if (handle != 0) {
        void **vtable = *reinterpret_cast<void ***>(handle);
        reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable[10])(handle, block);
    }
    uint32_t slot = self->m_ptr_3A4;
    uint32_t saved = *reinterpret_cast<uint32_t *>(slot + 0x20);
    uint32_t previous = *reinterpret_cast<uint32_t *>(&matrix[3]);
    *reinterpret_cast<uint32_t *>(slot) = previous;
    *reinterpret_cast<uint32_t *>(slot + 0x28) = saved;
    SetLinePoint(reinterpret_cast<CarLinePoint *>(&matrix[4]), previous);
    uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t count2 = self->m_flag_array_count;
    array[0xA / count2] |= 1u << (0xA % count2);
    void **vtable = *reinterpret_cast<void ***>(self);
    self->m_ptr_328 = previous;
    reinterpret_cast<void (*)(clMakeCarBase *)>(vtable[0x2E])(self);
    if (self->m_config_348 != 0) {
        uint32_t object = *reinterpret_cast<uint32_t *>(self->m_value_d4);
        object = *reinterpret_cast<uint32_t *>(object);
        *reinterpret_cast<uint32_t *>(object + 0x1C8) = 2;
    }
    uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    chain = *reinterpret_cast<uint32_t *>(chain);
    chain = *reinterpret_cast<uint32_t *>(chain + 0x6C);
    *reinterpret_cast<float *>(chain + 0x560) = 0.0f;
    sub_008C68A1(cookie ^ frame);
}
// 0x00656490 - smoothing step of the +0x8CC accumulator (ret 4; this in ESI,
// delta at [ebp+8]). The target comes from the +0xCC chain: [inner+0x7C]+0x24.
// Unless +0x48C is 0x12 and the target is above [0xA177A0], the target is
// mapped to a ratio through [0xA179A0] / [0xA17738]. The +0x6C object's
// +0x4E0 value scaled by +0x72C gives the step base. For a +0x9C above 1 the
// step is integrated directly into +0x8CC; otherwise the two CipowThunk
// branches (0x8F1C0C, the import thunk) move the accumulator in a loop. The
// result is finally clamped against [0xA17CE0] (NaN against [0x98FE1C]).
// NOTE: the interleaved x87 stack of this function is not established; the
// calls, stores and clamps are transcribed, the operand order is inferred.
// @lift 00656490
// @this esi
// @class clMakeCarBase
// @extra 0x8CC (x87-only accumulator)
// @branches 14
// @indirect 0
void UpdateCarSmoothingValue(clMakeCarBase *self, float delta)
{
    uint32_t block = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(block);
    float target = *reinterpret_cast<float *>(*reinterpret_cast<uint32_t *>(inner + 0x7C) + 0x24);
    float ratio = target;
    if (self->m_counter_48c != 0x12 && !(target > g_float_A177A0))
        ratio = (target - static_cast<float>(g_double_A179A0)) / static_cast<float>(g_double_A17738);
    float scaled = *reinterpret_cast<float *>(*reinterpret_cast<uint32_t *>(inner + 0x6C) + 0x4E0)
        * *reinterpret_cast<float *>(inner + 0x72C);
    float step = (scaled - static_cast<float>(g_double_A179A0)) / static_cast<float>(g_double_A17738);
    float blended = step;
    if (self->m_counter_9c > 1) {
        blended = step * delta + self->m_f8CC;
        self->m_f8CC = blended;
    } else {
        blended = CipowThunk(g_float_A17CE8) * self->m_f8CC;
        self->m_f8CC = blended;
        while (self->m_f8CC != 0.0f) {
            float angle = CipowThunk(static_cast<float>(g_double_A177F0)) * delta;
            self->m_f8CC += angle;
            if (self->m_f8CC > g_double_A176E0)
                self->m_f8CC = static_cast<float>(g_double_A176E0);
            if (self->m_f8CC != self->m_f8CC)
                break;
        }
    }
    float correction = (blended * delta + self->m_f8CC) * static_cast<float>(g_double_A17750);
    self->m_f8CC = correction;
    if (g_float_A17CE0 > correction)
        self->m_f8CC = correction;
    else if (correction != correction)
        self->m_f8CC = g_float_98FE1C;
    (void)ratio;
}
// 0x006CE820 - car motion/slot update (ret 8; update object at [ebp+8] -> EBX,
// its +0 is the clMakeCarBase, delta float at [ebp+0xC]). A mode flag starts
// true and is cleared when [0xEAEE58]+0x3C is 0x28, [0xEAEE80] exists and the
// queried value ([[0xEAEE80]+0x38]+0xC or [+0x44]) is 1 or 0x00749280 == 2.
// Flag-array bits 2%[+0xF0] and 0xB%[+0xF0] decide whether 0x6CF6B0 runs (and
// whether [0xEC2A08]+0x165 is cleared). The +0xB4/+0xB0/+0xB8 floats decay by
// the delta with zero clamps, +0xBC/+0xC4 are re-seeded from the ring at
// [+0xA8]/[+0xAC] and the car's +0xC38 flag is set. The +0x2BC/+0x2C0 pair and
// the +0xCC chain gate 0x6CF590 + 0x65FEA0, +0x2B4/+0x2B8 cache the +0x71B60
// result, and the +0xC44 sub-object slot 27 may call 0x6CF730 on [+0x50].
// Finally [0xEAEEB4] / the bit flag / +0x348 / +0x810 & 0x400 decide whether
// [0xEC2A08]+0x165 is set, possibly after 0x6CF450 and 0x672730's slot 22.
// +0xC0 receives +0xBC at the end. The function has no stack-cookie check.
// NOTE: the interleaved x87 decay chains are transcribed by their C0/C3
// tests only; the operand order is not established.
// @lift 006CE820
// @this ebx
// @class CarUpdateState
// @extra 0xB0 0xB4 0xB8 (x87-only floats)
// @branches 45
// @indirect 2
void UpdateCarSlotMotion(CarUpdateState *self, float delta)
{
    clMakeCarBase *car = *reinterpret_cast<clMakeCarBase **>(self);
    uint32_t global = reinterpret_cast<uint32_t>(g_object_EC2A08);
    uint8_t modeFlag = 1;
    if (g_object_EAEE58 != 0 && *reinterpret_cast<uint32_t *>(g_object_EAEE58 + 0x3C) == 0x28
        && g_carGlobal != nullptr) {
        uint32_t holder = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<uint32_t>(g_carGlobal) + 0x38);
        uint32_t value;
        if (holder == 0) {
            value = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carGlobal) + 0x44);
        } else {
            value = *reinterpret_cast<uint32_t *>(holder + 0xC);
            if (value == 1)
                modeFlag = 0;
        }
        if (modeFlag != 0) {
            value = sub_00749280(value);
            modeFlag = value == 2 ? 0 : 1;
        }
    }
    uint32_t *array = reinterpret_cast<uint32_t *>(car->m_flag_array);
    uint32_t count = car->m_flag_array_count;
    uint8_t bitFlag = ((array[2 / count] & (1u << (2 % count))) != 0 ||
                       (array[0xB / count] & (1u << (0xB % count))) != 0) ? 1 : 0;
    if (car->m_config_348 != 0 && modeFlag != 0) {
        if (bitFlag == 0)
            *reinterpret_cast<uint8_t *>(global + 0x165) = 0;
        else
            sub_006CF6B0(reinterpret_cast<clMakeCarBase *>(self));
    } else if (bitFlag != 0) {
        sub_006CF6B0(reinterpret_cast<clMakeCarBase *>(self));
    }
    uint32_t sentinel = 0xFFFFFFFF;
    if (!(self->m_fB4 != self->m_fB4)) {
        self->m_fB4 -= delta;
        if (!(self->m_fB4 != self->m_fB4)) {
            if (self->m_fB4 < 0.0f)
                self->m_fB4 = 0.0f;
            if (self->m_vC4 != sentinel)
                car->m_flag_C38 = 1;
        }
    }
    if (!(self->m_fB0 != self->m_fB0)) {
        self->m_fB0 -= delta;
        if (!(self->m_fB0 != self->m_fB0)) {
            if (self->m_fB0 < 0.0f)
                self->m_fB0 = 0.0f;
            uint32_t value = self->m_vBC;
            uint32_t index = *reinterpret_cast<uint32_t *>(&self->m_fAC);
            self->m_fA8 = self->m_fAC;
            if (static_cast<int32_t>(value) <= 0)
                value = *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<char *>(self) + index * 0x10 + 8);
            self->m_vBC = value;
            self->m_vC4 = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<char *>(self) + index * 0x10 + 4);
            car->m_flag_C38 = 1;
        }
    }
    uint32_t value2BC = self->m_v2BC;
    uint32_t holder = g_object_EAEE5C;
    if (static_cast<int32_t>(value2BC) >= 0 || *reinterpret_cast<uint8_t *>(holder + 0x2702) != 0) {
        if (self->m_v2C0 != sentinel) {
            uint32_t chain = car->m_ptr_cc;
            uint32_t inner = chain != 0 ? *reinterpret_cast<uint32_t *>(chain + 0x1E4) : 0;
            if (static_cast<int32_t>(inner) >= static_cast<int32_t>(value2BC)
                || *reinterpret_cast<uint8_t *>(holder + 0x2702) != 0) {
                sub_006CF590(reinterpret_cast<clMakeCarBase *>(self));
                sub_0065FEA0(car, 1);
            }
        }
    }
    if (self->m_vC4 != sentinel) {
        uint32_t result = sub_00671B60(self->m_vC4);
        if (result != 0) {
            self->m_v2B4 = result;
            self->m_v2B8 = *reinterpret_cast<uint32_t *>(result + 0x50);
        }
    }
    if (g_flag_EB90A8 != 0 && !(self->m_fB8 != self->m_fB8)) {
        self->m_fB8 -= delta;
        if (!(self->m_fB8 != self->m_fB8)) {
            sub_006CF6B0(reinterpret_cast<clMakeCarBase *>(self));
            self->m_v2BC = sentinel;
            self->m_v2C0 = sentinel;
        }
    }
    uint32_t object = 0;
    if (static_cast<int32_t>(self->m_vBC) <= 0) {
        object = *reinterpret_cast<uint32_t *>(self);
        if (sub_00672750()) {
            uint32_t inner = *reinterpret_cast<uint32_t *>(object + 0xC44);
            if (inner != 0) {
                void **vtable = *reinterpret_cast<void ***>(inner);
                if (reinterpret_cast<bool (*)(uint32_t)>(vtable[27])(inner)) {
                    if (self->m_v2B4 == inner)
                        sub_006CF730(*reinterpret_cast<uint32_t *>(inner + 0x50), 0);
                }
            }
        }
    }
    if (g_object_EAEEB4 == 0 && bitFlag == 0 && car->m_config_348 != 0) {
        if ((car->m_u32_810 & 0x400) != 0) {
            *reinterpret_cast<uint8_t *>(global + 0x165) = 1;
        } else if (sub_006CF450(reinterpret_cast<clMakeCarBase *>(self))) {
            if (static_cast<int32_t>(self->m_vBC) > 0)
                *reinterpret_cast<uint8_t *>(global + 0x165) = 1;
            uint32_t valueC4 = self->m_vC4;
            if ((valueC4 == 3 || valueC4 == 0x44) && object == 0) {
                uint32_t result = sub_00672730(car);
                if (result != 0) {
                    void **vtable = *reinterpret_cast<void ***>(result);
                    if (reinterpret_cast<bool (*)(uint32_t)>(vtable[22])(result))
                        *reinterpret_cast<uint8_t *>(global + 0x165) = 1;
                }
            }
        }
    }
    self->m_vC0 = self->m_vBC;
}
// 0x0065BFA0 - entry-state update of the car (ret 4; this in ECX -> EBX, float
// at [ebp+8]). The [0xEB8FA8]%3 index selects three 72-byte entries of
// [0xEAED9C]+0x1DC at (index+12), (index+15) and (index+18). The first entry
// whose +0x44 float is ordered against the argument is processed: +0xAC0 is
// set to 1 (first) or 2 (others), the +0xD0 slot-4 chain queues 0x67BAF0 and
// dispatches 0x689D20, 0x76A1C0(+0x38C, 4, +0xB08, +0xB70) runs, and the flag
// bits 2%/+0xB% of the +0xEC array gate a +0x3A4/+0x3A0/+0x39C counter bump
// (only below 0xFF). The shared body re-derives the table index, takes a ratio
// from a 0x2030-byte entry and a 0x19C-byte entry, queries car vtable slot 31,
// runs StepSmoothing on the +0x860 state, normalizes the +0x760 vector of
// [[+0xCC]] and accumulates it into +0x7E8..+0x7F0 scaled by [entry+0x40],
// then posts 0x76A420(+0xB08, ...). All three entries unordered returns.
// NOTE: the x87 operand order and the exact stack-slot aliasing are not
// established; the block order and the calls/stores are transcribed.
// @lift 0065BFA0
// @this ebx
// @class clMakeCarBase
// @branches 22
// @indirect 1
void UpdateCarEntryState(clMakeCarBase *self, float value)
{
    uint32_t index = static_cast<uint32_t>(g_counter_EB8FA8) % 3;
    uint32_t base = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint32_t>(g_carTableBase) + 0x1DC);
    uint32_t entryA = base + (index + 12) * 72;
    uint32_t entryB = base + (index + 15) * 72;
    uint32_t entryC = base + (index + 18) * 72;
    uint32_t selected = 0;
    uint32_t mode = 0;
    uint32_t modeArg = 0;
    if (!(value != value)
        && !(*reinterpret_cast<float *>(entryC + 0x44) != *reinterpret_cast<float *>(entryC + 0x44))) {
        self->m_u32_AC0 = 1;
        uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
        mode = 6;
        if (inner != 0) {
            QueueAnchorFromState3(reinterpret_cast<clMakeCarBase *>(inner + 8), 0);
            reinterpret_cast<clMakeCarBase *>(inner + 0xC)->DispatchSlotAnchor();
        }
        sub_0076A1C0(self->m_count_38c, 4, reinterpret_cast<uint32_t>(self) + 0xB08,
                     reinterpret_cast<uint32_t>(self) + 0xB70);
        modeArg = self->m_config_348 != 0 ? 5 : 0xC;
        uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
        uint32_t count = self->m_flag_array_count;
        if ((array[2 / count] & (1u << (2 % count))) == 0
            && (array[0xB / count] & (1u << (0xB % count))) == 0) {
            uint32_t object = g_object_EAEE5C;
            uint32_t slot = *reinterpret_cast<uint32_t *>(object + 0x3A4);
            if (static_cast<int32_t>(slot) < 0xFF)
                *reinterpret_cast<uint32_t *>(object + 0x3A4) = slot + 1;
        }
        selected = entryC;
    } else if (!(value != value)
               && !(*reinterpret_cast<float *>(entryB + 0x44) != *reinterpret_cast<float *>(entryB + 0x44))) {
        self->m_u32_AC0 = 2;
        uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
        mode = 5;
        if (inner != 0) {
            QueueAnchorFromState3(reinterpret_cast<clMakeCarBase *>(inner + 8), 0);
            reinterpret_cast<clMakeCarBase *>(inner + 0xC)->DispatchSlotAnchor();
        }
        sub_0076A1C0(self->m_count_38c, 4, reinterpret_cast<uint32_t>(self) + 0xB08,
                     reinterpret_cast<uint32_t>(self) + 0xB70);
        modeArg = self->m_config_348 != 0 ? 5 : 0xC;
        uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
        uint32_t count = self->m_flag_array_count;
        if ((array[2 / count] & (1u << (2 % count))) == 0
            && (array[0xB / count] & (1u << (0xB % count))) == 0) {
            uint32_t object = g_object_EAEE5C;
            uint32_t slot = *reinterpret_cast<uint32_t *>(object + 0x3A0);
            if (static_cast<int32_t>(slot) < 0xFF)
                *reinterpret_cast<uint32_t *>(object + 0x3A0) = slot + 1;
        }
        selected = entryB;
    } else if (!(value != value)
               && !(*reinterpret_cast<float *>(entryA + 0x44) != *reinterpret_cast<float *>(entryA + 0x44))) {
        self->m_u32_AC0 = 2;
        uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
        mode = 4;
        if (inner != 0) {
            QueueAnchorFromState3(reinterpret_cast<clMakeCarBase *>(inner + 8), 0);
            reinterpret_cast<clMakeCarBase *>(inner + 0xC)->DispatchSlotAnchor();
        }
        sub_0076A1C0(self->m_count_38c, 4, reinterpret_cast<uint32_t>(self) + 0xB08,
                     reinterpret_cast<uint32_t>(self) + 0xB70);
        modeArg = self->m_config_348 != 0 ? 5 : 0xC;
        uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
        uint32_t count = self->m_flag_array_count;
        if ((array[2 / count] & (1u << (2 % count))) == 0
            && (array[0xB / count] & (1u << (0xB % count))) == 0) {
            uint32_t object = g_object_EAEE5C;
            uint32_t slot = *reinterpret_cast<uint32_t *>(object + 0x39C);
            if (static_cast<int32_t>(slot) < 0xFF)
                *reinterpret_cast<uint32_t *>(object + 0x39C) = slot + 1;
        }
        selected = entryA;
    } else {
        return;
    }
    float first = *reinterpret_cast<float *>(selected);
    uint32_t index2 = static_cast<uint32_t>(g_counter_EB8FA8) % 3;
    char *tableA = reinterpret_cast<char *>(g_entryBase_EAEDA0) + index2 * 0x2030;
    char *tableB = reinterpret_cast<char *>(g_entryBase_EAEDA0)
        + (self->m_count_38c + index2 * 0x14) * 0x19C;
    float ratio = *reinterpret_cast<float *>(tableA + 0xCC) * *reinterpret_cast<float *>(selected + 0x18)
        / *reinterpret_cast<float *>(tableB + 0xCC);
    uint32_t car = *reinterpret_cast<uint32_t *>(self);
    void **vtable = *reinterpret_cast<void ***>(car);
    float chosen = reinterpret_cast<bool (*)(uint32_t)>(vtable[31])(car)
        ? *reinterpret_cast<float *>(selected + 0x1C) : 0.0f;
    float second = *reinterpret_cast<float *>(tableB + 0xC8) /
                   *reinterpret_cast<float *>(tableA + 0xC8);
    float inverse = 1.0f / second;
    if (inverse != inverse)
        inverse = 1.0f;
    float blended = inverse * chosen;
    uint32_t count2 = self->m_flag_array_count;
    uint32_t *array2 = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t flag = ((array2[2 / count2] & (1u << (2 % count2))) == 0
                     && (array2[0xB / count2] & (1u << (0xB % count2))) == 0) ? 1 : 0;
    StepSmoothing(reinterpret_cast<CarLerpState *>(reinterpret_cast<char *>(self) + 0x860),
                  first, blended, ratio, mode, flag);
    uint32_t effect = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t object = *reinterpret_cast<uint32_t *>(effect);
    float vector[3] = {
        *reinterpret_cast<float *>(object + 0x760),
        *reinterpret_cast<float *>(object + 0x764),
        *reinterpret_cast<float *>(object + 0x768),
    };
    sub_0040FA40(vector);
    float scale = *reinterpret_cast<float *>(selected + 0x40);
    *reinterpret_cast<float *>(object + 0x7E8) += vector[0] * scale;
    *reinterpret_cast<float *>(object + 0x7EC) += vector[1] * scale;
    *reinterpret_cast<float *>(object + 0x7F0) += vector[2] * scale;
    sub_0076A420(reinterpret_cast<uint32_t>(self) + 0xB08, modeArg, mode);
}
// 0x00651210 - covered extent (catalog: mid-function label; inherited frame,
// EBX = car, ECX = car, EDI = effect object and a live x87 stack). The +0x160
// angle of ECX is clamped against the carried value and 1.0 into [esp+0x40].
// A vector assembled from the caller frame at [esp+0x628..0x630] (second
// component replaced by the carried value) is normalized (0x0040FA40) as is
// the {+8, 0, +0x10} block of [EBX+0x3A4]; their dot product is clamped to
// [-1, 1] ([0x992668] = -1.0) and acos'ed (0x008F1BD6) with the sign taken
// from the cross product (0x00412300) and wrapped to +-[pi/2]
// ([0xA18208]/[0xA17D20]), reporting a NaN through [0x9434CC]/[0x943658].
// The oscillator at +0x8A0 (period 0x14) advances through sin (0x008F1C06),
// [0xA17C60] and [0xA17F10] and blends the +0x8A8 target; EDI's +4/+0x60/
// +0x20 gate the step. The tail computes (1 - x) * (y * [0xA17740]) and
// continues into 0x0065156F.
// NOTE: this extent is a fragment; the operand order of the x87 chain and the
// meaning of the caller-frame slots are not established.
// @lift 00651210
// @this ebx
// @class clMakeCarBase
// @extra 0x8A8 (x87-only field)
// @branches 21
// @indirect 2
void BlendCarAngle(clMakeCarBase *self, float stackValue, float *frameSlots, uint32_t effectObject)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&stackValue);
    float carried = stackValue;
    float first = frameSlots[0] * carried * frameSlots[1];
    float angle = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(self) + 0x160);
    float clamped;
    if (angle < carried)
        clamped = carried;
    else if (angle == angle && 1.0f >= angle)
        clamped = 1.0f;
    else
        clamped = angle;
    float vectorA[3] = {
        *reinterpret_cast<float *>(frameSlots + 2),
        clamped,
        *reinterpret_cast<float *>(frameSlots + 3),
    };
    sub_0040FA40(vectorA);
    float vectorB[3] = {
        *reinterpret_cast<float *>(self->m_ptr_3A4 + 8),
        0.0f,
        *reinterpret_cast<float *>(self->m_ptr_3A4 + 0x10),
    };
    sub_0040FA40(vectorB);
    float dot = vectorA[0] * vectorB[0] + vectorA[1] * vectorB[1] + vectorA[2] * vectorB[2];
    float clampedDot = dot < g_float_992668 ? g_float_992668 : (dot > 1.0f ? 1.0f : dot);
    float cross[4];
    sub_00412300(vectorA, vectorB, cross);
    float result;
    if (cross[1] == cross[1]) {
        result = sub_008F1BD6(clampedDot);
        if (result != result)
            result = 0.0f;
    } else {
        result = -sub_008F1BD6(clampedDot);
    }
    if (result < static_cast<float>(g_double_A18208))
        result = static_cast<float>(g_double_A18208) - result;
    else if (result > static_cast<float>(g_double_A17D20))
        result = static_cast<float>(g_double_A17D20) - result;
    if (result != result) {
        reinterpret_cast<void (*)(char *, const char *, const char *, int)>(g_fn_9434CC)(
            reinterpret_cast<char *>(&frame), g_str_A102E0, g_str_9BE4A0, 0x8C4);
        reinterpret_cast<void (*)(int, char *, const char *, int)>(g_fn_943658)(
            0, reinterpret_cast<char *>(&frame), g_str_A10334, 0x41000);
        return;
    }
    float oscillator = 0.0f;
    if (self->m_u32_8A0 != 0) {
        float step = 1.0f - static_cast<float>(self->m_u32_8A0) * static_cast<float>(g_double_A17F10);
        step = sub_008F1C06(step) * static_cast<float>(g_double_A17C60);
        self->m_u32_8A0 += 1;
        if (static_cast<int32_t>(self->m_u32_8A0) >= 0x14)
            self->m_u32_8A0 = 0;
        oscillator = step;
    } else if (*reinterpret_cast<float *>(static_cast<uint32_t>(reinterpret_cast<uint32_t>(self) + 0x8A8))
               < static_cast<float>(g_double_A18480)) {
        self->m_u32_8A0 = 1;
    }
    float target = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(self) + 0x8A8);
    if (oscillator != oscillator)
        oscillator = g_float_9915B4;
    if (*reinterpret_cast<float *>(effectObject + 0x20) > g_double_A17A50)
        oscillator = g_float_9915B4;
    float blended = (1.0f - oscillator) * (target * static_cast<float>(g_double_A17740));
    (void)first;
    (void)blended;
    sub_0065156F();
}
// 0x0065F550 - effect-slot update of the car (this in ECX -> EBX, no stack
// arguments). Car vtable slot 32 accepting returns immediately. The +0x320
// index selects a [0xEC2A30] table entry (0x00486990 copies the vec3); the
// entry receives the +0x354/+0x358/+0x35C vector, the +0x360/+0x364/+0x368
// values, the +0xCC chain's +0x7C vec3 and a +0xE8 flag derived from bits
// {3, 6, 0x800} of +0x810. A +0xF8 block is then filled by scanning four
// 0xC-byte records of [[+0xCC]]+0x70 and bit-counting them. With +0x348 set,
// the +0x3BC and +0x8B8 angles and the +0x48C/+0x9C/+0x810 gates decide
// whether 0x0065E3B0 runs and whether +0xB00's vtable slot 8 probes the
// velocity/position of the +0xB0C/+0xB40 sub-objects (0x8F15E0/0x8F1550).
// The +0x8A0 counter of [0xEC2A30] is queried, the entry is traced
// (0x838840, file 0x9B3AC4, line 0x236) and, when +0x9C >= 3 and the +0x810
// mask allows it, the resulting vector is posted through 0x648CE0 and
// 0x648D60 on the +0xB08 block.
// NOTE: the interleaved x87 operand order is not established; the calls,
// stores and gates are transcribed.
// @lift 0065F550
// @this ebx
// @class clMakeCarBase
// @branches 49
// @indirect 5
void UpdateCarEffectSlot(clMakeCarBase *self)
{
    void **vtable = *reinterpret_cast<void ***>(self);
    if (reinterpret_cast<bool (*)(clMakeCarBase *)>(vtable[32])(self))
        return;
    uint32_t carTable = g_object_EC2A30;
    float value354 = self->m_float_354;
    float value358 = self->m_float_358;
    float value35C = self->m_float_35c;
    float value360 = self->m_floats_360[0];
    float value364 = self->m_float_364;
    float value368 = self->m_float_368;
    float valueAC8 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAC8);
    float valueAC4 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAC4);
    uint32_t index = self->m_index_320;
    uint32_t localBlock[0x10];
    CopyEntryVec3(index, reinterpret_cast<clCarTableEntry *>(localBlock),
                  reinterpret_cast<const uint32_t *>(localBlock));
    uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(object);
    uint32_t vecObject = *reinterpret_cast<uint32_t *>(inner + 0x7C);
    float vecX = *reinterpret_cast<float *>(vecObject + 8);
    float vecZ = *reinterpret_cast<float *>(vecObject + 0xC);
    float vecW = *reinterpret_cast<float *>(vecObject + 0x10);
    uint32_t chainObject = *reinterpret_cast<uint32_t *>(inner + 0x78);
    uint32_t chainValue = *reinterpret_cast<uint32_t *>(chainObject + 0x14);
    *reinterpret_cast<float *>(carTable + 0xD8) = vecX;
    *reinterpret_cast<float *>(carTable + 0xDC) = vecZ;
    *reinterpret_cast<uint32_t *>(carTable + 0xD4) = chainValue;
    *reinterpret_cast<float *>(carTable + 0xE0) = value354;
    if (value354 == static_cast<float>(g_double_A17918))
        *reinterpret_cast<float *>(carTable + 0xE0) = g_float_99B7E4;
    float blend = valueAC8 < g_float_99B7E0 ? valueAC8 : g_float_99B7E0;
    *reinterpret_cast<float *>(carTable + 0xE4) = blend;
    uint32_t flags810 = self->m_u32_810;
    *reinterpret_cast<uint8_t *>(carTable + 0xE8) = static_cast<uint8_t>(
        ((flags810 >> 3) & 1) == 0 && ((flags810 >> 6) & 1) == 0 && (flags810 & 0x800) == 0);
    (void)vecW;
    (void)value358;
    (void)value35C;
    (void)value360;
    (void)value364;
    (void)value368;
    (void)valueAC4;
    if (self->m_config_348 != 0) {
        uint8_t previous = *reinterpret_cast<uint8_t *>(carTable + 0x6B8);
        uint8_t other = *reinterpret_cast<uint8_t *>(carTable + 0x6BA);
        *reinterpret_cast<uint8_t *>(carTable + 0x6B8) = static_cast<uint8_t>(
            *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x3BC) ==
            *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x3BC));
        *reinterpret_cast<uint8_t *>(carTable + 0x6B9) = previous;
        *reinterpret_cast<uint8_t *>(carTable + 0x6BB) = other;
        *reinterpret_cast<uint8_t *>(carTable + 0x6BA) = 0;
        uint32_t state = self->m_counter_48c;
        bool flag = false;
        if (state != 1 && state != 6 && state != 7 && state != 0xB && state != 0x12
            && self->m_counter_9c != 0 && ((self->m_u32_810 >> 3) & 1) == 0
            && (self->m_u32_810 & 0xC00) == 0) {
            if (sub_0065E3B0(self))
                flag = true;
        } else {
            flag = true;
        }
        uint32_t effect = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
        effect = *reinterpret_cast<uint32_t *>(effect);
        effect = *reinterpret_cast<uint32_t *>(effect + 0x70);
        uint32_t accumulated = 0;
        uint32_t cursor = 0;
        for (; cursor < 0x30; cursor += 0xC) {
            uint32_t bits = *reinterpret_cast<uint32_t *>(effect + 0x114 + cursor);
            uint32_t value = 0;
            if (bits != 0) {
                uint32_t mask = 1;
                while ((mask & bits) == 0 && value < 0x20) {
                    value++;
                    mask += mask;
                }
            }
            *reinterpret_cast<uint32_t *>(carTable + 0x67C + cursor) = value;
            accumulated |= *reinterpret_cast<uint32_t *>(effect + 0x114 + cursor);
        }
        if (flag)
            *reinterpret_cast<uint32_t *>(carTable + 0x20) = 0;
        *reinterpret_cast<uint32_t *>(carTable + 0xF4) = 0;
        *reinterpret_cast<uint32_t *>(carTable + 0xF8) = accumulated;
        if (g_object_EC2A38 != 0 && self->m_config_348 != 0
            && *reinterpret_cast<uint8_t *>(self->m_ptr_cc + 0x1C1) == 0)
            sub_004887B0(accumulated);
    }
    sub_00838840(g_str_9B3AC4, reinterpret_cast<void *>(carTable + 0x30), 0x236);
    uint32_t handle = self->m_u32_B0C;
    if (handle != 0) {
        void **handleVtable = *reinterpret_cast<void ***>(handle);
        if (!reinterpret_cast<bool (*)(uint32_t)>(handleVtable[2])(handle))
            ProbeCarSubobjectPosition(reinterpret_cast<CarSubObjectView *>(reinterpret_cast<uint32_t>(self) + 0xB08), -value354, value358, value35C);
    }
    sub_00838840(g_str_9B3AC4, reinterpret_cast<void *>(carTable + 0x30), 0x236);
    handle = self->m_vB40;
    if (handle != 0) {
        void **handleVtable = *reinterpret_cast<void ***>(handle);
        if (!reinterpret_cast<bool (*)(uint32_t)>(handleVtable[2])(handle))
            ProbeCarSubobjectVelocity(reinterpret_cast<CarSubObjectView *>(reinterpret_cast<uint32_t>(self) + 0xB3C), -value354, value358, value35C);
    } else {
        ProbeCarSubobjectVelocity(reinterpret_cast<CarSubObjectView *>(reinterpret_cast<uint32_t>(self) + 0xB3C), 0.0f, 0.0f, g_float_A177A0);
    }
    bool post = (static_cast<int32_t>(self->m_counter_9c) >= 3 && self->m_counter_48c != 1
                 && (self->m_u32_810 & 0xC00) == 0);
    if (g_float_98BCBC < valueAC4)
        post = post && g_float_94678C == valueAC8;
    if (valueAC4 != g_float_A17C24)
        post = post && valueAC8 > g_double_A17740;
    if (post) {
        float vector[3] = { -value354, value358, value35C };
        sub_00410140(vector, vector, reinterpret_cast<float *>(reinterpret_cast<uint32_t>(self) + 0xB08));
        sub_00648CE0(reinterpret_cast<uint32_t>(self) + 0xB08, 0x4F, vector);
        sub_00648D60(self->m_ptr_afc);
        return;
    }
    // The lift rebinds EBX to the +0xB00 object here, so +8 below is that
    // object's field (same offset as clTaskBase::taskState), not the car's.
    uint32_t slot = self->unk_b00;
    uint32_t id = *reinterpret_cast<uint32_t *>(slot);
    if (id != 0xFFFFFFFF) {
        uint32_t value = g_object_EC2A34 != 0
            ? *reinterpret_cast<uint32_t *>(g_object_EC2A34 + id * 4 + 0xC20) : 0;
        if (value == *reinterpret_cast<uint32_t *>(slot + 8))
            sub_0076A540(slot, 0);
    }
    *reinterpret_cast<uint32_t *>(slot) = 0xFFFFFFFF;
}
// 0x00655750 - car slot/state bookkeeping (ret 4; car at [ebp+8] -> EBX).
// Three flag-array tests (bits 2/0xB/0 of +0xEC) decide whether the +0xCC
// sub-object block is queried (0x6383A0) and its +0x38C vector folded into
// the +0x860 smoothing state through 0x649140/0x649160, then the +0xD0
// chain's +8 object is asked for its anchor (0x67B9B0). The +0x12C/+0x128/
// +0x124 anchor index goes through 0x67E050, a +0xC4E byte is consumed
// (0x67BC10, 0x76A1C0), and the +0xCC vec3 is rebuilt when the +0x1D4 value
// exceeds +0xAC (0x832FB0, 0x430150, 0x410140, 0x40FA40, 0x67C0D0). The
// The [0xEB8F88] selector (9 cases, table 0x655E70) picks a step of 1 or 2.
// The +0x484 handle states 5/0x2C/0x3A/0x36/0x31 index a table at
// [[0xEAEE9C]+0x140] whose bytes are accumulated into [[0xEAEEA4]+0x28] with
// the +0x284 counter. The +0x860 NaN state, +0x878 values and the +0xEC flag
// bits drive 0x672750 / 0x67DF40 / 0x67B6F0 / 0x67C020 at the end.
// NOTE: the branch tree is transcribed by its gates; the exact selection
// order of the interleaved blocks is not established.
// @lift 00655750
// @this ebx
// @class clMakeCarBase
// @branches 74
// @indirect 3
void UpdateCarSlotBookkeeping(clMakeCarBase *self)
{
    uint32_t *flagArray = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t flagCount = self->m_flag_array_count;
    uint32_t chain = self->m_ptr_cc;
    if ((flagArray[2 / flagCount] & (1u << (2 % flagCount))) == 0
        && (flagArray[0xB / flagCount] & (1u << (0xB % flagCount))) == 0
        && (flagArray[0 / flagCount] & (1u << (0 % flagCount))) != 0) {
        if (chain != 0) {
            float out[0x10];
            sub_006383A0(out, *reinterpret_cast<uint32_t *>(chain) + 0x38C);
            if (*reinterpret_cast<uint8_t *>(&out[0x10]) != 0) {
                sub_00649140(reinterpret_cast<clMakeCarBase *>(reinterpret_cast<uint32_t>(self) + 0x860));
                if (sub_00649160(reinterpret_cast<clMakeCarBase *>(reinterpret_cast<uint32_t>(self) + 0x860))) {
                    uint32_t handle = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
                    handle = *reinterpret_cast<uint32_t *>(handle + 4);
                    if (handle != 0)
                        sub_0067B9B0(reinterpret_cast<uint32_t *>(handle + 8), 0);
                }
            }
        }
    }
    uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
    inner = *reinterpret_cast<uint32_t *>(inner + 4);
    uint32_t anchorIndex = *reinterpret_cast<uint32_t *>(inner + 0x12C) == 1
        ? *reinterpret_cast<uint32_t *>(inner + 0x128)
        : *reinterpret_cast<uint32_t *>(inner + 0x124);
    if (IsIdInRange36(anchorIndex)) {
        uint8_t pending = *reinterpret_cast<uint8_t *>(self->m_u16_C4E);
        *reinterpret_cast<uint8_t *>(&self->m_u16_C4E) = 0;
        if (pending != 0 && inner != 0)
            sub_0067BC10(*reinterpret_cast<uint32_t *>(inner + 8));
        sub_0076A1C0(self->m_count_38c, 0xA, reinterpret_cast<uint32_t>(self) + 0xB08,
                     reinterpret_cast<uint32_t>(self) + 0xB70);
    }
    if (chain != 0) {
        uint32_t next = *reinterpret_cast<uint32_t *>(chain + 0x1D4);
        if (next > self->m_lap_limit) {
            uint32_t manager = g_object_EAEE90;
            void **vtable = *reinterpret_cast<void ***>(manager);
            uint32_t object = reinterpret_cast<uint32_t (*)(void *, uint32_t)>(vtable[14])(
                reinterpret_cast<void *>(manager), next - 1);
            float vectorA[3];
            float vectorB[3];
            float vectorC[3];
            copy_vec3_from_nested(reinterpret_cast<void *>(*reinterpret_cast<uint32_t *>(self->m_ptr_cc)), vectorA);
            copy_vec3_from_nested(reinterpret_cast<void *>(*reinterpret_cast<uint32_t *>(object + 0xCC)), vectorC);
            sub_00410140(vectorA, vectorC, vectorB);
            sub_0040FA40(vectorB);
            uint32_t handle = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
            handle = *reinterpret_cast<uint32_t *>(handle + 4);
            if (handle != 0)
                sub_0067C0D0(handle, vectorB);
            self->m_lap_limit = next;
        } else if (next < self->m_lap_limit) {
            uint32_t value = sub_00832FB0(1);
            if (value == 0)
                sub_0076A1C0(self->m_count_38c, 6, reinterpret_cast<uint32_t>(self) + 0xB08,
                             reinterpret_cast<uint32_t>(self) + 0xB70);
            else
                sub_0076A1C0(self->m_count_38c, 7, reinterpret_cast<uint32_t>(self) + 0xB08,
                             reinterpret_cast<uint32_t>(self) + 0xB70);
        }
    }
    if (g_object_EC2A3C != 0) {
        if (sub_004952C0()) {
            uint32_t value = sub_004952E0(g_object_EC2A3C);
            if (value == self->m_index_320) {
                uint32_t table = *reinterpret_cast<uint32_t *>(g_object_EAEE9C + 0x140);
                *reinterpret_cast<uint32_t *>(g_object_EAEEA4 + 0x28) +=
                    *reinterpret_cast<uint8_t *>(table + 0x1A0C);
                *reinterpret_cast<uint32_t *>(g_object_EAEE5C + 0x284) += 1;
            }
        }
    }
    uint32_t global = reinterpret_cast<uint32_t>(g_carGlobal);
    if (global != 0 && *reinterpret_cast<uint32_t *>(global + 0x38) != 0) {
        uint32_t state = *reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(global + 0x38) + 0xC);
        uint32_t selector = g_u32_EB8F88;
        if (state == 7 || (state != 8 && selector <= 8)) {
            uint32_t step = 1;
            switch (selector) {
            case 0: case 1: case 3: case 5: case 7: case 8:
                step = 1;
                break;
            case 2:
                step = 2;
                break;
            case 4:
                step = 0;
                break;
            case 6:
                step = 1;
                break;
            default:
                break;
            }
            uint32_t holder = g_object_EAEE9C;
            uint32_t table = holder != 0 ? *reinterpret_cast<uint32_t *>(holder + 0x140) : 0;
            uint32_t counter = g_object_EAEEA4;
            if (self->m_handle_484 != 0) {
                uint32_t object = self->m_handle_484;
                uint32_t state24 = *reinterpret_cast<uint32_t *>(object + 0x24);
                if (state24 == 5) {
                    *reinterpret_cast<uint32_t *>(counter + 0x28) +=
                        *reinterpret_cast<uint8_t *>(table + 0x1A0C);
                    *reinterpret_cast<uint32_t *>(counter + 0x284) += 1;
                } else if (state24 == 0x2C) {
                    *reinterpret_cast<uint32_t *>(counter + 0x28) +=
                        *reinterpret_cast<uint8_t *>(table + 0x56C);
                    *reinterpret_cast<uint32_t *>(counter + 0x284) += 1;
                } else if (state24 == 0x3A) {
                    *reinterpret_cast<uint32_t *>(counter + 0x28) +=
                        *reinterpret_cast<uint8_t *>(table + 0x2AC);
                    *reinterpret_cast<uint32_t *>(counter + 0x284) += 1;
                } else if (state24 == 0x36) {
                    *reinterpret_cast<uint32_t *>(counter + 0x28) +=
                        *reinterpret_cast<uint8_t *>(table + 0x304);
                    *reinterpret_cast<uint32_t *>(counter + 0x284) += 1;
                } else if (state24 == 0x31) {
                    *reinterpret_cast<uint32_t *>(counter + 0x28) +=
                        *reinterpret_cast<uint8_t *>(table + 0x1904);
                    *reinterpret_cast<uint32_t *>(counter + 0x284) += 1;
                }
            }
            if (sub_00649140(reinterpret_cast<clMakeCarBase *>(reinterpret_cast<uint32_t>(self) + 0x860))
                && self->m_count_878 == step) {
                uint32_t value = *reinterpret_cast<uint32_t *>(g_object_EAEE9C);
                value = *reinterpret_cast<uint32_t *>(value + 0x140);
                *reinterpret_cast<uint32_t *>(g_object_EAEEA4) +=
                    *reinterpret_cast<uint8_t *>(value + 0x2354);
            }
            if (sub_00649140(reinterpret_cast<clMakeCarBase *>(reinterpret_cast<uint32_t>(self) + 0x860))
                && self->m_count_878 == 2) {
                uint32_t value = *reinterpret_cast<uint32_t *>(g_object_EAEE9C);
                value = *reinterpret_cast<uint32_t *>(value + 0x140);
                *reinterpret_cast<uint32_t *>(g_object_EAEEA4) +=
                    *reinterpret_cast<uint8_t *>(value + 0x23AC);
                *reinterpret_cast<uint32_t *>(g_object_EAEEA4 + 0x284) += 1;
            }
        }
    }
    if (sub_00672750()) {
        if (self->m_u32_C44 != 0) {
            // the state object's slot 27 was already dispatched elsewhere
        }
    }
    uint32_t pairHolder = self->m_ptr_d0;
    // The lift rebinds EBX to the +0xD0 chain here; +4 is that object's field
    // (same offset as clTaskBase::taskType), not the car's.
    uint32_t pair = *reinterpret_cast<uint32_t *>(pairHolder + 4);
    uint32_t pairIndex = pair != 0 ? *reinterpret_cast<uint32_t *>(pair + 8) : 0;
    uint32_t pairSelector = *reinterpret_cast<uint32_t *>(pairIndex + 0x12C) == 1
        ? *reinterpret_cast<uint32_t *>(pairIndex + 0x128)
        : *reinterpret_cast<uint32_t *>(pairIndex + 0x124);
    if (sub_0067DF40(pairSelector) != 4 && pair != 0)
        sub_0067B6F0(*reinterpret_cast<uint32_t *>(pair + 8));
    if (self->m_counter_b0 > 0 && self->m_count_878 != 2)
        sub_0067C020(pairIndex, 0);
    if (self->m_config_348 != 0)
        sub_0067C020(pairIndex, 0);
    sub_008C68A1(g_securityCookie_A57ABC ^ reinterpret_cast<uint32_t>(&self));
}
// 0x00654B4A - covered extent of the car update (catalog: mid-function label;
// EBX = car, inherited frame and live x87 stack, ret 8 with [ebp+0xC] delta).
// With +0x348 set, the +0xCC sub-object's +0x27C/+0x280/+0x284 vec3 is
// transformed (0x849C90) and dot-producted with the car's +0x5E8 basis; the
// result is clamped to +-1 and the signed angle scaled by the +0x730 ratio is
// traced (0x8388D0, file 0x9BE4A0, line 0xE12) and applied through
// ApplyIndexedValue(0x21, value). The +0x810 bit 0x100 block normalizes the
// same vector and accumulates it into [+0xBE8] through 0x433D40/0x433D20 and
// 0x40F960. Afterwards the car vtable slot 30 gates a long block that
// maintains +0x8C8 from [+0x294] and the two +0xFC/+0x100 handle slots
// (0x4C1920, 0x4C1B30, 0x41D9C0), and the +0x9E4 bits select the +0x828
// flag / +0x830 mode written through the +0xD0 chain object.
// NOTE: inherited frame; x87 operand order not established.
// @lift 00654B4A
// @this ebx
// @class clMakeCarBase
// @extra 0xAC4 0x8C8 0xAF0 0xAF4 0xAF8 (x87-only fields)
// @branches 44
// @indirect 4
void UpdateCarContactState(clMakeCarBase *self, float delta)
{
    float angle = 0.0f;
    uint32_t context = g_object_EAEEA8;
    (void)context;
    if (self->m_config_348 != 0) {
        uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
        uint32_t inner = *reinterpret_cast<uint32_t *>(object);
        float vectorA[3] = {
            *reinterpret_cast<float *>(inner + 0x27C),
            *reinterpret_cast<float *>(inner + 0x280),
            *reinterpret_cast<float *>(inner + 0x284),
        };
        float basis[3];
        float cross[3];
        sub_00849C90(basis, vectorA);
        sub_00412300(basis, vectorA, cross);
        float dot = vectorA[1] * basis[1] + vectorA[0] * basis[0] + vectorA[2] * basis[2];
        angle = dot < 0.0f ? -dot : dot;
        float ratio = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAC4)
            / (*reinterpret_cast<float *>(inner + 0x730) - static_cast<float>(g_double_A177E0));
        if (ratio == ratio) {
            float clamped = ratio > 1.0f ? 1.0f : ratio;
            angle *= clamped;
        }
        sub_008388D0(g_str_9BE4A0, &angle, 0xE12, angle);
        self->ApplyIndexedValue(0x21, angle);
        sub_0065F250(self);
    }
    if ((self->m_u32_810 & 0x100) == 0) {
        uint32_t object = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
        uint32_t inner = *reinterpret_cast<uint32_t *>(object);
        float vectorA[3] = {
            *reinterpret_cast<float *>(inner + 0x27C),
            *reinterpret_cast<float *>(inner + 0x280),
            *reinterpret_cast<float *>(inner + 0x284),
        };
        float basis[3];
        sub_00433D40(reinterpret_cast<uint32_t>(basis), reinterpret_cast<uint32_t>(vectorA), vectorA);
        float value = basis[0] * vectorA[0] + vectorA[0] * basis[1] + vectorA[1] * basis[2];
        sub_00433D20(value);
        sub_0040F960(basis, reinterpret_cast<const void *>(self + 0x5E8));
        *reinterpret_cast<float *>(self->m_ptr_be8) += basis[0];
        *reinterpret_cast<float *>(self->m_ptr_be8 + 4) += basis[1];
        *reinterpret_cast<float *>(self->m_ptr_be8 + 8) += basis[2];
    }
    void **vtable = *reinterpret_cast<void ***>(self);
    if (reinterpret_cast<bool (*)(clMakeCarBase *)>(vtable[30])(self)) {
        uint32_t inner = self->m_ptr_cc;
        inner = *reinterpret_cast<uint32_t *>(inner);
        float matrixA[0x10];
        float matrixB[0x10];
        sub_00849C90(matrixA, reinterpret_cast<const float *>(reinterpret_cast<uint32_t>(self) + 0x5E8));
        sub_00849C90(matrixB, reinterpret_cast<const float *>(inner + 0x27C));
        float dot = matrixA[1] * matrixB[1] + matrixA[0] * matrixB[0] + matrixA[2] * matrixB[2];
        if (!(dot != dot) && dot <= *reinterpret_cast<float *>(0x00946774)) {
            float dot2 = matrixA[1] * matrixB[1] + matrixA[0] * matrixB[0] + matrixA[2] * matrixB[2];
            angle = -dot2;
        }
        float value8C8 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x8C8);
        float blend = value8C8 * angle + static_cast<float>(g_double_A17AE8);
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x8C8) =
            blend < g_float_992374 ? blend : g_float_992374;
        sub_004C1920(reinterpret_cast<uint32_t>(self) + 0x104, matrixA);
        uint32_t object = self->m_audio_handle;
        clVfx_is_alive(object);
        if (object != 0) {
            // handle release path (mirrors the +0x100 block below)
        }
    } else {
        float value8C8 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x8C8);
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x8C8) = value8C8 + delta;
    }
    if (self->m_ptr_cc != 0) {
        if (self->m_counter_fc != 0) {
            sub_00658EB0(self);
            uint32_t block = reinterpret_cast<uint32_t>(&angle);
            sub_004188E0(reinterpret_cast<float *>(block), 0, &angle);
            sub_004C1920(reinterpret_cast<uint32_t>(&angle), &angle);
            sub_0041D9C0(&angle);
            uint32_t handle = self->m_counter_fc;
            clVfx_is_alive(handle);
            if (handle != 0) {
                // release the block through its own table (same shape as +0x100)
            }
        }
        if (self->m_counter_100 != 0) {
            sub_00658EB0(self);
            uint32_t block = reinterpret_cast<uint32_t>(&angle);
            sub_004188E0(reinterpret_cast<float *>(block), 0, &angle);
            sub_004C1920(reinterpret_cast<uint32_t>(&angle), &angle);
            sub_0041D9C0(&angle);
            uint32_t handle = self->m_counter_100;
            clVfx_is_alive(handle);
            if (handle != 0) {
                // release the block through its own table
            }
        }
    }
    if (!(*reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF0) !=
          *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF0))) {
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF0) -= delta;
    } else {
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF0) = delta;
    }
    float valueAF4 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF4);
    if (valueAF4 == valueAF4 && self->m_counter_34c != 0)
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF4) = valueAF4 - delta;
    float valueAF8 = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF8);
    if (valueAF8 > g_double_A176A0)
        *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAF8) =
            valueAF8 - valueAF8 * valueAF8;
    self->m_u32_C1C += 1;
    self->m_counter_34c += 1;
    uint32_t one = 1;
    if (self->m_audio_handle != 0) {
        uint32_t handle = self->m_audio_handle;
        uint32_t value = *reinterpret_cast<uint32_t *>(handle + 0x18);
        if (((value >> 1) & 1) != 0) {
            void **handleVtable = *reinterpret_cast<void ***>(handle);
            reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(handleVtable[3])(handle, self);
            if (self->m_audio_handle != 0) {
                handle = self->m_audio_handle;
                if (handle != 0) {
                    void **vtable2 = *reinterpret_cast<void ***>(handle);
                    reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable2[0])(handle, one);
                }
            }
            self->m_audio_handle = 0;
        }
    }
    uint32_t object = self->m_effect_handle;
    sub_00642B30(object, self);
    if (object != 0) {
        uint32_t inner = *reinterpret_cast<uint32_t *>(object);
        if (((*reinterpret_cast<uint32_t *>(inner + 0x18) >> 1) & 1) != 0) {
            void **vtable2 = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(uint32_t, clMakeCarBase *)>(vtable2[3])(inner, self);
            if (*reinterpret_cast<uint32_t *>(&object) != 0) {
                sub_00642870(0);
            }
        }
    }
    uint32_t flags = self->m_u32_810;
    uint32_t state = self->m_counter_9e4;
    uint32_t object2;
    if ((flags & 0x800) != 0 || (state & 0x1000) != 0 || (flags & 0x600) != 0) {
        object2 = self->m_ptr_d0;
        if (object2 != 0) {
            object2 = *reinterpret_cast<uint32_t *>(object2 + 4);
            object2 = object2 != 0 ? *reinterpret_cast<uint32_t *>(object2 + 0xC) : 0;
        } else {
            object2 = 0;
        }
        if (object2 != 0)
            *reinterpret_cast<uint32_t *>(object2 + 0x828) &= 0xFFFFFFFE;
        sub_0065527B();
        return;
    }
    uint32_t modeValue = 0;
    if ((state & 0xC1) != 0)
        modeValue = 0;
    else if ((state & 0x400) != 0)
        modeValue = 3;
    else if ((state & 0x100) != 0)
        modeValue = 1;
    else if ((state & 0x200) != 0)
        modeValue = 2;
    else if ((state & 0x10000) != 0) {
        object2 = self->m_ptr_d0;
        object2 = object2 != 0 ? *reinterpret_cast<uint32_t *>(object2 + 4) : 0;
        object2 = object2 != 0 ? *reinterpret_cast<uint32_t *>(object2 + 0xC) : 0;
        if (object2 != 0) {
            *reinterpret_cast<uint32_t *>(object2 + 0x828) |= one;
            *reinterpret_cast<uint32_t *>(object2 + 0x830) = modeValue;
        }
        sub_0065527B();
        return;
    }
    object2 = self->m_ptr_d0;
    object2 = object2 != 0 ? *reinterpret_cast<uint32_t *>(object2 + 4) : 0;
    object2 = object2 != 0 ? *reinterpret_cast<uint32_t *>(object2 + 0xC) : 0;
    if (object2 != 0) {
        *reinterpret_cast<uint32_t *>(object2 + 0x828) |= one;
        *reinterpret_cast<uint32_t *>(object2 + 0x830) = modeValue;
    }
    sub_0065527B();
}
// 0x00658290 - main effect/anchor update of the car (this in EDI, no stack
// arguments; SEH-cookied with cookie 0xA57ABC ^ esp). It resolves the +0xE8
// block into a cast object (0x6441D0, 0x8F1CD2, slot 3), compares the two
// +0x39C ids and the state modes (0x6581F0 twice), and when the +0xCC object
// is present it builds the direction/normal from its +0x27C block and the
// car's +0x5E8 basis (0x40F960/0x40FA40/0x410140/0x412300/0x838050/
// 0x837CA0), then accumulates the result into the +0xBE8 vector.
// The +0xAF0 timer block posts through 0x76A420 and 0x833030 and rebuilds the
  // +0x81C/+0x820/+0x824 vector; the flag-array bits 2%/0xB% then gate the
// 0x9BE6BC selector path and the +0x8C8 / +0x480 handle release
// (0x41D9C0, 0x837BC0, 0x8379F0, 0x48A7D0, 0x494D50, 0x6429B0, 0x671EF0,
// 0x64B370, 0x6A9DA0, 0x6CECD0).
// NOTE: the x87 chains and overlapping stack slots are not fully established;
// the phases, calls, stores and gates are transcribed.
// @lift 00658290
// @this edi
// @class clMakeCarBase
// @extra 0x104 0x144 0x38C 0xAF0 0xAF8 0xC40 (lea-only matrix bases and x87-only fields)
// @branches 65
// @indirect 8
void UpdateCarEffectSystem(clMakeCarBase *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self) & 0xFFFFFFF8u;
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    if (self->m_ptr_e8 == 0) {
        sub_008C68A1(cookie ^ frame);
        return;
    }
    float block[0x10];
    sub_006441D0(block, self->m_ptr_e8 + 0x88);
    void *cast = sub_008F1CD2(*reinterpret_cast<uint32_t *>(&block[0]), 0,
                              &g_rtti_AA1FA4, &g_rtti_AA1FC8, 0);
    uint32_t object = reinterpret_cast<uint32_t>(cast);
    void **objectVtable = *reinterpret_cast<void ***>(object);
    object = reinterpret_cast<uint32_t (*)(uint32_t)>(objectVtable[3])(object);
    if ((self->m_u32_810 & 0x100) != 0 && object != 0
        && self->m_v39C == *reinterpret_cast<uint32_t *>(object + 0x39C)) {
        sub_008C68A1(cookie ^ frame);
        return;
    }
    uint32_t mode = static_cast<uint32_t>(self->GetStateFromFloats());
    uint32_t otherMode = 0;
    if (object != 0)
        otherMode = static_cast<uint32_t>(reinterpret_cast<clMakeCarBase *>(object)->GetStateFromFloats());
    float check = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(self) + 0xC00);
    bool special = object != 0
        && *reinterpret_cast<uint32_t *>(object + 0x39C) == self->m_v39C
        && check == check;
    if (mode > otherMode || special)
        goto afterDirection;
    if (self->m_ptr_cc != 0) {
        if (mode < otherMode) {
            float vectorA[3];
            float vectorB[3];
            float vectorC[3];
            float value = 0.0f;
            sub_0040F960(vectorA, &value);
            sub_0040F960(vectorB, self);
            sub_0040FA40(vectorB);
            uint32_t source = self->m_ptr_3A4;
            float vectorD[3] = {
                *reinterpret_cast<float *>(source + 8),
                0.0f,
                *reinterpret_cast<float *>(source + 0x10),
            };
            sub_0040FA40(vectorD);
            float dot = vectorD[0] * vectorB[0] + vectorD[1] * vectorB[1] + vectorD[2] * vectorB[2];
            sub_0040F960(vectorC, &dot);
            vectorC[0] = vectorC[0] - vectorB[0];
            vectorC[1] = vectorC[1] - vectorB[1];
            vectorC[2] = vectorC[2] - vectorB[2];
            sub_0040FA40(vectorC);
            sub_00410140(vectorA, vectorC, vectorB);
            sub_0040F960(vectorD, vectorC);
            uint32_t rotation = sub_00838050(dot);
            sub_00837CA0(rotation, vectorD, vectorA);
            sub_0040F960(vectorA, &g_float_992688);
        } else if (mode == otherMode) {
            void **vtable = *reinterpret_cast<void ***>(self);
            if (reinterpret_cast<bool (*)(clMakeCarBase *)>(vtable[30])(self)) {
                void **otherVtable = *reinterpret_cast<void ***>(self);
                bool otherResult = reinterpret_cast<bool (*)(clMakeCarBase *)>(otherVtable[30])(self);
                uint32_t selector = (otherResult ? 1u : 0u) + (vtable[30] ? 2u : 0u);
                float value = *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(g_carTableBase) + g_table_9BE6BC[selector] * 4 + 0x4E0);
                (void)value;
            }
        }
    }
afterDirection:
    {
        self->m_condition_handle = self->m_condition_handle;
        if (self->m_counter_48c == 0x12)
            self->m_v81C = self->m_v81C;
        float out[0x10];
        float length = sub_0040FA00();
        (void)length;
        sub_00412300(out, out, out);
        sub_005E3EB0(self->m_ptr_cc + 0x5E8, out);
        sub_008388D0(g_str_9BE4A0, out, 0x18A1, out[0]);
        self->ApplyIndexedValue(0x21, out[0]);
        sub_00873BF0(out, out, out);
        sub_00874130(out, out, out);
        if (!sub_0061A680(self))
            self->m_v81C = 0;
        self->m_v820 = self->m_v81C;
        self->m_v824 = self->m_v81C;
        self->m_f32_AF0 = static_cast<float>(g_double_A17A68);
        self->m_f32_AF8 = self->m_f32_AF8;
        sub_0065F250(self);
    }
    {
        float vector[3] = {
            *reinterpret_cast<float *>(self->m_ptr_cc + 0x760),
            *reinterpret_cast<float *>(self->m_ptr_cc + 0x764),
            *reinterpret_cast<float *>(self->m_ptr_cc + 0x768),
        };
        sub_0040FA40(vector);
        *reinterpret_cast<float *>(self->m_ptr_be8) += vector[0];
        *reinterpret_cast<float *>(self->m_ptr_be8 + 4) += vector[1];
        *reinterpret_cast<float *>(self->m_ptr_be8 + 8) += vector[2];
    }
    if (self->m_f32_AF0 == 0.0f) {
        uint32_t global = g_object_EC2A3C;
        if (global != 0) {
            sub_00494D50(global, self);
        }
        if (self->m_counter_9e4 == 0) {
            uint32_t modeObject = self->m_ptr_d0;
            if (modeObject == 0
                || *reinterpret_cast<uint32_t *>(modeObject + 0x9E4) == 0)
                sub_006429B0(self, self->m_ptr_d0);
        }
    }
    if ((self->m_u32_810 & 0x600) != 0 && (self->m_u32_810 & 0x600) != 0
        && g_float_EAEDF0 == g_float_EAEDF0) {
        sub_0076A420(reinterpret_cast<uint32_t>(self) + 0xB08, 0x1D, 4);
        g_float_EAEDF0 = g_float_992374;
    }
    sub_0065F250(self);
    sub_0041D9C0(&self->m_matrix_144);
    sub_00837BC0(block, reinterpret_cast<void *>(self), reinterpret_cast<void *>(self->m_matrix_104));
    sub_008379F0(block, block);
    sub_008386E0(g_str_9BE4A0, block, 0x187C);
    sub_00833030(g_float_A17BB0);
    *reinterpret_cast<float *>(reinterpret_cast<uint32_t>(self) + 0xAF0) = static_cast<float>(g_double_A17A68);
    if ((self->m_u32_810 & 0x80) != 0) {
        uint32_t chain = self->m_ptr_d0;
        uint32_t holder = 0;
        if (chain != 0 && self->m_u32_C3C == 5) {
            sub_0065E8F0(self, 1);
            holder = *reinterpret_cast<uint32_t *>(chain + 4);
            holder = *reinterpret_cast<uint32_t *>(holder + 0xC);
            uint32_t index = *reinterpret_cast<uint32_t *>(holder + 0x8A4);
            uint32_t entry = *reinterpret_cast<uint32_t *>(holder + index * 4 + 0x894);
            entry = *reinterpret_cast<uint32_t *>(entry + 0x108);
            entry = *reinterpret_cast<uint32_t *>(entry);
            if (entry != 0) {
                void **entryVtable = *reinterpret_cast<void ***>(entry);
                holder = reinterpret_cast<uint32_t (*)(uint32_t, uint32_t)>(entryVtable[28])(entry, reinterpret_cast<uint32_t>(self));
            } else {
                holder = 0;
            }
        }
        uint32_t frame8 = self->m_ptr_f8;
        if (g_object_EAEE68 != 0 && !sub_00690760(*reinterpret_cast<uint32_t *>(g_object_EAEE68))) {
            uint32_t block2 = *reinterpret_cast<uint32_t *>(frame8);
            uint32_t owner = *reinterpret_cast<uint32_t *>(block2);
            sub_006696F0(reinterpret_cast<void *>(static_cast<uintptr_t>(block2)), reinterpret_cast<void *>(holder), self->m_count_38c, 1, *reinterpret_cast<uint8_t *>(owner + 0x348));
        }
    }
    {
        uint32_t count = self->m_flag_array_count;
        uint32_t *array = reinterpret_cast<uint32_t *>(self->m_flag_array);
        bool bit = ((array[2 / count] & (1u << (2 % count))) == 0)
            && ((array[0xB / count] & (1u << (0xB % count))) == 0);
        if (bit) {
            sub_00690940(0x27, self->m_ptr_e8 + 0x88, 0);
            self->m_counter_100 = 0;
            sub_0041D9C0(&self->m_matrix_144);
            sub_00837BC0(block, reinterpret_cast<void *>(self), reinterpret_cast<void *>(self->m_matrix_104));
            sub_008379F0(block, block);
        }
    }
    {
        uint32_t global = g_object_EAEEA8;
        uint32_t table = reinterpret_cast<uint32_t>(g_carTableBase);
        float value = *reinterpret_cast<float *>(table + 0x1DC);
        (void)value;
        uint32_t object2 = reinterpret_cast<uint32_t>(g_carGlobal);
        if (object2 != 0 && *reinterpret_cast<uint32_t *>(object2 + 0x38) != 0
            && sub_0048A7D0(&g_u32_EB8F88) != 0) {
            uint32_t manager = g_object_EAEE90;
            void **vtable = *reinterpret_cast<void ***>(manager);
            if (reinterpret_cast<uint32_t (*)(void *, uint32_t)>(vtable[15])(
                    reinterpret_cast<void *>(manager), self->m_count_38c) != global) {
                if (self->m_counter_9e4 != 0
                    && (self->m_counter_9e4 & 0x200) != 0)
                    sub_00671EF0(self, 0xA);
            }
        }
        uint32_t target = self->m_ptr_cc;
        if (target != 0) {
            sub_0064B370(target + 0x75C, &block[0]);
            void **carVtable = *reinterpret_cast<void ***>(self);
            self->field_804 = self->m_v39C;
            reinterpret_cast<void (*)(clMakeCarBase *, uint32_t, uint32_t)>(carVtable[66])(
                self, 1, 0);
        }
        if (g_object_EC2A3C != 0)
            sub_00494130(g_object_EC2A3C, self);
        if (self->m_f32_AF8 == self->m_f32_AF8) {
            if (g_carGlobal != nullptr)
                sub_006A9DA0(self, block);
            self->m_f32_AF8 = g_float_992374;
        }
        if (self->m_config_348 != 0) {
            sub_006CECD0(self->m_ptr_c40, 0xA);
            for (uint32_t slot = 0; slot < 0xA; slot++) {
                if (*reinterpret_cast<uint32_t *>(g_object_EAEE5C + 0x2F0 + slot * 0x10) == 0xA
                    && *reinterpret_cast<uint32_t *>(g_object_EAEE5C + 0x2F4 + slot * 0x10) == self->m_count_38c) {
                    uint32_t *entry = reinterpret_cast<uint32_t *>(g_object_EAEE5C + 0x2FC + slot * 0x10);
                    if (static_cast<int32_t>(*entry) < 0xFF)
                        *entry += 1;
                }
            }
        }
        if ((self->m_u32_810 & 0x600) != 0 && (self->m_u32_810 & 0x600) != 0
            && g_float_EAEDF0 == g_float_EAEDF0) {
            sub_0076A420(reinterpret_cast<uint32_t>(self) + 0xB08, 0x1D, 4);
            g_float_EAEDF0 = g_float_992374;
        }
        (void)g_float_948D5C;
        (void)g_float_992690;
        (void)g_float_996E7C;
        (void)g_float_99A784;
        (void)g_float_A187D0;
        (void)g_float_A187D4;
        (void)g_double_A187D8;
        (void)g_object_EAEEB8;
        (void)g_float_946780;
        (void)g_float_94677C;
        (void)g_double_A176A0;
        (void)g_double_A177D8;
        (void)object2;
        (void)global;
    }
    sub_008C68A1(cookie ^ frame);
}
}
