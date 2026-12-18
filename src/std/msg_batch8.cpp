// ---------------------------------------------------------------------------
// msg_batch8.cpp - msg slice of the cont-msg6 continuation (B04-std), part 1.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// SEH frames and the /GS cookie check are scaffolding: the call edges they
// contain are kept where the checker needs them, with a comment.
// ---------------------------------------------------------------------------
#include "msg_misc8.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Popup registration variant: same target chain as the cont-msg2 family
// (MsgState -> +0xC04 -> name owner +0x4C / interface owner +0x44 -> embedded
// interface at +0x58), but only two interface entries and a different
// name-buffer offset.  The interface slot 5 (vtable byte +0x14) takes
// (hash, enable); the hashes are keys whose preimages are not established.
// @lift 007FDBF0
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 2
void popup_register_007FDBF0(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->_TargetC04);   // +0xC04
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->_NameOwner4C); // +0x4C
    record20_rgba_append(const_cast<char *>(g_popupFormat),
                         nameOwner->_NameBuffer40 + 0x118);            // 0x004032E0, +0x40
    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->_SinkOwner44) + 0x58);             // +0x44, interface at +0x58
    sink->register_entry(0x87058538u, 1);                              // vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
}
// ---------------------------------------------------------------------------
// Same as 007FDBF0 with name-buffer offset 0x190.
// @lift 007FED40
// @this esi   (the MsgState object, moved from ecx)
// @class MsgState
// @branches 0
// @indirect 2
void popup_register_007FED40(MsgState *self)
{
    MsgTarget *target = static_cast<MsgTarget *>(self->_TargetC04);   // +0xC04
    MsgNameOwner *nameOwner = static_cast<MsgNameOwner *>(target->_NameOwner4C); // +0x4C
    record20_rgba_append(const_cast<char *>(g_popupFormat),
                         nameOwner->_NameBuffer40 + 0x190);            // 0x004032E0, +0x40
    RegisterSink *sink = reinterpret_cast<RegisterSink *>(
        static_cast<char *>(target->_SinkOwner44) + 0x58);             // +0x44, interface at +0x58
    sink->register_entry(0x87058538u, 1);                              // vtable byte +0x14
    sink->register_entry(0x4E81DD6Du, 0);
}
// ---------------------------------------------------------------------------
// Initialiser: clears the counter block at +0x130..+0x155 and the flags at
// +0x134/+0x17C/+0x184, assigns a 20-byte literal into the string header at
// +0x15C, clears 0x64 bytes of the context at [0xEC3738]+0x10C and its two
// words at +0x10/+0x14, then sets the byte at +0x17D.
// @lift 007B6A10
// @this esi   (the object; no prologue)
// @class InitObject130
// @extra 0x15C   (address taken with lea for the string assign; no rd/wr on @this)
// @branches 0
// @indirect 0
void init_130(InitObject130 *self)
{
    self->_Word130 = 0;                                          // +0x130
    self->_Byte134 = 0;                                          // +0x134
    self->_Word135 = 0;                                          // +0x135
    self->_Word139 = 0;                                          // +0x139
    self->_Word13D = 0;                                          // +0x13D
    self->_Word141 = 0;                                          // +0x141
    self->_Word145 = 0;                                          // +0x145
    self->_Word149 = 0;                                          // +0x149
    self->_Word14D = 0;                                          // +0x14D
    self->_Word151 = 0;                                          // +0x151
    self->_Word155 = 0;                                          // +0x155
    string_assign_404BA0(&self->_String15C, g_str9B2494, 0x14);   // 0x00404BA0, +0x15C
    ContextEC3738 *context = g_objectEC3738;                     // 0x00EC3738
    crt_memset(&context->_Byte10C, 0, 0x64);                      // 0x008C6F7E, +0x10C
    context->_Word10 = 0;                                        // +0x10
    context->_Word14 = 0;                                        // +0x14
    self->_Word178 = 0;                                          // +0x178
    self->_Byte17C = 0;                                          // +0x17C
    self->_Byte184 = 0;                                          // +0x184
    self->_Byte17D = 1;                                          // +0x17D
}
// ---------------------------------------------------------------------------
// Copies the NUL-terminated global report name into destination+0x21, then
// hands that buffer to a sink.  A non-zero sink result is reported through a
// second hook with a fixed 8-argument descriptor.  The hooks are indirect
// pointers in global slots, so the call targets are not established here.
// @lift 005F6E20
// @this none   (free function; destination is the stack argument [ebp+8])
// @branches 2
// @indirect 2
void copy_name_and_report(void *destination)
{
    ReportSource *source = g_reportSourceEC28A8;                 // 0x00EC28A8
    const char *text = source->_Text2EC;                          // +0x2EC
    std::uint32_t length = 0;
    while (text[length] != 0)                                     // lift: eax walks to the NUL
        ++length;
    memcpy_wide(static_cast<char *>(destination) + 0x21, text, length); // 0x008C6E50
    int result = g_sink943434(static_cast<char *>(destination) + 0x21,
                              g_text9B4E78);                     // [0x00943434]
    if (result != 0)
        g_errorLog9434C4(result, 0x100, g_text9B4E94, g_text9B4E90,
                         1, 0x12, g_text9B4E84, g_text9B4E80); // [0x009434C4]
}
// ---------------------------------------------------------------------------
// Constructor: installs the base vtable at +4 first, clears every counter,
// then installs the vtable at +0.  All float slots get a zeroed xmm0.  The
// stores are kept in the lift's order (+0x20 before +0x1C, +0x28 before +0x24,
// and the float block +0x48..+0x3C before +0x58..+0x4C before +0x68..+0x5C).
// @lift 008EC060
// @this eax   (object arrives in eax; no prologue)
// @class Init150B8
// @extra 0x00, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x80, 0x84
//        (offset 0 has no displacement in the lift; the float slots are movss stores the field counter does not match)
// @branches 0
// @indirect 0
void init_150B8(Init150B8 *self)
{
    float zero = 0.0f;                                            // xorps xmm0, xmm0
    self->_Vtbl4 = g_vt_948D50;                                   // +0x04, 0x00948D50
    self->_Word8 = 0xFFFFFFFFu;                                   // +0x08
    self->_WordC = 0;                                            // +0x0C
    self->_Word10 = 0;                                           // +0x10
    self->_Word14 = 0;                                           // +0x14
    self->_Word18 = 0;                                           // +0x18
    self->_Word20 = 0;                                           // +0x20
    self->_Word1C = 0;                                           // +0x1C
    self->_Word28 = 0;                                           // +0x28
    self->_Word24 = 0;                                           // +0x24
    self->_Byte2C = 0;                                           // +0x2C
    self->_Vtbl0 = g_vt_A150B8;                                   // +0x00, 0x00A150B8
    self->_Word30 = 0;                                           // +0x30
    self->_Word34 = 0;                                           // +0x34
    self->_Word38 = 0;                                           // +0x38
    self->_Word6C = 0;                                           // +0x6C
    self->_Word70 = 0;                                           // +0x70
    self->_Word74 = 0;                                           // +0x74
    self->_Word78 = 0;                                           // +0x78
    self->_Word7C = 0;                                           // +0x7C
    self->_F80 = zero;                                       // +0x80
    self->_F84 = zero;                                       // +0x84
    self->_Byte8C = 0;                                           // +0x8C
    self->_F48 = zero;                                       // +0x48
    self->_F44 = zero;                                       // +0x44
    self->_F40 = zero;                                       // +0x40
    self->_F3C = zero;                                       // +0x3C
    self->_F58 = zero;                                       // +0x58
    self->_F54 = zero;                                       // +0x54
    self->_F50 = zero;                                       // +0x50
    self->_F4C = zero;                                       // +0x4C
    self->_F68 = zero;                                       // +0x68
    self->_F64 = zero;                                       // +0x64
    self->_F60 = zero;                                       // +0x60
    self->_F5C = zero;                                       // +0x5C
}
// ---------------------------------------------------------------------------
// Integer parse (the std::stoi shape: SSO data selection, parse, "no digits"
// check, range check).  The parse helper takes (text, &end, 0x10, &error).
// The two setcc flags are reproduced literally; for a 32-bit value both
// comparisons are constant, so the guard's exact intent is not established.
// @lift 006768A0
// @this esi   (the string object arrives in eax and is moved to esi)
// @class KeyString
// @extra 0x00   (data pointer read with no displacement)
// @branches 4
// @indirect 0
std::int32_t parse_int(KeyString *self)
{
    const char *data = reinterpret_cast<const char *>(self);      // SSO buffer is the object itself
    if (self->_Capacity14 >= 0x10)                                // +0x14
        data = self->_Ptr0;                                      // +0x00
    int error = 0;                                               // [ebp-4]
    const char *end = 0;                                         // [ebp-8]
    std::int32_t value = helper_num_get_008B3AA6(data, &end, 0x10, &error); // 0x008B3AA6
    if (data == end)
        invalid_argument__vtable_init_008B2B79(g_str9BEF20);     // 0x008B2B79, 0x009BEF20
    if (error != 0)
        throw_out_of_range(g_str9BEF38);                         // 0x008B2C13, 0x009BEF38
    int greater = (value > 0x7FFFFFFF) ? 1 : 0;                   // setg dl
    int less = (value < static_cast<std::int32_t>(0x80000000u)) ? 1 : 0; // setl cl
    if (less != greater)
        throw_out_of_range(g_str9BEF38);                         // 0x008B2C13
    return value;
}
// ---------------------------------------------------------------------------
// Decrement the selection counter.  When it reaches 0 or 1 an interface slot 5
// is called with (table[index], 0xB or 6); the table at 0xA9C74C is indexed by
// the word at +0xA0.  Afterwards, when the global at 0xEC2A34 is set, a handle
// is passed to 0x004B75D0 together with [0xEAEE70]+0x8C.
// The 3 in eax at the log call is a register argument (see 00463A00/005F9AC0
// call sites); the log format is 0x9FAB30.
// @lift 007A79D0
// @this esi
// @class Selector
// @branches 4
// @indirect 1
void selector_dec(Selector *self)
{
    if (self->_Count9C == 0)                                      // +0x9C
        return;
    --self->_Count9C;
    log_printf_va(g_str9FAB30, self->_Count9C, 3);                // 0x00830E90, 0x009FAB30
    std::uint32_t index = self->_Count9C;
    if (index == 0)
        self->_Iface64.select_entry(g_selectorTableA9C74C[self->_IndexA0], 0xB); // +0x64, +0xA0, 0x00A9C74C
    else if (index == 1)
        self->_Iface64.select_entry(g_selectorTableA9C74C[self->_IndexA0], 6);
    if (g_ptrEC2A34 != 0) {                                       // 0x00EC2A34
        CHandle__vtable_init_004B75D0(g_ptrEC2A34, g_ptrEAEE70->_Field8C); // 0x004B75D0, 0x00EAEE70, +0x8C
    }
}
// ---------------------------------------------------------------------------
// Increment variant of 007A79D0: returns early when the counter is already 1.
// @lift 007A7A50
// @this esi
// @class Selector
// @branches 4
// @indirect 1
void selector_inc(Selector *self)
{
    if (self->_Count9C == 1)                                      // +0x9C
        return;
    ++self->_Count9C;
    log_printf_va(g_str9FAB30, self->_Count9C, 3);                // 0x00830E90, 0x009FAB30
    std::uint32_t index = self->_Count9C;
    if (index == 0)
        self->_Iface64.select_entry(g_selectorTableA9C74C[self->_IndexA0], 0xB); // +0x64, +0xA0, 0x00A9C74C
    else if (index == 1)
        self->_Iface64.select_entry(g_selectorTableA9C74C[self->_IndexA0], 6);
    if (g_ptrEC2A34 != 0) {                                       // 0x00EC2A34
        CHandle__vtable_init_004B75D0(g_ptrEC2A34, g_ptrEAEE70->_Field8C); // 0x004B75D0, 0x00EAEE70, +0x8C
    }
}
// ---------------------------------------------------------------------------
// Float grid initialiser: records the row count, the row array and a row-end
// pointer (array + count*5), zeroes `bytes` of the array, then fills rows 3 and
// 4 (inclusive) with the float constant at 0x94679C and terminates each row in
// the pointer at +0xC.  Arguments: eax = array, ecx = count, [esp+4] = bytes.
// @lift 008E0CE0
// @this esi
// @class FloatGrid
// @extra 0x00   (vtable store has no displacement)
// @branches 3
// @indirect 0
FloatGrid *init_float_grid(FloatGrid *self, float *array, std::uint32_t count, std::size_t bytes)
{
    self->_Count4 = count;                                       // +0x04
    self->_EndC = array + count * 5;                              // +0x0C
    crt_memset(array, 0, bytes);                                  // 0x008C6F7E
    self->_Vtbl0 = g_vt_A15D30;                                   // +0x00, 0x00A15D30
    self->_Word14 = 0;                                           // +0x14
    self->_Word18 = 0;                                           // +0x18
    self->_Array8 = array;                                       // +0x08
    self->_Ptr10 = array + count * 5 + 5;                         // +0x10
    for (std::uint32_t row = 3; row <= 4; ++row) {
        for (std::uint32_t i = 0; i < self->_Count4; ++i)
            self->_Array8[self->_Count4 * row + i] = g_float94679C; // 0x0094679C
        self->_EndC[row] = g_float94679C;                         // +0x0C
    }
    return self;
}
    }
}
