// ---------------------------------------------------------------------------
// msg_batch6.cpp - msg slice of the cont-msg4 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "msg_misc6.h"
namespace mkdx {
    namespace stdx {
// Control block of the shared pointer assigned by 0060D9A0.
struct RefCountBlock {
    std::uint32_t _Refs;
    std::uint32_t _Other;
};
// ---------------------------------------------------------------------------
// Initialise the subobject at +0xE4, seed the default field of view and the
// fixed word, then ask the object behind +0x08 for a value (virtual slot
// +0x5C).  The result (or -1 when the link is null) is stored at +0x134.
// @lift 00730060
// @this esi
// @class MsgObject
// @extra 0xE4, 0x124   (subobject reached through lea; +0x124 is a wrf32 store)
// @branches 1
// @indirect 1
void msg_object_init_e4(MsgObject *self)
{
    subobject_init_8EF8D0(&self->_SubE4);          // 0x008EF8D0, +0xE4
    float fov = g_defaultFov;                       // 0x0098CF10
    self->_SubE4._Flag28 = 1;                       // +0x28 of the subobject
    self->_SubE4._Word30 = 1;                       // +0x30 of the subobject
    self->_F124 = fov;                             // +0x124
    void *link = self->_Link08;                     // +0x08
    self->_Word12C = 0x676;                         // +0x12C
    void *object = *static_cast<void **>(link);
    std::uint32_t result;
    if (object) {
        Vtbl5C *vt = *static_cast<Vtbl5C **>(object);
        result = vt->slot5C(g_msgType_9EF8E8);      // +0x5C, 0x009EF8E8
    } else {
        result = 0xFFFFFFFFu;                      // or eax, -1
    }
    self->_PtrD4 = &self->_SubE4;                   // +0xD4
    self->_Word134 = result;                        // +0x134
    self->_WordDC = 1;                             // +0xDC
}
// ---------------------------------------------------------------------------
// Advance the cursor over the characters of a numeric literal: digits,
// '.', 'e', 'E', '+' and '-'.  Stops at the end of the range or the first
// other byte.  The digit test is the signed-char pair (al < '0' / al <= '9').
// @lift 00896810
// @this edx
// @class JsonRange
// @branches 9
// @indirect 0
void json_scan_number(JsonRange *self)
{
    if (self->_Cur == self->_End)                   // +0x54, +0x50
        return;
    for (;;) {
        signed char ch = *self->_Cur;               // +0x54
        bool accepted = (ch >= '0' && ch <= '9') ||
                        ch == '.' || ch == 'e' || ch == 'E' || ch == '+' || ch == '-';
        if (!accepted)
            return;
        self->_Cur = self->_Cur + 1;                // +0x54
        if (self->_Cur == self->_End)               // +0x50
            return;
    }
}
// ---------------------------------------------------------------------------
// Reset the command state fields, notify the command helper, then patch one
// entry of the 0x638-byte-stride command table when the flag byte is set.
// @lift 00604C80
// @this eax   (the object arrives in eax)
// @class CommandState
// @delegated 0x1, 0x3   (eax is reassigned to the command table entry; these stores are not members of this object)
// @branches 2
// @indirect 0
bool command_state_init(CommandState *self)
{
    self->_Word04 = 6;                             // +0x04
    self->_Byte108 = 0;                            // +0x108
    self->_Byte110 = 0;                            // +0x110
    self->_Word115 = 0;                            // +0x115
    self->_Word117 = 0;                            // +0x117
    self->_Word11B = 0;                            // +0x11B
    self->_Word120 = 0;                            // +0x120
    init_helper_8AD460(1, 0x53, 3);                 // 0x008AD460 (first argument in eax)
    if (g_commandFlag) {                           // 0x00EC5C00
        unsigned char index = g_commandIndex;      // 0x00EC6261
        unsigned char *entry = g_commandTable + index * 0x638;   // 0x00EC6A70
        if (entry) {
            *reinterpret_cast<std::uint16_t *>(entry + 1) = 0x2001;
            entry[3] = 6;
        }
    }
    return false;                                  // xor al, al
}
// ---------------------------------------------------------------------------
// Seed a camera parameter record: clear the float fields and the four-word
// block, install the four default words, then clear the remaining floats.
// @lift 007CEA80
// @this eax   (the object arrives in ecx and is moved to eax)
// @class CamParams
// @extra 0x0, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34
//         (word 0 has no displacement; the floats are wrf32 stores, which the
//          checker does not count)
// @branches 0
// @indirect 0
void cam_params_init(CamParams *self)
{
    float zero = 0.0f;
    self->_F18 = zero;                             // +0x18
    self->_F14 = zero;                             // +0x14
    self->_F10 = zero;                             // +0x10
    self->_F24 = zero;                             // +0x24
    self->_F20 = zero;                             // +0x20
    self->_F1C = zero;                             // +0x1C
    self->_W00 = 0;                                // +0x00
    self->_W04 = 0;                                // +0x04
    self->_W08 = 0;                                // +0x08
    self->_W0C = 0;                                // +0x0C
    self->_W00 = g_camInitWord0;                    // 0x00A04A60
    self->_W04 = g_camInitWord1;                    // 0x00A04A64
    self->_W08 = g_camInitWord2;                    // 0x00A04A68
    self->_F28 = zero;                             // +0x28
    self->_F2C = zero;                             // +0x2C
    self->_W0C = g_camInitWord3;                    // 0x00A04A6C
    self->_F30 = zero;                             // +0x30
    self->_F34 = zero;                             // +0x34
}
// ---------------------------------------------------------------------------
// Seed a 0x1C-byte argument block (three floats, a flag byte, a zero byte and
// a code word), ask the object behind +0x08 for a result through virtual slot
// +0x5C (or -1 when the link is null), then hand the block to virtual slot
// +0x2C of this object.  One word of the block is never written.
// @lift 00730010
// @this esi
// @class MsgObject2
// @extra 0x0   (vtable pointer has no displacement in the lift)
// @branches 1
// @indirect 2
void msg_object_init_2(MsgObject2 *self)
{
    MsgArgs args;
    args._F10 = 0.0f;                               // [ebp-0xc]
    args._Byte0D = 0;                               // [ebp-0xf]
    args._F14 = 0.0f;                               // [ebp-8]
    args._Code04 = 0x11B;                           // [ebp-0x18]
    args._F18 = 0.0f;                               // [ebp-4]
    void *object = *static_cast<void **>(self->_Link08);   // +0x08
    if (object) {
        void **vtbl = *static_cast<void ***>(object);
        reinterpret_cast<void (*)(void *)>(vtbl[0x5C / 4])(g_msgType_9EF8DC); // 0x009EF8DC
    } else {
        args._Result08 = 0xFFFFFFFFu;               // or eax, -1
    }
    args._Flag0C = 1;                              // [ebp-0x10]
    void **vtbl = self->_Vptr00;                    // +0x00
    reinterpret_cast<void (*)(MsgObject2 *, MsgArgs *)>(vtbl[0x2C / 4])(self, &args);
}
// ---------------------------------------------------------------------------
// Print a formatted value from the child object at +0xC04, then fire two
// virtual notifications on the owner's subobject at +0x58.
// @lift 007FDAF0
// @this esi
// @class Widget4
// @branches 0
// @indirect 2
void popup_swtex_a(Widget4 *self)
{
    Child4 *child = static_cast<Child4 *>(self->_ObjC04);   // +0xC04
    Owner4 *owner = static_cast<Owner4 *>(child->_Field44); // +0x44
    void **table = *reinterpret_cast<void ***>(reinterpret_cast<char *>(child) + 0x4C);
    print_4032E0(g_popupFormat,                             // 0x004032E0, 0x009FA928
                 reinterpret_cast<char *>(*reinterpret_cast<void **>(reinterpret_cast<char *>(table) + 0x40)) + 0xF0);
    void *subobject = reinterpret_cast<char *>(owner) + 0x58;   // +0x58
    void **vtbl = owner->_Vptr58;                           // +0x58
    reinterpret_cast<void (*)(void *, std::uint32_t, std::uint32_t)>(
        vtbl[0x14 / 4])(subobject, 0x87058538u, 1);
    child = static_cast<Child4 *>(self->_ObjC04);           // +0xC04
    owner = static_cast<Owner4 *>(child->_Field44);         // +0x44
    subobject = reinterpret_cast<char *>(owner) + 0x58;     // +0x58
    vtbl = owner->_Vptr58;                                  // +0x58
    reinterpret_cast<void (*)(void *, std::uint32_t, std::uint32_t)>(
        vtbl[0x14 / 4])(subobject, 0x4E81DD6Du, 0);
}
// ---------------------------------------------------------------------------
// Constructor: install the two vtables and clear every field.  The eight
// bytes at +0xE4 and the eight words at +0xEC are cleared in a loop.
// @lift 008EA4C0
// @this eax
// @class EffectObject
// @extra 0x0, 0xE4, 0xEC   (vtable store has no displacement; the loop stores are indexed)
// @branches 1
// @indirect 0
void effect_object_construct(EffectObject *self)
{
    std::uint32_t zero = 0;
    self->_Vptr04 = g_vt_948D50;                    // +0x04, 0x00948D50
    self->_W08 = 0xFFFFFFFFu;                       // +0x08
    self->_W0C = zero;                             // +0x0C
    self->_W10 = zero;                             // +0x10
    self->_W14 = zero;                             // +0x14
    self->_W18 = zero;                             // +0x18
    self->_W20 = zero;                             // +0x20
    self->_W1C = zero;                             // +0x1C
    self->_W28 = zero;                             // +0x28
    self->_W24 = zero;                             // +0x24
    self->_B2C = 0;                                // +0x2C
    self->_Vptr00 = g_vt_A15454;                    // +0x00, 0x00A15454
    self->_W34 = 0;                                // +0x34
    self->_W38 = zero;                             // +0x38
    self->_W3C = zero;                             // +0x3C
    self->_W40 = zero;                             // +0x40
    for (std::uint32_t i = 0; i < 8; ++i) {
        self->_BytesE4[i] = 0;                      // +0xE4
        self->_WordsEC[i] = 0;                      // +0xEC
    }
}
// ---------------------------------------------------------------------------
// Classify a 16-bit value into one of three ranges: [a, a+9] -> 0..9,
// [b, b+5] -> 10..15, [c, c+5] -> 10..15, otherwise -1.  The first stack
// argument is never read.  (The 16-bit upper bounds are compared as 32-bit
// signed sums.)
// @lift 008B677E
// @branches 6
// @indirect 0
std::int32_t range_lookup(std::int32_t unused, std::uint16_t value,
                          std::uint16_t a, std::uint16_t b, std::uint16_t c)
{
    (void)unused;
    if (value >= a && static_cast<std::int32_t>(value) <= static_cast<std::int32_t>(a) + 9)
        return static_cast<std::int32_t>(value) - a;
    if (value >= b && static_cast<std::int32_t>(value) <= static_cast<std::int32_t>(b) + 5)
        return static_cast<std::int32_t>(value) - b + 0xA;
    if (value >= c && static_cast<std::int32_t>(value) <= static_cast<std::int32_t>(c) + 5)
        return static_cast<std::int32_t>(value) - c + 0xA;
    return -1;
}
// ---------------------------------------------------------------------------
// Shared-pointer assignment: allocate a fresh control block (refcount 1,
// zero) when the new object is non-null, save the old pair on the stack,
// install the new pair and release the old one.
// @lift 0060D9A0
// @this esi
// @class RefPair
// @extra 0x0   (object pointer has no displacement in the lift)
// @branches 2
// @indirect 0
void shared_ptr_assign_0060D9A0(RefPair *self, void *object)
{
    RefCountBlock *block = 0;
    if (object) {
        block = static_cast<RefCountBlock *>(operator_new(8)); // 0x00830CA0
        if (block) {
            block->_Refs = 1;
            block->_Other = 0;
        } else {
            block = 0;
        }
    }
    RefPair old;
    old._Object = self->_Object;       // +0x00
    old._Control = self->_Control;     // +0x04
    self->_Object = object;           // +0x00
    self->_Control = block;           // +0x04
    refpair_release_60D900(&old);      // 0x0060D900
}
// ---------------------------------------------------------------------------
// Release the resource of the global singleton (two virtual calls through
// the table pointers at 0x009431C0 / 0x009431A4), null the slot, then call a
// helper and copy a 15-byte constant into the singleton's +0x40 buffer.
// @lift 0071C0D0
// @branches 2
// @indirect 3
void singleton_shutdown()
{
    void *singleton = g_singletonAAAC64;               // 0x00AAAC64
    if (!singleton)
        return;
    void *resource = *reinterpret_cast<void **>(static_cast<char *>(singleton) + 0x168);
    if (resource) {
        g_freeFunc_9431C0(resource, 0xFFFFFFFFu);      // [0x009431C0]
        g_otherFunc_9431A4(*reinterpret_cast<void **>(static_cast<char *>(singleton) + 0x168)); // [0x009431A4]
        *reinterpret_cast<void **>(static_cast<char *>(singleton) + 0x168) = 0;
        singleton = g_singletonAAAC64;                 // 0x00AAAC64
    }
    helper_720190();                                   // 0x00720190
    g_copyFunc_943470(static_cast<char *>(g_singletonAAAC64) + 0x40,
                      g_text_9B0800, 0xF);              // [0x00943470], 0x009B0800
}
// ---------------------------------------------------------------------------
// One-time global lookup: the first caller creates the object, resolves a
// value from it and caches it; every caller then invokes the cached value as
// a function of the argument and 2.  Without a cached value the function
// returns 0x12340042.
// @lift 008708E0
// @branches 3
// @indirect 3
std::uint32_t global_get(std::uint32_t arg)
{
    std::uint32_t value;
    if (g_initFlag) {                                  // 0x00EC3898
        value = g_value;                               // 0x00EC389C
    } else {
        g_initFlag = 1;                                // 0x00EC3898
        void *created = g_create_943150(const_cast<char *>(g_arg_A1397C)); // 0x00943150
        if (created) {
            value = static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(
                    g_lookup_943158(created, const_cast<char *>(g_arg_A139C0)))); // 0x00943158
            g_value = value;                           // 0x00EC389C
        } else {
            value = g_value;                           // 0x00EC389C
        }
    }
    if (value) {
        return reinterpret_cast<std::uint32_t (*)(std::uint32_t, std::uint32_t)>(value)(arg, 2);
    }
    return 0x12340042u;
}
// ---------------------------------------------------------------------------
// Construct the char string at +0x00 from a C string: length by scanning,
// format into scratch (owner in eax), then assign the result.
// @lift 00895A10
// @this esi
// @class StringVal6
// @extra 0x0   (string buffer has no displacement in the lift)
// @branches 1
// @indirect 0
StringVal6 *string_construct_from_text(StringVal6 *self, void *owner, const char *text)
{
    const char *p = text;
    const char *start = text + 1;
    while (*p++)
        ;
    std::uint32_t length = static_cast<std::uint32_t>(p - start);
    std::uint32_t result = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(format_611410(owner, 0, text, length))); // 0x00611410
    self->_Myres = 0xF;                               // +0x14
    self->_Mysize = 0;                                // +0x10
    self->_Bx._Buf[0] = 0;                             // +0x00
    string_assign_404690(self, result);                // 0x00404690
    return self;
}
    }
}
