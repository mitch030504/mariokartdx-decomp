// ---------------------------------------------------------------------------
// msg_batch3.cpp - third batch of small msg helpers of the B04-std
// continuation (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "msg_misc3.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// State-dependent message dispatch: state 1 -> (0x00995F4C, 2, 1),
// state 2 -> (0x00995C70, 1, 1), anything else does nothing.
// @lift 00678590
// @this ecx
// @class Object15C
// @branches 2
// @indirect 0
void msg_don_hero(Object15C *self)
{
    std::uint32_t state = self->_State;     // +0x15C
    if (state == 1) {
        msg_don_hero_impl(self, reinterpret_cast<void *>(0x00995F4C), 2, 1);   // 0x00678BD0
        return;
    }
    if (state == 2)
        msg_don_hero_impl(self, reinterpret_cast<void *>(0x00995C70), 1, 1);   // 0x00678BD0
}
// ---------------------------------------------------------------------------
// True when the owner has a live entry, the global state has the 0x100 flag,
// and the entry's callback at +0x10 reports true.
// @lift 006CAF50
// @branches 3
// @indirect 1
bool msg_active()
{
    void *owner = g_msgOwner;                        // 0x00EAEE60
    if (!*reinterpret_cast<std::uint32_t *>(static_cast<char *>(owner) + 0xC))
        return false;
    void *state = g_msgState;                        // 0x00EC29F4
    void *inner = *reinterpret_cast<void **>(static_cast<char *>(state) + 0x10);
    if (!(*reinterpret_cast<std::uint32_t *>(static_cast<char *>(inner) + 0x7C) & 0x100u))
        return false;
    void *object = *reinterpret_cast<void **>(owner);
    void *callback = *reinterpret_cast<void **>(static_cast<char *>(object) + 0x10);
    bool ok = reinterpret_cast<bool (*)()>(callback)();
    return ok;
}
// ---------------------------------------------------------------------------
// Clear the state byte at +0xCE when the state query reports 2 or 4.
// @lift 00793170
// @this esi
// @class ObjectCE
// @branches 3
// @indirect 1
bool msg_state_clear(ObjectCE *self)
{
    if (self->_State != 1)                          // +0xCE
        return false;
    void *table = self->_Table;                     // +0x64
    int (*query)(void *, std::uint32_t) =
        *reinterpret_cast<int (**)(void *, std::uint32_t)>(static_cast<char *>(table) + 0x20);
    std::uint32_t result = static_cast<std::uint32_t>(query(&self->_Table, 0x41490FEFu));
    if (static_cast<std::uint8_t>(result) != 2 && static_cast<std::uint8_t>(result) != 4)
        return false;
    self->_State = 0;                              // +0xCE
    return true;
}
// ---------------------------------------------------------------------------
// Prepend a two-word facet node to the list at 0x00AAA59C; a failed
// allocation stores null in the list head (as the lift does).
// @lift 008B3008
// @branches 1
// @indirect 0
void facet_register(void *facet)
{
    void **node = static_cast<void **>(operator_new(8));   // 0x00830CA0
    if (node) {
        node[0] = g_facetList;                  // 0x00AAA59C
        node[1] = facet;
    }
    g_facetList = node;                        // 0x00AAA59C
}
// ---------------------------------------------------------------------------
// Static initialiser: zero the words, install the vtable/field constants, then
// run the constructor helper on the sub-object at +0x38.
// @lift 008F0250
// @this edx
// @class StaticInit
// @extra 0x38, 0x0   (sub-object through lea; vptr at offset 0 has no displacement)
// @branches 0
// @indirect 0
StaticInit *init_static(StaticInit *self)
{
    self->_Field0C = 0;                     // +0x0C
    self->_Field10 = 0;                     // +0x10
    self->_Field14 = 0;                     // +0x14
    self->_Field18 = 0;                     // +0x18
    self->_Field20 = 0;                     // +0x20
    self->_Field1C = 0;                     // +0x1C
    self->_Field28 = 0;                     // +0x28
    self->_Field24 = 0;                     // +0x24
    self->_Field2C = 0;                     // +0x2C
    self->_Field30 = 0;                     // +0x30
    self->_Field34 = 0;                     // +0x34
    self->_Field04 = reinterpret_cast<void *>(0x00948D50);   // +0x04
    self->_Field08 = 0xFFFFFFFFu;           // +0x08
    self->_Vptr = reinterpret_cast<void *>(0x00A156B8);      // +0x00
    helper_8DB310(&self->_Field38);         // 0x008DB310 (argument in eax)
    return self;
}
// ---------------------------------------------------------------------------
// Message COM helper: fill the 8-byte entry at self+index*8 and call the COM
// routine; on success record the index and the state 2.
// @lift 00601510
// @this edi
// @class Object100
// @branches 1
// @indirect 1
std::uint32_t msg_com_helper(Object100 *self, std::uint32_t index)
{
    struct Entry {
        std::uint32_t _Word0;          // +0x00
        std::uint32_t _Word4;          // +0x04
    };
    Entry *entry = reinterpret_cast<Entry *>(reinterpret_cast<char *>(self) + index * 8);
    entry->_Word0 = 0xFFFFFFFFu;
    entry->_Word4 = 2;
    std::uint32_t result = g_comCall(index, reinterpret_cast<void *>(0x006012C0), entry);   // [0x0094373C]
    if (result == 1) {
        self->_Field100 = 2;               // +0x100
        self->_FieldFC = index;            // +0xFC
        return result;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// Read the 0x2000000 flag of the global object's +0x48 word.
// @lift 00606F40
// @branches 2
// @indirect 0
bool get_field_0x48()
{
    void *object = g_someObject;           // 0x00EAF498
    if (!object)
        return false;
    std::uint32_t word = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(object) + 0x48);
    return (word & 0x2000000u) != 0;
}
// ---------------------------------------------------------------------------
// Localisation setup: lookup call, then a conversion call with the 0x10 size.
// @lift 0076D340
// @branches 0
// @indirect 2
void msg_japanese(void *arg0, void *arg1)
{
    g_lookup_943368(0, reinterpret_cast<void *>(0x009BA8C8));   // [0x00943368]
    std::uint32_t local = 0;
    g_convert_943398(&local, arg1, 0x10, arg0, -1);             // [0x00943398]
}
// ---------------------------------------------------------------------------
// State predicate: both flags set and the state query reports 2 or 4.
// @lift 007AE080
// @this ecx
// @class ObjectCE2
// @branches 4
// @indirect 1
bool msg_state_is_2_or_4(ObjectCE2 *self)
{
    if (!self->_FlagB0)                     // +0xB0
        return false;
    if (!self->_FlagB4)                     // +0xB4
        return false;
    void *table = self->_Table;             // +0x94
    int (*query)(void *, std::uint32_t) =
        *reinterpret_cast<int (**)(void *, std::uint32_t)>(static_cast<char *>(table) + 0x20);
    std::uint32_t result = static_cast<std::uint32_t>(query(&self->_Table, 0x5966E3D4u));
    return static_cast<std::uint8_t>(result) == 2 || static_cast<std::uint8_t>(result) == 4;
}
    }
}
