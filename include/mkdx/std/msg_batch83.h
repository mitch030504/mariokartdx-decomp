#pragma once
// ---------------------------------------------------------------------------
// msg_batch83.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_batch10.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008B6D13 - constructor of a locale-information object (this in ecx,
// two stack arguments, ret 8; the frame is established by the SEH prolog
// 008C6E8F, which is scaffolding).  It stores a two-word result of
// 008B3631, initialises the +0x08/+0x10/+0x14/+0x18 members, allocates
// [ptd+0x1C] bytes, converts three texts with 008B5F43 and two chars with
// 008B5F15 into the members, clamps +0x1C to 0 unless it is in 0..0x7E, builds
// two patterns with 008C3148 and, when the second argument is non-zero, copies
// both into the static descriptors at 0x9449EC.
// maklocstr/maklocchr/Makpat are the symbol-map roles (LIKELY).
// ---------------------------------------------------------------------------
class MsgPair83 {
public:
    std::uint32_t _First0;                                   // +0x00 (eax)
    std::uint32_t _Second4;                                  // +0x04 (edx)
};
class PtdObject83 {
public:
    char _Reserved0[0xC];
    void *_Field0C;                                          // +0x0C
    void *_Field10;                                          // +0x10
    const char *_Field14;                                    // +0x14
    const char *_Field18;                                    // +0x18
    std::uint32_t _Size1C;                                   // +0x1C
    void *_Field20;                                          // +0x20
    void *_Field24;                                          // +0x24
    std::int8_t _Byte28;                                     // +0x28
    std::int8_t _Byte29;                                     // +0x29
    std::int8_t _Byte2A;                                     // +0x2A
    std::int8_t _Byte2B;                                     // +0x2B
    std::int8_t _Byte2C;                                     // +0x2C
    std::int8_t _Byte2D;                                     // +0x2D
    std::int8_t _Byte2E;                                     // +0x2E
    std::int8_t _Byte2F;                                     // +0x2F
};
class MsgLocaleInfo83 {
public:
    char _Reserved0[8];
    std::uint32_t _Field08;                                  // +0x08
    std::uint16_t _Word0C;                                   // +0x0C
    std::uint16_t _Word0E;                                   // +0x0E
    std::uint32_t _Field10;                                  // +0x10
    std::uint32_t _Field14;                                  // +0x14
    std::uint32_t _Field18;                                  // +0x18
    std::int32_t _Field1C;                                   // +0x1C
    void *_Field20;                                         // +0x20
    void *_Field24;                                         // +0x24
    std::uint8_t _Byte28;                                    // +0x28
    char _Reserved29[3];
    MsgPair83 _Pair2C;                                      // +0x2C
};
extern void *g_ptr9449EC;                                    // 0x009449EC
extern const char g_text99CEA0[];                            // 0x0099CEA0
extern const char g_text9B538C[];                            // 0x009B538C
// 0x008C6E8F - SEH prolog (scope size, scope table) - scaffolding.
void seh_prolog_8C6E8F(std::uint32_t scopeSize, void *scopeTable);
// 0x008C6B34 - returns the per-thread data pointer (role LIKELY).
void *helper_8C6B34();
// 0x008B3631 - returns the collate pointer; the pair form also models edx.
void *crt_getcoll_008B3631();
MsgPair83 crt_getcoll_pair_008B3631();
// 0x004BDE10 - the runtime allocator.
void *operator_new_004BDE10(std::uint32_t size);
// 0x008B5F43 - string constructor (text, 0, destination pair).
void *std_maklocstr_008B5F43(const void *text, std::uint32_t zero, void *dest);
// 0x008B5F15 - char constructor (value, 0, destination pair).
std::uint32_t std_maklocchr_008B5F15(std::uint32_t value, std::uint32_t zero, void *dest);
// 0x008C3148 - pattern builder (this = object; destination and three chars).
void Makpat(void *self, void *dest, std::int32_t a, std::int32_t b, std::int32_t c);
// 0x008C6E50 - wide copy.
void thunk_memcpy_008C6E50(void *dest, const void *source, std::uint32_t size);
void construct_008B6D13(MsgLocaleInfo83 *self, std::uint32_t unused8,
                        std::uint8_t flagC);
    }
}
#pragma pack(pop)
