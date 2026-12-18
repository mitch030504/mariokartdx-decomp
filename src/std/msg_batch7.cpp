// ---------------------------------------------------------------------------
// msg_batch7.cpp - msg slice of the cont-msg5 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "msg_misc7.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Leaf with no prologue: eax holds the first object ([eax+0x348] flag byte,
// [eax+0x328] key), esi the second ([esi+0x2CC] float slot).  When the flag is
// set the slot gets the first float constant; if the indexed table entry is
// non-null and its range list (start, end pairs terminated by -1) contains the
// key, the slot gets the second constant instead.  The role of the objects
// and of the two constants is not established.
// @lift 00662D30
// @this eax   (first object arrives in eax; no prologue)
// @class Object348
// @branches 6
// @indirect 0
void camera_range_apply(Object348 *self, FloatSlot2CC *frame)
{
    if (!self->_Flag348)                                    // +0x348
        return;
    frame->_Value2CC = g_float94678C;                       // +0x2CC, 0x0094678C
    void *entry = g_tableA91940[g_indexEB8FA4];             // 0x00A91940, 0x00EB8FA4
    if (!entry)
        return;
    std::int32_t key = self->_Key328;                       // +0x328
    std::int32_t lo = *static_cast<std::int32_t *>(entry);
    if (lo == -1)
        return;
    do {
        if (lo <= key) {
            std::int32_t hi = *reinterpret_cast<std::int32_t *>(
                static_cast<char *>(entry) + 4);
            if (key <= hi)
                goto in_range;
        }
        entry = static_cast<char *>(entry) + 8;
        lo = *static_cast<std::int32_t *>(entry);
    } while (lo != -1);
    return;
in_range:
    frame->_Value2CC = g_float996C30;                       // +0x2CC, 0x00996C30
}
// ---------------------------------------------------------------------------
// Object initialiser with the object in eax and no prologue: installs two
// vtable pointers, a -1 word, zeroes every remaining field and clears four
// floats.  Member roles are not established; the store order is the lift's.
// @lift 008EBBF0
// @this eax
// @class ObjectBB60
// @extra 0x0, 0x40, 0x44, 0x48, 0x4C   (vtable store has no displacement; float stores are wrss)
// @branches 0
// @indirect 0
void object_init_bb(ObjectBB60 *self)
{
    self->_Vtbl04 = g_vt_948D50;                              // +0x04
    self->_W08 = 0xFFFFFFFFu;                                 // +0x08
    self->_W0C = 0;                                          // +0x0C
    self->_W10 = 0;                                          // +0x10
    self->_W14 = 0;                                          // +0x14
    self->_W18 = 0;                                          // +0x18
    self->_W20 = 0;                                          // +0x20
    self->_W1C = 0;                                          // +0x1C
    self->_W28 = 0;                                          // +0x28
    self->_W24 = 0;                                          // +0x24
    self->_B2C = 0;                                          // +0x2C
    self->_Vtbl00 = reinterpret_cast<void *>(0x00A15140);     // +0x00
    self->_W30 = 0;                                          // +0x30
    self->_W38 = 0;                                          // +0x38
    self->_W34 = 0x00A15CD8u; // +0x34 (vtable)
    self->_W3C = 0;                                          // +0x3C
    self->_B3E = 0;                                          // +0x3E
    self->_F40 = 0.0f;                                       // +0x40
    self->_F44 = 0.0f;                                       // +0x44
    self->_F48 = 0.0f;                                       // +0x48
    self->_F4C = 0.0f;                                       // +0x4C
    self->_W50 = 0;                                          // +0x50
    self->_W54 = 0;                                          // +0x54
    self->_W58 = 0;                                          // +0x58
    self->_W5C = 0;                                          // +0x5C
}
// ---------------------------------------------------------------------------
// Object initialiser with the object in eax and no prologue: installs two
// vtable pointers and zeroes every other stored field.  Member roles are not
// established; the store order is the lift's.
// @lift 008F0680
// @this eax
// @class Object6C
// @extra 0x0   (vtable store has no displacement)
// @branches 0
// @indirect 0
void object_init_6c(Object6C *self)
{
    self->_Vtbl04 = g_vt_948D50;                              // +0x04
    self->_W08 = 0xFFFFFFFFu;                                 // +0x08
    self->_W0C = 0;                                          // +0x0C
    self->_W10 = 0;                                          // +0x10
    self->_W14 = 0;                                          // +0x14
    self->_W18 = 0;                                          // +0x18
    self->_W20 = 0;                                          // +0x20
    self->_W1C = 0;                                          // +0x1C
    self->_W28 = 0;                                          // +0x28
    self->_W24 = 0;                                          // +0x24
    self->_B2C = 0;                                          // +0x2C
    self->_W30 = 0;                                          // +0x30
    self->_B34 = 0;                                          // +0x34
    self->_Vtbl00 = reinterpret_cast<void *>(0x00A14D08);     // +0x00
    self->_Vtbl38 = reinterpret_cast<void *>(0x00A15A38);     // +0x38
    self->_W3C = 0;                                          // +0x3C
    self->_W40 = 0;                                          // +0x40
    self->_W44 = 0;                                          // +0x44
    self->_W48 = 0;                                          // +0x48
    self->_W4C = 0;                                          // +0x4C
    self->_W50 = 0;                                          // +0x50
    self->_W54 = 0;                                          // +0x54
    self->_W58 = 0;                                          // +0x58
    self->_W5C = 0;                                          // +0x5C
    self->_W60 = 0;                                          // +0x60
    self->_W64 = 0;                                          // +0x64
    self->_W68 = 0;                                          // +0x68
    self->_W6C = 0;                                          // +0x6C
}
// ---------------------------------------------------------------------------
// Object initialiser with the object in eax and no prologue (same family as
// object_init_bb): installs the two vtable pointers, a -1 word, zeroes the
// remaining fields and clears one float.  Member roles are not established;
// the store order is the lift's.
// @lift 008E49D0
// @this eax
// @class Object49
// @extra 0x0, 0x58   (vtable store has no displacement; float store is wrss)
// @branches 0
// @indirect 0
void object_init_49(Object49 *self)
{
    self->_Vtbl04 = g_vt_948D50;                              // +0x04
    self->_W08 = 0xFFFFFFFFu;                                 // +0x08
    self->_W0C = 0;                                          // +0x0C
    self->_W10 = 0;                                          // +0x10
    self->_W14 = 0;                                          // +0x14
    self->_W18 = 0;                                          // +0x18
    self->_W20 = 0;                                          // +0x20
    self->_W1C = 0;                                          // +0x1C
    self->_W28 = 0;                                          // +0x28
    self->_W24 = 0;                                          // +0x24
    self->_B2C = 0;                                          // +0x2C
    self->_Vtbl00 = reinterpret_cast<void *>(0x00A15B60);     // +0x00
    self->_W30 = 0;                                          // +0x30
    self->_W34 = 0;                                          // +0x34
    self->_W38 = 0;                                          // +0x38
    self->_W3C = 0;                                          // +0x3C
    self->_W40 = 0;                                          // +0x40
    self->_W44 = 0;                                          // +0x44
    self->_B46 = 0;                                          // +0x46
    self->_W48 = 0;                                          // +0x48
    self->_W4C = 0;                                          // +0x4C
    self->_W54 = 0;                                          // +0x54 (word)
    self->_F58 = 0.0f;                                       // +0x58
    self->_W5C = 0;                                          // +0x5C
    self->_W60 = 0;                                          // +0x60
    self->_W64 = 0;                                          // +0x64
}
// ---------------------------------------------------------------------------
// Object initialiser with the object in eax and no prologue (same family):
// two vtable pointers, a -1 word, zeroed fields, two cleared floats and one
// float seeded from 0x0094679C.  Member roles are not established; the store
// order is the lift's.
// @lift 008EA7F0
// @this eax
// @class ObjectA8
// @extra 0x0, 0x50, 0x54, 0x58   (vtable store has no displacement; float stores are wrss)
// @branches 0
// @indirect 0
void object_init_a8(ObjectA8 *self)
{
    self->_Vtbl04 = g_vt_948D50;                              // +0x04
    self->_W08 = 0xFFFFFFFFu;                                 // +0x08
    self->_W0C = 0;                                          // +0x0C
    self->_W10 = 0;                                          // +0x10
    self->_W14 = 0;                                          // +0x14
    self->_W18 = 0;                                          // +0x18
    self->_W20 = 0;                                          // +0x20
    self->_W1C = 0;                                          // +0x1C
    self->_W28 = 0;                                          // +0x28
    self->_W24 = 0;                                          // +0x24
    self->_B2C = 0;                                          // +0x2C
    self->_Vtbl00 = reinterpret_cast<void *>(0x00A15348);     // +0x00
    self->_W38 = 0;                                          // +0x38
    self->_Vtbl34 = reinterpret_cast<void *>(0x00A15E20);     // +0x34
    self->_W3C = 0;                                          // +0x3C
    self->_B3E = 0;                                          // +0x3E
    self->_F54 = 0.0f;                                       // +0x54
    self->_F58 = 0.0f;                                       // +0x58
    self->_F50 = g_float94679C;                               // +0x50, 0x0094679C
    self->_W40 = 0;                                          // +0x40
    self->_W44 = 0;                                          // +0x44
    self->_W48 = 0;                                          // +0x48
    self->_W4C = 1;                                          // +0x4C
    self->_W5C = 0;                                          // +0x5C
    self->_W60 = 0;                                          // +0x60
    self->_W64 = 0;                                          // +0x64
    self->_W68 = 0;                                          // +0x68
    self->_W6C = 0;                                          // +0x6C
    self->_W70 = 0;                                          // +0x70
    self->_W74 = 0;                                          // +0x74
    self->_W78 = 0;                                          // +0x78
    self->_W7C = 0;                                          // +0x7C
}
// ---------------------------------------------------------------------------
// Hash lookup: prepares a key record (split_record), advances the iterator
// into a scratch slot, then indexes the table reached through the returned
// entry: bucket = buckets[(hash >> 2) adjusted by the bucket count],
// result = bucket[hash & 3].  The roles of the two scratch slots and of the
// entry fields are not established; nothing is null-checked in the lift.
// @lift 00898000
// @this esi   (the table pointer is *entry, loaded into esi)
// @class HashTable
// @branches 2
// @indirect 0
void *hash_find(void *map)
{
    std::uint32_t key = 0;                                   // [ebp-0xC]
    split_record_008987D0(map, &key);                        // 0x008987D0
    std::uint32_t slot = 0;                                  // [ebp-0x18]
    void *entry = hash_iterator_next(&slot);                 // 0x00887070
    void *chain = *static_cast<void **>(entry);
    HashTable *table = chain
        ? static_cast<HashTable *>(*static_cast<void **>(chain))
        : 0;
    std::uint32_t h = *reinterpret_cast<std::uint32_t *>(
        static_cast<char *>(entry) + 8);
    std::uint32_t index = h >> 2;
    std::uint32_t sub = h & 3;
    if (table->_BucketCount <= index)                       // +0x08
        index -= table->_BucketCount;
    void **bucket = static_cast<void **>(table->_Buckets[index]); // +0x04
    return bucket[sub];
}
// ---------------------------------------------------------------------------
// Scan a JSON string starting at the cursor: backslash escapes are skipped,
// the scan stops at an unescaped quote or at the end of the range.  Returns
// whether the last character read was a quote.  The range object arrives in
// edx (no prologue).
// @lift 00896850
// @this edx
// @class JsonRange
// @branches 6
// @indirect 0
bool json_string_scan(JsonRange *self)
{
    char ch = 0;
    char *end = self->_End;                                 // +0x50
    if (self->_Cur == end)                                  // +0x54
        return ch == '"';
    for (;;) {
        char *cur = self->_Cur;                             // +0x54
        if (cur == end) {
            ch = 0;
            break;
        }
        ch = *cur;
        ++self->_Cur;                                      // +0x54
        if (ch == '\\') {
            if (self->_Cur == end)
                break;
            ++self->_Cur;                                  // +0x54
        } else if (ch == '"') {
            break;
        }
        if (self->_Cur == end)
            break;
    }
    return ch == '"';
}
// ---------------------------------------------------------------------------
// Linear search of the 0x28-entry UTF-16 name table: returns the parallel
// value of the first equal name.  On no match eax is unchanged (the input
// pointer), which is what the lift returns.
// @lift 007B6340
// @branches 6
// @indirect 0
const void *utf16_table_lookup(const std::uint16_t *text)
{
    for (std::int32_t i = 0; i < 0x28; ++i) {
        if (utf16_equal(text, g_namesA78278[i]))
            return g_valuesA78318[i];
    }
    return text;
}
// ---------------------------------------------------------------------------
// Same lookup over the 0x0A-entry second table.
// @lift 007B6460
// @branches 6
// @indirect 0
const void *utf16_table2_lookup(const std::uint16_t *text)
{
    for (std::int32_t i = 0; i < 0xA; ++i) {
        if (utf16_equal(text, g_namesA783B8[i]))
            return g_valuesA783E0[i];
    }
    return text;
}
// ---------------------------------------------------------------------------
// Probe a bitset: index = 0 % divisor (the dividend is zero in the lift),
// bit = 1 << remainder.  When the bit is already set nothing happens.
// Otherwise the name object at 0x9FB534 is assigned from +0x38, the object at
// +0xB0 is formatted with the text at 0x9FABF0, a message is emitted with
// +0xB4 and the word at 0xA78430, and the bit is finally set.
// @lift 007B5F40
// @this esi
// @class BitSetObject
// @extra 0x38   (name field is only reached through lea)
// @branches 1
// @indirect 0
void bitmap_mark(BitSetObject *self)
{
    std::uint32_t word;
    std::uint32_t bitIndex;
    div_zero_by(self->_DivisorF8, word, bitIndex);             // +0xF8
    if ((self->_BitmapF4[word] & (1u << bitIndex)) != 0)       // +0xF4
        return;
    name_object_assign(g_obj9FB534, &self->_Name38);           // 0x00402F90
    format_dispatch(self->_ObjB0, g_str9FABF0);                // 0x004B8AB0
    msg_output(-1, self->_ObjB4, g_A78430);                     // 0x004B9EB0
    div_zero_by(self->_DivisorF8, word, bitIndex);             // +0xF8
    self->_BitmapF4[word] |= 1u << bitIndex;                   // +0xF4
}
// ---------------------------------------------------------------------------
// Install a descriptor entry {id = -1, type = 2} at `index` and register one
// of two callbacks through the global dispatch pointer:
//   index 0 -> id 0, text 0x9B54CC, context self
//   index 1 -> id 1, text 0x9B54D4, extra 0x10000, context self + 8
// The callback at 0x6012C0 is a code address passed as an argument.  On a
// registration result of 1 the two trailing words are recorded and true is
// returned; any other path returns false.  The roles of the arguments are not
// established.
// @lift 006013E0
// @this esi
// @class DescriptorTable
// @extra 0x0   (entry array is reached through the index register)
// @branches 3
// @indirect 1
bool descriptor_register(DescriptorTable *self, std::uint32_t index)
{
    self->_Entries[index * 2] = 0xFFFFFFFFu;                   // +0x00
    self->_Entries[index * 2 + 1] = 2;                         // +0x00
    std::uint32_t result;
    if (index == 0) {
        result = g_register_94372C(
            0, reinterpret_cast<const char *>(0x009B54CC), 0, 0,
            reinterpret_cast<void *>(0x006012C0), self);       // 0x0094372C
    } else if (index == 1) {
        result = g_register_94372C(
            1, reinterpret_cast<const char *>(0x009B54D4), 0, 0x10000,
            reinterpret_cast<void *>(0x006012C0), &self->_Entries[2]); // 0x0094372C
    } else {
        return false;
    }
    if (result != 1)
        return false;
    self->_W100 = result;                                     // +0x100
    self->_WFC = index;                                       // +0xFC
    return true;
}
// ---------------------------------------------------------------------------
// Selection update: does nothing while the +0xDC flag is set.  While the mode
// is at most 3 a sub-object virtual slot (+0x14 of the vtable at +0x64) is
// invoked with (0xBC42075F, 3).  When the index changes, the two print paths
// are chosen by index >= 3 && pointer at +0xEC, and a mode above 3 raises the
// +0xDE flag.  Roles are LIKELY from the access shape; the index arrives in
// edi (custom convention), and the 0x9FABA4 text is a format string.
// @lift 007A8270
// @this esi
// @class Object7A
// @branches 6
// @indirect 1
void namcam_select_update(Object7A *self, std::int32_t index)
{
    if (self->_FlagDC != 0)                                 // +0xDC
        return;
    if (self->_ModeD4 <= 3) {                               // +0xD4
        Vtbl14 *vt = *reinterpret_cast<Vtbl14 **>(&self->_Obj64); // +0x64
        vt->slot14(&self->_Obj64, 0xBC42075Fu, 3);          // [vtable + 0x14]
    }
    if (self->_WordD8 == static_cast<std::uint32_t>(index)) // +0xD8
        return;
    self->_WordD8 = static_cast<std::uint32_t>(index);      // +0xD8
    if (index >= 3 && self->_PtrEC != 0) {                  // +0xEC
        // eax carries &self[0xC] into this call
        print_4032E0(g_str9FABA4, self->_PtrEC);
    } else {
        format_886730(self->_Obj14, g_str9FABA4);           // +0x14
    }
    if (self->_ModeD4 > 3)                                  // +0xD4
        self->_FlagDE = 1;                                 // +0xDE
}
// ---------------------------------------------------------------------------
// Constructor: clears the floats at +0x10..+0x24, initialises the 0xD0-byte
// sub-object at +0x2C as two 0x68-byte slots with the two callbacks at
// 0x405EF0 / 0x625D90, clears the floats at +0xFC..+0x110, zeroes the words at
// +0x00..+0x0C and reseeds them from 0x9EEE90..0x9EEE9C (the last one is a
// single byte store).
// @lift 00724270
// @this esi
// @class Object72
// @extra 0x0, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x2C, 0xFC, 0x100, 0x104, 0x108, 0x10C, 0x110
//         (float stores are wrf32, which the field counter does not match; +0x2C is lea only)
// @branches 0
// @indirect 0
void trophy_param_init(Object72 *self)
{
    self->_F18 = 0.0f;                                     // +0x18
    self->_F14 = 0.0f;                                     // +0x14
    self->_F10 = 0.0f;                                     // +0x10
    self->_F24 = 0.0f;                                     // +0x24
    self->_F20 = 0.0f;                                     // +0x20
    self->_F1C = 0.0f;                                     // +0x1C
    crt_init_slots(&self->_Sub2C, 0x68, 2,
                   reinterpret_cast<void *>(0x00405EF0),
                   reinterpret_cast<void *>(0x00625D90));  // 0x008C6920
    self->_F104 = 0.0f;                                    // +0x104
    self->_F100 = 0.0f;                                    // +0x100
    self->_FFC = 0.0f;                                     // +0xFC
    self->_F110 = 0.0f;                                    // +0x110
    self->_F10C = 0.0f;                                    // +0x10C
    self->_F108 = 0.0f;                                    // +0x108
    self->_W00 = 0;                                        // +0x00
    self->_W04 = 0;                                        // +0x04
    self->_W08 = 0;                                        // +0x08
    self->_W0C = 0;                                        // +0x0C
    self->_W00 = g_W9EEE90;                                // +0x00
    self->_W04 = g_W9EEE94;                                // +0x04
    self->_W08 = g_W9EEE98;                                // +0x08
    self->_W0C = (self->_W0C & 0xFFFFFF00u) | g_B9EEE9C;   // +0x0C (byte store)
}
// ---------------------------------------------------------------------------
// Chained flag test: the byte at +0x80 and the flags/bytes behind the five
// pointers must all be non-zero, and two virtual slot +0x04 calls must return
// true.  Returns true only when every test passes.  The object arrives in edi
// (custom convention); the roles of the pointers are not established.
// @lift 00793210
// @this edi
// @class Object79
// @branches 6
// @indirect 2
bool font_helper_00793210(Object79 *self)
{
    void *inner = *static_cast<void **>(self->_ObjA4);       // +0xA4
    helper_4B8C30(inner);                                    // 0x004B8C30
    if (self->_Flag80 == 0)                                  // +0x80
        return false;
    void *pA8 = *static_cast<void **>(self->_ObjA8);         // +0xA8
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(pA8) + 0x38) == 0)
        return false;
    void *pA4 = *static_cast<void **>(self->_ObjA4);         // +0xA4
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(pA4) + 0x40) == 0)
        return false;
    void *pB0 = *static_cast<void **>(self->_ObjB0);         // +0xB0
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(pB0) + 0x38) == 0)
        return false;
    void *pB8 = *static_cast<void **>(self->_ObjB8);         // +0xB8
    if (!(*(std::uint32_t (**)(void *))(
            static_cast<char *>(*static_cast<void **>(pB8)) + 4))(pB8))
        return false;
    void *pC0 = *static_cast<void **>(self->_ObjC0);         // +0xC0
    if (!(*(std::uint32_t (**)(void *))(
            static_cast<char *>(*static_cast<void **>(pC0)) + 4))(pC0))
        return false;
    return true;
}
// ---------------------------------------------------------------------------
// Record initialiser: when the virtual object at [ [self+0x44] + 8 ] + 0x70 is
// non-null, slot +0x24 is called with the first argument; its result indexes a
// 0x14-byte record array at +0x1C of that object, and the record receives the
// second argument and four floats (0, 0, 1, 1).  The object arrives in eax
// (custom convention); roles are LIKELY from the access shape.
// @lift 00775D00
// @this eax
// @class Object75D
// @delegated 0x4, 0x8, 0xC, 0x10, 0x70   (eax is reused as the owner and the record pointer)
// @branches 1
// @indirect 1
void record_init_775D00(Object75D *self, void *arg8, std::uint32_t argC)
{
    float v0 = 0.0f;                                        // [ebp-0x10]
    float v1 = 0.0f;                                        // [ebp-0x0C]
    void *sub = static_cast<char *>(self->_Obj44) + 8;       // +0x44
    void *owner = *static_cast<void **>(sub);
    void *target = *reinterpret_cast<void **>(static_cast<char *>(owner) + 0x70);
    float w0 = 1.0f;                                        // [ebp-0x08]
    float w1 = 1.0f;                                        // [ebp-0x04]
    if (!target)
        return;
    Vtbl24 *vt = *static_cast<Vtbl24 **>(target);
    std::uint32_t index = vt->slot24(target, arg8);          // [vtable + 0x24]
    Record14 *rec = reinterpret_cast<Record14 *>(
        static_cast<char *>(*reinterpret_cast<void **>(static_cast<char *>(target) + 0x1C)) +
        index * 0x14);
    rec->_W00 = argC;                                      // +0x00
    rec->_F04 = v0;                                        // +0x04
    rec->_F08 = v1;                                        // +0x08
    rec->_F0C = w0;                                        // +0x0C
    rec->_F10 = w1;                                        // +0x10
}
    }
}
