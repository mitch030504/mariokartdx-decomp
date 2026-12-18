// ---------------------------------------------------------------------------
// clPlayerCar.cpp - clPlayerCar (RTTI clPlayerCar, vtable 0x009BE6DC,
// 77 slots, base clMakeCarBase) - cont-kart5 continuation.
// Target: MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// Each function carries its guest VA, the register holding the guest object
// and the measured branch/indirect counts (tools/selfcheck_kart.py checks
// them against lift/<VA>.c).
// ---------------------------------------------------------------------------
#include "mkdx/race/clPlayerCar.h"
#include <cstring>
namespace mkdx {
// Out-of-slice guest callee (named in tools/externals-fragment.tsv).
void clDrawKartObj__member_00686BC0(void *self, void *arg); // 0x00686BC0
// 0x00660380 - returns this + 0xCD4 (the three-float block at +0xCD4).
// lea-only: no field is read or written, so the offset is documented here
// rather than named through a member.
// @lift 00660380
// @this ecx
// @class clPlayerCar
// @branches 0
// @indirect 0
void *clPlayerCar::GetVec3CD4()
{
    return reinterpret_cast<char *>(this) + 0xCD4;
}
// 0x00662FF0 - stores the byte argument at +0xD6C (ret 4).
// @lift 00662FF0
// @this ecx
// @class clPlayerCar
// @branches 0
// @indirect 0
void clPlayerCar::SetByteD6C(uint8_t value)
{
    m_b0D6C = value;
}
// 0x00660370 - returns the float at +0xCD0 (x87 load, returned in st0).
// @lift 00660370
// @this ecx
// @class clPlayerCar
// @extra 0xCD0 (x87 rdf32 load: the checker only measures integer rd/wr)
// @branches 0
// @indirect 0
float clPlayerCar::GetFloatCD0()
{
    return m_f0CD0;
}
// 0x00666AB0 - when the +0xD0 pointer exists and +0xC3C is 5, calls vtable
// slot 4 (+0x10) of the pointed object with argument 0.
// @lift 00666AB0
// @this ecx
// @class clPlayerCar
// @branches 2
// @indirect 1
void clPlayerCar::UpdateD0Object()
{
    clVtblObject *object = reinterpret_cast<clVtblObject *>(m_ptr_d0);
    if (!object)
        return;
    if (m_u32_C3C != 5)
        return;
    object->Slot4(0);
}
// 0x00649140 - NaN test of the float at +0x08 (x87 fucompp against 0.0,
// parity flag). The guest passes the object in EAX.
// @lift 00649140
// @this eax
// @class clPlayerCar
// @extra 0x8 (x87 rdf32 load: the checker only measures integer rd/wr)
// @branches 1
// @indirect 0
bool clPlayerCar::Field8IsNaN()
{
    float value = *reinterpret_cast<float *>(&taskState);
    return value != value;
}
// 0x006CF450 - false when +0xC4 is -1; otherwise true when the float at
// +0xB0 is not greater than 0.0 (x87 fcomp + parity test; unordered counts
// as true). The guest passes the object in EAX.
// @lift 006CF450
// @this eax
// @class clPlayerCar
// @extra 0xB0 (x87 fcomp load: the checker only measures integer rd/wr)
// @branches 2
// @indirect 0
bool clPlayerCar::CheckB0C4()
{
    if (m_value_c4 == 0xFFFFFFFF)
        return false;
    return !(m_counter_b0 > 0.0f);
}
// 0x0065FC30 - releases the +0x848 audio handle through vtable slot 4, then
// the +0x85C effect handle through slot 4 (tail jump). Guest object in ESI.
// @lift 0065FC30
// @this esi
// @class clPlayerCar
// @extra 0x848 0x85C (read through the CPU-state register, no _r_esi in the lift)
// @branches 2
// @indirect 1
void clPlayerCar::ReleaseAudioSlot4()
{
    if (m_audio_handle) {
        clVtblObject *audio = reinterpret_cast<clVtblObject *>(m_audio_handle);
        audio->Slot4(0);
    }
    if (m_effect_handle) {
        clVtblObject *effect = reinterpret_cast<clVtblObject *>(m_effect_handle);
        effect->Slot4(0);
    }
}
// 0x0065FC60 - same as 0x0065FC30 but through vtable slot 5 (+0x14).
// @lift 0065FC60
// @this esi
// @class clPlayerCar
// @extra 0x848 0x85C (read through the CPU-state register, no _r_esi in the lift)
// @branches 2
// @indirect 1
void clPlayerCar::ReleaseAudioSlot5()
{
    if (m_audio_handle) {
        clVtblObject *audio = reinterpret_cast<clVtblObject *>(m_audio_handle);
        audio->Slot5();
    }
    if (m_effect_handle) {
        clVtblObject *effect = reinterpret_cast<clVtblObject *>(m_effect_handle);
        effect->Slot5();
    }
}
// 0x0041F220 - returns |value| (x87 fabs of the stack argument).
// @lift 0041F220
// @branches 0
// @indirect 0
float AbsFloat(float value)
{
    return __builtin_fabsf(value);
}
// 0x006611D0 - conditional release (ret 4): returns early when the global at
// 0x00EAEEB4 exists and its +0x20/+0x24 words are both 2; otherwise, when
// +0x348 is set, clears byte +0x164 of the object at 0x00EC2A08.
// @lift 006611D0
// @this ecx
// @class clPlayerCar
// @branches 4
// @indirect 0
void clPlayerCar::ReleaseConditional(uint32_t unused)
{
    (void)unused;
    void *state = g_object_EAEEB4;
    if (state && *reinterpret_cast<uint32_t *>(static_cast<char *>(state) + 0x20) == 2
        && *reinterpret_cast<uint32_t *>(static_cast<char *>(state) + 0x24) == 2)
        return;
    if (m_config_348) {
        uint8_t *obj = static_cast<uint8_t *>(g_object_EC2A08);
        obj[0x164] = 0;
    }
}
// 0x00660FD0 - deleting destructor (ret 4, vtable slot 0): runs the
// destructor body 0x00661000, then, when the flag byte is set, decrements the
// live-block counter and frees this through [0x00943480].
// @lift 00660FD0
// @this ecx
// @class clPlayerCar
// @branches 1
// @indirect 1
clPlayerCar *clPlayerCar::Destroy(bool deleteThis)
{
    this->~clPlayerCar();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        reinterpret_cast<void (*)(void *)>(g_operatorDelete)(this);
    }
    return this;
}
// 0x0076B810 - zeroes the dword block +0x2C..+0x4C and +0xB4, then stores
// 0x1E0028 at [0x00EC2A08]+0x138, a zero word at +0x136 and a zero byte at
// +0x13C. The guest passes the object in EAX.
// @lift 0076B810
// @this eax
// @class clMakeCarBase
// @delegated 0x136 0x138 0x13C (second-level: fields of the object at [0xEC2A08])
// @branches 0
// @indirect 0
void clPlayerCar::ResetBlock2C()
{
    field_2C = 0;
    field_30 = 0;
    field_34 = 0;
    *reinterpret_cast<uint32_t *>(&field_38) = 0;
    field_3C = 0;
    field_40 = 0;
    m_pos_x = 0.0f;
    m_pos_y = 0.0f;
    m_quat_x = 0.0f;
    m_dwords_0B4[0] = 0;
    uint8_t *obj = static_cast<uint8_t *>(g_object_EC2A08);
    *reinterpret_cast<uint32_t *>(obj + 0x138) = 0x1E0028;
    *reinterpret_cast<uint16_t *>(obj + 0x136) = 0;
    obj[0x13C] = 0;
}
// 0x0076B860 - zeroes the dword block +0x50..+0x70 and +0xAC, then stores the
// same +0x138/+0x136/+0x13C values on [0x00EC2A08]. Guest object in EAX.
// @lift 0076B860
// @this eax
// @class clMakeCarBase
// @delegated 0x60 0x64 0x68 0x6C 0x70 (elements 1..5 of m_floats_05C) 0x136 0x138 0x13C (second-level: fields of [0xEC2A08])
// @branches 0
// @indirect 0
void clPlayerCar::ResetBlock50()
{
    m_quat_y = 0.0f;
    m_quat_z = 0.0f;
    m_quat_w = 0.0f;
    for (int i = 0; i < 6; ++i)
        m_floats_05C[i] = 0.0f;
    m_lap_limit = 0;
    uint8_t *obj = static_cast<uint8_t *>(g_object_EC2A08);
    *reinterpret_cast<uint32_t *>(obj + 0x138) = 0x1E0028;
    *reinterpret_cast<uint16_t *>(obj + 0x136) = 0;
    obj[0x13C] = 0;
}
// 0x0076B8B0 - zeroes the dword block +0x74..+0x94 and +0xB0, then stores the
// same +0x138/+0x136/+0x13C values on [0x00EC2A08]. Guest object in EAX.
// @lift 0076B8B0
// @this eax
// @class clMakeCarBase
// @extra 0x5C (array base of the zeroed elements)
// @delegated 0x74 0x78 0x7C 0x80 0x84 0x88 0x8C 0x90 (elements 6..13 of m_floats_05C) 0x136 0x138 0x13C (second-level: fields of [0xEC2A08])
// @branches 0
// @indirect 0
void clPlayerCar::ResetBlock74()
{
    for (int i = 6; i < 14; ++i)
        m_floats_05C[i] = 0.0f;
    m_scale = 0.0f;
    m_counter_b0 = 0;
    uint8_t *obj = static_cast<uint8_t *>(g_object_EC2A08);
    *reinterpret_cast<uint32_t *>(obj + 0x138) = 0x1E0028;
    *reinterpret_cast<uint16_t *>(obj + 0x136) = 0;
    obj[0x13C] = 0;
}
// 0x00660330 - name buffer (vtable slot 6): when the length at +0xCA8 is 0,
// assigns the literal at 0x009BE668; returns the heap buffer when the
// capacity at +0xCAC is >= 0x10, else the inline buffer at +0xC98.
// @lift 00660330
// @this edi   (edi = ecx at entry)
// @class clPlayerCar
// @extra 0xC98 (lea only: address of the inline name buffer)
// @branches 2
// @indirect 0
char *clPlayerCar::GetNameBuffer()
{
    if (m_nBufferLength0CA8 == 0)
        reinterpret_cast<xelib::TaskName *>(&m_pBuffer0C98)->assign(g_str_9BE668);
    if (m_nBufferCapacity0CAC >= 0x10)
        return reinterpret_cast<char *>(m_pBuffer0C98);
    return reinterpret_cast<char *>(&m_pBuffer0C98);
}
// 0x00662E00 - stores value/1 at +0xD28/+0xD2C for the given index (8-byte
// slots) and, when index >= +0xD60, records it and calls vtable slot 0x47
// (+0x11C) with (value, floatArg) (ret 0xC).
// @lift 00662E00
// @this ecx
// @class clPlayerCar
// @extra 0xD28 0xD2C (indexed stores: the checker's field pattern needs a constant offset after the register)
// @branches 1
// @indirect 1
void clPlayerCar::SetSlotEntry(uint32_t value, uint32_t index, float floatArg)
{
    (&m_n0D28)[index * 2] = value;
    *reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(&m_b0D2C) + index * 8) = 1;
    if (m_n0D60 > index)
        return;
    m_n0D60 = index;
    void **vtable = *reinterpret_cast<void ***>(this);
    void (*fn)(void *, uint32_t, float) =
        reinterpret_cast<void (*)(void *, uint32_t, float)>(vtable[0x47]);
    fn(this, value, floatArg);
}
// 0x0060AD50 - clamps index to [1, +0x18C], reads the byte at
// +0x188[index*4-3] and returns &records[clamped-1] (20-byte stride); index
// arrives in EAX, the table in EDX.
// @lift 0060AD50
// @this edx
// @class CarRecordTable
// @branches 4
// @indirect 0
void *FindCarRecord(CarRecordTable *table, uint32_t index)
{
    if (static_cast<int32_t>(index) < 1)
        index = 1;
    else if (static_cast<int32_t>(index) > static_cast<int32_t>(table->m_max_18C))
        index = table->m_max_18C;
    uint8_t value = table->m_flags[index * 4 - 3];
    if (static_cast<int32_t>(value) < 1)
        return reinterpret_cast<char *>(table->m_records) + (1 * 5) * 4 - 0x14;
    if (static_cast<int32_t>(value) > static_cast<int32_t>(table->m_count_184))
        value = static_cast<uint8_t>(table->m_count_184);
    return reinterpret_cast<char *>(table->m_records) + value * 20 - 0x14;
}
// 0x00677210 - walks the list at owner+4: for each node, when node+8 leads to
// an object whose +0x108->[0] exists, calls its vtable slot 0xD4 (+0x35) with
// the argument; then recurses into the next node through 0x00686BC0.
// @lift 00677210
// @this eax
// @class CarListNodeOwner
// @delegated 0x108 (second-level: field of the object at node+8)
// @branches 5
// @indirect 1
void DispatchListNodes(CarListNodeOwner *owner, void *arg)
{
    CarListNode *node = static_cast<CarListNode *>(owner->m_listHead);
    if (!node)
        return;
    void *object = node->m_object;
    if (object) {
        void *field = *reinterpret_cast<void **>(static_cast<char *>(object) + 0x108);
        if (field) {
            void *inner = *reinterpret_cast<void **>(field);
            if (inner) {
                void **vtable = *reinterpret_cast<void ***>(inner);
                void (*fn)(void *, void *) =
                    reinterpret_cast<void (*)(void *, void *)>(vtable[0x35]);
                fn(inner, arg);
            }
        }
    }
    node = node->m_next;
    if (!node)
        return;
    clDrawKartObj__member_00686BC0(node, arg);
}
// 0x006668D0 - item-slot use gate: returns when +0xC20/+0xC21 are set, when
// 0x00405AF0(this+0x20) is false, when [0x00EAF4C8] has bit 3, or when the
// (5 % [this+0xF0]) bit of the +0xEC mask is set; otherwise runs
// 0x0040F4E0(0x80), 0x006580F0 and ReleaseAudioSlot4.
// @lift 006668D0
// @this esi   (esi = ecx at entry)
// @class clPlayerCar
// @branches 5
// @indirect 0
void clPlayerCar::TryUseItemSlot()
{
    if (unk_c20 & 0xFF)
        return;
    if (m_b_c21)
        return;
    if (!handle_bitmap_test_00405AF0(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x20)))
        return;
    if (g_flags_EAF4C8 & 8)
        return;
    uint32_t quotient = 5 / m_flag_array_count;
    uint32_t remainder = 5 % m_flag_array_count;
    uint32_t bit = 1u << remainder;
    uint32_t *mask = reinterpret_cast<uint32_t *>(m_flag_array);
    if (mask[quotient] & bit)
        return;
    render_set_effect_flags(0x80);
    helper_clPlayerCar_006580F0();
    ReleaseAudioSlot4();
}
// 0x00662E40 - clears slot index (8-byte slots at +0xD28/+0xD2C); when it is
// the current +0xD60 slot, scans down to the previous non-empty slot and calls
// vtable slot 0x47 (+0x11C) with (slot value, floatArg) (ret 8).
// @lift 00662E40
// @this ecx
// @class clPlayerCar
// @extra 0xD28 0xD2C (indexed accesses: the checker's field pattern needs a constant offset after the register)
// @branches 4
// @indirect 1
void clPlayerCar::ClearSlot(uint32_t index, float value)
{
    (&m_n0D28)[index * 2] = 0;
    *reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(&m_b0D2C) + index * 8) = 0;
    if (m_n0D60 != index)
        return;
    if (static_cast<int32_t>(m_n0D60) > 0) {
        do {
            --m_n0D60;
            if (*reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(&m_b0D2C) + m_n0D60 * 8) != 0)
                break;
        } while (static_cast<int32_t>(m_n0D60) > 0);
    }
    void **vtable = *reinterpret_cast<void ***>(this);
    void (*fn)(void *, uint32_t, float) =
        reinterpret_cast<void (*)(void *, uint32_t, float)>(vtable[0x47]);
    fn(this, (&m_n0D28)[m_n0D60 * 2], value);
}
// 0x0076B910 - busy predicate: starts from byte [0x00EAEF50][taskType] (when
// taskType != 0x86), ORs in +0xB0>0, +0xAC>0 and byte +0x2C, and returns true
// when the float at +0xB8 is NaN, else the accumulated flag. Object in EDX.
// @lift 0076B910
// @this edx
// @class clPlayerCar
// @branches 6
// @indirect 0
bool clPlayerCar::IsBusy()
{
    uint32_t index = taskType;
    uint8_t flag = 0;
    if (index != 0x86) {
        if (g_byteTable_EAEF50[index] != 0)
            flag = 1;
    }
    if (static_cast<int32_t>(m_counter_b0) > 0)
        flag = 1;
    if (static_cast<int32_t>(m_lap_limit) > 0)
        flag = 1;
    if (*reinterpret_cast<uint8_t *>(&field_2C) != 0)
        flag = 1;
    float value = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0xB8);
    if (value != value)
        return true;
    return flag != 0;
}
// 0x00662EB0 - when slot index holds expected: clears it, scans down from the
// current +0xD60 slot to the previous non-empty slot and calls vtable slot
// 0x47 (+0x11C) with (slot value, floatArg) (ret 0xC).
// @lift 00662EB0
// @this ecx
// @class clPlayerCar
// @extra 0xD28 0xD2C (indexed accesses: the checker's field pattern needs a constant offset after the register)
// @branches 5
// @indirect 1
void clPlayerCar::ClearSlotIfValue(uint32_t expected, uint32_t index, float value)
{
    if ((&m_n0D28)[index * 2] != expected)
        return;
    (&m_n0D28)[index * 2] = 0;
    *reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(&m_b0D2C) + index * 8) = 0;
    if (m_n0D60 != index)
        return;
    if (static_cast<int32_t>(m_n0D60) > 0) {
        do {
            --m_n0D60;
            if (*reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(&m_b0D2C) + m_n0D60 * 8) != 0)
                break;
        } while (static_cast<int32_t>(m_n0D60) > 0);
    }
    void **vtable = *reinterpret_cast<void ***>(this);
    void (*fn)(void *, uint32_t, float) =
        reinterpret_cast<void (*)(void *, uint32_t, float)>(vtable[0x47]);
    fn(this, (&m_n0D28)[m_n0D60 * 2], value);
}
// 0x00663160 - when the +0xCE8 task exists calls its vtable slot 6 (+0x18)
// with 1 and clears it; when create is true allocates a 0x24-byte object
// (vtable 0x009BE2F0, zeroed floats at +4/+8/+0xC/+0x10/+0x14/+0x20, byte +0x18
// and dword +0x1C zero) into +0xCE8 (ret 4).
// @lift 00663160
// @this esi   (esi = ecx at entry)
// @class clPlayerCar
// @branches 3
// @indirect 1
void clPlayerCar::ReleaseOrCreateTask(bool create)
{
    if (m_pTask0CE8) {
        clVtblObject *object = reinterpret_cast<clVtblObject *>(m_pTask0CE8);
        object->Slot6(1);
        m_pTask0CE8 = 0;
    }
    if (!create)
        return;
    uint8_t *object = reinterpret_cast<uint8_t *>(operator_new(0x24));
    if (!object) {
        m_pTask0CE8 = 0;
        return;
    }
    *reinterpret_cast<uint32_t *>(object) = 0x9BE2F0;
    *reinterpret_cast<float *>(object + 4) = 0.0f;
    *reinterpret_cast<uint8_t *>(object + 0x18) = 0;
    *reinterpret_cast<float *>(object + 8) = 0.0f;
    *reinterpret_cast<uint32_t *>(object + 0x1C) = 0;
    *reinterpret_cast<float *>(object + 0xC) = 0.0f;
    *reinterpret_cast<float *>(object + 0x10) = 0.0f;
    *reinterpret_cast<float *>(object + 0x14) = 0.0f;
    *reinterpret_cast<float *>(object + 0x20) = 0.0f;
    m_pTask0CE8 = reinterpret_cast<uint32_t>(object);
}
// 0x00430AE0 - searches [ [object] + 4 ] entries (0x28 stride, 16-bit key at
// +0x24) for id; returns the entry and stores its index when outIndex is
// non-null (ret 4).
// @lift 00430AE0
// @branches 5
// @indirect 0
uint8_t *FindCarRecordById(void *object, uint32_t id, uint32_t *outIndex)
{
    uint8_t *outer = *reinterpret_cast<uint8_t **>(object);
    if (!outer)
        return nullptr;
    uint8_t *list = *reinterpret_cast<uint8_t **>(outer + 4);
    int32_t count = *reinterpret_cast<int32_t *>(list + 4);
    uint8_t *entries = *reinterpret_cast<uint8_t **>(list);
    for (int32_t i = 0; i < count; ++i) {
        uint16_t key = *reinterpret_cast<uint16_t *>(entries + 0x24 + i * 0x28);
        if (key == id) {
            if (outIndex)
                *outIndex = static_cast<uint32_t>(i);
            return entries + i * 0x28;
        }
    }
    return nullptr;
}
// 0x006632D0 - audio/flag update. Bails out when the +0xC20 byte is set, the
// +0xC21 byte is clear, the +0x20 collision bitmap test fails or the
// 0x00EAF4C8 bit 3 is set. Then tests bit (5 % [+0xF0]) of the mask at +0xEC:
// when set it returns; otherwise it posts render effect flag 0x80, asks
// 0x0064EA30, and (when that fails, +0xC3C is 5 and the flag bits allow)
// calls vtable slot 3 of the +0xD0 object with 0. Finally it releases the two
// audio slots.
// @lift 006632D0
// @this esi (this arrives in ecx)
// @class clPlayerCar
// @extra 0x20 (address of the collision subobject, taken by lea)
// @branches 9
// @indirect 1
void clPlayerCar::UpdateAudioFlagState()
{
    if (m_b_c20 != 0)
        return;
    if (m_b_c21 == 0)
        return;
    if (!handle_bitmap_test_00405AF0(&m_vtable_has_collision))
        return;
    if ((g_flags_EAF4C8 & 8) != 0)
        return;
    uint32_t quotient = 5 / m_flag_array_count;
    uint32_t remainder = 5 % m_flag_array_count;
    uint32_t mask = 1u << (remainder & 31);
    if (reinterpret_cast<uint32_t *>(m_flag_array)[quotient] & mask)
        return;
    render_set_effect_flags(0x80);
    if (!sub_0064EA30(this)) {
        if (m_u32_C3C == 5) {
            uint8_t flags = g_flags_EAF4C8;
            if ((flags & 1) != 0 || (flags & 2) == 0)
                reinterpret_cast<clSlot3ArgView *>(m_ptr_d0)->Slot3(0);
        }
    }
    ReleaseAudioSlot4();
    ReleaseAudioSlot5();
}
// 0x00663370 - second flag-array variant. When the 0x00EAD0B0 object exists,
// the +0x38 byte is clear and the +0x5FB0 counter (-1 replaced by +0x24) maps
// to a set bit in the mask at +0x28 by divisor +0x2C, it continues; a clear bit
// returns immediately (opposite of 0x006632D0). If bit 6 of +0x810 is set it
// tail-jumps through slot 7 of the +0x484 object; otherwise the same
// 0x0064EA30 / +0xC3C / +0xD0 block as 0x006632D0 runs.
// @lift 00663370
// @this ecx
// @class clPlayerCar
// @extra 0x38 0x24 0x2C 0x28 0x810 0x484 0xC3C 0xD0 (lift keeps the object in the CPU struct, so no _r_ field base is visible)
// @branches 10
// @indirect 1
void clPlayerCar::UpdateFlagArrayTail()
{
    if (g_object_EAD0B0 != nullptr && field_38 == 0) {
        uint32_t counter = *reinterpret_cast<uint32_t *>(static_cast<char *>(g_object_EAD0B0) + 0x5FB0);
        if (counter == 0xFFFFFFFF)
            counter = field_24;
        uint32_t mask = 1u << ((counter % field_2C) & 31);
        if ((reinterpret_cast<uint32_t *>(field_28)[counter / field_2C] & mask) == 0)
            return;
    }
    if ((m_u32_810 >> 6) & 1) {
        if (m_handle_484 == 0)
            return;
        reinterpret_cast<clSlot7View *>(m_handle_484)->Slot7();
        return;
    }
    if (sub_0064EA30(this))
        return;
    if (m_u32_C3C != 5)
        return;
    uint8_t flags = g_flags_EAF4C8;
    if ((flags & 1) == 0 && (flags & 2) != 0)
        return;
    reinterpret_cast<clSlot3ArgView *>(m_ptr_d0)->Slot3(0);
}
// 0x0066EBE0 - masked-slot update (ret 8, two float arguments; object in EDI,
// bit index in CL). bit = 1 << (index & 31); nonzero = (value != 0). The
// current mask is divided by bit: unless that quotient equals nonzero the
// function returns. It then stores value at +0x04 and, when value is zero,
// stores extra at +0x08 and sets the bit; when value is non-zero it clears it.
// @lift 0066EBE0
// @this edi
// @class clSmallSlotView
// @extra 0x4 0x8 (x87-only accesses, invisible to the field check)
// @branches 3
// @indirect 0
void UpdateMaskedSlot(clSmallSlotView *slot, uint32_t index, float value, float extra)
{
    uint32_t bit = 1u << (index & 31);
    bool nonzero = value != 0.0f;
    uint32_t quotient = slot->m_mask_0C / bit;
    if (quotient != (nonzero ? 1u : 0u))
        return;
    slot->m_value_04 = value;
    if (!nonzero) {
        slot->m_value_08 = extra;
        slot->m_mask_0C |= bit;
    } else {
        slot->m_mask_0C &= ~bit;
    }
}
// Out-of-slice callees used by 0x0066E750.
bool sub_00690760();
void sub_00669500(clMakeCarBase *object);
void sub_0066A4A0(clMakeCarBase *object);
void sub_00669DD0(uint32_t object);
void sub_0066E160(uint32_t ecxArg, float value);
void sub_0066E320(uint32_t eaxArg, float value);
void sub_0066E500(uint32_t ecxArg, float value);
void sub_0066D3A0(uint32_t object);
void sub_0066DB50(uint32_t object);
void sub_0066A730(uint32_t object);
void sub_0066C750(uint32_t object);
void sub_0066B610(uint32_t object);
void sub_0066B780(uint32_t object);
void sub_0066C170(uint32_t object);
void sub_006698A0(uint32_t object);
void sub_0066C3E0(uint32_t object);
void sub_005E3AE0(uint32_t value);
// Out-of-slice callee used by 0x00662090.
bool sub_0065E390(clMakeCarBase *self);
// Out-of-slice callees used by 0x0076B460.
void sub_0076B860(CarCallbackState *self);
void sub_0076B8B0(CarCallbackState *self);
void sub_0076B7B0(CarCallbackState *self, uint32_t value);
void sub_0076B810(CarCallbackState *self);
void sub_0076A650();
void sub_0076A6F0(float value);
// Out-of-slice callee used by 0x006723D0.
bool sub_0067B590(uint32_t object, void *out);
// Out-of-slice callees used by 0x0066A4A0 (the slot-query chain and the effect
// creator; these overloads keep the EAX return value the lift uses, which the
// void* declarations in the header do not model).
uint32_t sub_006696F0(clPlayerCar *holder, uint32_t matrix, uint32_t object, uint32_t arg1, uint32_t arg2);
uint32_t sub_00669830(clPlayerCar *holder, uint32_t code);
// Out-of-slice callees used by 0x0066C170.
uint32_t sub_00690940(uint32_t code, uint32_t matrix, uint32_t object);
void sub_005E3D40(uint32_t object, uint32_t context, uint32_t matrix, uint32_t value);
void sub_0065E8F0(uint32_t value);
void sub_00658F50(uint32_t object, uint32_t value);
uint32_t sub_00669830(uint32_t holder, uint32_t code);
uint32_t sub_006696F0(uint32_t holder, uint32_t matrix, uint32_t object, uint32_t arg1, uint32_t arg2);
void sub_00690B40(uint32_t object);
// Out-of-slice callees used by 0x0067B9B0.
bool sub_0067E050(uint32_t value);
void sub_0040FA40(float *vector);
void sub_004122B0(float *out, const float *lhs, const float *rhs);
void sub_006A0A30(uint32_t object, uint32_t value);
// Out-of-slice callees used by 0x00873AA0.
void *operator_new(uint32_t size);
uint32_t sub_008757F0(uint32_t object);
void sub_0087D630(void *object);
void sub_008C6F7E(uint32_t size, uint32_t value, void *object);
bool sub_00672750();                       // 0x00672750
uint32_t sub_0060AD50(uint32_t value, uint32_t context);
bool sub_006682E0(clPlayerCar *self, const float *local, float a, float b, uint32_t mode);
bool sub_006685A0(clPlayerCar *self, const float *local, float value);
// 0x006681F0 - dispatches one car event (ret 4, this in EAX -> ESI, the
// event entry is the stack argument). The +0xC44 sub-object's vtable slot 32
// classifies the event; index 0..10 selects through the byte table at
// 0x006682D0 (0 -> two-float form with 0, 1 -> two-float form with 1,
// 2 -> one-float form) on the float block at EDI. The byte table was read
// from the PE: 0,1,1,0,1,2,2,2,2,0,2. Returns true only when the handler
// returns non-zero.
// @lift 006681F0
// @this esi
// @class clPlayerCar
// @branches 7
// @indirect 1
bool CheckCarEvent(clPlayerCar *self, uint32_t entry)
{
    static const uint8_t kEventSelector[11] = {0, 1, 1, 0, 1, 2, 2, 2, 2, 0, 2};
    if (entry == 0)
        return false;
    if (!sub_00672750())
        return false;
    uint32_t context = sub_0060AD50(
        *reinterpret_cast<uint32_t *>(&self->m_f0D20), g_object_EAEE98);
    CarEventView *view = reinterpret_cast<CarEventView *>(context);
    float local[3];
    copy_vec3_from_nested(reinterpret_cast<void *>(*reinterpret_cast<uint32_t *>(entry + 0xCC)), local);
    uint32_t sub = self->m_u32_C44;
    void **vtable = *reinterpret_cast<void ***>(sub);
    uint32_t state = reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[32])(sub);
    if (state > 0xA)
        return false;
    bool result;
    switch (kEventSelector[state]) {
    case 0:
        result = sub_006682E0(self, local, view->m_float_0, view->m_float_4, 0);
        break;
    case 1:
        result = sub_006682E0(self, local, view->m_float_8, view->m_float_C, 1);
        break;
    default:
        result = sub_006685A0(self, local, view->m_float_10);
        break;
    }
    return result;
}
// 0x00873AA0 - constructor-like initialisation of the car effect fields
// (ret 0, this arrives in ESI). +0x1BC is set, +0/+0x1C0/+0x1C4 are cleared,
// the float block at +0x1C8..+0x1D0 is zeroed, +0x1D4/+0x1D8 become -1,
// +0x1DC/+0x1E0 take [0x992668], and +0x1E8 is cleared. A 0x830-byte object is
// allocated into [0] and its vtable slot 1 runs. The +4..+0x1C scalars are
// seeded from [0x946780], 1.0 and [0x94677C], then 0x0087D630 runs on +0x20
// and 0x008C6F7E(0x84, 0, +0x1EC) clears the trailing block. SEH-cookied
// (handler 0x008F7C6B); the frame is not reproduced.
// @lift 00873AA0
// @this esi
// @class clPlayerCar
// @branches 1
// @indirect 1
void InitCarEffect(clPlayerCar *self)
{
    uint32_t frame = reinterpret_cast<uint32_t>(&self);
    uint32_t cookie = g_securityCookie_A57ABC ^ frame;
    (void)cookie;
    char *base = reinterpret_cast<char *>(self);
    self->m_flag_1BC = 1;
    *reinterpret_cast<uint32_t *>(self) = 0;
    self->m_state_1C0 = 0;
    self->m_u32_1C4 = 0;
    *reinterpret_cast<float *>(base + 0x1D0) = 0.0f;
    *reinterpret_cast<float *>(base + 0x1CC) = 0.0f;
    *reinterpret_cast<float *>(base + 0x1C8) = 0.0f;
    self->m_u32_1D4 = 0xFFFFFFFFu;
    self->m_u32_1D8 = 0xFFFFFFFFu;
    *reinterpret_cast<float *>(base + 0x1DC) = g_float_992668;
    self->m_dwords_1E4[0] = 0;
    *reinterpret_cast<float *>(base + 0x1E0) = g_float_992668;
    self->m_u32_1E8 = 0;
    uint32_t object = reinterpret_cast<uint32_t>(operator_new(0x830));
    if (object != 0)
        object = sub_008757F0(object);
    else
        object = 0;
    float *block = reinterpret_cast<float *>(base + 0x1EC);
    for (uint32_t i = 0; i < 0x10; ++i)
        block[i] = 0.0f;
    block[0x1D] = 0.0f;
    block[0x1C] = 0.0f;
    block[0x1B] = 0.0f;
    block[0x20] = 0.0f;
    block[0x1F] = 0.0f;
    block[0x1E] = 0.0f;
    *reinterpret_cast<uint32_t *>(self) = object;
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(uint32_t)>(vtable[1])(object);
    *reinterpret_cast<float *>(base + 4) = g_float_946780;
    *reinterpret_cast<float *>(base + 8) = 1.0f;
    *reinterpret_cast<float *>(base + 0xC) = 1.0f;
    *reinterpret_cast<float *>(base + 0x10) = 1.0f;
    *reinterpret_cast<float *>(base + 0x14) = 1.0f;
    *reinterpret_cast<float *>(base + 0x18) = 1.0f;
    *reinterpret_cast<float *>(base + 0x1C) = g_float_94677C;
    sub_0087D630(base + 0x20);
    sub_008C6F7E(0x84, 0, base + 0x1EC);
}
// 0x0067B9B0 - anchor state gate and queue (ret 4; the car is the stack
// argument -> EBX, a float block arrives in EAX -> EDI). The +0x1C0 state must
// not be 0xB, the selected +0x124/+0x128 index must classify as 4, 0x0067E050
// must refuse it, the state must not be 6, a set +0x1BC requires the +0x1A8
// anchor to classify as 4, and +0x198 must be empty. Two vectors built from
// +0xE4/+0xEC and the EAX block are normalized by 0x0040FA40, crossed by
// 0x004122B0, and 0x00677930 fills the anchor descriptor: code 0x1C, or 0x1D
// when the cross product's Y is not positive. SetAnchor5Dword sends it and
// 0x006A0A30(+0x198, 3) follows.
// @lift 0067B9B0
// @this ebx
// @class clPlayerCar
// @branches 10
// @indirect 0
void CheckAnchorState(clPlayerCar *self, CarEventView *view)
{
    uint32_t state = self->m_state_1C0;
    if (state == 0xB)
        return;
    uint32_t selector = self->m_index_12C;
    uint32_t index = selector == 1 ? self->m_index_128 : self->m_index_124;
    if (sub_0067DF40(index) != 4)
        return;
    index = selector == 1 ? self->m_index_128 : self->m_index_124;
    if (sub_0067E050(index))
        return;
    if (state == 6)
        return;
    if (self->m_flag_1BC != 0) {
        if (sub_0067DF40(self->m_anchor_1A8) != 4)
            return;
    }
    if (self->m_dwords_198[0] != 0)
        return;
    uint32_t anchorBase = reinterpret_cast<uint32_t>(&self->m_dwords_198[0]);
    uint32_t deadHandle = self->m_ptr_e8;
    (void)deadHandle;
    float first[3];
    first[0] = *reinterpret_cast<float *>(&self->m_ptr_e4);
    first[1] = 0.0f;
    first[2] = *reinterpret_cast<float *>(&self->m_flag_array);
    sub_0040FA40(first);
    float second[3];
    second[0] = view->m_float_0;
    second[1] = 0.0f;
    second[2] = view->m_float_8;
    sub_0040FA40(second);
    float cross[3];
    sub_004122B0(cross, second, first);
    AnchorDescriptor descriptor;
    sub_00677930(&descriptor);
    descriptor.m_code = 0x1C;
    descriptor.m_field8 = 0;
    if (!(cross[1] > 0.0f))
        descriptor.m_code = 0x1D;
    self->SetAnchor5Dword(reinterpret_cast<const uint32_t *>(&descriptor));
    sub_006A0A30(anchorBase, 3);
}
// 0x00649180 - speed integration step (ret 4; the state block arrives in ECX,
// a car holder in ESI, the delta at [ebp+8]). A zero +0 channel returns
// immediately. When the +0xC channel exceeds the car's +0x72C speed, or that
// speed equals [0xA17820], the +8 channel accumulates the delta, otherwise it
// takes the delta directly. While +8 stays below [0x992264] and +4 below
// [0xA17D18], the effect at +0x7C is enabled, a target speed is derived from
// +0x730 through the three double constants and written to [+0x6C]+0x564, and
// +4 integrates itself. Otherwise the three channels and the target speed are
// all reset to one value.
// NOTE: the x87 stack order is reconstructed from the lift's sync lines; the
// exact choice of operand in the fadd/fsubrp chains is uncertain.
// @lift 00649180
// @this ecx
// @class CarSpeedState
// @extra 0x0 0x4 0x8 0xC (x87-only float channels)
// @branches 5
// @indirect 0
void IntegrateSpeed(CarSpeedState *state, uint32_t carHolder, float delta)
{
    if (state->m_value_00 == 0.0f)
        return;
    uint32_t car = *reinterpret_cast<uint32_t *>(carHolder);
    float carSpeed = *reinterpret_cast<float *>(car + 0x72C);
    if (state->m_value_0C > carSpeed || g_float_A17820 == carSpeed)
        state->m_value_08 += delta;
    else
        state->m_value_08 = delta;
    if (state->m_value_08 <= g_float_992264 && state->m_value_04 <= g_float_A17D18) {
        uint32_t effect = *reinterpret_cast<uint32_t *>(car + 0x7C);
        *reinterpret_cast<float *>(effect + 0x30) = 1.0f;
        float base = *reinterpret_cast<float *>(car + 0x730) + static_cast<float>(g_double_A179A0);
        uint32_t target = *reinterpret_cast<uint32_t *>(car + 0x6C);
        float t = base - static_cast<float>(state->m_value_04 * g_double_A17810 / g_double_A17738);
        t = t * static_cast<float>(g_double_A176C0 / g_double_A17738 / g_double_A17738);
        *reinterpret_cast<float *>(target + 0x564) = t;
        state->m_value_04 += state->m_value_04;
        return;
    }
    float value = state->m_value_08;
    state->m_value_00 = value;
    state->m_value_04 = value;
    state->m_value_08 = value;
    uint32_t target = *reinterpret_cast<uint32_t *>(car + 0x6C);
    *reinterpret_cast<float *>(target + 0x564) = value;
}
// 0x0066E750 - per-frame driver for the car subsystems (ret 8: a holder
// object at [ebp+8] and a delta float at [ebp+0xC]). Returns immediately
// when the global at 0x00EAEE68 is null or its slot 0 accepts. Flag bit
// (7 % [+0xA0]) of the mask array at +0x9C is kept in sync with whether +0xC4
// is non-zero (0x00669500 runs when they differ), then the whole update chain
// runs with the delta and the holder's object, ending in a 0x005E3AE0 call on
// the object's +4 slot.
// @lift 0066E750
// @this esi
// @class clPlayerCar
// @branches 4
// @indirect 0
void UpdateCarSubsystems(uint32_t holder, float delta)
{
    if (g_object_EAEE68 == 0 || sub_00690760())
        return;
    clMakeCarBase *car = *reinterpret_cast<clMakeCarBase **>(holder);
    bool hasC4 = car->m_value_c4 != 0;
    uint32_t count = car->m_counter_a0;
    uint32_t quotient = 7 / count;
    uint32_t remainder = 7 % count;
    bool bitSet = (reinterpret_cast<uint32_t *>(car->m_counter_9c)[quotient] &
                   (1u << remainder)) != 0;
    if (bitSet != hasC4) {
        sub_00669500(car);
        count = car->m_counter_a0;
        quotient = 7 / count;
        remainder = 7 % count;
        uint32_t *slot = reinterpret_cast<uint32_t *>(car->m_counter_9c) + quotient;
        if (hasC4)
            *slot |= 1u << remainder;
        else
            *slot &= ~(1u << remainder);
    }
    sub_0066A4A0(car);
    sub_00669DD0(*reinterpret_cast<uint32_t *>(holder));
    sub_0066E160(0, delta);
    uint32_t object = *reinterpret_cast<uint32_t *>(holder);
    sub_0066E320(object, delta);
    sub_0066E500(object, delta);
    reinterpret_cast<clMakeCarBase *>(object)->UpdateSlotTimer(delta);
    sub_0066D3A0(object);
    sub_0066DB50(object);
    sub_0066A730(object);
    sub_0066C750(object);
    sub_0066B610(object);
    sub_0066B780(object);
    sub_0066C170(object);
    sub_006698A0(object);
    sub_0066C3E0(object);
    sub_005E3AE0(*reinterpret_cast<uint32_t *>(object + 4));
}
// 0x006723D0 - selection state machine (ret 0, guest this in EAX -> ESI,
// returns bool). The +0xC44 object's slot 21 must accept. The current id is
// [[+0xD0]+4]+8 (0 when absent); the +0xC44 state (slot 32) maps through the
// 10-entry jump table at 0x006724F4 to a code: 0/8 -> 0x2A, 1/2 -> 0x2B,
// 5 -> 0x34, 6 -> 0x30, 7 -> 0x2C, 9 -> 0x2F, else 0x3E. When the id differs
// and 0x00672750 passes, 0x0067B590(+0xB3C) stores the state at +0x5C and
// clears +0x830. Finally slot 22 (and slot 21 again when it accepts) gate the
// true return.
// @lift 006723D0
// @this esi
// @class clPlayerCar
// @branches 17
// @indirect 6
bool CheckC44Selection(clPlayerCar *self)
{
    uint32_t sub = self->m_u32_C44;
    void **vtable = *reinterpret_cast<void ***>(sub);
    if (!reinterpret_cast<bool (*)(uint32_t)>(vtable[21])(sub))
        return false;
    uint32_t inner = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
    if (inner != 0)
        inner = *reinterpret_cast<uint32_t *>(inner + 8);
    else
        inner = 0;
    sub = self->m_u32_C44;
    vtable = *reinterpret_cast<void ***>(sub);
    uint32_t state = reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[32])(sub);
    uint32_t code;
    switch (state) {
    case 0:
    case 8:
        code = 0x2A;
        break;
    case 1:
    case 2:
        code = 0x2B;
        break;
    case 5:
        code = 0x34;
        break;
    case 6:
        code = 0x30;
        break;
    case 7:
        code = 0x2C;
        break;
    case 9:
        code = 0x2F;
        break;
    default:
        code = 0x3E;
        break;
    }
    if (inner == code)
        return false;
    if (sub_00672750()) {
        sub = self->m_u32_C44;
        vtable = *reinterpret_cast<void ***>(sub);
        (void)reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[32])(sub);
        uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
        if (chain != 0) {
            chain = *reinterpret_cast<uint32_t *>(chain + 8);
            if (sub_0067B590(chain, reinterpret_cast<void *>(reinterpret_cast<char *>(self) + 0xB3C))) {
                sub = self->m_u32_C44;
                vtable = *reinterpret_cast<void ***>(sub);
                uint32_t value = reinterpret_cast<uint32_t (*)(uint32_t)>(vtable[32])(sub);
                *reinterpret_cast<uint32_t *>(sub + 0x5C) = value;
                *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x830) = 0.0f;
            }
        }
    }
    sub = self->m_u32_C44;
    vtable = *reinterpret_cast<void ***>(sub);
    if (reinterpret_cast<bool (*)(uint32_t)>(vtable[22])(sub)) {
        sub = self->m_u32_C44;
        vtable = *reinterpret_cast<void ***>(sub);
        if (!reinterpret_cast<bool (*)(uint32_t)>(vtable[21])(sub))
            return false;
    }
    return true;
}
namespace {

// State classification of the global car object used by 0x00662090. The
// interleaved compares are transcribed literally from the lift (including the
// dead null re-tests), returning BL in *flagB and AL in *flagA.
void ClassifyGlobalCarState(uint32_t global, bool *flagB, bool *flagA)
{
    uint32_t node = *reinterpret_cast<uint32_t *>(global + 0x38);
    uint32_t value = *reinterpret_cast<uint32_t *>(global + 0x44);
    uint32_t other = *reinterpret_cast<uint32_t *>(global + 0x3C);
    uint32_t state;
    bool b = false;
    bool a = false;
    if (node == 0) {
        if (value == 0)
            goto L_DB;
        if (value != other)
            goto L_DB;
        goto L_C3;
    }
    state = *reinterpret_cast<uint32_t *>(node + 0xC);
    if (static_cast<int32_t>(state) < 1)
        goto L_DB;
L_C3:
    if (node == 0)
        goto L_112;
    state = *reinterpret_cast<uint32_t *>(node + 0xC);
    if (static_cast<int32_t>(state) >= 7)
        goto L_DB;
L_CF:
    if (node == 0)
        goto L_125;
    state = *reinterpret_cast<uint32_t *>(node + 0xC);
    if (state != 3)
        goto L_128;
L_DB:
    if (node == 0)
        goto L_181;
    state = *reinterpret_cast<uint32_t *>(node + 0xC);
    if (state == 8)
        goto L_128;
L_EB:
    if (node == 0)
        goto L_189;
    state = *reinterpret_cast<uint32_t *>(node + 0xC);
    if (state == 0xA)
        goto L_128;
    b = false;
    goto L_12A;
L_112:
    if (value == 0)
        goto L_CF;
    if (value == other)
        goto L_DB;
    goto L_CF;
L_125:
L_128:
    b = true;
    goto L_12A;
L_181:
    goto L_EB;
L_189:
    if (value == 0)
        goto L_FB;
    a = value == other;
    b = false;
    goto L_12A;
L_FB:
    b = false;
L_12A:
    *flagB = b;
    *flagA = a;
}

} // namespace
// 0x00662090 - flag byte +0x46D update (ret 0, object in ESI). When the
// object's vtable slot 32 accepts, nothing runs. Otherwise +0x46D is cleared,
// the global at 0x00EAEE80 is classified into two booleans (node state at
// +0x38 vs values +0x44/+0x3C), and a positive result requires +0x814 == 0,
// +0x810 bit 0x800 and bit 6 clear, the +0x848 audio object's slot 6 not to
// be 0x2B, 0x0065E390 to be false and +0x810 & 0x600 clear. +0x46D is set
// only when +0x46C is non-zero and both classification booleans hold.
// @lift 00662090
// @this esi
// @class clPlayerCar
// @branches 26
// @indirect 2
bool UpdateCarFlag46D(clMakeCarBase *self)
{
    void **selfVtable = *reinterpret_cast<void ***>(self);
    if (reinterpret_cast<bool (*)(clMakeCarBase *)>(selfVtable[32])(self))
        return true;
    self->m_b_46D = 0;
    bool flagB = false;
    bool flagA = false;
    ClassifyGlobalCarState(reinterpret_cast<uint32_t>(g_carGlobal), &flagB, &flagA);
    bool result;
    if (self->m_u32_814 == 0 && (self->m_u32_810 & 0x800) == 0) {
        bool blocked = false;
        if (self->m_audio_handle != 0) {
            void *handle = reinterpret_cast<void *>(self->m_audio_handle);
            void **vtable = *reinterpret_cast<void ***>(handle);
            if (reinterpret_cast<uint32_t (*)(void *)>(vtable[6])(handle) == 0x2B)
                blocked = true;
        }
        uint32_t flags = self->m_u32_810;
        if (!blocked && ((flags >> 6) & 1) == 0 && !sub_0065E390(self) && (flags & 0x600) == 0)
            result = true;
        else
            result = false;
    } else {
        result = false;
    }
    if (self->m_flags_46c != 0 && flagB && result)
        self->m_b_46D = 1;
    return result;
}
// 0x0076B460 - stepped callback state (ret 4; object in ESI, a holder object
// is the stack argument and its float return overwrites [ebp+8]). The holder's
// vtable slot 0 runs first. Then the first non-empty counter among +0xAC,
// +0xB0 and +0xA8 dispatches through g_callbackTable_A79B44 with its phase
// byte (+0x50, +0x74, +0x8) and either keeps +0x98 as the result or falls
// into a tail helper (0x0076B860/0x0076B8B0/0x0076B7B0). The +0x2C phase path
// runs 0x0076B810/0x0076A650 around +0xA4/+0xB4. Finally the holder's slot 0
// runs again and its float goes to 0x0076A6F0.
// @lift 0076B460
// @this esi
// @class CarCallbackState
// @extra 0x98 (x87-only float)
// @branches 13
// @indirect 6
float StepCallbackState(CarCallbackState *self, uint32_t holder)
{
    float result = 0.0f;
    if (holder != 0) {
        void **vtable = *reinterpret_cast<void ***>(holder);
        result = reinterpret_cast<float (*)(uint32_t)>(vtable[0])(holder);
    }
    bool keepValue = false;
    bool finished = false;
    if (static_cast<int32_t>(self->m_count_AC) > 0) {
        uint32_t phase = self->m_phase_50;
        reinterpret_cast<void (*)(CarCallbackState *, void *)>(g_callbackTable_A79B44[phase])(self, &self->m_phase_50);
        if (--self->m_count_AC > 0) {
            keepValue = true;
        } else {
            sub_0076B860(self);
            finished = true;
        }
    } else if (static_cast<int32_t>(self->m_count_B0) > 0) {
        uint32_t phase = self->m_phase_74;
        reinterpret_cast<void (*)(CarCallbackState *, void *)>(g_callbackTable_A79B44[phase])(self, &self->m_phase_74);
        if (--self->m_count_B0 > 0) {
            keepValue = true;
        } else {
            sub_0076B8B0(self);
            finished = true;
        }
    } else if (static_cast<int32_t>(self->m_state_04) < 0x86 && static_cast<int32_t>(self->m_state_04) >= 0) {
        uint32_t phase = self->m_phase_08;
        reinterpret_cast<void (*)(CarCallbackState *, void *)>(g_callbackTable_A79B44[phase])(self, &self->m_phase_08);
        if (--self->m_count_A8 > 0) {
            keepValue = true;
        } else {
            sub_0076B7B0(self, 0x86);
            finished = true;
        }
    } else if (self->m_phase_2C != 0) {
        if (self->m_flag_A4 == 0)
            sub_0076B810(self);
        self->m_flag_A4 = 0;
        uint32_t count = self->m_count_B4;
        if (static_cast<int32_t>(count) > 0) {
            uint32_t phase = self->m_phase_2C;
            self->m_count_B4 = count - 1;
            reinterpret_cast<void (*)(CarCallbackState *, void *)>(g_callbackTable_A79B44[phase])(self, &self->m_phase_2C);
            result = self->m_value_98;
            if (self->m_count_B4 == 0)
                sub_0076A650();
        }
    }
    if (keepValue)
        result = self->m_value_98;
    (void)finished;
    if (holder != 0) {
        void **vtable = *reinterpret_cast<void ***>(holder);
        float value = reinterpret_cast<float (*)(uint32_t)>(vtable[0])(holder);
        sub_0076A6F0(value);
    }
    return result;
}
// 0x0065E950 - collects ten named sub-objects into the car's slot fields
// (ret 0, object in ESI). The chain is always
// [[[[+0xD0]+4]+0xC]+0x898]+0x108 -> [0]; that object's vtable slot 23 is
// called with a name literal and the answer (or -1 when the object is null)
// is stored into +0x1EC, +0x1F0, +0x1F4, +0x1F8, +0x1E8, +0x1FC, +0x200,
// +0x204, +0x208 and +0x20C. The lift reloads the chain for every field; it
// is hoisted here because nothing in between writes it.
// @lift 0065E950
// @this esi
// @class clPlayerCar
// @branches 10
// @indirect 10
void RefreshSlotsFromNames(clPlayerCar *self)
{
    auto query = [](uint32_t object, uint32_t name) -> uint32_t {
        if (object == 0)
            return 0xFFFFFFFFu;
        void **vtable = *reinterpret_cast<void ***>(object);
        return reinterpret_cast<uint32_t (*)(uint32_t, uint32_t)>(vtable[23])(object, name);
    };
    uint32_t chain = *reinterpret_cast<uint32_t *>(self->m_ptr_d0 + 4);
    chain = *reinterpret_cast<uint32_t *>(chain + 0xC);
    chain = *reinterpret_cast<uint32_t *>(chain + 0x898);
    chain = *reinterpret_cast<uint32_t *>(chain + 0x108);
    uint32_t source = *reinterpret_cast<uint32_t *>(chain);
    self->m_field_1EC = query(source, 0x009BE454u);
    self->m_field_1F0 = query(source, 0x009BE44Cu);
    self->m_field_1F4 = query(source, 0x009BB534u);
    self->m_field_1F8 = query(source, 0x009BB528u);
    self->m_u32_1E8 = query(source, 0x009BB520u);
    self->m_field_1FC = query(source, 0x009BB514u);
    self->m_state_200 = query(source, 0x009BB508u);
    self->m_field_204 = query(source, 0x009BE440u);
    self->m_field_208 = query(source, 0x009BE434u);
    self->m_field_20C = query(source, 0x009BE420u);
}
// 0x0066C170 - car mask/effect state update (ret 0; the car is [edi], so the
// holder is EDI and the car lands in ESI). A speed comparison against
// [[+0xCC]+0x730] * [0xA17A50] plus the +0xBF4 bit 0x400000 and the +0x810
// bit 11 select the active path: mask bit (0xF % [+0xA0]) gates creating a
// 0x17B effect into the [[+0xD0] chain]+0x7C object, then the +0xD0 chain's
// slot 28 result is passed to 0x006696F0 with codes 0x17A/0x17C, 0x00658F50
// runs and the mask bit is set. The inactive path calls 0x00690B40,
// 0x00669830 and clears the mask bit.
// @lift 0066C170
// @this esi
// @class clPlayerCar
// @delegated 0x4 0x68 0x9 (fields of the +0xD0 child and of the created effect object)
// @extra 0xC3C 0xD0 (clMakeCarBase fields reached through ECX, not the @this register)
// @branches 12
// @indirect 1
void UpdateCarMaskState(clPlayerCar *self, uint32_t holder)
{
    uint32_t effect = *reinterpret_cast<uint32_t *>(self->m_ptr_cc);
    uint32_t inner = *reinterpret_cast<uint32_t *>(effect);
    float current = *reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0xAC4);
    float scaled = *reinterpret_cast<float *>(inner + 0x730) * g_double_A17A50;
    bool speedBelow = scaled < current;
    uint32_t flags = self->m_u32_810;
    bool needUpdate = ((flags >> 0xB) & 1) == 0;
    if ((self->m_u32_BF4 & 0x400000u) != 0 && speedBelow && needUpdate) {
        uint32_t count = *reinterpret_cast<uint32_t *>(holder + 0xA0);
        uint32_t *mask = reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(holder + 0x9C));
        uint32_t quotient = 0xF / count;
        uint32_t remainder = 0xF % count;
        if ((mask[quotient] & (1u << remainder)) != 0)
            return;
        if (self->m_config_348 != 0) {
            uint32_t manager = g_object_EAEE68;
            uint32_t sub = *reinterpret_cast<uint32_t *>(
                *reinterpret_cast<uint32_t *>(manager) + 0xC28);
            uint32_t subEffect = *reinterpret_cast<uint32_t *>(sub + 0x7C);
            if (*reinterpret_cast<uint32_t *>(subEffect + 0x54) == 0) {
                uint32_t object = sub_00690940(0x17B, sub + 0x38, 0);
                if (object != 0) {
                    sub_005E3D40(object, *reinterpret_cast<uint32_t *>(sub + 0x78),
                                 sub + 0x38, 0);
                    *reinterpret_cast<uint32_t *>(object + 0x68) = 4;
                    *reinterpret_cast<uint8_t *>(object + 9) = 1;
                    *reinterpret_cast<uint32_t *>(
                        *reinterpret_cast<uint32_t *>(sub + 0x7C) + 0x54) = object;
                }
            }
        }
        uint32_t d0 = self->m_ptr_d0;
        uint32_t result = 0;
        if (d0 != 0 && self->m_u32_C3C == 5) {
            sub_0065E8F0(1);
            uint32_t chain = *reinterpret_cast<uint32_t *>(d0 + 4);
            chain = *reinterpret_cast<uint32_t *>(chain + 0xC);
            uint32_t object = *reinterpret_cast<uint32_t *>(chain + 0x8A4);
            object = *reinterpret_cast<uint32_t *>(chain + object * 4 + 0x894);
            object = *reinterpret_cast<uint32_t *>(object + 0x108);
            object = *reinterpret_cast<uint32_t *>(object);
            if (object != 0) {
                void **vtable = *reinterpret_cast<void ***>(object);
                result = reinterpret_cast<uint32_t (*)(uint32_t, uint32_t)>(vtable[28])(object, 0);
            }
        }
        sub_00669830(holder, 0x24);
        uint32_t car = *reinterpret_cast<uint32_t *>(holder);
        uint32_t matrix = car + 0x6D8;
        uint32_t created = sub_006696F0(holder, matrix, result, 1, 0x17A);
        *reinterpret_cast<uint32_t *>(holder + 0x98) = created;
        if (created != 0)
            *reinterpret_cast<uint8_t *>(created + 9) = 1;
        sub_00658F50(*reinterpret_cast<uint32_t *>(holder), 1);
        sub_006696F0(holder, matrix, created, 1, 0x17C);
        uint32_t count2 = *reinterpret_cast<uint32_t *>(holder + 0xA0);
        uint32_t *mask2 = reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(holder + 0x9C));
        mask2[0xF / count2] |= 1u << (0xF % count2);
        return;
    }
    if (self->m_config_348 != 0) {
        uint32_t manager = g_object_EAEE68;
        uint32_t sub = *reinterpret_cast<uint32_t *>(
            *reinterpret_cast<uint32_t *>(manager) + 0xC28);
        sub_00690B40(*reinterpret_cast<uint32_t *>(sub + 0x7C) + 0x54);
    }
    sub_00669830(holder, 0x24);
    uint32_t count = *reinterpret_cast<uint32_t *>(holder + 0xA0);
    uint32_t *mask = reinterpret_cast<uint32_t *>(*reinterpret_cast<uint32_t *>(holder + 0x9C));
    mask[0xF / count] &= ~(1u << (0xF % count));
}
// 0x0066A4A0 - effect slot refresh (ret 0, holder in ESI). The selector is
// 0x50, or vtable slot 6 of the +0xE8 object. It returns immediately when
// +0xE8 already holds it; otherwise messages 0x22/0x23 run and the selector
// (offset 5..0x4A) selects through the byte table at 0x0066A69C
// ({0,2,2,2,2,2,0,1,2,...}, 5 -> 0x66A5FD, 0xB -> 0x66A4FB, 0x4A -> 0x66A5FD,
// everything else ends). Each path resolves an object through the car's
// +0xD0 chain (slot 28), creates effects with 0x006696F0 and stores them at
// +0x90/+0x94. The selector is finally written to +0xE8.
// @lift 0066A4A0
// @this esi
// @class clPlayerCar
// @branches 17
// @indirect 4
void UpdateEffectSlots(clPlayerCar *self)
{
    auto slotQuery = [](uint32_t d0) -> uint32_t {
        uint32_t chain = *reinterpret_cast<uint32_t *>(d0 + 4);
        chain = *reinterpret_cast<uint32_t *>(chain + 0xC);
        uint32_t object = *reinterpret_cast<uint32_t *>(chain + 0x8A4);
        object = *reinterpret_cast<uint32_t *>(chain + object * 4 + 0x894);
        object = *reinterpret_cast<uint32_t *>(object + 0x108);
        object = *reinterpret_cast<uint32_t *>(object);
        if (object == 0)
            return 0;
        void **vtable = *reinterpret_cast<void ***>(object);
        return reinterpret_cast<uint32_t (*)(uint32_t, uint32_t)>(vtable[28])(object, object);
    };
    uint32_t selector = 0x50;
    if (self->m_ptr_e8 != 0) {
        void *handle = reinterpret_cast<void *>(self->m_ptr_e8);
        void **vtable = *reinterpret_cast<void ***>(handle);
        selector = reinterpret_cast<uint32_t (*)(void *)>(vtable[6])(handle);
    }
    if (self->m_ptr_e8 == selector)
        return;
    sub_00669830(self, 0x22);
    sub_00669830(self, 0x23);
    uint32_t key = selector - 5;
    if (key > 0x45)
        return;
    switch (selector) {
    case 0xB: {
        uint32_t car = *reinterpret_cast<uint32_t *>(self);
        uint32_t d0 = *reinterpret_cast<uint32_t *>(car + 0xD0);
        uint32_t result = 0;
        if (d0 != 0 && *reinterpret_cast<uint32_t *>(car + 0xC3C) == 5) {
            sub_0065E8F0(6);
            result = slotQuery(d0);
        }
        sub_00669830(self, 0x22);
        uint32_t effect = sub_006696F0(self, car + 0x6D8, result, 1, 0xB9);
        self->m_ptr_90 = effect;
        if (effect != 0)
            *reinterpret_cast<uint8_t *>(effect + 9) = 1;
        d0 = *reinterpret_cast<uint32_t *>(car + 0xD0);
        result = 0;
        if (d0 != 0 && *reinterpret_cast<uint32_t *>(car + 0xC3C) == 5) {
            sub_0065E8F0(7);
            result = slotQuery(d0);
        }
        sub_00669830(self, 0x23);
        uint32_t effect2 = sub_006696F0(self, car + 0x6D8, result, 1, 0xB9);
        *reinterpret_cast<uint32_t *>(&self->m_scale) = effect2;
        if (effect2 != 0)
            *reinterpret_cast<uint8_t *>(effect2 + 9) = 1;
        break;
    }
    case 5:
    case 0x4A: {
        uint32_t car = *reinterpret_cast<uint32_t *>(self);
        uint32_t d0 = *reinterpret_cast<uint32_t *>(car + 0xD0);
        uint32_t result = 0;
        if (d0 != 0 && *reinterpret_cast<uint32_t *>(car + 0xC3C) == 5) {
            sub_0065E8F0(1);
            result = slotQuery(d0);
        }
        sub_00669830(self, 0x22);
        uint32_t effect = sub_006696F0(self, car + 0x6D8, result, 1, 0x73);
        self->m_ptr_90 = effect;
        if (effect != 0)
            *reinterpret_cast<uint8_t *>(effect + 9) = 1;
        break;
    }
    default:
        break;
    }
    self->m_ptr_e8 = selector;
}
// 0x00661000 - clPlayerCar destructor body (vtable slot 0, ret 0, this in
// ECX -> ESI). The three RTTI vtables are stamped first, then the owned
// objects are released: +0xCE4 (its vtable becomes 0x9EDD98) and +0xCF0
// through g_operatorDelete with g_liveBlockCount decrements, +0xCE8 through
// vtable slot 6 with argument 1, the global 0x00EAEE64 the same way, and the
// +0xC98 buffer when +0xCAC says it does not use the small-string storage.
// +0xCAC/+0xCA8/+0xC98 are reset and the clMakeCarBase destructor runs.
// SEH-cookied (handler 0x008F9AD6); the frame is not reproduced.
// @lift 00661000
// @this esi
// @class clPlayerCar
// @branches 5
// @indirect 5
clPlayerCar::~clPlayerCar()
{
    uint32_t cookie = g_securityCookie_A57ABC ^ reinterpret_cast<uint32_t>(this);
    (void)cookie;
    *reinterpret_cast<uint32_t *>(this) = 0x009BE6DCu;
    m_vtable_collision_gate = 0x009BE814u;
    m_vtable_has_collision = 0x009BE82Cu;
    if (m_pNetGameInput != 0) {
        --g_liveBlockCount;
        *reinterpret_cast<uint32_t *>(m_pNetGameInput) = 0x009EDD98u;
        reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(m_pNetGameInput);
        m_pNetGameInput = 0;
    }
    if (m_pTask0CE8 != 0) {
        uint32_t task = m_pTask0CE8;
        void **vtable = *reinterpret_cast<void ***>(task);
        reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable[6])(task, 1);
        m_pTask0CE8 = 0;
    }
    if (m_pAllocated0CF0 != 0) {
        --g_liveBlockCount;
        reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(m_pAllocated0CF0);
        m_pAllocated0CF0 = 0;
    }
    if (g_object_EAEE64 != 0) {
        uint32_t object = g_object_EAEE64;
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(uint32_t, uint32_t)>(vtable[6])(object, 1);
        g_object_EAEE64 = 0;
    }
    if (m_nBufferCapacity0CAC >= 0x10) {
        --g_liveBlockCount;
        reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(m_pBuffer0C98);
    }
    m_nBufferCapacity0CAC = 0xF;
    m_nBufferLength0CA8 = 0;
    *reinterpret_cast<uint8_t *>(&m_pBuffer0C98) = 0;
    this->~clMakeCarBase();
}
// Out-of-slice callees of this continuation (named in
// tools/externals-fragment.tsv unless already mapped).
bool CheckC44Selection(clPlayerCar *self); // 0x006723D0 (reconstructed in cont-kart3)
bool sub_00672280(clPlayerCar *self);      // 0x00672280
bool sub_00672520(clPlayerCar *self);      // 0x00672520
bool sub_006725E0(clPlayerCar *self);      // 0x006725E0
bool sub_006CF470(uint32_t object);         // 0x006CF470
// 0x00672080 - state router for the car (object in EAX -> ESI, no stack
// arguments). The +0x810 mask decides the early gates: bit 26 with bit 11
// clear returns false; bit 11 requires the +0xC44 sub-object state to be
// 0x61 unless it is absent; without bit 11 the state check is skipped.
// The flag-array bit 9%[+0xF0] or bit 1 of [[[+0xD0]+4]+0x10] may then veto
// the route unless the +0xC44 state was accepted. After a 0x00672750 query
// and a non-positive +0xC7C, the +0xC44 state (minus 3, 0..0x70) is routed
// through the byte table at 0x67220C and the jump table at 0x6721F4 to one
// of the car methods 0x6723D0 / 0x672520 / 0x6725E0 / 0x672280, or to the
// slot-31 / manager-scan paths for states 0x10 and 0x69.
// @lift 00672080
// @this esi
// @class clPlayerCar
// @extra 0xC7C (x87-only compare operand)
// @branches 25
// @indirect 3
bool DispatchCarState(clPlayerCar *self)
{
    uint32_t flags = self->m_u32_810;
    bool accepted = false;
    if ((flags & 0x4000000) != 0 && (flags & 0x800) == 0)
        return false;
    if ((flags & 0x800) != 0) {
        uint32_t stateObject = self->m_u32_C44;
        if (stateObject != 0 && *reinterpret_cast<uint32_t *>(stateObject + 0x44) != 0x61)
            return false;
        accepted = true;
    }
    uint32_t *flagArray = reinterpret_cast<uint32_t *>(self->m_flag_array);
    uint32_t index = 9 / self->m_flag_array_count;
    uint32_t mask = 1u << (9 % self->m_flag_array_count);
    uint32_t block = *reinterpret_cast<uint32_t *>(self->m_ptr_d0);
    block = *reinterpret_cast<uint32_t *>(block + 4);
    uint32_t value = *reinterpret_cast<uint32_t *>(block + 0x10);
    if ((flagArray[index] & mask) != 0 || ((value >> 1) & 1) != 0) {
        if (!accepted)
            return false;
    }
    if (!sub_00672750())
        return false;
    if (0.0f < self->m_f32_C7C)
        return false;
    uint32_t state = *reinterpret_cast<uint32_t *>(self->m_u32_C44 + 0x44);
    switch (state) {
    case 0x3: case 0x44: case 0x67:
        return CheckC44Selection(self);
    case 0xF: case 0x43: case 0x4B: case 0x68:
        return sub_006725E0(self);
    case 0x10: {
        void **vtable = *reinterpret_cast<void ***>(self);
        if (!reinterpret_cast<bool (*)(clPlayerCar *)>(vtable[31])(self))
            return sub_00672280(self);
        uint32_t manager = g_object_EAEE90;
        for (uint32_t i = 0; i < 8; i++) {
            void **managerVtable = *reinterpret_cast<void ***>(manager);
            uint32_t entry = reinterpret_cast<uint32_t (*)(void *, uint32_t)>(managerVtable[6])(
                reinterpret_cast<void *>(manager), i);
            if (entry != 0 && entry != reinterpret_cast<uint32_t>(self)) {
                if (sub_006CF470(*reinterpret_cast<uint32_t *>(entry + 0xC40)))
                    return sub_00672280(self);
            }
        }
        return false;
    }
    case 0x4E: case 0x52: case 0x5E: case 0x60: case 0x62: case 0x63: case 0x64: case 0x73:
        return sub_00672520(self);
    case 0x69: {
        uint32_t manager = g_object_EAEE90;
        void **managerVtable = *reinterpret_cast<void ***>(manager);
        uint32_t car = reinterpret_cast<uint32_t (*)(void *, clPlayerCar *)>(managerVtable[15])(
            reinterpret_cast<void *>(manager), self);
        if (car != 0 && (*reinterpret_cast<uint32_t *>(car + 0x810) & 0x1000) != 0)
            return false;
        if (sub_00672280(self)) {
            self->m_u32_810 |= 0x1000;
            return true;
        }
        return false;
    }
    default:
        return sub_00672280(self);
    }
}
// ---------------------------------------------------------------------------
// 0x00660390 - clPlayerCar constructor.
//
// The guest keeps the object in EBX (it arrives on the stack at [ebp+8]), the
// "car id" argument at [ebp+0xC], a flag in ECX (stored as clMakeCarBase
// +0x348 through the base constructor) and a 0x2C-byte settings block in EDX
// (clMakeCarBase +0x344 is the first settings dword). It ends in `ret 8`, so
// the caller pops the object and the id.
//
// The reconstruction is the whole 869-line lift: base construction, the
// clPlayerCar vtables and own-field init, camera and net-input sub-objects,
// the 0x270-byte physics wrapper (clXnContBase + input block), the item-slot
// queue registration, and the +0x890/+0x894/+0x898 handle-block replacement
// that cont-kart4 also reconstructed separately as the covered extent
// 0x00660CBC (clPlayerCar::ReplaceCarHandleBlocks).
//
// The SEH prologue (handler 0x009197E3, cookie 0xA57ABC) is elided; the
// epilogue's cookie check is modelled at the end.
// @lift 00660390
// @this ebx
// @class clPlayerCar
// @extra 0xCB4 0xCB8 0xCC0 0xCC8 0xCCC 0xCD0 0xCD4 0xCD8 0xCDC 0xCF4 0xCF8 0xCFC 0xD00 0xD04 0xD08 0xD0C 0xD10 0xD14 0xD18 0xD1C 0xD20 0xD24 0xD64 0xD68
// @branches 60
// @indirect 24
void ConstructPlayerCar(clPlayerCar *self, uint32_t arg, uint32_t ecxFlag, const CarSettings *settings)
{
    // ---- 0x006603BE..0x006603D7: base clMakeCarBase construction ----------
    // Four stack arguments: this, mode 4, the car id and the ECX flag (the
    // base ctor stores the id at +0x344 and the flag byte at +0x348).
    clMakeCarBase_ctor(self, 4, arg, ecxFlag);

    // ---- 0x006603DC..0x0066053C: clPlayerCar vtables and own fields -------
    // The three vtable stamps are the clPlayerCar vtable at +0 and the two
    // embedded interface vtables at +0x1C/+0x20.
    *reinterpret_cast<uint32_t *>(self) = 0x009BE6DC;
    self->m_vtable_collision_gate = 0x009BE814;
    self->m_vtable_has_collision = 0x009BE82C;

    // Name buffer: MSVC std::string (SSO buffer at +0xC98, size, capacity).
    self->m_nBufferCapacity0CAC = 0xF;
    self->m_nBufferLength0CA8 = 0;
    *reinterpret_cast<uint8_t *>(&self->m_pBuffer0C98) = 0;

    // Float / pointer init, in lift order.
    self->m_f0CB4 = 0.0f;
    self->m_nActionState0CBC = 0;
    self->m_f0CB8 = 0.0f;
    self->m_n0CC4 = 0;
    self->m_f0CC0 = 0.0f;
    self->m_f0CC8 = 0.0f;
    self->m_f0CCC = 0.0f;
    self->m_f0CD0 = 0.0f;
    self->m_f0CDC = 0.0f;
    self->m_f0CD4 = 0.0f;
    self->m_f0CD8 = 1.0f;
    self->m_b0CE0 = 0;
    self->m_pNetGameInput = 0;
    self->m_pTask0CE8 = 0;
    self->m_pObject0CEC = 0;
    self->m_pAllocated0CF0 = 0;
    self->m_f0CFC = 0.0f;
    self->m_f0CF8 = 0.0f;
    self->m_f0CF4 = 0.0f;
    self->m_f0D00 = 0.0f;
    self->m_f0D04 = 0.0f;
    self->m_f0D10 = 0.0f;
    self->m_f0D0C = 0.0f;
    self->m_f0D08 = 0.0f;
    self->m_f0D18 = 0.0f;
    self->m_f0D14 = 1.0f;
    self->m_f0D24 = 0.0f;
    self->m_f0D20 = 0.0f;
    self->m_f0D1C = 0.0f;
    self->m_n0D28 = 0;
    self->m_b0D2C = 0;
    self->m_n0D30 = 0;
    self->m_b0D34 = 0;
    self->m_n0D38 = 0;
    self->m_b0D3C = 0;
    self->m_n0D40 = 0;
    self->m_b0D44 = 0;
    self->m_n0D48 = 0;
    self->m_b0D4C = 0;
    self->m_n0D50 = 0;
    self->m_b0D54 = 0;
    self->m_n0D58 = 0;
    self->m_b0D5C = 0;
    self->m_n0D60 = 0;
    self->m_f0D64 = g_float_992308; // -100.0
    self->m_f0D68 = 0.0f;
    *reinterpret_cast<uint16_t *>(&self->m_b0D6C) = 0; // word at +0xD6C

    // ---- 0x00660543..0x00660589: camera holder and camera ----------------
    // +0xD4 is a 4-byte cell holding the camera object.
    uint32_t *cameraHolder = reinterpret_cast<uint32_t *>(operator_new(4));
    self->m_value_d4 = reinterpret_cast<uint32_t>(cameraHolder);
    if (cameraHolder == nullptr) {
        // The guest jumps to the shared epilogue (SEH unwind, cookie check,
        // ret 8) and returns this in EAX.
        __security_check_cookie(g_securityCookie_A57ABC);
        return;
    }
    uint32_t cameraRaw = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x2D4);
    uint32_t camera = 0;
    if (cameraRaw != 0) {
        clRaceCameraBase_ctor(reinterpret_cast<void *>(cameraRaw)); // this in EAX
        *reinterpret_cast<uint32_t *>(cameraRaw) = 0x009BE83C;     // clRaceCameraDrive vtable
        camera = cameraRaw;
    }
    *cameraHolder = camera;

    // ---- 0x0066058D..0x0066065D: settings block ---------------------------
    // Copied from the EDX pointer, or assembled from the 0xEB8F98 default
    // block when EDX is null.
    CarSettings config;
    uint8_t flagSource = 0;
    config.m_slotIndex_24 = -1;
    if (settings != nullptr) {
        std::memcpy(&config, settings, sizeof(config));
    } else {
        config.m_value_00 = g_u32_EB8F98;
        config.m_value_04 = g_u32_EB8F9C;
        config.m_value_08 = g_u32_EB8FB4;
        config.m_value_0C = g_u32_EB8FA0;
        config.m_index_10 = static_cast<int16_t>(g_u16_EB8FBC);
        config.m_flag_12 = g_u8_EB8FDC;
        config.m_flag_13 = g_u8_EB8FE0;
        config.m_value_14 = g_u32_EB8FE4;
        config.m_value_18 = g_u32_EB8FE8;
        config.m_value_1C = g_u32_EB8FEC;
        config.m_flag_20 = g_u8_EB8FF0;
        config.m_flag_21 = g_u8_EB8FF1;
        config.m_flag_22 = g_u8_EB8FF2;
        config.m_flag_28 = g_flag_EB90A8;
        flagSource = g_flag_EB90A8;
    }
    self->m_flag_394 = (flagSource >> 1) & 1;

    // ---- 0x00660660..0x006606C3: stack clDrawCarObj temporary ------------
    clDrawCarObj drawObject;
    std::memset(&drawObject, 0, sizeof(drawObject));
    drawObject.m_field_00 = config.m_value_00;
    drawObject.m_field_04 = config.m_value_04;
    drawObject.m_field_0C = config.m_flag_12;
    drawObject.m_field_20 = config.m_flag_13;
    drawObject.m_field_24 = arg;
    drawObject.m_field_28 = reinterpret_cast<uint32_t>(self);
    *reinterpret_cast<uint16_t *>(drawObject.m_bytes_18 + 0x00) = 1;
    drawObject.m_bytes_18[0x02] = 1;
    *reinterpret_cast<uint16_t *>(drawObject.m_bytes_18 + 0x03) = 0;
    drawObject.m_bytes_18[0x05] = 0;
    clDrawCarObj_ctor(&drawObject, self); // this in ECX, car pushed

    // ---- 0x006606C8..0x0066073E: configuration fan-out -------------------
    if (self->m_config_348 != 0) {
        // 0x006744C0 resets the [0xEAEEA4] car-state object and tail-jumps to
        // 0x00606A80 with [0xEAEEA4]+0x4C as the receiver; the incoming EAX is
        // not used.
        ResetRivalCarData();
        uint8_t *rival = reinterpret_cast<uint8_t *>(g_rivalData);
        *reinterpret_cast<uint32_t *>(rival + 0x2C) = config.m_value_00;
        *reinterpret_cast<uint32_t *>(rival + 0x30) = config.m_value_04;
        *reinterpret_cast<uint32_t *>(rival + 0x34) = config.m_value_14;
        *reinterpret_cast<uint32_t *>(rival + 0x38) = config.m_value_18;
        *reinterpret_cast<uint32_t *>(rival + 0x3C) = config.m_value_1C;
        *reinterpret_cast<uint32_t *>(rival + 0x40) = config.m_flag_20;
        *reinterpret_cast<uint32_t *>(rival + 0x44) = config.m_flag_21;
        *reinterpret_cast<uint32_t *>(rival + 0x48) = config.m_flag_22;
    }
    self->m_v39C = config.m_value_0C;
    self->m_field_3A0 = config.m_value_08;

    // ---- 0x00660741..0x0066075B: input block for the physics wrapper -----
    InputBlock inputBlock;
    InitInputBlock(&inputBlock); // this in EAX, 0x19C bytes of defaults
    sub_0065F290(&inputBlock, self->m_count_38c, config.m_value_04); // stdcall 12

    // ---- 0x00660760..0x0066088A: the 0x270-byte wrapper ------------------
    // [ebp-0x250] holds vtable 0x009BE834 (nsXnCar::clCarBehaviorFactory)
    // before the allocation; this extent never stores it.
    uint32_t wrapperRaw = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x270);
    clXnContWrap *wrapper = nullptr;
    if (wrapperRaw != 0)
        wrapper = InitXnContWrap(reinterpret_cast<clXnContWrap *>(wrapperRaw)); // this in ESI
    self->m_ptr_cc = reinterpret_cast<uint32_t>(wrapper);

    // The guest does not null-check the result: [wrapper] is read directly.
    clXnContBaseView *cont = *reinterpret_cast<clXnContBaseView **>(wrapper);
    cont->m_counters_67C[0] = 1; // +0x67C
    cont->m_counters_67C[1] = 1; // +0x680
    cont->m_counters_67C[2] = 1; // +0x684
    cont->m_counters_67C[3] = 1; // +0x688
    cont->m_counters_67C[4] = 0; // +0x68C
    cont->m_counters_67C[6] = 1; // +0x694
    cont->m_counters_67C[7] = 0; // +0x698
    cont->m_state_69C[0] = 0;    // +0x69C

    // Selector: the 20-dword table is shared stack space with the (dead)
    // draw object; only entries 0..4 are reachable because the index
    // [this+0x38C] is range-checked against 4 first. The PE jump table at
    // 0x660FB8 is {0x66085B, 0x660844, 0x660848, 0x66084F, 0x660856}.
    uint32_t selectorTable[20] = {
        0, 0, 1, 3, 3, 1, 0, 2, 3, 1, 2, 3, 3, 2, 0, 4, 4, 0, 4, 2,
    };
    uint32_t selector = 3;
    uint32_t tableIndex = self->m_count_38c;
    if (tableIndex <= 4) {
        switch (selectorTable[tableIndex]) {
        case 0: selector = 3; break;
        case 1: selector = 4; break;
        case 2: selector = 5; break;
        case 3: selector = 6; break;
        case 4: selector = 7; break;
        }
    }

    // 0x0066085B..0x0066088A: wrapper is the first stack argument (ECX also
    // holds it); the block is passed by value and ret 0x1A4 pops it all.
    ApplyInput(wrapper, inputBlock, selector);

    // 0x0066087D..0x006608D1: identity matrix into clXnContBase +0x740 and
    // state +0x4DC = 1.
    const float identity[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f,
    };
    std::memcpy(cont->m_matrix_740, identity, sizeof(identity));
    cont->m_state_4DC = 1;
    if (self->m_config_348 != 0)
        g_u32_EAEE88 = reinterpret_cast<uint32_t>(wrapper);

    // ---- 0x006608EA..0x00660C24: item-slot queue registration ------------
    if (self->m_ptr_c40 != 0) {
        uint32_t manager = self->m_ptr_c40;
        uint8_t category = 0;
        int32_t index = static_cast<int32_t>(self->m_config_344);
        if (index < 0 || index >= 4) {
            index = g_int_A7AF18;
            // The guest compares the fallback index unsigned (`ja`).
            if (static_cast<uint32_t>(index) <= 3u)
                category = g_byteTable_EB9300[static_cast<uint32_t>(index) * 0x34];
        } else {
            category = g_byteTable_EB9300[static_cast<uint32_t>(index) * 0x34];
        }
        *reinterpret_cast<uint8_t *>(manager + 0xC9) = category;
        *reinterpret_cast<uint8_t *>(manager + 0xCC) = category;

        uint32_t globalBase = g_object_EAEE5C + 0x110; // slot table at +0x2F0
        uint32_t slotBase = 0;
        // The lift reads the three byte flags and the three dwords as adjacent
        // table elements; they are spelled out here instead of indexed.
        const uint32_t types[3] = {config.m_flag_20, config.m_flag_21, config.m_flag_22};
        const uint32_t values[3] = {config.m_value_14, config.m_value_18, config.m_value_1C};
        for (uint32_t i = 0; i < 3; i++) {
            uint32_t type = types[i];
            uint32_t value = values[i];
            uint32_t id = slotBase;
            if (category != 0)
                id += 6;
            QueuePush(manager, id, type); // object in EAX, id in ECX
            slotBase += 1;
            if (self->m_config_348 == 0)
                continue;
            uint32_t slot = 0;
            while (slot < 10u &&
                   *reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10) != 0xFFFFFFFF)
                slot++;
            if (slot >= 10u)
                continue;
            uint32_t *entry = reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10);
            if (g_flag_EB90A8 != 0) {
                entry[3] = 0;
                entry[2] = 0;
                if (slot == 0) {
                    entry[0] = 0x83;
                    entry[1] = 1;
                } else if (slot == 1) {
                    entry[0] = 0x85;
                    entry[1] = 1;
                } else {
                    entry[1] = 0xFFFFFFFF;
                    entry[0] = 0xFFFFFFFF;
                }
            } else {
                entry[0] = value;
                entry[1] = type;
                entry[2] = 0;
                entry[3] = 0;
            }
        }

        if (category == 0 && g_flag_EB90A8 == 0) {
            QueuePush(manager, slotBase, 1);
            QueuePush(manager, slotBase + 1, 1);
            QueuePush(manager, slotBase + 2, 1);
            if (self->m_config_348 != 0) {
                const uint32_t ids[3] = {0, 0x45, 0x52};
                for (uint32_t i = 0; i < 3; i++) {
                    uint32_t slot = 0;
                    while (slot < 10u &&
                           *reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10) != 0xFFFFFFFF)
                        slot++;
                    if (slot >= 10u)
                        continue;
                    uint32_t *entry = reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10);
                    entry[0] = ids[i];
                    entry[1] = 1;
                    entry[2] = 0;
                    entry[3] = 0;
                }
            }
        }

        if (config.m_slotIndex_24 != -1) {
            // 0x006CB3C0 rebuilds the 0xA8EDB8 table; its EDI argument is only
            // echoed back, so the category address is passed as an opaque value.
            RefreshItemCategoryTable(reinterpret_cast<uint32_t>(&category));
            QueuePush(manager, g_table_A8EDB8[config.m_slotIndex_24] + 0xC, 1);
            if (self->m_config_348 != 0) {
                uint32_t slot = 0;
                while (slot < 10u &&
                       *reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10) != 0xFFFFFFFF)
                    slot++;
                if (slot < 10u) {
                    uint32_t *entry = reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10);
                    entry[0] = static_cast<uint32_t>(config.m_slotIndex_24);
                    entry[1] = 1;
                    entry[2] = 0;
                    entry[3] = 0;
                }
            }
        }

        if (g_flag_EB90A8 == 0) {
            uint32_t idx = SelectSlotIndex(self->m_v398, self->m_count_38c);
            if (idx != 0xFFFFFFFF) {
                RefreshItemCategoryTable(reinterpret_cast<uint32_t>(&category));
                QueuePush(manager, g_table_A8EDB8[idx] + 9, 1);
                if (self->m_config_348 != 0) {
                    uint32_t slot = 0;
                    while (slot < 10u &&
                           *reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10) != 0xFFFFFFFF)
                        slot++;
                    if (slot < 10u) {
                        uint32_t *entry = reinterpret_cast<uint32_t *>(globalBase + 0x1E0 + slot * 0x10);
                        entry[0] = idx;
                        entry[1] = 1;
                        entry[2] = 0;
                        entry[3] = 0;
                    }
                }
            }
        }
    }

    // ---- 0x00660C24..0x00660C63: model selector and 0x9E8 -----------------
    int32_t carIndex = static_cast<int32_t>(self->m_config_344);
    if (carIndex >= 0)
        self->m_count_388 = g_table_9BE6BC[carIndex];
    else
        self->m_count_388 = 0;
    if (g_gameMode != 0 || g_counter_EB8FA8 < 1)
        self->m_counter_9e8 = static_cast<uint32_t>(static_cast<int32_t>(config.m_index_10));

    // ---- 0x00660C63..0x00660CBC: clNetGameInput --------------------------
    if (carIndex >= 0) {
        g_liveBlockCount += 1;
        uint32_t netInput = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x10);
        if (netInput == 0) {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(0, 0);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x10, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                0, g_str_EAB8A0, g_str_A10168, 0x51000);
        } else {
            *reinterpret_cast<uint32_t *>(netInput) = 0x009EDD98; // clNetGameInput vtable
            *reinterpret_cast<float *>(netInput + 4) = 0.0f;
            *reinterpret_cast<float *>(netInput + 8) = 0.0f;
            *reinterpret_cast<uint32_t *>(netInput + 0xC) = static_cast<uint32_t>(carIndex);
        }
        self->m_pNetGameInput = netInput;
    }

    // ---- 0x00660CC2..0x00660F64: handle-block replacement ----------------
    // Same code as the covered extent 0x00660CBC reconstructed as
    // clPlayerCar::ReplaceCarHandleBlocks in cont-kart4, with its `second`
    // argument 0 and the carried x87 value 0.0 (fldz before each block).
    if (self->m_config_348 != 0) {
        if (self->m_ptr_890 != 0) {
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(self->m_ptr_890);
            self->m_ptr_890 = 0;
        }
        g_liveBlockCount += 1;
        uint32_t block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x10);
        if (block != 0) {
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<float *>(block + 8) = 1.0f;
            *reinterpret_cast<uint32_t *>(block + 0xC) = 0;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(0, 0);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x10, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                0, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_890 = block;

        uint32_t old = self->m_ptr_894;
        if (old != 0) {
            // fcom 0.0, [old]; test ah, 5; jp: store unless 0.0 >= [old]
            // (less-than or unordered both store).
            float oldValue = *reinterpret_cast<float *>(old);
            if (!(0.0f >= oldValue)) {
                uint32_t holder = reinterpret_cast<uint32_t>(g_gameRoot);
                if (holder != 0) {
                    uint32_t target = *reinterpret_cast<uint32_t *>(holder + 0x4498);
                    if (target != 0)
                        *reinterpret_cast<float *>(target + 0x384) = 0.0f;
                }
            }
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(old);
            self->m_ptr_894 = 0;
        }

        g_liveBlockCount += 1;
        block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x10);
        if (block != 0) {
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<float *>(block + 8) = 1.0f;
            *reinterpret_cast<uint32_t *>(block + 0xC) = 0;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(0, 0);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x10, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                0, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_894 = block;

        old = self->m_ptr_898;
        if (old != 0) {
            uint32_t holder = reinterpret_cast<uint32_t>(g_gameRoot);
            if (holder != 0) {
                uint32_t target = *reinterpret_cast<uint32_t *>(holder + 0x4498);
                if (target != 0) {
                    *reinterpret_cast<float *>(target + 0x38C) = 0.0f;
                    *reinterpret_cast<float *>(target + 0x390) = 0.0f;
                    *reinterpret_cast<float *>(target + 0x394) = 0.0f;
                    *reinterpret_cast<float *>(target + 0x398) = 0.0f;
                }
            }
            g_liveBlockCount -= 1;
            reinterpret_cast<void (*)(uint32_t)>(g_operatorDelete)(old);
            self->m_ptr_898 = 0;
        }

        g_liveBlockCount += 1;
        block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x20);
        if (block != 0) {
            *reinterpret_cast<uint32_t *>(block) = 0;
            *reinterpret_cast<uint32_t *>(block + 4) = 0;
            *reinterpret_cast<uint32_t *>(block + 8) = 0;
            *reinterpret_cast<uint32_t *>(block + 0xC) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x10) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x14) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x18) = 0;
            *reinterpret_cast<uint32_t *>(block + 0x1C) = 0;
        } else {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(0, 0);
            reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                g_str_EAB8A0, g_str_A10178, 0x20, static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                0, g_str_EAB8A0, g_str_A10168, 0x51000);
            block = 0;
        }
        self->m_ptr_898 = block;

        if (g_object_EAEE64 == 0) {
            g_liveBlockCount += 1;
            uint32_t task = reinterpret_cast<uint32_t (*)(uint32_t)>(g_operatorNew_943374)(0x28);
            if (task != 0) {
                task = clGameInput_ctor(task); // this in ESI, returns it
            } else {
                reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_fn_94365C)(0, 0);
                reinterpret_cast<void (*)(const char *, const char *, uint32_t, uint32_t)>(g_fn_9434CC)(
                    g_str_EAB8A0, g_str_A10178, 0x28, static_cast<uint32_t>(g_liveBlockCount));
                reinterpret_cast<void (*)(uint32_t, const char *, const char *, uint32_t)>(g_fn_943658)(
                    0, g_str_EAB8A0, g_str_A10168, 0x51000);
                task = 0;
            }
            g_object_EAEE64 = task;
        }
        self->m_pObject0CEC = g_object_EAEE64;
    }

    // ---- 0x00660F32..0x00660F64 ------------------------------------------
    self->m_n0D28 = 0;
    self->m_b0D2C = 1;
    if (self->m_n0D60 <= 0) {
        void **vtable = *reinterpret_cast<void ***>(self);
        self->m_n0D60 = 0;
        reinterpret_cast<void (*)(clPlayerCar *, uint32_t, float)>(vtable[71])(
            self, 0, g_float_991618);
    }
    self->m_flags_46c &= 0xFF00; // low byte at +0x46C cleared

    // SEH epilogue: [ebp-0x10] held cookie ^ ebp, so the check receives the
    // cookie value again.
    __security_check_cookie(g_securityCookie_A57ABC);
}
}
