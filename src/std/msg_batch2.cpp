// ---------------------------------------------------------------------------
// msg_batch2.cpp - second batch of small msg helpers of the B04-std
// continuation (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "msg_misc2.h"
#include "std_containers.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Map a message kind selector: 0 -> 3, 2 -> 2, everything else -> 1.
// @lift 005F1680
// @branches 3
// @indirect 0
int msg_kind(std::uint32_t value)
{
    if (value == 0)
        return 3;
    if (value == 2)
        return 2;
    return 1;
}
// ---------------------------------------------------------------------------
// Initialise the sub-object at +0x04; on success set the flag at +0x38.
// Register convention: this in edi, one argument in eax.
// @lift 0069C800
// @this edi
// @class Object38
// @branches 1
// @indirect 0
bool object_init(Object38 *self, void *arg)
{
    void *inner = static_cast<char *>(static_cast<void *>(self)) + 4;
    int ok = ctor_849560(self, arg, reinterpret_cast<void *>(0x0069C990), inner);   // 0x00849560
    if (!ok)
        return false;
    self->_Flag = 1;                       // +0x38
    return true;
}
// ---------------------------------------------------------------------------
// Two-level indexed lookup: index tables at 0x00A78B4C and 0x0098FFA0, then
// the object at base + entry*8 + 0xCC and its field at +0x40.
// Register convention: eax = key, ecx = sub-index, [ebp+8] = base,
// [ebp+0xC] = slot.
// @lift 00790BA0
// @branches 0
// @indirect 0
void *get_field_0x40(void *base, std::uint32_t slot, std::uint32_t key, std::uint32_t sub)
{
    std::uint32_t entry = g_indexTableA[key];          // 0x00A78B4C
    std::uint32_t i = sub + entry * 4;
    std::uint32_t j = slot + i * 2 + i;
    std::uint32_t k = g_indexTableB[j];                // 0x0098FFA0
    void *object = *reinterpret_cast<void **>(static_cast<char *>(base) + entry * 8 + 0xCC);
    void *field = *reinterpret_cast<void **>(static_cast<char *>(object) + 0x40);
    std::uint32_t scaled = k + k * 4;
    return static_cast<char *>(field) + scaled * 4;
}
// ---------------------------------------------------------------------------
// Follow four pointers and tail-jump through the vtable slot at +0x70; when
// the last pointer is null return 0.
// @lift 00677040
// @branches 1
// @indirect 0   (the tail jump is dispatch_jmp, not counted by the facts tool)
void *msg_effect_helper(void *object)
{
    void *inner = *reinterpret_cast<void **>(static_cast<char *>(object) + 4);
    void *owner = *reinterpret_cast<void **>(static_cast<char *>(inner) + 0xC);
    std::uint32_t index = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(owner) + 0x8A4);
    void *entry = *reinterpret_cast<void **>(static_cast<char *>(owner) + index * 4 + 0x894);
    void *field = *reinterpret_cast<void **>(static_cast<char *>(entry) + 0x108);
    void *value = *reinterpret_cast<void **>(field);
    if (!value)
        return 0;
    void *vtable = *reinterpret_cast<void **>(value);
    void *target = *reinterpret_cast<void **>(static_cast<char *>(vtable) + 0x70);
    // Tail jump: the callee inherits this frame's arguments and returns to
    // our caller, so its result is returned directly.
    return reinterpret_cast<void *(*)()>(target)();
}
// ---------------------------------------------------------------------------
// One-time message initialisation guarded by the flag at 0x00EC3858, then the
// vtable registration.
// @lift 0076EE90
// @branches 1
// @indirect 0
void msg_game_end()
{
    if (!(g_msgInitFlag & 1)) {             // 0x00EC3858
        g_msgInitFlag |= 1;
        g_msgInitCount = 0;                // 0x00EC3860
        crt_atexit_8C6AED(reinterpret_cast<void (*)()>(0x00942600));   // 0x008C6AED
    }
    msg_register_vtable(3, reinterpret_cast<void *>(0x009F60CC), 8);   // 0x00868D60
}
// ---------------------------------------------------------------------------
// Error report path: guarded by the flag at +0x78, then three dispatches.
// @lift 00609130
// @this esi
// @class MsgSubObject
// @branches 1
// @indirect 0
void msg_error(MsgSubObject *self)
{
    if (self->_Flag)                       // +0x78
        return;
    self->_Flag = 1;                       // +0x78
    name_object_assign(reinterpret_cast<void *>(0x009B2A40), self);   // 0x00402F90
    format_dispatch(self->_FieldA0, reinterpret_cast<void *>(0x009BACD8));   // +0xA0; 0x004B8AB0
    msg_output(self->_Field90, reinterpret_cast<void *>(0x009B5754), -1);    // +0x90; 0x004B9EB0 (ecx = -1)
}
// ---------------------------------------------------------------------------
// clMakeCarBase::set_anchor: fill the 5-word parameter block and apply it.
// @lift 0067C310
// @branches 0
// @indirect 0
void set_anchor()
{
    struct Params {
        std::uint32_t mode;        // +0x00
        std::uint32_t count;       // +0x04
        std::uint16_t flags;       // +0x08
        float zero;                // +0x0C
        float scale;               // +0x10
    } params;
    params.zero = 0.0f;
    params.count = 8;
    params.scale = g_anchorScale;          // 0x00992668
    params.flags = 0;
    params.mode = 6;
    set_anchor_apply(&params);             // 0x0067C350 (argument in edi)
}
// ---------------------------------------------------------------------------
// _Maklocbyte: convert one byte through the _Locinfo state.
// [ebp+8] is the source byte, [ebp+0xC] the _Locinfo.
// @lift 008B65FB
// @branches 0
// @indirect 0
std::uint8_t maklocbyte(std::uint8_t ch, const void *locinfo)
{
    std::uint32_t state = 0;
    std::uint8_t result = 0;
    locinfo_convert_byte(&result, ch, &state, locinfo);   // 0x008B35AA
    return result;
}
// ---------------------------------------------------------------------------
// Mid-entry tail of the message step: save the selector at +0xAC, then format
// through the two-entry table.
// The guest writes the table into its inherited stack frame ([esp+0x10]);
// the facsimile models it as a local array.
// @lift 0060726F
// @this edi
// @class ObjectAC
// @branches 0
// @indirect 0
void msg_step_init(ObjectAC *self, std::uint32_t index)
{
    self->_Index = index;                  // +0xAC
    std::uint32_t table[2] = { 0x009B9A34u, 0x009B9A74u };
    std::uint32_t entry = table[self->_Index];
    msg_error_box(0x64, 0x64, reinterpret_cast<void *>(0x009B9A80), entry);   // 0x00854E70
}
    }
}
