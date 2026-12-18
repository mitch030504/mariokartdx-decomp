#pragma once
// ---------------------------------------------------------------------------
// msg_misc8.h - msg shapes of the cont-msg6 continuation (B04-std), part 1.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets (the lift shows unaligned accesses in several of them).
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc7.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Msg registration family (same shape as msg_vtable_register.h of cont-msg2;
// re-declared here because each continuation directory is self-contained).
// ---------------------------------------------------------------------------
// The object the family is called on (thiscall, `this` moved to esi).
class MsgState {
public:
    char _Reserved0[0xC04];
    void *_TargetC04;                              // +0xC04
};
// [MsgState+0xC04]: the name owner and the interface owner.
struct MsgTarget {
    char _Reserved0[0x44];
    void *_SinkOwner44;                            // +0x44
    char _Reserved48[4];
    void *_NameOwner4C;                            // +0x4C
};
struct MsgNameOwner {
    char _Reserved0[0x40];
    char *_NameBuffer40;                           // +0x40
};
// The interface whose vtable slot 5 (byte +0x14) takes one registration.
class RegisterSink {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void register_entry(unsigned hash, int enable);
};
// 0x004032E0 - appends the formatted record to the destination buffer.
void record20_rgba_append(void *destination, const void *source);
// ---------------------------------------------------------------------------
// 007B6A10: initialiser of the object at esi.  The words are cleared and a
// 20-byte literal is assigned into the string header at +0x15C; the object
// reached through [0xEC3738] gets 0x64 bytes cleared from +0x10C and two words
// at +0x10/+0x14 cleared.
// ---------------------------------------------------------------------------
// String header (SSO layout: union at +0, size +0x10, capacity +0x14).
class KeyString {
public:
    unsigned char _FirstByte0;                     // +0x00 (first byte of the SSO buffer / data pointer)
    char _Reserved1[3];
    char *_Ptr0;                                   // +0x00
    char _Reserved4[0x0C];                          // SSO buffer bytes 4..0xF
    std::uint32_t _Size10;                         // +0x10
    std::uint32_t _Capacity14;                      // +0x14
};
class InitObject130 {
public:
    char _Reserved0[0x130];
    std::uint32_t _Word130;                        // +0x130
    unsigned char _Byte134;                        // +0x134
    std::uint32_t _Word135;                        // +0x135
    std::uint32_t _Word139;                        // +0x139
    std::uint32_t _Word13D;                        // +0x13D
    std::uint32_t _Word141;                        // +0x141
    std::uint32_t _Word145;                        // +0x145
    std::uint32_t _Word149;                        // +0x149
    std::uint32_t _Word14D;                        // +0x14D
    std::uint32_t _Word151;                        // +0x151
    std::uint32_t _Word155;                        // +0x155
    char _Reserved159[3];
    KeyString _String15C;                          // +0x15C
    char _Reserved174[4];
    std::uint32_t _Word178;                        // +0x178
    unsigned char _Byte17C;                        // +0x17C
    unsigned char _Byte17D;                        // +0x17D
    char _Reserved17E[6];
    unsigned char _Byte184;                        // +0x184
};
// [0xEC3738]: context object; only the touched fields are named.
class ContextEC3738 {
public:
    char _Reserved0[0x10];
    std::uint32_t _Word10;                         // +0x10
    std::uint32_t _Word14;                         // +0x14
    char _Reserved18[0x10C - 0x18];
    unsigned char _Byte10C;                        // +0x10C
};
// ---------------------------------------------------------------------------
// 005F6E20: a global report object at [0xEC28A8]; its string starts at +0x2EC.
// ---------------------------------------------------------------------------
class ReportSource {
public:
    char _Reserved0[0x2EC];
    char _Text2EC[1];                              // +0x2EC (NUL-terminated byte string)
};
// ---------------------------------------------------------------------------
// 008EC060: constructor of a 0x90-byte object; two vtables installed in the
// lift's order (+4 first, +0 near the end) and all counters cleared.  The
// float slots are written with movss from a zeroed xmm0.
// ---------------------------------------------------------------------------
class Init150B8 {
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
    float _F3C;                                // +0x3C
    float _F40;                                // +0x40
    float _F44;                                // +0x44
    float _F48;                                // +0x48
    float _F4C;                                // +0x4C
    float _F50;                                // +0x50
    float _F54;                                // +0x54
    float _F58;                                // +0x58
    float _F5C;                                // +0x5C
    float _F60;                                // +0x60
    float _F64;                                // +0x64
    float _F68;                                // +0x68
    std::uint32_t _Word6C;                         // +0x6C
    std::uint32_t _Word70;                         // +0x70
    std::uint32_t _Word74;                         // +0x74
    std::uint32_t _Word78;                         // +0x78
    std::uint32_t _Word7C;                         // +0x7C
    float _F80;                                // +0x80
    float _F84;                                // +0x84
    char _Reserved88[4];
    unsigned char _Byte8C;                         // +0x8C
};
// ---------------------------------------------------------------------------
// 007A79D0 / 007A7A50: a selection counter with an embedded interface at +0x64.
// ---------------------------------------------------------------------------
class SelectionIface {
public:
    virtual void _Slot0();
    virtual void _Slot1();
    virtual void _Slot2();
    virtual void _Slot3();
    virtual void _Slot4();
    virtual void select_entry(std::uint32_t entry, std::uint32_t mode);
};
class Selector {
public:
    char _Reserved0[0x64];
    SelectionIface _Iface64;                       // +0x64
    char _Reserved68[0x9C - 0x68];
    std::uint32_t _Count9C;                        // +0x9C
    std::uint32_t _IndexA0;                        // +0xA0
};
// [0xEAEE70]: object whose +0x8C word is passed on with the selector update.
class SubEAEE70 {
public:
    char _Reserved0[0x8C];
    void *_Field8C;                                // +0x8C
};
// ---------------------------------------------------------------------------
// 008E0CE0: float grid; row count at +4, row array at +8, row ends at +0xC,
// extra pointer at +0x10, two words at +0x14/+0x18.
// ---------------------------------------------------------------------------
class FloatGrid {
public:
    void *_Vtbl0;                                  // +0x00
    std::uint32_t _Count4;                         // +0x04
    float *_Array8;                                // +0x08
    float *_EndC;                                  // +0x0C
    float *_Ptr10;                                 // +0x10
    std::uint32_t _Word14;                         // +0x14
    std::uint32_t _Word18;                         // +0x18
};
// ---------------------------------------------------------------------------
// Globals of this part.
// ---------------------------------------------------------------------------
extern ContextEC3738 *g_objectEC3738;             // 0x00EC3738
extern const char g_str9B2494[];                  // 0x009B2494
extern ReportSource *g_reportSourceEC28A8;        // 0x00EC28A8
extern const char g_text9B4E78[];                 // 0x009B4E78
extern const char g_text9B4E80[];                 // 0x009B4E80
extern const char g_text9B4E84[];                 // 0x009B4E84
extern const char g_text9B4E90[];                 // 0x009B4E90
extern const char g_text9B4E94[];                 // 0x009B4E94
extern int (*g_sink943434)(void *buffer, const char *text);   // 0x00943434
extern void (*g_errorLog9434C4)(int result, int limit, const char *a,
                               const char *b, int c, int d,
                               const char *e, const char *f); // 0x009434C4
extern void *const g_vt_A150B8;                   // 0x00A150B8
extern const char g_str9FAB30[];                  // 0x009FAB30
extern void *g_ptrEC2A34;                         // 0x00EC2A34
extern SubEAEE70 *g_ptrEAEE70;                    // 0x00EAEE70
extern const char g_str9BEF20[];                  // 0x009BEF20
extern const char g_str9BEF38[];                  // 0x009BEF38
extern void *const g_vt_A15D30;                   // 0x00A15D30
extern std::uint32_t g_selectorTableA9C74C[];     // 0x00A9C74C
// ---------------------------------------------------------------------------
// Callees (names as registered in the batch MAPPING / symbol map).
// ---------------------------------------------------------------------------
void crt_memset(void *destination, int value, std::size_t size);   // 0x008C6F7E
void string_assign_404BA0(KeyString *self, const char *text,
                          std::size_t length);                    // 0x00404BA0
void log_printf_va(const char *format, ...);                       // 0x00830E90
void CHandle__vtable_init_004B75D0(void *handle, void *arg);       // 0x004B75D0
std::int32_t helper_num_get_008B3AA6(const char *text, const char **end,
                                     int base, int *error);        // 0x008B3AA6
void invalid_argument__vtable_init_008B2B79(const void *what);    // 0x008B2B79
void throw_out_of_range(const void *what);                         // 0x008B2C13
// ---------------------------------------------------------------------------
// Functions of this part.
// ---------------------------------------------------------------------------
void popup_register_007FDBF0(MsgState *self);
void popup_register_007FED40(MsgState *self);
void init_130(InitObject130 *self);
void copy_name_and_report(void *destination);
void init_150B8(Init150B8 *self);
std::int32_t parse_int(KeyString *self);
void selector_dec(Selector *self);
void selector_inc(Selector *self);
FloatGrid *init_float_grid(FloatGrid *self, float *array, std::uint32_t count, std::size_t bytes);
    }
}
#pragma pack(pop)
