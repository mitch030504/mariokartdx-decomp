#pragma once
// ---------------------------------------------------------------------------
// msg_misc9.h - msg shapes of the cont-msg6 continuation (B04-std), part 2.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc8.h"
#include "msg_misc2.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00774700: this in ecx.  A list head at +0x40, a sub-object at +0x24 whose
// +8 pointer reaches a holder whose +0x70 node receives a 0x14-byte entry.
// ---------------------------------------------------------------------------
class Entry14 {
public:
    void *_Ptr0;                                   // +0x00
    float _F4;                                     // +0x04
    float _F8;                                     // +0x08
    float _FC;                                     // +0x0C
    float _F10;                                    // +0x10
};
class Node70 {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void _Slot5();
    virtual void _Slot6();
    virtual void _Slot7();
    virtual void _Slot8();
    virtual std::uint32_t slot9(const char *name);  // vtable byte +0x24
    char _Reserved4[0x1C - 0x04];
    Entry14 *_Array1C;                             // +0x1C
};
class Holder70 {
public:
    char _Reserved0[0x70];
    Node70 *_Node70;                               // +0x70
};
class Sub24 {
public:
    char _Reserved0[8];
    Holder70 *_Holder8;                            // +0x08
};
class VecOwner {
public:
    char _Reserved0[0x24];
    Sub24 *_Sub24;                                 // +0x24
    char _Reserved28[0x40 - 0x28];
    void *_List40;                                 // +0x40
};
// ---------------------------------------------------------------------------
// 0078FF40: information panel; table of owner slots at +0xCC (8-byte stride),
// selection at +0x94, table index at +0x90, rolling counter at +0x98.
// ---------------------------------------------------------------------------
class Owner40 {
public:
    char _Reserved0[0x40];
    Entry14 *_Array40;                             // +0x40
};
struct OwnerSlot {
    Owner40 *_Owner;                               // +0x00
    std::uint32_t _Pad4;                           // +0x04
};
class InfoPanel {
public:
    char _Reserved0[0x0C];
    void *_Sub0C;                                  // +0x0C (address taken for the append call)
    char _Reserved10[0x90 - 0x10];
    std::uint32_t _Index90;                        // +0x90
    std::int32_t _Sel94;                           // +0x94
    std::uint32_t _Counter98;                      // +0x98
    char _Reserved9C[0xCC - 0x9C];
    OwnerSlot _SlotsCC[1];                         // +0xCC (8-byte stride)
};
// ---------------------------------------------------------------------------
// 00773430: lazy initialiser with an SEH frame (omitted); flag at +0x9A, a
// sub-object at +0x0C and a second one at +0x204.
// ---------------------------------------------------------------------------
class Sub0C {
public:
    char _Reserved0[8];
    void *_Next8;                                  // +0x08
};
class Sub150 {
public:
    char _Reserved0[0x150];
    unsigned char _Flag150;                        // +0x150
    std::uint32_t _Value154;                       // +0x154
};
class LazyInit {
public:
    Sub0C _Sub0C;                                  // +0x0C
    char _Reserved18[0x9A - 0x18];
    unsigned char _Flag9A;                         // +0x9A
    char _Reserved9B[0x204 - 0x9B];
    void *_Sub204;                                 // +0x204
};
// The stack local at [esp+0xC] (offsets are relative to its start; the SEH
// frame words are not part of it).
struct SharedLocal {
    void *_Ptr0;                                   // +0x00
    void *_Control4;                               // +0x04
    char _Reserved8[0x0C];
    std::int32_t _Count14;                         // +0x14
};
// 00775D60: sibling of the 00774700 append; the owner arrives in eax and its
// +0x44 pointer reaches the same sub-object chain.
class VecOwner2 {
public:
    char _Reserved0[0x44];
    Sub24 *_Sub44;                                 // +0x44
};
// ---------------------------------------------------------------------------
// 008ED690: 0x38-byte node allocated by the hook at 0x008ED5A0.
// ---------------------------------------------------------------------------
class SourceED {
public:
    void *_Word0;                                  // +0x00
    void *_Word4;                                  // +0x04
};
class Node38 {
public:
    void *_Vtbl0;                                  // +0x00
    void *_Vtbl4;                                  // +0x04
    void *_Word8;                                  // +0x08
    std::uint32_t _WordC;                          // +0x0C
    std::uint32_t _Word10;                         // +0x10
    std::uint32_t _Word14;                         // +0x14
    std::uint32_t _Word18;                         // +0x18
    std::uint32_t _Word1C;                         // +0x1C
    std::uint32_t _Word20;                         // +0x20
    void *_Word24;                                 // +0x24
    std::uint32_t _Word28;                         // +0x28
    unsigned char _Byte2C;                         // +0x2C
    char _Reserved2D[3];
    void *_Word30;                                 // +0x30
    unsigned char _Byte34;                         // +0x34
};
// 008EB670: constructor of a 0x140-byte object with an embedded float grid
// at +0x70 (see init_float_grid) and two vtable words.
class Init15280 {
public:
    void *_Vtbl0;                                  // +0x00
    void *_Vtbl4;                                  // +0x04
    std::uint32_t _Word8;                          // +0x08
    std::uint32_t _WordC;                          // +0x0C
    std::uint32_t _Word10;                         // +0x10
    std::uint32_t _Word14;                         // +0x14
    std::uint32_t _Word18;                         // +0x18
    std::uint32_t _Word1C;                         // +0x1C
    std::uint32_t _Word20;                         // +0x20
    std::uint32_t _Word24;                         // +0x24
    std::uint32_t _Word28;                         // +0x28
    unsigned char _Byte2C;                         // +0x2C
    char _Reserved2D[3];
    std::uint32_t _Word30;                         // +0x30
    std::uint32_t _Word34;                         // +0x34
    std::uint32_t _Word38;                         // +0x38
    std::uint32_t _Word3C;                         // +0x3C
    std::uint32_t _Word40;                         // +0x40
    std::uint32_t _Word44;                         // +0x44
    std::uint32_t _Word48;                         // +0x48
    std::uint32_t _Word4C;                         // +0x4C
    std::uint32_t _Word50;                         // +0x50
    std::uint32_t _Word54;                         // +0x54
    std::uint32_t _Word58;                         // +0x58
    std::uint32_t _Word5C;                         // +0x5C
    std::uint16_t _Word60;                         // +0x60
    char _Reserved62[4];
    unsigned char _Byte66;                         // +0x66
    std::uint32_t _Word68;                         // +0x68
    std::uint32_t _Word6C;                         // +0x6C
    FloatGrid _Grid70;                             // +0x70
    char _Reserved8C[0x10C - 0x8C];
    std::uint32_t _Word10C;                        // +0x10C
    std::uint32_t _Word110;                        // +0x110
    std::uint32_t _Word114;                        // +0x114
    unsigned char _Byte118;                        // +0x118
    char _Reserved119[0x17];
    std::uint32_t _Word130;                        // +0x130
    std::uint32_t _Word134;                        // +0x134
    std::uint32_t _Word138;                        // +0x138
    std::uint32_t _Word13C;                        // +0x13C
};
// 0065E3E0: bit test through a bitmap base at +0xEC with a modulus at +0xF0.
class BitmapObject {
public:
    char _Reserved0[0xD0];
    void *_SubD0;                                  // +0xD0
    char _ReservedD4[0xEC - 0xD4];
    std::uint32_t *_BitsEC;                        // +0xEC
    std::uint32_t _DivisorF0;                      // +0xF0
};
// Incoming index object of 008537D0.
class TableIndex {
public:
    std::uint32_t _Reserved0;
    std::uint32_t _Index4;                         // +0x04
};
// ---------------------------------------------------------------------------
// Globals of this part.
// ---------------------------------------------------------------------------
extern char g_object9F6344[];                     // 0x009F6344
extern void *g_ptrEC3758;                         // 0x00EC3758
extern void *const g_vt_A15694;                   // 0x00A15694
extern void *const g_vt_A15474;                   // 0x00A15474
extern void *const g_vt_A15494;                   // 0x00A15494
extern void *const g_vt_A15280;                   // 0x00A15280
extern const char g_str9F638C[];                  // 0x009F638C
extern const char g_strA09E84[];                  // 0x00A09E84
extern const char g_str9F9E90[];                  // 0x009F9E90
extern const char g_str9F9EC0[];                  // 0x009F9EC0
extern const std::uint16_t g_charMap98D418[];     // 0x0098D418
extern const std::uint16_t g_charMap98D4D8[];     // 0x0098D4D8
extern const char *g_strTableA1166C[];            // 0x00A1166C
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
void __security_check_cookie();                                    // 0x008C68A1
void name_object_assign(void *receiver, void *argument);            // 0x00402F90
void asset_area_base_pac_00798410(void *owner, void *result);       // 0x00798410
void std_shared_ptr_assign_00887110(void *target);                  // 0x00887110
void shared_ptr_decref(void *control);                              // 0x00606C50
void *global_hook_dispatch(std::size_t size);                       // 0x008ED5A0
void audio_registry_insert_008ECD90(void *node, int kind);          // 0x008ECD90
// ---------------------------------------------------------------------------
// Functions of this part.
// ---------------------------------------------------------------------------
int atoi_75E400(const char *text);
void push_entry(VecOwner *self);
void push_entry_775D60(VecOwner2 *self);
void info_refresh(InfoPanel *self, std::uint32_t mode);
void convert_name(const std::uint16_t *source, std::uint16_t *destination);
KeyString *string_from_table(KeyString *self, TableIndex *source);
void lazy_ensure(LazyInit *self);
std::uint32_t node_factory(void **out, SourceED *source);
std::uint32_t node_factory_7A0(void **out, SourceED *source);
std::uint32_t node_factory_820(void **out, SourceED *source);
Init15280 *init_15280(Init15280 *self);
unsigned char bitmap_test(BitmapObject *self);
    }
}
#pragma pack(pop)
