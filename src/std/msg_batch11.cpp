// ---------------------------------------------------------------------------
// msg_batch11.cpp - msg slice of the cont-msg7 continuation (B04-std), part 2.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "msg_misc11.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Entry append variant: 0x79CE30(this) produces the first word of the entry
// and a zero result skips everything.  The context at +0x84 reaches the node
// (+8 -> holder -> +0x70); the entry {result, 0, 0, 1, 1} is stored at the
// index from slot 9 (name 0x9FA6E0).  Finally the context interface at +0x58
// receives slot 5 with (0xF13DC96E, 1).
// @lift 0079CD60
// @this edi   (moved from eax by the prologue)
// @class PopupEntry5
// @branches 2
// @indirect 2
void push_entry_79CD60(PopupEntry5 *self)
{
    void *result = helper_79CE30(self);                         // 0x0079CE30
    if (!result)
        return;
    Node70 *node = self->_Sub84->_Holder8->_Node70;             // +0x84, +0x08, +0x70
    if (node) {
        std::uint32_t index = node->slot9(g_str9FA6E0);         // 0x009FA6E0, vtable byte +0x24
        Entry14 *entry = &node->_Array1C[index];                // +0x1C, 0x14-byte stride
        entry->_Ptr0 = result;
        entry->_F4 = 0.0f;
        entry->_F8 = 0.0f;
        entry->_FC = 1.0f;
        entry->_F10 = 1.0f;
    }
    self->_Sub84->_Interface58._Slot5(0xF13DC96Eu, 1);          // +0x58, vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Update of the object at this+0x0C -> +0x54.  The +0x14/+0x18 words are set
// to 4 and 0x484360 is called on the +0x1148 sub-object with
// (0x9B070C, 1, 0, 0).  When it returns 1, 0x71DA30 decides: non-zero returns
// 1 untouched, zero reports through 0x830E90 (3, 0x9B0E88, 0x9B2338), clears
// the byte at +0x13B4 and calls 0x484AB0(1) before returning 0.  Any other
// 0x484360 result reports and returns 0 without 0x484AB0.
// @lift 006FDDE0
// @this esi   (the target object, loaded from the context)
// @class FadeState
// @extra 0x1148   (only an address taken with lea)
// @branches 2
// @indirect 0
unsigned char fade_update(HolderC *holder)
{
    Ctx54 *ctx = static_cast<Ctx54 *>(holder->_Ctx0C);          // +0x0C
    FadeState *self = ctx->_Target54;                           // +0x54
    self->_Field18 = 4;                                        // +0x18
    self->_Field14 = 4;                                        // +0x14
    std::uint32_t result = helper_484360(&self->_Sub1148, g_table9B070C, 1, 0, 0); // 0x00484360, 0x009B070C
    if (result != 1) {
        error_helper(3, g_msgTable_9B0E88, reinterpret_cast<std::uint32_t>(g_msgTable_9B2338));  // 0x00830E90
        self->_Byte13B4 = 0;                                   // +0x13B4
        return 0;
    }
    if (helper_71DA30() != 0)                                   // 0x0071DA30
        return 1;
    error_helper(3, g_msgTable_9B0E88, reinterpret_cast<std::uint32_t>(g_msgTable_9B2338));      // 0x00830E90
    self->_Byte13B4 = 0;                                       // +0x13B4
    helper_484AB0(1);                                          // 0x00484AB0
    return 0;
}
// ---------------------------------------------------------------------------
// Popup registration, sibling of 007FDE80 / 007FE8F0: same context chain and
// interface at owner+0x58, name buffer offset 0x21C, no reset call, and the
// five slot-5 calls are (0x87058538, 1), (0x31C8810F, 0), (0x4E81DD6D, 1),
// (0x55434B18, 1), (0x1AF1BA9D, 0).
// @lift 007FEDA0
// @this esi   (moved from ecx by the prologue)
// @class MsgState7
// @branches 0
// @indirect 5
void popup_register_7FEDA0(MsgState7 *self)
{
    PopupCtx7 *ctx = self->_SubC04;                             // +0xC04
    record20_rgba_append(const_cast<char *>(g_popupFormat),     // 0x004032E0, 0x009FA928
                         reinterpret_cast<char *>(ctx->_NameOwner4C->_Buf40) + 0x21C); // +0x4C, +0x40
    InterfaceOwner7 *owner = ctx->_InterfaceOwner44;           // +0x44
    owner->_Interface58._Slot5(0x87058538u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x31C8810Fu, 0);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x4E81DD6Du, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x55434B18u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x1AF1BA9Du, 0);                 // vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Rebuilds the text buffer at this+0xDD0 (SEH frame omitted).  An inlined
// byte loop measures the buffer, the text is copied into a stack SSO string,
// a second stack string is built from the 10-char literal at 0x9B2284 and
// handed to 0x850B00 (this in ecx), and the original buffer is finally cleared
// with memset(buffer, 0, 0x100).
// @lift 00468D70
// @this ecx
// @class Owner46
// @extra 0xDD0   (address taken with lea only)
// @delegated 0x10, 0x14   (ecx is reloaded with the stack strings before their SSO headers are written)
// @branches 1
// @indirect 0
void build_text(Owner46 *self)
{
    char *text = self->_TextDD0;                                // +0xDD0
    KeyString first;                                            // [esp], 0x1C-byte SSO string
    first._Capacity14 = 0xF;                                    // +0x14
    first._Size10 = 0;                                          // +0x10
    first._FirstByte0 = 0;                                      // +0x00
    const char *q = text;
    const char *start = text + 1;                                // edi
    char ch;
    do {
        ch = *q++;
    } while (ch != 0);
    string_assign_404BA0(&first, text, static_cast<std::size_t>(q - start)); // 0x00404BA0
    KeyString second;                                           // second stack string
    second._Capacity14 = 0xF;                                   // +0x14
    second._Size10 = 0;                                         // +0x10
    second._FirstByte0 = 0;                                     // +0x00
    string_assign_404BA0(&second, g_str9B2284, 0xA);            // 0x00404BA0, 0x009B2284
    helper_850B00(&second);                                     // 0x00850B00 (this in ecx)
    memset(text, 0, 0x100);                                     // 0x008C6F7E
}
// ---------------------------------------------------------------------------
// One-shot instance bootstrap: the word at 0xEAF98C caches the instance.  When
// empty, 0x94315C(name) creates it; eight interfaces are then created through
// 0x943158(instance, name) and stored at 0xEAF990..0xEAF9AC.  Returns whether
// the instance is set (setne).
// @lift 008704D0
// @this none   (no object register)
// @branches 2
// @indirect 9
unsigned char create_instance()
{
    if (g_instanceEAF98C != 0)                                  // 0x00EAF98C
        return 1;
    g_instanceEAF98C = g_create94315C(g_strA1372C);             // 0x0094315C, 0x00A1372C
    if (g_instanceEAF98C == 0)
        return 0;
    g_ifaceEAF990 = g_create943158(g_instanceEAF98C, g_strA13740); // 0x00943158, 0x00A13740
    g_ifaceEAF994 = g_create943158(g_instanceEAF98C, g_strA13750); // 0x00A13750
    g_ifaceEAF998 = g_create943158(g_instanceEAF98C, g_strA13764); // 0x00A13764
    g_ifaceEAF99C = g_create943158(g_instanceEAF98C, g_strA13778); // 0x00A13778
    g_ifaceEAF9A0 = g_create943158(g_instanceEAF98C, g_strA1378C); // 0x00A1378C
    g_ifaceEAF9A4 = g_create943158(g_instanceEAF98C, g_strA137A0); // 0x00A137A0
    g_ifaceEAF9A8 = g_create943158(g_instanceEAF98C, g_strA137BC); // 0x00A137BC
    g_ifaceEAF9AC = g_create943158(g_instanceEAF98C, g_strA137D0); // 0x00A137D0
    return g_instanceEAF98C != 0;                               // setne
}
// ---------------------------------------------------------------------------
// Builds a timestamp into the text at this+0 through 0x9434C4 (sprintf-like)
// with format 0x9F61E0 and (year % 100, mon + 1, mday, hour, min, sec) from
// localtime() of a time() local.  The word at +0x104 and byte at +0x108 are
// cleared first.  Four words are then copied from 0x9F6250..0x9F625C to
// 0xA5C824..0xA5C830, 0xEAF47C is set to 1, and 13 12-byte records of
// [0xEC3740]+8 get byte +8 = 1 at the indices from the table at 0x9F6260.
// @lift 00771560
// @this esi   (the object; no prologue move)
// @class TimeOwner
// @extra 0x00   (the text buffer is only passed to the sprintf-like call)
// @branches 1
// @indirect 3
TimeOwner *init_timestamp(TimeOwner *self)
{
    std::int32_t now = 0;                                      // [ebp-8]
    self->_Word104 = 0;                                        // +0x104
    self->_Byte108 = 0;                                        // +0x108
    g_time9433AC(&now);                                        // 0x009433AC
    Tm *tm = static_cast<Tm *>(g_localtime9433A0(&now));        // 0x009433A0
    g_sprintf9434C4(self->_Text0, 0x104, g_fmt9F61E0,           // 0x009434C4, 0x009F61E0
                    (tm->_Year14 + 0x76C) % 0x64,              // idiv 0x64
                    tm->_Mon10 + 1,
                    tm->_MdayC, tm->_Hour8, tm->_Min4, tm->_Sec0);
    g_A5C824 = g_9F6250;                                       // 0x00A5C824, 0x009F6250
    g_A5C828 = g_9F6254;                                       // 0x00A5C828, 0x009F6254
    g_A5C82C = g_9F6258;                                       // 0x00A5C82C, 0x009F6258
    g_A5C830 = g_9F625C;                                       // 0x00A5C830, 0x009F625C
    g_EAF47C = 1;                                             // 0x00EAF47C
    TimeTable *table = static_cast<TimeTable *>(g_ptrEC3740);   // 0x00EC3740
    for (std::uint32_t offset = 0; offset < 0x34; offset += 4) {
        std::uint32_t index = g_table9F6260[offset / 4];       // 0x009F6260 (byte-indexed in the lift)
        table->_Array8[index]._Flag8 = 1;                       // +0x08 of the 12-byte record
    }
    return self;
}
// ---------------------------------------------------------------------------
// Initialises element `index` of the 0x58-stride array at this (this in ebx,
// ret 0x10).  The two sub-objects (+0xE4, +0x13C) are constructed and flagged,
// the stack floats land at +0x124 / +0x17C, the ids 0x679 / 0x67A at +0x12C /
// +0x184, and the vtable-slot value (or -1) at +0x134 / +0x18C.  Then
// this+0xE4 and index+2 are recorded at +0xD4 / +0xDC.
// @lift 007300C0
// @this ebx   (the owner, from [ebp+8])
// @class Owner73
// @branches 2
// @indirect 2
void init_element_7300C0(Owner73 *self, std::uint32_t index, float first, float second)
{
    Elem58 *elem = reinterpret_cast<Elem58 *>(
        reinterpret_cast<char *>(self) + index * 0x58);        // imul 0x58
    SubE4b *a = &elem->_SubE4;                                  // +0xE4
    ctor_8EF8D0(a);                                            // 0x008EF8D0
    a->_Byte28 = 1;                                            // +0x28
    a->_Word30 = 1;                                            // +0x30
    elem->_F124 = first;                                       // +0x124
    elem->_W12C = 0x679;                                       // +0x12C
    Sub08b *object = self->_Sub8->_Object0;                      // +0x08
    if (object)
        elem->_W134 = reinterpret_cast<std::uint32_t>(
            object->_Vtbl0->_Slot5C(object, const_cast<void *>(g_9EF8D0))); // vtable byte +0x5C
    else
        elem->_W134 = 0xFFFFFFFFu;                              // or eax, -1
    SubE4b *b = &elem->_Sub13C;                                 // +0x13C
    ctor_8EF8D0(b);                                            // 0x008EF8D0
    b->_Byte28 = 1;                                            // +0x28
    b->_Word30 = 1;                                            // +0x30
    elem->_F17C = second;                                      // +0x17C
    elem->_W184 = 0x67A;                                       // +0x184
    object = self->_Sub8->_Object0;                             // +0x08
    if (object)
        elem->_W18C = reinterpret_cast<std::uint32_t>(
            object->_Vtbl0->_Slot5C(object, const_cast<void *>(g_9EF8D0))); // vtable byte +0x5C
    else
        elem->_W18C = 0xFFFFFFFFu;                              // or eax, -1
    self->_PtrD4 = reinterpret_cast<void *>(
        reinterpret_cast<char *>(self) + 0xE4);                 // +0xD4 = &element-0 sub-object
    self->_ValueDC = index + 2;                                 // +0xDC
}
// ---------------------------------------------------------------------------
// Formats the global counter at 0xA7AF28 into the buffer (no object register).
// -1 writes an empty string.  Otherwise the value is split by the lift's magic
// divisions: centis = value / 10, hours = centis / 60, days = hours / 24, and
// sprintf(buffer, 0x9EE7E8, days, hours % 24, centis % 60, value % 10) is
// called through 0x9434CC.
// @lift 0071DD60
// @this none   (no object register)
// @branches 1
// @indirect 1
void format_time(char *buffer)
{
    std::uint32_t value = g_A7AF28;                             // 0x00A7AF28
    if (value == 0xFFFFFFFFu) {
        *buffer = 0;
        return;
    }
    std::uint32_t centis = value / 10;                          // magic 0x66666667 in the lift
    std::uint32_t hours = centis / 60;                          // magic 0x88888889 in the lift
    std::uint32_t days = hours / 24;                            // magic 0x2AAAAAAB in the lift
    g_format9434CC(buffer, g_fmt9EE7E8,                         // 0x009434CC, 0x009EE7E8
                    days,
                    hours - days * 24,                         // hours % 24
                    centis - hours * 60,                       // centis % 60
                    value - centis * 10);                      // value % 10
}
// ---------------------------------------------------------------------------
// Node factory sibling of 008ED690 with vtable 0xA15098.  On allocation
// failure clears *out (edi, nullable) and returns 0x80000004.  Otherwise the
// node is initialised, 0x8EC520 runs (this in ecx, the stack argument in eax);
// a non-null result runs vtable slot 0 with 0, calls 0x8ED470, clears *out and
// is returned.  A null result reports 0x8ECD90(0xF), stores the node in *out
// and returns 0.
// @lift 008ED600
// @this esi   (the node, moved from eax after the allocation)
// @class Node38
// @extra 0x00   (the vtable store has no displacement)
// @branches 3
// @indirect 1
std::uint32_t node_factory_8ED600(void *arg, Node38 **out)
{
    Node38 *node = static_cast<Node38 *>(global_hook_dispatch(0x38)); // 0x008ED5A0
    if (!node) {
        if (out)
            *out = 0;
        return 0x80000004u;
    }
    node->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    node->_Word8 = reinterpret_cast<void *>(0xFFFFFFFFu);      // +0x08
    node->_WordC = 0;                                         // +0x0C
    node->_Word10 = 0;                                        // +0x10
    node->_Word14 = 0;                                        // +0x14
    node->_Word18 = 0;                                        // +0x18
    node->_Word20 = 0;                                        // +0x20
    node->_Word1C = 0;                                        // +0x1C
    node->_Word28 = 0;                                        // +0x28
    node->_Word24 = 0;                                        // +0x24
    node->_Byte2C = 0;                                        // +0x2C
    node->_Vtbl0 = g_vt_A15098;                                // +0x00, 0x00A15098
    node->_Byte34 = 0;                                        // +0x34
    void *result = helper_8EC520(node, arg);                    // 0x008EC520 (ecx = node, eax = arg)
    if (!result) {
        audio_registry_insert_008ECD90(node, 0xF);             // 0x008ECD90 (this still the node)
        *out = node;
        return 0;
    }
    reinterpret_cast<Node38Vtbl *>(node->_Vtbl0)->_Slot0(node, 0); // vtable byte +0x00
    helper_8ED470(node);                                       // 0x008ED470
    *out = 0;
    return reinterpret_cast<std::uint32_t>(result);            // eax = the 0x8EC520 result
}
    }
}
