#pragma once
// ---------------------------------------------------------------------------
// msg_misc7.h - msg shapes of the cont-msg5 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc6.h"
namespace mkdx {
    namespace stdx {
// Object reached through eax by 00662D30 (no prologue): an integer key at
// +0x328 and a byte flag at +0x348.  Role not established.
class Object348 {
public:
    std::int32_t _Key328;          // +0x328
    unsigned char _Flag348;        // +0x348
};
// Object reached through esi by 00662D30: a float slot at +0x2CC.
class FloatSlot2CC {
public:
    float _Value2CC;              // +0x2CC
};
// Globals of 00662D30: an index, a pointer table indexed by it, and two float
// constants.  Roles beyond the access shape are not established.
extern std::uint32_t g_indexEB8FA4;                            // 0x00EB8FA4
extern void *g_tableA91940[];                                  // 0x00A91940
extern float g_float94678C;                                    // 0x0094678C
extern float g_float996C30;                                    // 0x00996C30
void camera_range_apply(Object348 *self, FloatSlot2CC *frame); // 0x00662D30
// ---------------------------------------------------------------------------
// 008EBBF0 / 008F0680: two 0x60/0x70-byte object initialisers reached with the
// object in eax and no prologue.  Only the stores the lifts make are declared.
// ---------------------------------------------------------------------------
class ObjectBB60 {
public:
    void *_Vtbl00;                // +0x00
    void *_Vtbl04;                // +0x04
    std::uint32_t _W08;           // +0x08
    std::uint32_t _W0C;           // +0x0C
    std::uint32_t _W10;           // +0x10
    std::uint32_t _W14;           // +0x14
    std::uint32_t _W18;           // +0x18
    std::uint32_t _W1C;           // +0x1C
    std::uint32_t _W20;           // +0x20
    std::uint32_t _W24;           // +0x24
    std::uint32_t _W28;           // +0x28
    unsigned char _B2C;           // +0x2C
    std::uint32_t _W30;           // +0x30
    std::uint32_t _W34;           // +0x34
    std::uint32_t _W38;           // +0x38
    std::uint16_t _W3C;           // +0x3C
    unsigned char _B3E;           // +0x3E
    float _F40;                   // +0x40
    float _F44;                   // +0x44
    float _F48;                   // +0x48
    float _F4C;                   // +0x4C
    std::uint32_t _W50;           // +0x50
    std::uint32_t _W54;           // +0x54
    std::uint32_t _W58;           // +0x58
    std::uint32_t _W5C;           // +0x5C
};
class Object6C {
public:
    void *_Vtbl00;                // +0x00
    void *_Vtbl04;                // +0x04
    std::uint32_t _W08;           // +0x08
    std::uint32_t _W0C;           // +0x0C
    std::uint32_t _W10;           // +0x10
    std::uint32_t _W14;           // +0x14
    std::uint32_t _W18;           // +0x18
    std::uint32_t _W1C;           // +0x1C
    std::uint32_t _W20;           // +0x20
    std::uint32_t _W24;           // +0x24
    std::uint32_t _W28;           // +0x28
    unsigned char _B2C;           // +0x2C
    std::uint32_t _W30;           // +0x30
    unsigned char _B34;           // +0x34
    void *_Vtbl38;                // +0x38
    std::uint32_t _W3C;           // +0x3C
    std::uint32_t _W40;           // +0x40
    std::uint32_t _W44;           // +0x44
    std::uint32_t _W48;           // +0x48
    std::uint32_t _W4C;           // +0x4C
    std::uint32_t _W50;           // +0x50
    std::uint32_t _W54;           // +0x54
    std::uint32_t _W58;           // +0x58
    std::uint32_t _W5C;           // +0x5C
    std::uint32_t _W60;           // +0x60
    std::uint32_t _W64;           // +0x64
    std::uint32_t _W68;           // +0x68
    std::uint32_t _W6C;           // +0x6C
};
void object_init_bb(ObjectBB60 *self);            // 0x008EBBF0
void object_init_6c(Object6C *self);             // 0x008F0680
class Object49 {
public:
    void *_Vtbl00;                // +0x00
    void *_Vtbl04;                // +0x04
    std::uint32_t _W08;           // +0x08
    std::uint32_t _W0C;           // +0x0C
    std::uint32_t _W10;           // +0x10
    std::uint32_t _W14;           // +0x14
    std::uint32_t _W18;           // +0x18
    std::uint32_t _W1C;           // +0x1C
    std::uint32_t _W20;           // +0x20
    std::uint32_t _W24;           // +0x24
    std::uint32_t _W28;           // +0x28
    unsigned char _B2C;           // +0x2C
    std::uint32_t _W30;           // +0x30
    std::uint32_t _W34;           // +0x34
    std::uint32_t _W38;           // +0x38
    std::uint32_t _W3C;           // +0x3C
    std::uint32_t _W40;           // +0x40
    std::uint32_t _W44;           // +0x44
    unsigned char _B46;           // +0x46
    std::uint32_t _W48;           // +0x48
    std::uint32_t _W4C;           // +0x4C
    std::uint32_t _W54;           // +0x54
    float _F58;                   // +0x58
    std::uint32_t _W5C;           // +0x5C
    std::uint32_t _W60;           // +0x60
    std::uint32_t _W64;           // +0x64
};
class ObjectA8 {
public:
    void *_Vtbl00;                // +0x00
    void *_Vtbl04;                // +0x04
    std::uint32_t _W08;           // +0x08
    std::uint32_t _W0C;           // +0x0C
    std::uint32_t _W10;           // +0x10
    std::uint32_t _W14;           // +0x14
    std::uint32_t _W18;           // +0x18
    std::uint32_t _W1C;           // +0x1C
    std::uint32_t _W20;           // +0x20
    std::uint32_t _W24;           // +0x24
    std::uint32_t _W28;           // +0x28
    unsigned char _B2C;           // +0x2C
    void *_Vtbl34;                // +0x34
    std::uint32_t _W38;           // +0x38
    std::uint16_t _W3C;           // +0x3C
    unsigned char _B3E;           // +0x3E
    std::uint32_t _W40;           // +0x40
    std::uint32_t _W44;           // +0x44
    std::uint32_t _W48;           // +0x48
    std::uint32_t _W4C;           // +0x4C
    float _F50;                   // +0x50
    float _F54;                   // +0x54
    float _F58;                   // +0x58
    std::uint32_t _W5C;           // +0x5C
    std::uint32_t _W60;           // +0x60
    std::uint32_t _W64;           // +0x64
    std::uint32_t _W68;           // +0x68
    std::uint32_t _W6C;           // +0x6C
    std::uint32_t _W70;           // +0x70
    std::uint32_t _W74;           // +0x74
    std::uint32_t _W78;           // +0x78
    std::uint32_t _W7C;           // +0x7C
};
extern float g_float94679C;                    // 0x0094679C
void object_init_49(Object49 *self);           // 0x008E49D0
void object_init_a8(ObjectA8 *self);           // 0x008EA7F0
// ---------------------------------------------------------------------------
// 00898000: hash table reached through the pointer returned by the iterator
// helper: bucket array at +0x04 and a size/modulus at +0x08.
// ---------------------------------------------------------------------------
class HashTable {
public:
    void **_Buckets;               // +0x04
    std::uint32_t _BucketCount;    // +0x08
};
void split_record_008987D0(void *self, void *key);             // 0x008987D0
void *hash_iterator_next(void *slot);                          // 0x00887070
void *hash_find(void *map);                                   // 0x00898000
// 00896850: JSON string scanner over the range object declared in
// msg_misc6.h (JsonRange: end +0x50, cursor +0x54).
bool json_string_scan(JsonRange *self);                        // 0x00896850
// ---------------------------------------------------------------------------
// 007B6340 / 007B6460: UTF-16 name tables and their parallel value tables.
// The lookup compares 16-bit units; the guest's wchar_t is 2 bytes.
// ---------------------------------------------------------------------------
extern const std::uint16_t *g_namesA78278[];                  // 0x00A78278
extern const void *g_valuesA78318[];                           // 0x00A78318
extern const std::uint16_t *g_namesA783B8[];                  // 0x00A783B8
extern const void *g_valuesA783E0[];                           // 0x00A783E0
inline bool utf16_equal(const std::uint16_t *a, const std::uint16_t *b)
{
    while (*a == *b) {
        if (*a == 0)
            return true;
        ++a;
        ++b;
    }
    return false;
}
const void *utf16_table_lookup(const std::uint16_t *text);      // 0x007B6340
const void *utf16_table2_lookup(const std::uint16_t *text);     // 0x007B6460
// ---------------------------------------------------------------------------
// 007B5F40: bitset/probe object: name field at +0x38 (lea only), two object
// pointers at +0xB0/+0xB4, the bitmap pointer at +0xF4 and the divisor at
// +0xF8.  Roles beyond the access shape are not established.
// ---------------------------------------------------------------------------
class BitSetObject {
public:
    void *_Name38;                 // +0x38
    void *_ObjB0;                  // +0xB0
    void *_ObjB4;                  // +0xB4
    std::uint32_t *_BitmapF4;      // +0xF4
    std::uint32_t _DivisorF8;     // +0xF8
};
// edx:eax is cleared just before each div in the lift, so the dividend is zero.
inline void div_zero_by(std::uint32_t divisor, std::uint32_t &quotient,
                        std::uint32_t &remainder)
{
    std::uint64_t dividend = 0;
    quotient = static_cast<std::uint32_t>(dividend / divisor);
    remainder = static_cast<std::uint32_t>(dividend % divisor);
}
void name_object_assign(void *self, void *arg);                // 0x00402F90
void format_dispatch(void *self, const void *format);          // 0x004B8AB0
void msg_output(std::int32_t self, void *arg0, std::uint32_t arg1); // 0x004B9EB0
extern void *g_obj9FB534;                                     // 0x009FB534
extern const char g_str9FABF0[];                               // 0x009FABF0
extern std::uint32_t g_A78430;                                 // 0x00A78430
void bitmap_mark(BitSetObject *self);                          // 0x007B5F40
// ---------------------------------------------------------------------------
// 006013E0: descriptor table: 8-byte entries at +0x00 (id, type), a word at
// +0xFC and a word at +0x100.  The registration routine is reached through
// the global pointer at 0x0094372C.
// ---------------------------------------------------------------------------
class DescriptorTable {
public:
    std::uint32_t _Entries[1];     // +0x00
    std::uint32_t _WFC;           // +0xFC
    std::uint32_t _W100;          // +0x100
};
extern std::uint32_t (*g_register_94372C)(
    std::uint32_t id, const char *name, std::uint32_t a, std::uint32_t b,
    void *callback, void *context);                            // 0x0094372C
bool descriptor_register(DescriptorTable *self, std::uint32_t index); // 0x006013E0
// ---------------------------------------------------------------------------
// 007A8270: selection object: sub-object vtable at +0x64, mode word at +0xD4,
// last index at +0xD8, byte flags at +0xDC/+0xDE, pointer at +0xEC.
// ---------------------------------------------------------------------------
class Vtbl14 {
public:
    void *slots[5];
    void (*slot14)(void *self, std::uint32_t a, std::uint32_t b); // +0x14
};
class Object7A {
public:
    void *_Obj14;                  // +0x14
    void *_Obj64;                  // +0x64
    std::int32_t _ModeD4;          // +0xD4
    std::uint32_t _WordD8;         // +0xD8
    unsigned char _FlagDC;         // +0xDC
    unsigned char _FlagDE;         // +0xDE
    void *_PtrEC;                  // +0xEC
};
extern const char g_str9FABA4[];                              // 0x009FABA4
void format_886730(void *self, const char *format);            // 0x00886730
void namcam_select_update(Object7A *self, std::int32_t index); // 0x007A8270
// ---------------------------------------------------------------------------
// 00724270: parameter record initialised by the constructor: floats through
// +0x24, a 0xD0-byte sub-object at +0x2C (two 0x68-byte slots), floats at
// +0xFC..+0x110 and words at +0x00..+0x0C seeded from the globals.
// ---------------------------------------------------------------------------
class Object72 {
public:
    std::uint32_t _W00;           // +0x00
    std::uint32_t _W04;           // +0x04
    std::uint32_t _W08;           // +0x08
    std::uint32_t _W0C;           // +0x0C
    float _F10;                   // +0x10
    float _F14;                   // +0x14
    float _F18;                   // +0x18
    float _F1C;                   // +0x1C
    float _F20;                   // +0x20
    float _F24;                   // +0x24
    char _Sub2C[0xD0];            // +0x2C
    float _FFC;                   // +0xFC
    float _F100;                  // +0x100
    float _F104;                  // +0x104
    float _F108;                  // +0x108
    float _F10C;                  // +0x10C
    float _F110;                  // +0x110
};
void crt_init_slots(void *self, std::uint32_t size, std::uint32_t count,
                    void *fnA, void *fnB);                     // 0x008C6920
extern std::uint32_t g_W9EEE90;                                // 0x009EEE90
extern std::uint32_t g_W9EEE94;                                // 0x009EEE94
extern std::uint32_t g_W9EEE98;                                // 0x009EEE98
extern unsigned char g_B9EEE9C;                                // 0x009EEE9C
void trophy_param_init(Object72 *self);                        // 0x00724270
// ---------------------------------------------------------------------------
// 00793210: object reached through edi (no prologue): pointers at +0xA4,
// +0xA8, +0xB0, +0xB8, +0xC0 and a byte flag at +0x80.  Returns true only when
// the flag and every pointer's dereferenced byte/flag/test is set.
// ---------------------------------------------------------------------------
class Object79 {
public:
    unsigned char _Flag80;         // +0x80
    void *_ObjA4;                  // +0xA4
    void *_ObjA8;                  // +0xA8
    void *_ObjB0;                  // +0xB0
    void *_ObjB8;                  // +0xB8
    void *_ObjC0;                  // +0xC0
};
void helper_4B8C30(void *arg);                                  // 0x004B8C30
bool font_helper_00793210(Object79 *self);                     // 0x00793210
// ---------------------------------------------------------------------------
// 00775D00: object reached through eax (no prologue) with a pointer at +0x44.
// The sub-object's +0x08 points to an owner, +0x70 of which is a virtual
// object; its slot +0x24 returns an index into a 0x14-byte record array at
// +0x1C, which is filled with the argument and four floats (0, 0, 1, 1).
// ---------------------------------------------------------------------------
class Vtbl24 {
public:
    void *slots[9];
    std::uint32_t (*slot24)(void *self, void *arg);   // +0x24
};
class Record14 {
public:
    std::uint32_t _W00;           // +0x00
    float _F04;                   // +0x04
    float _F08;                   // +0x08
    float _F0C;                   // +0x0C
    float _F10;                   // +0x10
};
class Object75D {
public:
    void *_Obj44;                  // +0x44
};
void record_init_775D00(Object75D *self, void *arg8, std::uint32_t argC); // 0x00775D00
    }
}
