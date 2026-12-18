#pragma once
// ---------------------------------------------------------------------------
// msg_misc10.h - msg shapes of the cont-msg7 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc6.h"
#include "msg_misc7.h"
#include "msg_misc8.h"
#include "msg_misc9.h"
#include "std_batch5.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 006F3380: state handler.  this is the object in esi; its vtable is called at
// byte offsets +0x1B4 (no args) and +0x88 (id 5, mode 0), the sub-object at
// +0x7C points at a holder whose +0x14 word must be 2, and the sub-object at
// +0x70 has a byte gate at +0x348.  One stack argument (ret 4).
// ---------------------------------------------------------------------------
class StateHandler;
// ---------------------------------------------------------------------------
// 00874A60: 0x7C-byte float parameter block initialiser (no prologue; the
// object arrives in eax and is also the return value).  Byte flags at +0x24
// and +0x68, two words at +0x74/+0x78, floats everywhere else.  Constant
// sources are named by address because their roles are not established.
// ---------------------------------------------------------------------------
class FloatInit {
public:
    float _F00;                                   // +0x00
    float _F04;                                   // +0x04
    float _F08;                                   // +0x08
    float _F0C;                                   // +0x0C
    float _F10;                                   // +0x10
    float _F14;                                   // +0x14
    float _F18;                                   // +0x18
    float _F1C;                                   // +0x1C
    float _F20;                                   // +0x20
    unsigned char _B24;                           // +0x24
    char _Reserved25[3];
    float _F28;                                   // +0x28
    float _F2C;                                   // +0x2C
    float _F30;                                   // +0x30
    float _F34;                                   // +0x34
    float _F38;                                   // +0x38
    float _F3C;                                   // +0x3C
    float _F40;                                   // +0x40
    float _F44;                                   // +0x44
    float _F48;                                   // +0x48
    float _F4C;                                   // +0x4C
    float _F50;                                   // +0x50
    float _F54;                                   // +0x54
    float _F58;                                   // +0x58
    float _F5C;                                   // +0x5C
    float _F60;                                   // +0x60
    float _F64;                                   // +0x64
    unsigned char _B68;                           // +0x68
    char _Reserved69[3];
    float _F6C;                                   // +0x6C
    float _F70;                                   // +0x70
    std::uint32_t _W74;                           // +0x74
    std::uint32_t _W78;                           // +0x78
};
// ---------------------------------------------------------------------------
// 007FDE80: popup registration.  this+0xC04 reaches a context with the
// interface owner at +0x44 and the name owner at +0x4C (its +0x40 buffer,
// +0x168 into it, is appended to the 0x9FA928 format).  The interface object
// embedded at owner+0x58 receives four slot-5 calls (vtable byte +0x14).
// ---------------------------------------------------------------------------
class PopupInterface7 {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void _Slot5(std::uint32_t id, std::uint32_t enable); // vtable byte +0x14
};
class InterfaceOwner7 {
public:
    char _Reserved0[0x58];
    PopupInterface7 _Interface58;                 // +0x58
};
class NameOwner7 {
public:
    char _Reserved0[0x40];
    void *_Buf40;                                 // +0x40
};
class PopupCtx7 {
public:
    char _Reserved0[0x44];
    InterfaceOwner7 *_InterfaceOwner44;           // +0x44
    NameOwner7 *_NameOwner4C;                      // +0x4C
};
class MsgState7 {
public:
    char _Reserved0[0xC04];
    PopupCtx7 *_SubC04;                           // +0xC04
};
// ---------------------------------------------------------------------------
// 00774770: entry append, sibling of 00774700.  this+0x24 reaches a sub-object
// with the holder pointer at +8 and an interface embedded at +0x58; the word
// at [0xEC2A08]+0x164 is cleared first.  The 0x14-byte entry (array at
// node+0x1C, index from virtual slot 9) is {0, 0.0f, 0.0f, 1.0f, 1.0f}.
// ---------------------------------------------------------------------------
class MsgGlobal164 {
public:
    char _Reserved0[0x164];
    std::uint16_t _Word164;                       // +0x164
};
class Sub24b : public Sub24 {
public:
    char _ReservedC[0x58 - 0x0C];
    PopupInterface7 _Interface58;                 // +0x58
};
// ---------------------------------------------------------------------------
// 00873720: per-frame debug channel flush.  The channel word at +0x56C gates
// it; the loop walks 12-byte records from 0x948D6C to 0x949210 together with
// the per-index byte flags at +0x507 and the value table at +0x318.  Each
// active record logs a string (with the value when the record's first byte is
// non-zero), then the channel is closed through the pointer at 0x94347C and
// the word cleared.
// ---------------------------------------------------------------------------
class ChannelRecord {
public:
    unsigned char _Active0;                       // +0x00
    char _Reserved1[0x0B];
};
class DebugOwner {
public:
    char _Reserved0[0x318];
    std::uint32_t _Values318[1];                   // +0x318
    char _Reserved31C[0x507 - 0x31C];
    unsigned char _Flags507[1];                   // +0x507
    char _Reserved508[0x56C - 0x508];
    std::uint32_t _Channel56C;                    // +0x56C
};
struct HandlerVtbl {
    char _Reserved0[0x88];
    void (*_Slot88)(void *self, std::uint32_t id, std::uint32_t mode); // vtable byte +0x88
    char _Reserved8C[0x1B4 - 0x8C];
    std::uint32_t (*_Slot1B4)(void *self);        // vtable byte +0x1B4
};
class Sub70 {
public:
    char _Reserved0[0x348];
    unsigned char _Byte348;                       // +0x348
};
class Sub4 {
public:
    char _Reserved0[0x14];
    std::uint32_t _Value14;                       // +0x14
};
class Sub7C {
public:
    char _Reserved0[4];
    Sub4 *_Field4;                                // +0x04
};
class StateHandler {
public:
    HandlerVtbl *_Vtbl0;                          // +0x00
    char _Reserved4[0x70 - 0x04];
    Sub70 *_Sub70;                                // +0x70
    char _Reserved74[0x7C - 0x74];
    Sub7C *_Sub7C;                                // +0x7C
};
// ---------------------------------------------------------------------------
// 007A6390 / 007AC4A0: entry append variants.  In 007A6390 the object arrives
// in eax: +0 points at a context with holder at +8 and interface at +0x58,
// +8 points at a buffer owner (+0x40, optionally +0x3C when the byte at
// 0xEAD0D0 is 1).  In 007AC4A0 the object arrives in eax: +0x64 is an embedded
// interface, +0x14 a holder (+0x70 node), +0x90 a buffer owner (+0x40), and
// the byte at +0xA0 selects 0xC vs 1 for the slot-5 argument.
// ---------------------------------------------------------------------------
class Owner40b {
public:
    char _Reserved0[0x40];
    char *_Buf40;                                  // +0x40
};
class PopupEntry3 {
public:
    Sub24b *_Ctx0;                                 // +0x00
    Owner40b *_Sub8;                               // +0x08
};
class PopupEntry4 {
public:
    char _Reserved0[0x14];
    Holder70 *_Sub14;                              // +0x14
    char _Reserved18[0x64 - 0x18];
    PopupInterface7 _Interface64;                  // +0x64
    char _Reserved68[0x90 - 0x68];
    Owner40b *_Owner90;                            // +0x90
    char _Reserved94[0xA0 - 0x94];
    unsigned char _ByteA0;                         // +0xA0
};
// ---------------------------------------------------------------------------
// 008E8B30: constructor-like initialiser of a 0xC0-byte object (no prologue;
// object in eax, returned unchanged).  Six 8-byte constants are copied into
// +0x38..+0x70, then two vtables are installed, the word +0x34 is set to 0x100
// and the remaining words are cleared.  All the float slots are written with
// movss: 0x94679C at +0x78/+0x8C/+0xA0/+0xB4 and zero elsewhere.
// ---------------------------------------------------------------------------
class Init8E8B30 {
public:
    void *_Vtbl0;                                 // +0x00
    void *_Vtbl4;                                 // +0x04
    std::uint32_t _Word8;                         // +0x08
    std::uint32_t _WordC;                         // +0x0C
    std::uint32_t _Word10;                        // +0x10
    std::uint32_t _Word14;                        // +0x14
    std::uint32_t _Word18;                        // +0x18
    std::uint32_t _Word1C;                        // +0x1C
    std::uint32_t _Word20;                        // +0x20
    std::uint32_t _Word24;                        // +0x24
    std::uint32_t _Word28;                        // +0x28
    unsigned char _Byte2C;                        // +0x2C
    char _Reserved2D[3];
    std::uint32_t _Word30;                        // +0x30
    std::uint32_t _Word34;                        // +0x34
    double _D38;                                  // +0x38
    double _D40;                                  // +0x40
    float _F48;                                   // +0x48
    float _F4C;                                   // +0x4C
    float _F50;                                   // +0x50
    float _F54;                                   // +0x54
    double _D58;                                  // +0x58
    double _D60;                                  // +0x60
    double _D68;                                  // +0x68
    double _D70;                                  // +0x70
    float _F78;                                   // +0x78
    float _F7C;                                   // +0x7C
    float _F80;                                   // +0x80
    float _F84;                                   // +0x84
    float _F88;                                   // +0x88
    float _F8C;                                   // +0x8C
    float _F90;                                   // +0x90
    float _F94;                                   // +0x94
    float _F98;                                   // +0x98
    float _F9C;                                   // +0x9C
    float _FA0;                                   // +0xA0
    float _FA4;                                   // +0xA4
    float _FA8;                                   // +0xA8
    float _FAC;                                   // +0xAC
    float _FB0;                                   // +0xB0
    float _FB4;                                   // +0xB4
    std::uint32_t _WordB8;                        // +0xB8
    std::uint16_t _WordBC;                        // +0xBC
};
// ---------------------------------------------------------------------------
// 005F5C80: debug dump + validation, this in edi, one stack argument (a byte
// array, ret 4).  When the byte at +0x78 is set, ten bytes of the argument are
// logged through 0x943450 with the string at 0x9B4E5C, then the closing string
// 0x9B4E64.  The embedded object at +0x24 is then asked (slot 6, count 10,
// text), 0x854240 is called on it and slot 8 must return 10 for a zero result;
// otherwise the function returns 0x61.
// ---------------------------------------------------------------------------
class Sub24c {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void _Slot5();
    virtual unsigned char _Slot6(const char *text, std::uint32_t count); // vtable byte +0x18
    virtual void _Slot7();
    virtual std::uint32_t _Slot8();                // vtable byte +0x20
};
class Owner5F {
public:
    char _Reserved0[0x24];
    Sub24c _Sub24;                                // +0x24
    char _Reserved28[0x74 - 0x28];
    std::uint32_t _Field74;                       // +0x74
    unsigned char _Byte78;                        // +0x78
};
// ---------------------------------------------------------------------------
// 007E69F0: SEH-guarded update (frame omitted), this in esi.  When the pointer
// at +0x1C exists it is passed to 0x7D48A0 with 1; if the word at +0xFC is
// still zero, 0x3DC bytes are allocated, initialised through 0x7BC940 (its eax
// return becomes the stored pointer) and the word at +0x3D8 is set to 0x12.
// The null-pointer dereference on allocation failure is the lift's.
// ---------------------------------------------------------------------------
class Object3D8 {
public:
    char _Reserved0[0x3D8];
    std::uint32_t _Field3D8;                      // +0x3D8
};
class Owner7E {
public:
    char _Reserved0[0x1C];
    void *_Sub1C;                                 // +0x1C
    char _Reserved20[0xFC - 0x20];
    void *_WordFC;                                // +0xFC
};
// 007F4B30: same SEH-guarded update as 007E69F0 with the pointers at +0x4DC
// and +0x5BC.
class Owner7F {
public:
    char _Reserved0[0x4DC];
    void *_Sub4DC;                                // +0x4DC
    char _Reserved4E0[0x5BC - 0x4E0];
    void *_Word5BC;                               // +0x5BC
};
// ---------------------------------------------------------------------------
// 006A4730: state update, this moved from ecx to esi.  Only state 7 at +0x7C
// runs.  The manager at 0xEAEE90 gets slot 8 (vtable byte +0x20); its result's
// +0x810 flags are tested later.  The counter at +0xD5C wraps 5 -> 0 else
// increments, and the code continues only when the stored value is 1 (the
// reloaded value decremented to zero).  Then the interface at +0x114 gets
// slot 5 (0xF530EBBD, 2) when bit 0x400 is set, slot 6 (0xF530EBBD) gives an
// index into the table at 0xA8F430 which is reported through 0x830E90 with
// (3, 0x9DA214, 0x2FA), and the function recurses before 0x6A5410(this, 1).
// ---------------------------------------------------------------------------
class Manager20 {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void _Slot5();
    virtual void _Slot6();
    virtual void _Slot7();
    virtual void *_Slot8();                       // vtable byte +0x20
};
class Interface114 {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void _Slot5(std::uint32_t id, std::uint32_t arg); // vtable byte +0x14
    virtual std::uint32_t _Slot6(std::uint32_t id);           // vtable byte +0x18
};
class Object810 {
public:
    char _Reserved0[0x810];
    std::uint32_t _Flags810;                      // +0x810
};
class State6A {
public:
    char _Reserved0[0x7C];
    std::uint32_t _State7C;                       // +0x7C
    char _Reserved80[0x114 - 0x80];
    Interface114 _Interface114;                   // +0x114
    char _Reserved118[0xD5C - 0x118];
    std::uint32_t _CounterD5C;                    // +0xD5C
};
extern float g_fA17B10;                            // 0x00A17B10
extern float g_fA17B0C;                            // 0x00A17B0C
extern float g_fA17B08;                            // 0x00A17B08
extern float g_fA17B04;                            // 0x00A17B04
extern float g_fA17B00;                            // 0x00A17B00
extern float g_fA17AFC;                            // 0x00A17AFC
extern float g_fA17AF8;                            // 0x00A17AF8
extern float g_fA17AF4;                            // 0x00A17AF4
extern float g_fA17AF0;                            // 0x00A17AF0
extern float g_fA17724;                            // 0x00A17724
extern float g_fA17774;                            // 0x00A17774
extern float g_f99318C;                            // 0x0099318C
extern float g_f946784;                            // 0x00946784
extern float g_f94677C;                            // 0x0094677C
extern float g_f992304;                            // 0x00992304
extern const ChannelRecord g_channelRecords948D6C[]; // 0x00948D6C
extern const ChannelRecord g_channelRecordsEnd949210[]; // 0x00949210
extern const char g_strA13AFC[];                   // 0x00A13AFC
extern const char g_strA101F8[];                   // 0x00A101F8
extern const char g_strA13B00[];                   // 0x00A13B00
extern void (*g_log943450)(std::uint32_t channel, const char *format, ...); // 0x00943450
extern void (*g_release94347C)(std::uint32_t channel); // 0x0094347C
extern void *g_9EC808;                            // 0x009EC808
extern void (*g_format9434CC)(char *out, const char *format, ...); // 0x009434CC
extern const char g_strA102E0[];                   // 0x00A102E0
extern const char g_strA1031C[];                   // 0x00A1031C
extern void (*g_check943658)(std::uint32_t kind, const char *message, const char *file, std::uint32_t code); // 0x00943658
extern unsigned char g_byteEAD0D0;                 // 0x00EAD0D0
extern const char g_str9F64C0[];                   // 0x009F64C0
extern double g_d948900;                           // 0x00948900
extern double g_d948908;                           // 0x00948908
extern double g_d948910;                           // 0x00948910
extern double g_d948918;                           // 0x00948918
extern double g_d948920;                           // 0x00948920
extern double g_d948928;                           // 0x00948928
extern void *const g_vt_A15558;                    // 0x00A15558
extern const char g_str9B4E5C[];                   // 0x009B4E5C
extern const char g_str9B4E64[];                   // 0x009B4E64
extern const char g_strA08434[];                   // 0x00A08434
extern const char g_strA04A70[];                   // 0x00A04A70
extern void *g_ptrEAEE90;                          // 0x00EAEE90
extern std::uint32_t g_tableA8F430[];              // 0x00A8F430
extern const char g_str9DA214[];                   // 0x009DA214
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
void helper_7FB330(std::uint32_t a, std::uint32_t b); // 0x007FB330
void helper_6D62E0(void *a, void *b, std::uint32_t c); // 0x006D62E0 (eax = 0xFE, ecx = 0 are register arguments)
void CHandle__vtable_init_004B75D0(void *handle, std::uint32_t arg); // 0x004B75D0 (symbol-map name)
unsigned char helper_854240(void *object);         // 0x00854240
void *operator_new(std::size_t size);             // 0x00830CA0
void helper_7D48A0(void *object, std::uint32_t flag); // 0x007D48A0
void *helper_7BC940(void *object, const char *a, const char *b, std::uint32_t flag); // 0x007BC940 (returns the object in eax)
void helper_6A5410(void *self, std::uint32_t arg); // 0x006A5410 (arg in eax)
void error_helper(std::uint32_t count, void *table, std::uint32_t code, std::uint32_t value); // 0x00830E90 (4-arg form)
// ---------------------------------------------------------------------------
// Functions of this part.
// ---------------------------------------------------------------------------
FloatInit *init_float_params(FloatInit *self);
void popup_register_7FDE80(MsgState7 *self);
void push_entry_774770(VecOwner *self);
void channel_flush(DebugOwner *self);
void state_update_6F3380(StateHandler *self, unsigned char flag);
void vector3_nan_report(const float *vector, std::uint32_t tag, std::uint32_t arg);
void push_entry_7A6390(PopupEntry3 *self);
void push_entry_7AC4A0(PopupEntry4 *self);
void popup_register_7FE8F0(MsgState7 *self);
Init8E8B30 *init_8E8B30(Init8E8B30 *self);
std::uint32_t check_5F5C80(Owner5F *self, const char *text);
void update_7E69F0(Owner7E *self);
void update_7F4B30(Owner7F *self);
void state_update_6A4730(State6A *self);
    }
}
#pragma pack(pop)
