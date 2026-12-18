// ---------------------------------------------------------------------------
// msg_batch14.cpp - msg slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_misc14.h"
namespace mkdx {
    namespace stdx {
// 0x004032E0 (owner in eax, format and value on the stack).
void record20_rgba_append(void *owner, const void *format, const void *value);
// 0x00854E70 (already shaped in msg_misc2.h).
void msg_error_box(std::uint32_t width, std::uint32_t height,
                   void *text, std::uint32_t entry);
// Message text addresses shared with 00606F70; declared in msg_batch19.h but
// repeated here to avoid its include chain in this translation unit.
extern char g_msg9B9A34[];   // 0x009B9A34
extern char g_msg9B9A74[];   // 0x009B9A74
extern char g_msg9B9A80[];   // 0x009B9A80
// ---------------------------------------------------------------------------
// Message swtex setup, shared tail of 0x00607220 (the branch at 0x00607237
// jumps to 0x0060727A).  This block has no prologue: edi is the object, and
// the epilogue pops ebx/esi/edi plus ebp from the head part's frame.  The
// scratch words at [esp+0x10]/[esp+0x14] belong to that frame too and are
// modelled as a local table.
//  - interface = [edi+0xA4]+0x58; its vtable slot +0x14 is called with five
//    different magics: first (0xA6ED9BE, 0), then (0xB3C0C070, arg),
//    (0x887797AD, arg), (0x371D2BB2, arg) and at the end (0x2A509249, arg),
//    where arg = g_indexSource9434D0() % 4 (signed modulo idiom);
//  - 0x00797900(g_uiOwnerEC3758, &table) then 0x00606C50(&table);
//  - the 0x14-stride array at [[0x797900 result]+0x40] is indexed by arg and
//    its element is appended to the 0x9B9A94 format record printed on
//    [edi+0xA4] (owner in eax);
//  - [edi+0xAC] is set to 1 and table[1] is passed with (100, 100, 0x9B9A80)
//    to 0x00854E70.
// @lift 0060727A
// @this edi   (object arrives in edi from the head part)
// @class MsgSwtexObj
// @branches 1
// @indirect 6
void msg_swtex_setup_tail(MsgSwtexObj *self)
{
    MsgIface58 *iface = reinterpret_cast<MsgIface58 *>(
        static_cast<char *>(self->_OwnerA4) + 0x58);          // +0xA4, +0x58
    iface->_Vtbl0->_Slot14(iface, 0xA6ED9BEu, 0);              // vtable +0x14
    std::uint32_t value = g_indexSource9434D0();               // 0x009434D0
    std::uint32_t arg = value & 0x80000003u;                    // signed % 4 idiom
    if (static_cast<std::int32_t>(arg) < 0) {
        --arg;
        arg |= 0xFFFFFFFCu;
        ++arg;
    }
    iface->_Vtbl0->_Slot14(iface, 0xB3C0C070u, arg);           // vtable +0x14
    iface->_Vtbl0->_Slot14(iface, 0x887797ADu, arg);           // vtable +0x14
    iface->_Vtbl0->_Slot14(iface, 0x371D2BB2u, arg);           // vtable +0x14

    void *table[2];                                           // [esp+0x10]
    void *lookup = *static_cast<void **>(
        sub_797900(g_uiOwnerEC3758, table));                   // 0x00797900
    sub_606C50(table);                                        // 0x00606C50
    void *array = *reinterpret_cast<void **>(
        static_cast<char *>(lookup) + 0x40);                   // +0x40
    void *element = static_cast<char *>(array) + arg * 0x14;   // [ecx + eax*4]
    record20_rgba_append(self->_OwnerA4,                       // +0xA4, eax
                         reinterpret_cast<void *>(0x009B9A94),
                         element);                            // 0x004032E0
    iface->_Vtbl0->_Slot14(iface, 0x2A509249u, arg);           // vtable +0x14
    self->_ModeAC = 1;                                        // +0xAC
    std::uint32_t index = self->_ModeAC;                       // +0xAC
    table[0] = g_msg9B9A34;                                   // [esp+0x10], 0x009B9A34
    table[1] = g_msg9B9A74;                                   // [esp+0x14], 0x009B9A74
    msg_error_box(0x64, 0x64, g_msg9B9A80,
                  reinterpret_cast<std::uint32_t>(table[index])); // 0x00854E70
}
// ---------------------------------------------------------------------------
// Popup record clear.  The node's first word leads to a sub-object (+8) and
// from there to the interface at +0x70; when the global owner and the
// interface exist, the interface's vtable slot +0x24 is called with the popup
// format (0x9FA928) and the returned index selects a 0x14-byte record in the
// array at [interface+0x1C]; the record's five words are all zero (four x87
// zeros stored to the stack first).  Then the sub-object at node+8 and the
// node pair are released.
// The SEH frame (handler 0x0090FDA3) and cookie are scaffolding.
// @lift 007A60A0
// @this ebx   (loaded from [ebp+8] by the prologue)
// @class MsgNode
// @extra 0x0, 0x8   (no-displacement load at [ebx]; +8 is lea-only)
// @branches 2
// @indirect 1
void msg_popup_clear_record(MsgNode *self)
{
    if (g_uiOwnerEC3758 != 0) {                                // 0x00EC3758
        float zero = 0.0f;                                    // fldz
        std::uint32_t z0 = 0;                                 // [ebp-0x1C]
        std::uint32_t z1 = 0;                                 // [ebp-0x18]
        std::uint32_t z2 = 0;                                 // [ebp-0x14]
        std::uint32_t z3 = 0;                                 // [ebp-0x10]
        void *sub = *reinterpret_cast<void **>(self);          // [ebx]
        void *obj = *reinterpret_cast<void **>(
            static_cast<char *>(sub) + 8);                     // +0x08
        void *ifacePtr = *reinterpret_cast<void **>(
            static_cast<char *>(obj) + 0x70);                  // +0x70
        if (ifacePtr != nullptr) {
            MsgIface *iface = static_cast<MsgIface *>(ifacePtr);
            std::uint32_t index = iface->_Vtbl0->_Slot24(
                iface, g_popupFormat);                         // vtable +0x24
            Record14 *rec = reinterpret_cast<Record14 *>(
                static_cast<char *>(iface->_Array1C) + index * 0x14); // +0x1C
            rec->_Word0 = 0;
            rec->_Word4 = z0;
            rec->_Word8 = z1;
            rec->_WordC = z2;
            rec->_Word10 = z3;
        }
        (void)zero;
    }
    sub_606C50(self->_Sub8);                                   // +0x08, 0x00606C50
    refpair_release_60D900(self);                              // 0x0060D900
}
    }
}
