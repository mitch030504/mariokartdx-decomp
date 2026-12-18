#pragma once
// ---------------------------------------------------------------------------
// msg_misc11.h - msg shapes of the cont-msg7 continuation (B04-std), part 2.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc10.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 006FDDE0: update of the object reached through this+0x0C -> +0x54 (no
// prologue; the argument arrives in eax).  The target's +0x14/+0x18 words are
// set to 4, 0x484360 runs on its +0x1148 sub-object and, depending on the
// result (1) and 0x71DA30, either reports through 0x830E90 and returns 0, or
// returns 1 without touching anything.
// ---------------------------------------------------------------------------
class FadeState;
// ---------------------------------------------------------------------------
// 007300C0: initialises one 0x58-byte element of the array based at this
// (index * 0x58), with this in ebx and four stack arguments (index, two
// floats; ret 0x10).  Two sub-objects of the element (+0xE4 and +0x13C) are
// constructed by 0x8EF8D0 and flagged (byte +0x28 = 1, word +0x30 = 1); the
// floats from the stack go to +0x124 and +0x17C, the words 0x679/0x67A to
// +0x12C/+0x184.  A value from the vtable slot at +0x5C of [this+8]'s first
// object (0xFFFFFFFF when absent, argument 0x9EF8D0) goes to +0x134/+0x18C.
// Finally this+0xE4 and index+2 are stored at +0xD4/+0xDC.
// ---------------------------------------------------------------------------
class Sub08Vtbl;
// ---------------------------------------------------------------------------
// 0079CD60: entry append, this moved from eax to edi.  The object at +0x84 is
// a context (holder at +8, interface at +0x58); 0x79CE30(this) returns the
// entry's first word.  The entry {result, 0, 0, 1, 1} goes to the node's array
// at the index from slot 9 (name 0x9FA6E0), then the interface gets slot 5
// with (0xF13DC96E, 1).
// ---------------------------------------------------------------------------
class PopupEntry5 {
public:
    char _Reserved0[0x84];
    Sub24b *_Sub84;                                // +0x84
};
class HolderC {
public:
    char _Reserved0[0xC];
    void *_Ctx0C;                                 // +0x0C
};
class Ctx54 {
public:
    char _Reserved0[0x54];
    FadeState *_Target54;                         // +0x54
};
class FadeState {
public:
    std::uint32_t _Field14;                       // +0x14
    std::uint32_t _Field18;                       // +0x18
    char _Reserved1C[0x1148 - 0x1C];
    void *_Sub1148;                               // +0x1148
    char _Reserved114C[0x13B4 - 0x114C];
    unsigned char _Byte13B4;                      // +0x13B4
};
// ---------------------------------------------------------------------------
// 00468D70: rebuilds the 0x100-byte text buffer at this+0xDD0 (SEH frame
// omitted).  It computes strlen of the buffer with an inlined byte loop, copies
// it into a stack SSO string, builds a second stack string from the 10-char
// literal at 0x9B2284, passes the second one to 0x850B00 (this in ecx), and
// finally clears the original buffer with memset(buffer, 0, 0x100).
// ---------------------------------------------------------------------------
class Owner46 {
public:
    char _Reserved0[0xDD0];
    char _TextDD0[1];                            // +0xDD0
};
// ---------------------------------------------------------------------------
// 00771560: builds a timestamp into the 0x104-byte text at this+0 (time() into
// a local, localtime(), then sprintf(this, 0x104, 0x9F61E0, year%100, mon+1,
// mday, hour, min, sec)), clears the word at +0x104 and byte at +0x108 first,
// copies four words from 0x9F6250..0x9F625C to 0xA5C824..0xA5C830, sets
// 0xEAF47C = 1 and marks 13 12-byte records of [0xEC3740]+8 with byte +8 = 1,
// the record indices coming from the table at 0x9F6260.
// ---------------------------------------------------------------------------
class Tm {
public:
    std::uint32_t _Sec0;                          // +0x00
    std::uint32_t _Min4;                          // +0x04
    std::uint32_t _Hour8;                         // +0x08
    std::uint32_t _MdayC;                         // +0x0C
    std::uint32_t _Mon10;                         // +0x10
    std::uint32_t _Year14;                        // +0x14
};
class TimeEntry {
public:
    char _Reserved0[8];
    unsigned char _Flag8;                         // +0x08
};
class TimeTable {
public:
    char _Reserved0[8];
    TimeEntry *_Array8;                           // +0x08
};
class TimeOwner {
public:
    char _Text0[0x104];                           // +0x00 (sprintf destination)
    std::uint32_t _Word104;                       // +0x104
    unsigned char _Byte108;                       // +0x108
};
class Sub08b {
public:
    Sub08Vtbl *_Vtbl0;                            // +0x00
};
struct Sub08Vtbl {
    char _Reserved0[0x5C];
    void *(*_Slot5C)(void *self, void *arg);       // vtable byte +0x5C
};
class Sub08 {
public:
    Sub08b *_Object0;                             // +0x00
};
class SubE4b {
public:
    char _Reserved0[0x28];
    unsigned char _Byte28;                        // +0x28
    char _Reserved29[0x30 - 0x29];
    std::uint32_t _Word30;                        // +0x30
};
class Elem58 {
public:
    char _Reserved0[0xE4];
    SubE4b _SubE4;                                // +0xE4
    char _Reserved118[0x124 - 0x118];
    float _F124;                                  // +0x124
    std::uint32_t _W12C;                          // +0x12C
    std::uint32_t _W134;                          // +0x134
    SubE4b _Sub13C;                               // +0x13C
    char _Reserved170[0x17C - 0x170];
    float _F17C;                                  // +0x17C
    std::uint32_t _W184;                          // +0x184
    std::uint32_t _W18C;                          // +0x18C
};
class Owner73 {
public:
    char _Reserved0[8];
    Sub08 *_Sub8;                                 // +0x08
    char _ReservedC[0xD4 - 0x0C];
    void *_PtrD4;                                 // +0xD4
    char _ReservedD8[0xDC - 0xD8];
    std::uint32_t _ValueDC;                        // +0xDC
};
// ---------------------------------------------------------------------------
// 008ED600: node factory, the 008ED690 sibling with vtable 0xA15098.  The
// 0x38-byte node is allocated, initialised (vtable at +4 0x948D50, +8 = -1,
// counters cleared, byte +0x2C and +0x34 zeroed), then 0x8EC520 is called with
// this in ecx and the stack argument in eax.  On a non-null result the node's
// vtable slot 0 runs with 0, 0x8ED470 is called and *out (edi) is cleared; on
// null 0x8ECD90(0xF) is called and *out receives the node.  The result is the
// 0x8EC520 return value.
// ---------------------------------------------------------------------------
struct Node38Vtbl {
    void (*_Slot0)(void *self, std::uint32_t arg); // vtable byte +0x00
};
// ---------------------------------------------------------------------------
// 008704D0: one-shot instance bootstrap (no object register; boolean result).
// The word at 0xEAF98C caches the instance.  When empty, 0x94315C(name) creates
// it and eight interfaces are created through 0x943158(instance, name) and
// stored at 0xEAF990..0xEAF9AC.  The result is whether the instance is set.
// The partition name says direct3dcreate9 (LIKELY only).
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Globals.
// ---------------------------------------------------------------------------
extern const char g_str9FA6E0[];                   // 0x009FA6E0
extern void *g_table9B070C;                        // 0x009B070C
extern void *g_msgTable_9B0E88;                    // 0x009B0E88
extern void *g_msgTable_9B2338;                    // 0x009B2338
extern const char g_str9B2284[];                   // 0x009B2284
extern void *g_instanceEAF98C;                      // 0x00EAF98C
extern void *g_ifaceEAF990;                         // 0x00EAF990
extern void *g_ifaceEAF994;                         // 0x00EAF994
extern void *g_ifaceEAF998;                         // 0x00EAF998
extern void *g_ifaceEAF99C;                         // 0x00EAF99C
extern void *g_ifaceEAF9A0;                         // 0x00EAF9A0
extern void *g_ifaceEAF9A4;                         // 0x00EAF9A4
extern void *g_ifaceEAF9A8;                         // 0x00EAF9A8
extern void *g_ifaceEAF9AC;                         // 0x00EAF9AC
extern const char g_strA1372C[];                   // 0x00A1372C
extern const char g_strA13740[];                   // 0x00A13740
extern const char g_strA13750[];                   // 0x00A13750
extern const char g_strA13764[];                   // 0x00A13764
extern const char g_strA13778[];                   // 0x00A13778
extern const char g_strA1378C[];                   // 0x00A1378C
extern const char g_strA137A0[];                   // 0x00A137A0
extern const char g_strA137BC[];                   // 0x00A137BC
extern const char g_strA137D0[];                   // 0x00A137D0
extern void *(*g_create94315C)(const char *name);   // 0x0094315C
extern void *(*g_create943158)(void *instance, const char *name); // 0x00943158
extern void (*g_time9433AC)(std::int32_t *out);     // 0x009433AC
extern void *(*g_localtime9433A0)(std::int32_t *time); // 0x009433A0
extern const char g_fmt9F61E0[];                    // 0x009F61E0
extern int (*g_sprintf9434C4)(char *out, std::uint32_t size, const char *format, ...); // 0x009434C4
extern std::uint32_t g_9F6250;                      // 0x009F6250
extern std::uint32_t g_9F6254;                      // 0x009F6254
extern std::uint32_t g_9F6258;                      // 0x009F6258
extern std::uint32_t g_9F625C;                      // 0x009F625C
extern std::uint32_t g_A5C824;                      // 0x00A5C824
extern std::uint32_t g_A5C828;                      // 0x00A5C828
extern std::uint32_t g_A5C82C;                      // 0x00A5C82C
extern std::uint32_t g_A5C830;                      // 0x00A5C830
extern void *g_ptrEC3740;                          // 0x00EC3740
extern std::uint32_t g_EAF47C;                      // 0x00EAF47C
extern const std::uint32_t g_table9F6260[];         // 0x009F6260
extern void *const g_9EF8D0;                        // 0x009EF8D0
extern std::uint32_t g_A7AF28;                      // 0x00A7AF28
extern const char g_fmt9EE7E8[];                    // 0x009EE7E8
extern void *const g_vt_A15098;                     // 0x00A15098
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
void *helper_79CE30(void *self);                   // 0x0079CE30
std::uint32_t helper_484360(void *self, void *table, std::uint32_t a, std::uint32_t b, std::uint32_t c); // 0x00484360
std::uint32_t helper_71DA30();                     // 0x0071DA30 (result in al)
void helper_484AB0(std::uint32_t arg);             // 0x00484AB0
void error_helper(std::uint32_t count, void *table, std::uint32_t code); // 0x00830E90
void helper_850B00(void *self);                    // 0x00850B00 (this in ecx; symbol-map name string_triple_dtor)
void *memset(void *destination, int value, std::size_t count); // 0x008C6F7E
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
void push_entry_79CD60(PopupEntry5 *self);
unsigned char fade_update(HolderC *holder);
void build_text(Owner46 *self);
unsigned char create_instance();
TimeOwner *init_timestamp(TimeOwner *self);
void init_element_7300C0(Owner73 *self, std::uint32_t index, float first, float second);
void ctor_8EF8D0(void *object);                     // 0x008EF8D0
void format_time(char *buffer);
std::uint32_t node_factory_8ED600(void *arg, Node38 **out);
void *helper_8EC520(void *node, void *arg);        // 0x008EC520 (ecx = node, eax = arg)
void helper_8ED470(void *node);                     // 0x008ED470
    }
}
#pragma pack(pop)
