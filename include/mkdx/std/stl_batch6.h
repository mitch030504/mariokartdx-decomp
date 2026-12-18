#pragma once
// ---------------------------------------------------------------------------
// stl_batch6.h - stl shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// MSVC (Dinkumware) short-string shape: 16-byte buffer, size, capacity.
// ---------------------------------------------------------------------------
struct MsvcString16 {
    char _Buf[16];                       // +0x00
    std::uint32_t _Size;                 // +0x10
    std::uint32_t _Capacity;             // +0x14
};
// 0x2C-byte element written by 00898A60: three words, a string at +0xC and a
// trailing word.
struct DequeElem {
    std::uint32_t _Word0;                // +0x00
    std::uint32_t _Word4;                // +0x04
    std::uint32_t _Word8;                // +0x08
    char _StrBufC[0x10];                 // +0x0C (string buffer)
    std::uint32_t _StrSize1C;            // +0x1C
    std::uint32_t _StrCap20;             // +0x20
    char _Pad24[4];
    std::uint32_t _Word28;               // +0x28
};
// Stack block the copy reads from ([ebp-0x40] in 00898A60): the string is
// written, the words are only read there (see the function note).
struct CopySource {
    std::uint32_t _Word0;                // [ebp-0x40]
    std::uint32_t _Word4;                // [ebp-0x3C]
    std::uint32_t _Word8;                // [ebp-0x38]
    MsvcString16 _Str;                   // [ebp-0x34]
    std::uint32_t _Pad1C;                // [ebp-0x1C]
    std::uint32_t _Word18;               // [ebp-0x18]
};
// 16-byte-element vector control block (the three pointers the code reloads).
struct Vector16 {
    void *_Begin0;                       // +0x00
    void *_End4;                         // +0x04
    void *_EndOfStorage8;                // +0x08
};
// 0x18-byte-element vector control block.
struct Vector24 {
    void *_Begin0;                       // +0x00
    void *_End4;                         // +0x04
    void *_EndOfStorage8;                // +0x08
};
// 0x3C-byte-element vector control block.
struct Vector3C {
    void *_Begin0;                       // +0x00
    void *_End4;                         // +0x04
    void *_EndOfStorage8;                // +0x08
};
// Length-error text pushed before the throw in 00866270.
extern char g_vectorLengthErrorText[];   // 0x0099C72C
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x004047D0 - string assign; this = destination string (ecx), stack args are
// (source, offset, count) with count = -1 meaning "to the end".
void string_assign_from(MsvcString16 *self, const MsvcString16 *source,
                        std::uint32_t offset, std::uint32_t count);
// 0x00898B35 - shared tail entered when the loop count reaches zero.
void deque_copy_end();
// 0x00866270 helpers.
void throw_length_error(const char *message);              // 0x008B2BC6
void *allocate_16(std::uint32_t count);                     // 0x006A06E0
void *move_range_10(void *dest, void *first, void *last);   // 0x00835480
void destroy_range(void *first, void *last, void *unused);  // 0x00866AB0
// 0x00866270 - grows the 16-byte-element vector to hold `count` elements:
// throws when count > 0xFFFFFFF, does nothing when the current capacity
// (byte span >> 4) already covers it; otherwise allocates count elements,
// moves [begin,end) to the new buffer, destroys the moved-from range, frees
// the old buffer, and rewrites begin/end/capacity.
void vector16_reserve_866270(Vector16 *self, std::uint32_t count);
// 0x00866160 helpers (0x18-byte elements).
void *allocate_24(std::uint32_t count);                     // 0x008665C0
void *copy_range_18(void *dest, void *first, void *last);   // 0x00866B40
// 0x00866160 - the same reserve pattern for 0x18-byte elements: throw above
// 0xAAAAAAA, capacity = byte span / 0x18, allocate, copy [begin,end), walk the
// old range, free the old buffer, rewrite the three pointers.
void vector24_reserve_866160(Vector24 *self, std::uint32_t count);
// 0x00866350 helpers (0x3C-byte elements).
void *allocate_3C(std::uint32_t count);                     // 0x00866620
void *copy_range_3C(void *dest, void *first, void *last);   // 0x00866B90
// 0x00866350 - the same reserve pattern for 0x3C-byte elements: throw above
// 0x4444444, capacity = byte span / 0x3C, allocate, copy [begin,end), free the
// old buffer, rewrite the three pointers (new end/capacity use count*15*4).
void vector3C_reserve_866350(Vector3C *self, std::uint32_t count);
// 0x00898A60 - constructs one 0x2C-byte element: copies the three source
// words, initialises and assigns the string member, copies the trailing word,
// destroys the temporary string (heap block counted in 0x00EAF02C and freed
// through 0x00943480 when its capacity is not small), then advances.
// The source words at [ebp-0x40..-0x38] and the trailing word [ebp-0x18] are
// read but never written in this body (not established; kept as-is).
void deque_copy_construct_898A60(DequeElem *dest);
    }
}
#pragma pack(pop)
