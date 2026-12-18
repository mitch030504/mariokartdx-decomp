// ---------------------------------------------------------------------------
// msg_batch10.cpp - msg slice of the cont-msg7 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "msg_misc10.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Initialises a 0x7C-byte float parameter block written through eax (no
// prologue).  Most slots are 0.0f or 1.0f; the rest are copied from the
// constants at the addresses in the comments.  Note that +0x48 and +0x58
// receive the same constant (the x87 value is kept on the stack between the
// two stores).  The two word slots at +0x74/+0x78 and the byte at +0x68 are
// cleared, the byte at +0x24 is set to 1.
// @lift 00874A60
// @this eax   (the object arrives in eax; no prologue; returned unchanged)
// @class FloatInit
// @extra 0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x6C, 0x70   (float stores go through x87 fst/wrf32, which the checker does not count; 0x00 has no displacement)
// @branches 0
// @indirect 0
FloatInit *init_float_params(FloatInit *self)
{
    self->_F00 = 0.0f;                                          // fldz, kept
    self->_F04 = g_fA17B10;                                     // 0x00A17B10
    self->_F08 = 0.0f;
    self->_F0C = 0.0f;
    self->_F10 = g_fA17B0C;                                     // 0x00A17B0C
    self->_F14 = 0.0f;
    self->_F18 = 0.0f;
    self->_F1C = g_fA17B08;                                     // 0x00A17B08
    self->_F20 = 0.0f;
    self->_B24 = 1;                                             // +0x24
    self->_B68 = 0;                                             // +0x68 (cl, zeroed at entry)
    self->_F28 = 1.0f;                                          // fld1, kept
    self->_W74 = 0;                                             // +0x74
    self->_F2C = g_fA17B04;                                     // 0x00A17B04
    self->_W78 = 0;                                             // +0x78
    self->_F30 = 1.0f;
    self->_F34 = g_f99318C;                                     // 0x0099318C
    self->_F38 = g_fA17B00;                                     // 0x00A17B00
    self->_F3C = g_f946784;                                     // 0x00946784
    self->_F40 = 1.0f;
    self->_F44 = g_fA17AFC;                                     // 0x00A17AFC
    self->_F48 = g_fA17AF8;                                     // 0x00A17AF8
    self->_F4C = g_fA17724;                                     // 0x00A17724
    self->_F50 = g_fA17AF4;                                     // 0x00A17AF4
    self->_F54 = g_f992304;                                     // 0x00992304
    self->_F58 = g_fA17AF8;                                     // same constant as +0x48
    self->_F5C = g_f94677C;                                     // 0x0094677C
    self->_F60 = g_fA17AF0;                                     // 0x00A17AF0
    self->_F64 = 1.0f;
    self->_F6C = 0.0f;
    self->_F70 = g_fA17774;                                     // 0x00A17774
    return self;
}
// ---------------------------------------------------------------------------
// Popup registration: appends the name buffer (name owner +0x40, +0x168) to
// the format at 0x9FA928, resets one UI helper with (2, 0), then issues four
// slot-5 calls on the interface embedded at owner+0x58 with the id/flag pairs
// (0x87058538, 1), (0x4E81DD6D, 0), (0x55434B18, 1), (0x1AF1BA9D, 1).  The
// owner is reloaded from this+0xC04 -> +0x44 before each call in the lift.
// @lift 007FDE80
// @this esi   (moved from ecx by the prologue)
// @class MsgState7
// @branches 0
// @indirect 4
void popup_register_7FDE80(MsgState7 *self)
{
    PopupCtx7 *ctx = self->_SubC04;                             // +0xC04
    record20_rgba_append(const_cast<char *>(g_popupFormat),     // 0x004032E0, 0x009FA928
                         reinterpret_cast<char *>(ctx->_NameOwner4C->_Buf40) + 0x168); // +0x4C, +0x40
    helper_7FB330(2, 0);                                        // 0x007FB330
    InterfaceOwner7 *owner = ctx->_InterfaceOwner44;           // +0x44
    owner->_Interface58._Slot5(0x87058538u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x4E81DD6Du, 0);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x55434B18u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x1AF1BA9Du, 1);                 // vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Entry append, sibling of 00774700: clears the word at [0xEC2A08]+0x164,
// reaches this+0x24 -> +8 -> holder -> node+0x70, asks the node's virtual
// slot 9 (vtable byte +0x24) for an index, and fills the 0x14-byte entry with
// {0, 0.0f, 0.0f, 1.0f, 1.0f}.  Finally the interface embedded at sub+0x58
// receives slot 5 with (0x1B040AC7, 0).
// @lift 00774770
// @this ecx
// @class VecOwner
// @branches 1
// @indirect 2
void push_entry_774770(VecOwner *self)
{
    static_cast<MsgGlobal164 *>(g_msgGlobal)->_Word164 = 0;    // 0x00EC2A08, +0x164
    Sub24b *sub = static_cast<Sub24b *>(self->_Sub24);         // +0x24 (same object, extended view)
    Node70 *node = sub->_Holder8->_Node70;                      // +0x08, +0x70
    if (node) {
        std::uint32_t index = node->slot9(g_str9F638C);        // 0x009F638C, vtable byte +0x24
        Entry14 *entry = &node->_Array1C[index];               // +0x1C, 0x14-byte stride
        entry->_Ptr0 = 0;
        entry->_F4 = 0.0f;
        entry->_F8 = 0.0f;
        entry->_FC = 1.0f;
        entry->_F10 = 1.0f;
    }
    sub->_Interface58._Slot5(0x1B040AC7u, 0);                   // vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Per-frame debug channel flush.  Returns at once when the channel word at
// +0x56C is zero.  Otherwise walks the 12-byte record table 0x948D6C..0x949210
// with an index: for each set byte flag at +0x507 the record logs the value at
// +0x318 (when the record's first byte is non-zero) or a bare string, both
// through the function pointer at 0x943450.  Afterwards the closing string is
// logged, the channel released through 0x94347C and the word cleared.
// @lift 00873720
// @this edi   (the owner; no prologue move)
// @class DebugOwner
// @extra 0x318, 0x507   (0x318 is only an address taken with lea; 0x507 is an indexed byte read)
// @branches 4
// @indirect 4
void channel_flush(DebugOwner *self)
{
    if (self->_Channel56C == 0)                                 // +0x56C
        return;
    std::uint32_t index = 0;                                    // [ebp-4]
    const ChannelRecord *record = g_channelRecords948D6C;       // 0x00948D6C
    for (;;) {
        if (self->_Flags507[index] != 0) {                      // +0x507 (indexed)
            if (record->_Active0 != 0) {                        // +0x00
                g_log943450(self->_Channel56C, g_strA13AFC, self->_Values318[index]); // 0x00943450, 0x00A13AFC, +0x318
            } else {
                g_log943450(self->_Channel56C, g_strA101F8);    // 0x00943450, 0x00A101F8
            }
        }
        ++index;
        ++record;
        if (!(record < g_channelRecordsEnd949210))              // 0x00949210 (signed compare in the lift)
            break;
    }
    g_log943450(self->_Channel56C, g_strA13B00);                // 0x00943450, 0x00A13B00
    g_release94347C(self->_Channel56C);                         // 0x0094347C
    self->_Channel56C = 0;                                      // +0x56C
}
// ---------------------------------------------------------------------------
// State handler gated by the virtual at vtable byte +0x1B4 (must return 2),
// by [this+0x7C]+4 -> +0x14 (must be 2) and by the byte at [this+0x70]+0x348.
// It then calls slot +0x88 with (5, 0), runs 0x006D62E0(this, 0x9EC808, 0),
// and finally, depending on the stack flag, initialises the handle at
// 0xEC2A34 with 0xB0 or 0xAF (ret 4 function, one stack argument).
// @lift 006F3380
// @this esi
// @class StateHandler
// @extra 0x00   (vtable reads have no displacement)
// @branches 6
// @indirect 2
void state_update_6F3380(StateHandler *self, unsigned char flag)
{
    std::uint32_t state = self->_Vtbl0->_Slot1B4(self);         // vtable byte +0x1B4
    if (state != 2)
        return;
    Sub4 *holder = self->_Sub7C->_Field4;                       // +0x7C, +0x04
    if (holder->_Value14 != 2)                                  // +0x14
        return;
    self->_Vtbl0->_Slot88(self, 5, 0);                          // vtable byte +0x88
    helper_6D62E0(self, g_9EC808, 0);                           // 0x006D62E0, 0x009EC808
    if (self->_Sub70->_Byte348 == 0)                            // +0x70, +0x348
        return;
    if (flag != 0) {                                           // [ebp+8]
        if (g_ptrEC2A34 == 0)                                   // 0x00EC2A34
            return;
        CHandle__vtable_init_004B75D0(g_ptrEC2A34, 0xB0);       // 0x004B75D0
        return;
    }
    if (g_ptrEC2A34 == 0)                                       // 0x00EC2A34
        return;
    CHandle__vtable_init_004B75D0(g_ptrEC2A34, 0xAF);           // 0x004B75D0
}
// ---------------------------------------------------------------------------
// NaN report for a 3-float vector.  Each component is compared with itself
// (fucompp); an unordered result (parity) means NaN and sets the flag.  When
// any component is NaN the message is formatted into a 0x404-byte buffer
// through 0x9434CC with format 0xA102E0 and (tag, arg), then handed to
// 0x943658 with (0, buffer, 0xA1031C, 0x41000).  The stack cookie is checked
// on the way out.
// @lift 00838840
// @this none   (free function: vector in edx, tag in esi, arg at [ebp+8])
// @branches 5
// @indirect 2
void vector3_nan_report(const float *vector, std::uint32_t tag, std::uint32_t arg)
{
    if (!vector)
        return;
    bool unordered = false;
    unordered = unordered || vector[0] != vector[0];            // fucompp parity
    unordered = unordered || vector[1] != vector[1];
    unordered = unordered || vector[2] != vector[2];            // the lift tests this parity directly
    if (!unordered)
        return;
    char buffer[0x404];
    g_format9434CC(buffer, g_strA102E0, tag, arg);               // 0x009434CC, 0x00A102E0
    g_check943658(0, buffer, g_strA1031C, 0x41000);              // 0x00943658, 0x00A1031C
    __security_check_cookie();                                  // 0x008C68A1 (cookie is scaffolding)
}
// ---------------------------------------------------------------------------
// Entry append variant: the object arrives in eax.  Its +0 pointer is a
// context (holder at +8, interface at +0x58) and its +8 pointer is a buffer
// owner whose +0x40 pointer is stored in the entry - advanced by 0x3C when
// the byte at 0xEAD0D0 equals 1.  The entry is {that pointer, 0, 0, 1, 1}
// from the node's virtual slot 9 (name 0x9FA928), then the context interface
// receives slot 5 with (0x27B5C307, 2).
// @lift 007A6390
// @this eax   (the object; no prologue move)
// @class PopupEntry3
// @extra 0x00   (vtable load has no displacement)
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x40   (eax is reused for the buffer owner and the entry pointer)
// @branches 2
// @indirect 2
void push_entry_7A6390(PopupEntry3 *self)
{
    Sub24b *ctx = self->_Ctx0;                                  // +0x00
    char *value = self->_Sub8->_Buf40;                          // +0x08, +0x40
    if (g_byteEAD0D0 == 1)                                      // 0x00EAD0D0
        value += 0x3C;
    Node70 *node = ctx->_Holder8->_Node70;                      // +0x08, +0x70
    if (node) {
        std::uint32_t index = node->slot9(g_popupFormat);      // 0x009FA928, vtable byte +0x24
        Entry14 *entry = &node->_Array1C[index];               // +0x1C, 0x14-byte stride
        entry->_Ptr0 = value;
        entry->_F4 = 0.0f;
        entry->_F8 = 0.0f;
        entry->_FC = 1.0f;
        entry->_F10 = 1.0f;
    }
    ctx->_Interface58._Slot5(0x27B5C307u, 2);                   // vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Entry append variant: the object arrives in eax.  The embedded interface at
// +0x64 receives slot 5 with (0xA37071E2, 0xC or 1): the byte at +0xA0 is
// negated and sbb'd into 0/-1, masked with 0xB and incremented.  Then the node
// from +0x14 -> +0x70 gets the entry {buffer from +0x90 -> +0x40, 0, 0, 1, 1}
// at the index from slot 9 (name 0x9F64C0).
// @lift 007AC4A0
// @this esi   (the object arrives in eax and is moved to esi by the prologue)
// @class PopupEntry4
// @delegated 0x1C   (esi is reloaded with the node pointer before the array access)
// @branches 1
// @indirect 2
void push_entry_7AC4A0(PopupEntry4 *self)
{
    std::uint32_t mode = self->_ByteA0 != 0 ? 0xC : 1;          // +0xA0: (byte != 0 ? 0xB : 0) + 1
    self->_Interface64._Slot5(0xA37071E2u, mode);              // +0x64, vtable byte +0x14
    Holder70 *holder = self->_Sub14;                           // +0x14
    Node70 *node = holder->_Node70;                             // +0x70
    if (node) {
        std::uint32_t index = node->slot9(g_str9F64C0);        // 0x009F64C0, vtable byte +0x24
        Entry14 *entry = &node->_Array1C[index];               // +0x1C, 0x14-byte stride
        entry->_Ptr0 = self->_Owner90->_Buf40;                  // +0x90, +0x40
        entry->_F4 = 0.0f;
        entry->_F8 = 0.0f;
        entry->_FC = 1.0f;
        entry->_F10 = 1.0f;
    }
}
// ---------------------------------------------------------------------------
// Popup registration, sibling of 007FDE80: same context chain
// (this+0xC04 -> +0x44 interface owner / +0x4C name owner -> +0x40 buffer),
// but the buffer offset is 0x258, there is no 0x7FB330 reset, and the five
// slot-5 calls are (0xFE50B122, 1), (0x87058538, 1), (0x4E81DD6D, 1),
// (0x55434B18, 1), (0x1AF1BA9D, 0).
// @lift 007FE8F0
// @this esi   (moved from ecx by the prologue)
// @class MsgState7
// @branches 0
// @indirect 5
void popup_register_7FE8F0(MsgState7 *self)
{
    PopupCtx7 *ctx = self->_SubC04;                             // +0xC04
    record20_rgba_append(const_cast<char *>(g_popupFormat),     // 0x004032E0, 0x009FA928
                         reinterpret_cast<char *>(ctx->_NameOwner4C->_Buf40) + 0x258); // +0x4C, +0x40
    InterfaceOwner7 *owner = ctx->_InterfaceOwner44;           // +0x44
    owner->_Interface58._Slot5(0xFE50B122u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x87058538u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x4E81DD6Du, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x55434B18u, 1);                 // vtable byte +0x14
    owner = ctx->_InterfaceOwner44;                             // reloaded
    owner->_Interface58._Slot5(0x1AF1BA9Du, 0);                 // vtable byte +0x14
}
// ---------------------------------------------------------------------------
// Initialises the 0xC0-byte object in eax (no prologue).  Six 8-byte
// constants from 0x948900..0x948928 go to +0x38, +0x40, +0x58, +0x60, +0x68,
// +0x70; the vtable at +4 is 0x948D50, the one at +0 is 0xA15558, +8 becomes
// -1 and +0x34 0x100.  All remaining words are cleared and the movss float
// slots are zero except +0x78/+0x8C/+0xA0/+0xB4 which take 0x94679C.
// @lift 008E8B30
// @this eax   (the object; no prologue; returned unchanged)
// @class Init8E8B30
// @extra 0x00, 0x38, 0x40, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x60, 0x68, 0x70, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4   (movq/movss stores, and the vtable store at 0 with no displacement)
// @branches 0
// @indirect 0
Init8E8B30 *init_8E8B30(Init8E8B30 *self)
{
    self->_D38 = g_d948900;                                    // 0x00948900
    self->_D40 = g_d948908;                                    // 0x00948908
    self->_D58 = g_d948910;                                    // 0x00948910
    self->_D60 = g_d948918;                                    // 0x00948918
    self->_D68 = g_d948920;                                    // 0x00948920
    self->_D70 = g_d948928;                                    // 0x00948928
    self->_Vtbl4 = g_vt_948D50;                                // +0x04, 0x00948D50
    self->_Word8 = 0xFFFFFFFFu;                                // +0x08
    self->_Vtbl0 = g_vt_A15558;                                // +0x00, 0x00A15558
    self->_Word34 = 0x100;                                     // +0x34
    self->_WordC = 0;                                          // +0x0C
    self->_Word10 = 0;                                         // +0x10
    self->_Word14 = 0;                                         // +0x14
    self->_Word18 = 0;                                         // +0x18
    self->_Word20 = 0;                                         // +0x20
    self->_Word1C = 0;                                         // +0x1C
    self->_Word28 = 0;                                         // +0x28
    self->_Word24 = 0;                                         // +0x24
    self->_Byte2C = 0;                                         // +0x2C
    self->_Word30 = 0;                                         // +0x30
    self->_WordB8 = 0;                                         // +0xB8
    self->_WordBC = 0;                                         // +0xBC
    self->_F54 = 0.0f;                                         // +0x54 (xmm0 = 0)
    self->_F50 = 0.0f;                                         // +0x50
    self->_F4C = 0.0f;                                         // +0x4C
    self->_F48 = 0.0f;                                         // +0x48
    self->_FB4 = g_float94679C;                                // +0xB4, 0x0094679C (xmm1)
    self->_FA0 = g_float94679C;                                // +0xA0
    self->_F8C = g_float94679C;                                // +0x8C
    self->_F78 = g_float94679C;                                // +0x78
    self->_F94 = 0.0f;                                         // +0x94 (xmm0)
    self->_F90 = 0.0f;                                         // +0x90
    self->_F88 = 0.0f;                                         // +0x88
    self->_F84 = 0.0f;                                         // +0x84
    self->_F80 = 0.0f;                                         // +0x80
    self->_F7C = 0.0f;                                         // +0x7C
    self->_FB0 = 0.0f;                                         // +0xB0
    self->_FAC = 0.0f;                                         // +0xAC
    self->_FA8 = 0.0f;                                         // +0xA8
    self->_FA4 = 0.0f;                                         // +0xA4
    self->_F9C = 0.0f;                                         // +0x9C
    self->_F98 = 0.0f;                                         // +0x98
    return self;
}
// ---------------------------------------------------------------------------
// Debug dump + validation: ten bytes of the text are logged with 0x9B4E5C
// when the byte at +0x78 is set, then the embedded object at +0x24 is asked
// for slot 6 (text, 10), 0x854240 is called on it, and slot 8 must return 10;
// any failure returns 0x61.
// @lift 005F5C80
// @this edi
// @class Owner5F
// @branches 5
// @indirect 4
std::uint32_t check_5F5C80(Owner5F *self, const char *text)
{
    if (self->_Byte78 != 0) {                                   // +0x78
        for (std::uint32_t i = 0; i < 10; ++i) {
            g_log943450(self->_Field74, g_str9B4E5C,             // 0x00943450, +0x74, 0x009B4E5C
                         static_cast<std::uint32_t>(
                             static_cast<unsigned char>(text[i])));
        }
        g_log943450(self->_Field74, g_str9B4E64);                // 0x00943450, 0x009B4E64
    }
    if (self->_Sub24._Slot6(text, 0xA) != 0                 // vtable byte +0x18
        && helper_854240(&self->_Sub24) != 0               // 0x00854240
        && self->_Sub24._Slot8() == 0xA)                   // vtable byte +0x20
        return 0;
    return 0x61;
}
// ---------------------------------------------------------------------------
// SEH-guarded update (frame omitted): the pointer at +0x1C is passed to
// 0x7D48A0 with 1; when the word at +0xFC is still zero, 0x3DC bytes are
// allocated and handed to 0x7BC940, whose eax return is stored at +0xFC and
// whose +0x3D8 word is forced to 0x12.  The lift dereferences the (possibly
// null) pointer after a failed allocation; that is kept.
// @lift 007E69F0
// @this esi
// @class Owner7E
// @branches 4
// @indirect 0
void update_7E69F0(Owner7E *self)
{
    if (!self->_Sub1C)                                         // +0x1C
        return;
    helper_7D48A0(self->_Sub1C, 1);                             // 0x007D48A0
    if (self->_WordFC != 0)                                    // +0xFC
        return;
    Object3D8 *object = static_cast<Object3D8 *>(operator_new(0x3DC)); // 0x00830CA0
    if (object != 0)
        object = static_cast<Object3D8 *>(
            helper_7BC940(object, g_strA08434, g_strA04A70, 1)); // 0x007BC940, 0x00A08434, 0x00A04A70
    self->_WordFC = object;                                    // +0xFC (post-call eax)
    if (object->_Field3D8 != 0x12) {                            // +0x3D8
        object->_Field3D8 = 0x12;
    }
    __security_check_cookie();                                  // 0x008C68A1 (cookie is scaffolding)
}
// ---------------------------------------------------------------------------
// Same SEH-guarded update as 007E69F0: pointer at +0x4DC handed to 0x7D48A0
// with 1; when +0x5BC is still zero, 0x3DC bytes are allocated, initialised
// through 0x7BC940, and its eax return is stored at +0x5BC with +0x3D8 forced
// to 0x12.  The null dereference on allocation failure is the lift's.
// @lift 007F4B30
// @this esi
// @class Owner7F
// @branches 4
// @indirect 0
void update_7F4B30(Owner7F *self)
{
    if (!self->_Sub4DC)                                        // +0x4DC
        return;
    helper_7D48A0(self->_Sub4DC, 1);                            // 0x007D48A0
    if (self->_Word5BC != 0)                                    // +0x5BC
        return;
    Object3D8 *object = static_cast<Object3D8 *>(operator_new(0x3DC)); // 0x00830CA0
    if (object != 0)
        object = static_cast<Object3D8 *>(
            helper_7BC940(object, g_strA08434, g_strA04A70, 1)); // 0x007BC940, 0x00A08434, 0x00A04A70
    self->_Word5BC = object;                                    // +0x5BC (post-call eax)
    if (object->_Field3D8 != 0x12) {                            // +0x3D8
        object->_Field3D8 = 0x12;
    }
    __security_check_cookie();                                  // 0x008C68A1 (cookie is scaffolding)
}
// ---------------------------------------------------------------------------
// State update: runs only in state 7, calls manager slot 8 (vtable byte
// +0x20), wraps/increments the counter at +0xD5C (5 -> 0 else +1) and continues
// only when the reloaded counter decrements to zero.  Then bit 0x400 of the
// manager result's +0x810 flags triggers interface slot 5 (0xF530EBBD, 2) at
// +0x114; slot 6 (0xF530EBBD) indexes 0xA8F430 for a report through 0x830E90
// (3, 0x9DA214, 0x2FA); the function recurses and calls 0x6A5410(this, 1).
// @lift 006A4730
// @this esi   (moved from ecx by the prologue)
// @class State6A
// @branches 4
// @indirect 3
void state_update_6A4730(State6A *self)
{
    if (self->_State7C != 7)                                    // +0x7C
        return;
    Manager20 *manager = static_cast<Manager20 *>(g_ptrEAEE90); // 0x00EAEE90
    Object810 *object = static_cast<Object810 *>(manager->_Slot8()); // vtable byte +0x20
    std::uint32_t counter = self->_CounterD5C;                  // +0xD5C
    if (counter == 5)
        self->_CounterD5C = 0;
    else
        self->_CounterD5C = counter + 1;
    if (self->_CounterD5C - 1 != 0)                             // reloaded, then dec
        return;
    if ((object->_Flags810 & 0x400) != 0)                       // +0x810
        self->_Interface114._Slot5(0xF530EBBDu, 2);             // +0x114, vtable byte +0x14
    std::uint32_t index = self->_Interface114._Slot6(0xF530EBBDu); // vtable byte +0x18
    error_helper(3, const_cast<char *>(g_str9DA214), 0x2FA, g_tableA8F430[index]); // 0x00830E90, 0x009DA214, 0x00A8F430
    state_update_6A4730(self);                                  // recursion
    helper_6A5410(self, 1);                                     // 0x006A5410
}
    }
}
