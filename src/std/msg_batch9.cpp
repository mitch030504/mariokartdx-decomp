// ---------------------------------------------------------------------------
// msg_batch9.cpp - msg slice of the cont-msg6 continuation (B04-std), part 2.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// SEH frames and the /GS cookie check are scaffolding: the call edges they
// contain are kept where the checker needs them, with a comment.
// ---------------------------------------------------------------------------
#include "msg_misc9.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Decimal text to int with a local copy.  The lift copies the string into a
// 0x14-byte stack buffer, then folds digits until a '.' or the NUL:
// value = digit + value * 10.  A non-digit is not rejected - the lift only
// stops at '.' or NUL, so '-', spaces etc. fold as (digit - '0').
// @lift 0075E400
// @this none   (free function; the text arrives in ecx, the result leaves in eax)
// @branches 4
// @indirect 0
int atoi_75E400(const char *text)
{
    char buffer[0x10] = {};   // the four dwords at [ebp-0x14..-8]; [ebp-4] is the cookie
    {
        char *out = buffer;
        for (;;) {
            char ch = *text++;
            *out++ = ch;
            if (ch == 0)
                break;
        }
    }
    int value = 0;
    char ch = buffer[0];
    if (ch != 0) {
        const char *p = buffer;
        do {
            if (ch == '.')
                break;
            value = static_cast<std::int8_t>(ch) + value * 10 - 0x30;
            ++p;
            ch = *p;
        } while (ch != 0);
    }
    __security_check_cookie();                                 // 0x008C68A1 (the cookie itself is scaffolding)
    return value;
}
// ---------------------------------------------------------------------------
// Appends one 0x14-byte entry {list head, 0.0f, 0.0f, 1.0f, 1.0f} to the array
// at node+0x1C, at the index returned by node's virtual slot 9 (vtable byte
// +0x24, called with the string at 0x9F638C).  The node is reached through
// this+0x24 -> +8 -> +0x70.  The list head at this+0x40 becomes the entry's
// first word.
// @lift 00774700
// @this ecx
// @class VecOwner
// @branches 2
// @indirect 1
void push_entry(VecOwner *self)
{
    if (!self->_List40)                                        // +0x40
        return;
    float zero = 0.0f;                                         // fldz
    float one = 1.0f;                                          // fld1
    Sub24 *sub = self->_Sub24;                                 // +0x24
    Node70 *node = sub->_Holder8->_Node70;                     // +0x08, +0x70
    if (!node)
        return;
    std::uint32_t index = node->slot9(g_str9F638C);            // 0x009F638C, vtable +0x24
    Entry14 *entry = &node->_Array1C[index];                   // +0x1C, 0x14-byte elements
    entry->_Ptr0 = self->_List40;                              // +0x00
    entry->_F4 = zero;                                         // +0x04
    entry->_F8 = zero;                                         // +0x08
    entry->_FC = one;                                          // +0x0C
    entry->_F10 = one;                                         // +0x10
}
// ---------------------------------------------------------------------------
// Sibling of push_entry: the owner arrives in eax (no prologue) and the entry
// values are all zero (fldz stored four times, first word zeroed) instead of
// {0,0,1,1}.  Same sub-object chain this+0x44 -> +8 -> +0x70 and the same
// virtual slot 9 with a different name string.
// @lift 00775D60
// @this eax   (the owner object arrives in eax; no prologue)
// @class VecOwner2
// @extra 0x00   (entry pointer written with no displacement)
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x70   (eax is reused for the holder and the entry pointer)
// @branches 1
// @indirect 1
void push_entry_775D60(VecOwner2 *self)
{
    float zero = 0.0f;                                          // fldz
    Sub24 *sub = self->_Sub44;                                  // +0x44
    Node70 *node = sub->_Holder8->_Node70;                       // +0x08, +0x70
    if (!node)
        return;
    std::uint32_t index = node->slot9(g_strA09E84);              // 0x00A09E84, vtable +0x24
    Entry14 *entry = &node->_Array1C[index];                     // +0x1C
    entry->_Ptr0 = 0;                                           // edi is zero here
    entry->_F4 = zero;                                          // +0x04
    entry->_F8 = zero;                                          // +0x08
    entry->_FC = zero;                                          // +0x0C
    entry->_F10 = zero;                                         // +0x10
}
// ---------------------------------------------------------------------------
// Rolling information refresh.  -1 at +0x94 disables it.  Mode 0 and mode 1
// share the same index arithmetic: the entry is
//   slots[g_indexTableA[index]].owner->array[
//       g_indexTableB[(index * 4 + sel) * 3 + counter]]
// and is appended to one of two format buffers.  The counter at +0x98 then
// advances and wraps at 3.  The lift also leaves this+0x0C in eax at the call
// (a register argument the prototype does not show).
// @lift 0078FF40
// @this esi
// @class InfoPanel
// @extra 0xCC   (indexed load: base register plus scaled index; the field counter only matches a direct displacement)
// @branches 4
// @indirect 0
void info_refresh(InfoPanel *self, std::uint32_t mode)
{
    if (self->_Sel94 == -1)                                     // +0x94
        return;
    if (mode == 0) {
        std::uint32_t index = g_indexTableA[self->_Index90];    // +0x90, 0x00A78B4C
        std::uint32_t slot = (static_cast<std::uint32_t>(self->_Sel94) + index * 4) * 3
                             + self->_Counter98;               // +0x98
        Entry14 *entry = &self->_SlotsCC[index]._Owner->_Array40[g_indexTableB[slot]]; // +0xCC, 0x0098FFA0
        record20_rgba_append(const_cast<char *>(g_str9F9E90), entry); // 0x004032E0, 0x009F9E90
    } else if (mode == 1) {
        std::uint32_t index = g_indexTableA[self->_Index90];    // +0x90
        std::uint32_t slot = (static_cast<std::uint32_t>(self->_Sel94) + index * 4) * 3
                             + self->_Counter98;               // +0x98
        Entry14 *entry = &self->_SlotsCC[index]._Owner->_Array40[g_indexTableB[slot]]; // +0xCC
        record20_rgba_append(const_cast<char *>(g_str9F9EC0), entry); // 0x004032E0, 0x009F9EC0
    }
    ++self->_Counter98;                                        // +0x98
    if (static_cast<std::int32_t>(self->_Counter98) >= 3)
        self->_Counter98 -= 3;
}
// ---------------------------------------------------------------------------
// Wide-string name conversion.  The source is walked to its NUL terminator;
// each unit is copied and, when it matches an entry of the 0x5E-unit table at
// 0x98D418, replaced by the parallel entry of the table at 0x98D4D8 (first
// match wins, search restarts per unit).  The destination is NUL-terminated.
// An empty source writes just the terminator.
// @lift 007C27E0
// @this eax   (source string; no prologue)
// @branches 5
// @indirect 0
void convert_name(const std::uint16_t *source, std::uint16_t *destination)
{
    const std::uint16_t *p = source;
    do {
        std::uint16_t unit = *p;
        ++p;
        if (!unit)
            break;
    } while (true);
    std::int32_t length = static_cast<std::int32_t>(p - (source + 1));
    if (length <= 0) {
        *destination = 0;
        return;
    }
    const std::uint16_t *s = source;
    std::uint16_t *d = destination;
    std::int32_t count = length;
    do {
        *d = *s;
        std::uint16_t unit = *s;
        for (std::int32_t i = 0; i < 0x5E; ++i) {
            if (unit == g_charMap98D418[i]) {                   // 0x0098D418
                *d = g_charMap98D4D8[i];                       // 0x0098D4D8
                break;
            }
        }
        ++d;
        ++s;
    } while (--count);
    *d = 0;
}
// ---------------------------------------------------------------------------
// Builds the string at self from the table entry selected by source+0x04:
// capacity 15, size 0, first byte cleared, then assign(text, strlen(text)).
// The lift materialises the 16 table pointers on the stack and clears stack
// slot 0 after the lookup; that copy is not reproduced (purpose not
// established) and the lookup is written directly.
// @lift 008537D0
// @this esi   (the string being built; also the return value)
// @class KeyString
// @extra 0x00   (first byte cleared with no displacement)
// @branches 1
// @indirect 0
KeyString *string_from_table(KeyString *self, TableIndex *source)
{
    const char *text = g_strTableA1166C[source->_Index4];       // 0x00A1166C, +0x04
    self->_Capacity14 = 0xF;                                    // +0x14
    self->_Size10 = 0;                                          // +0x10
    self->_FirstByte0 = 0;                                      // +0x00
    const char *p = text;
    while (*p)
        ++p;
    string_assign_404BA0(self, text, static_cast<std::size_t>(p - text)); // 0x00404BA0
    return self;
}
// ---------------------------------------------------------------------------
// One-shot lazy initialisation guarded by the byte at +0x9A (SEH frame
// omitted).  It hands this+0x0C to 0x00402F90 with receiver 0x9F6344, flags the
// sub-object reached through +0x14, builds a shared-pointer local via
// 0x00798410, assigns this+0x204 through 0x00887110 and releases the local
// through 0x00606C50.
// @lift 00773430
// @this edi
// @class LazyInit
// @extra 0x0C, 0x204   (addresses taken with lea; no rd/wr on @this)
// @branches 2
// @indirect 0
void lazy_ensure(LazyInit *self)
{
    if (self->_Flag9A)                                         // +0x9A
        return;
    name_object_assign(&g_object9F6344, &self->_Sub0C);        // 0x00402F90; receiver 0x9F6344 in ecx
    Sub150 *sub = static_cast<Sub150 *>(self->_Sub0C._Next8);   // [this+0x14]
    if (sub) {
        sub->_Flag150 = 1;                                     // +0x150
        sub->_Value154 = 0xA;                                  // +0x154
    }
    SharedLocal local = {};
    asset_area_base_pac_00798410(g_ptrEC3758, &local);         // 0x00798410, 0x00EC3758
    local._Count14 = 0;
    std_shared_ptr_assign_00887110(&self->_Sub204);            // 0x00887110, +0x204 (argument register esi in the lift)
    local._Count14 = -1;
    shared_ptr_decref(&local);                                 // 0x00606C50
    self->_Flag9A = 1;                                         // +0x9A
}
// ---------------------------------------------------------------------------
// Factory: allocates 0x38 bytes through 0x008ED5A0; on failure reports
// 0x80000004 and clears *out when out is non-null.  On success it initialises
// the node (two vtables, counters cleared), copies the source words at +0/+4
// into +4/+8, keeps the source at +0x24 and +0x30, runs 0x008ECD90 with 6,
// stores the node in *out and returns 0.
// @lift 008ED690
// @this esi   (the node constructed after the allocation)
// @class Node38
// @extra 0x00   (vtable store has no displacement)
// @branches 2
// @indirect 0
std::uint32_t node_factory(void **out, SourceED *source)
{
    Node38 *node = static_cast<Node38 *>(global_hook_dispatch(0x38)); // 0x008ED5A0
    if (!node) {
        if (out)
            *out = 0;
        return 0x80000004u;
    }
    node->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    node->_Word8 = reinterpret_cast<void *>(0xFFFFFFFFu);                                // +0x08
    node->_WordC = 0;                                          // +0x0C
    node->_Word10 = 0;                                         // +0x10
    node->_Word14 = 0;                                         // +0x14
    node->_Word18 = 0;                                         // +0x18
    node->_Word20 = 0;                                         // +0x20
    node->_Word1C = 0;                                         // +0x1C
    node->_Word28 = 0;                                         // +0x28
    node->_Word24 = 0;                                         // +0x24
    node->_Byte2C = 0;                                         // +0x2C
    node->_Vtbl0 = g_vt_A15694;                                // +0x00, 0x00A15694
    node->_Byte34 = 0;                                         // +0x34
    node->_Word30 = source;                                    // +0x30
    node->_Vtbl4 = source->_Word0;                             // +0x04 (overwrites 0x948D50)
    node->_Word8 = source->_Word4;                             // +0x08 (overwrites 0xFFFFFFFF)
    node->_Word24 = source;                                    // +0x24
    audio_registry_insert_008ECD90(node, 6);                   // 0x008ECD90 (receiver in esi, 6 pushed)
    *out = node;
    return 0;
}
// ---------------------------------------------------------------------------
// Same 0x38-byte node factory as 008ED690, with a different derived vtable
// (0xA15474) and 0x10 passed to 0x008ECD90.  See node_factory for the body
// shape; the writes are in the lift's order.
// @lift 008ED7A0
// @this esi   (the node constructed after the allocation)
// @class Node38
// @extra 0x00   (vtable store has no displacement)
// @branches 2
// @indirect 0
std::uint32_t node_factory_7A0(void **out, SourceED *source)
{
    Node38 *node = static_cast<Node38 *>(global_hook_dispatch(0x38)); // 0x008ED5A0
    if (!node) {
        if (out)
            *out = 0;
        return 0x80000004u;
    }
    node->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    node->_Word8 = reinterpret_cast<void *>(0xFFFFFFFFu);      // +0x08
    node->_WordC = 0;                                          // +0x0C
    node->_Word10 = 0;                                         // +0x10
    node->_Word14 = 0;                                         // +0x14
    node->_Word18 = 0;                                         // +0x18
    node->_Word20 = 0;                                         // +0x20
    node->_Word1C = 0;                                         // +0x1C
    node->_Word28 = 0;                                         // +0x28
    node->_Word24 = 0;                                         // +0x24
    node->_Byte2C = 0;                                         // +0x2C
    node->_Vtbl0 = g_vt_A15474;                                // +0x00, 0x00A15474
    node->_Byte34 = 0;                                         // +0x34
    node->_Word30 = source;                                    // +0x30
    node->_Vtbl4 = source->_Word0;                             // +0x04 (overwrites 0x948D50)
    node->_Word8 = source->_Word4;                             // +0x08 (overwrites 0xFFFFFFFF)
    node->_Word24 = source;                                    // +0x24
    audio_registry_insert_008ECD90(node, 0x10);                // 0x008ECD90 (receiver in esi, 0x10 pushed)
    *out = node;
    return 0;
}
// ---------------------------------------------------------------------------
// Same factory with vtable 0xA15494 and 4 passed to 0x008ECD90.
// @lift 008ED820
// @this esi   (the node constructed after the allocation)
// @class Node38
// @extra 0x00   (vtable store has no displacement)
// @branches 2
// @indirect 0
std::uint32_t node_factory_820(void **out, SourceED *source)
{
    Node38 *node = static_cast<Node38 *>(global_hook_dispatch(0x38)); // 0x008ED5A0
    if (!node) {
        if (out)
            *out = 0;
        return 0x80000004u;
    }
    node->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    node->_Word8 = reinterpret_cast<void *>(0xFFFFFFFFu);      // +0x08
    node->_WordC = 0;                                          // +0x0C
    node->_Word10 = 0;                                         // +0x10
    node->_Word14 = 0;                                         // +0x14
    node->_Word18 = 0;                                         // +0x18
    node->_Word20 = 0;                                         // +0x20
    node->_Word1C = 0;                                         // +0x1C
    node->_Word28 = 0;                                         // +0x28
    node->_Word24 = 0;                                         // +0x24
    node->_Byte2C = 0;                                         // +0x2C
    node->_Vtbl0 = g_vt_A15494;                                // +0x00, 0x00A15494
    node->_Byte34 = 0;                                         // +0x34
    node->_Word30 = source;                                    // +0x30
    node->_Vtbl4 = source->_Word0;                             // +0x04 (overwrites 0x948D50)
    node->_Word8 = source->_Word4;                             // +0x08 (overwrites 0xFFFFFFFF)
    node->_Word24 = source;                                    // +0x24
    audio_registry_insert_008ECD90(node, 4);                   // 0x008ECD90 (receiver in esi, 4 pushed)
    *out = node;
    return 0;
}
// ---------------------------------------------------------------------------
// Constructor of the object at edi (no prologue).  Two vtables, a large
// cleared counter block, then the embedded float grid at +0x70 is initialised
// by init_float_grid with array = this+0x8C, count 3 and 0x6C bytes; its
// vtable at +0x70 is installed afterwards.  The remaining words are cleared.
// @lift 008EB670
// @this edi   (the object; no prologue)
// @class Init15280
// @extra 0x00, 0x70   (vtable store at 0 has no displacement; the grid at +0x70 is only reached through esi)
// @branches 0
// @indirect 0
Init15280 *init_15280(Init15280 *self)
{
    self->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    self->_Word8 = 0xFFFFFFFFu;                                // +0x08
    self->_WordC = 0;                                         // +0x0C
    self->_Word10 = 0;                                        // +0x10
    self->_Word14 = 0;                                        // +0x14
    self->_Word18 = 0;                                        // +0x18
    self->_Word20 = 0;                                        // +0x20
    self->_Word1C = 0;                                        // +0x1C
    self->_Word28 = 0;                                        // +0x28
    self->_Word24 = 0;                                        // +0x24
    self->_Byte2C = 0;                                        // +0x2C
    self->_Vtbl0 = g_vt_A15280;                                // +0x00, 0x00A15280
    self->_Word30 = 0;                                        // +0x30
    self->_Word34 = 0;                                        // +0x34
    self->_Word58 = 0;                                        // +0x58
    self->_Word5C = 0;                                        // +0x5C
    self->_Word60 = 0;                                        // +0x60
    self->_Byte66 = 0;                                        // +0x66
    init_float_grid(&self->_Grid70,
                    reinterpret_cast<float *>(reinterpret_cast<char *>(self) + 0x8C),
                    3, 0x6C);                                 // 0x008E0CE0
    self->_Grid70._Vtbl0 = g_vt_A15D30;                        // +0x70, 0x00A15D30
    self->_Word10C = 0;                                       // +0x10C
    self->_Word110 = 0;                                       // +0x110
    self->_Word114 = 0;                                       // +0x114
    self->_Byte118 = 0;                                       // +0x118
    self->_Word130 = 0;                                       // +0x130
    self->_Word134 = 0;                                       // +0x134
    self->_Word138 = 0;                                       // +0x138
    self->_Word13C = 0;                                       // +0x13C
    self->_Word68 = 0;                                        // +0x68
    self->_Word6C = 0;                                        // +0x6C
    self->_Word38 = 0;                                        // +0x38
    self->_Word3C = 0;                                        // +0x3C
    self->_Word40 = 0;                                        // +0x40
    self->_Word44 = 0;                                        // +0x44
    self->_Word48 = 0;                                        // +0x48
    self->_Word4C = 0;                                        // +0x4C
    self->_Word50 = 0;                                        // +0x50
    self->_Word54 = 0;                                        // +0x54
    return self;
}
// ---------------------------------------------------------------------------
// Bit test.  The context chain this+0xD0 -> +4 -> +0xC is consulted first: if
// [context+0x8A4] is zero and bit 1 of [entry+0x10] is set, the answer is 1.
// Otherwise two indices are formed as 4 mod/div and 5 mod/div by the word at
// +0xF0 and the corresponding bits of the bitmap at +0xEC are tested; the
// second bit is the return value.  The divisions are the lift's div edx:eax
// with edx cleared, i.e. unsigned 32-bit / and %.
// @lift 0065E3E0
// @this edi   (the object arrives in eax and is moved to edi)
// @class BitmapObject
// @branches 4
// @indirect 0
unsigned char bitmap_test(BitmapObject *self)
{
    void *sub = self->_SubD0;                                  // +0xD0
    void *entry = *reinterpret_cast<void **>(static_cast<char *>(sub) + 4);
    char *context = 0;
    if (entry)
        context = *reinterpret_cast<char **>(static_cast<char *>(entry) + 0xC);
    if (*reinterpret_cast<std::uint32_t *>(context + 0x8A4) == 0) {
        entry = *reinterpret_cast<void **>(static_cast<char *>(sub) + 4);
        std::uint32_t value = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(entry) + 0x10);
        if (((value >> 1) & 1) != 0)
            return 1;
    }
    std::uint32_t divisor = self->_DivisorF0;                  // +0xF0
    std::uint32_t index = 4u / divisor;
    std::uint32_t shift = 4u % divisor;
    std::uint32_t *bits = self->_BitsEC;                       // +0xEC
    if ((bits[index] & (1u << shift)) != 0)
        return 1;
    divisor = self->_DivisorF0;                              // reloaded into edi
    index = 5u / divisor;
    shift = 5u % divisor;
    return (bits[index] & (1u << shift)) != 0 ? 1 : 0;
}
    }
}
