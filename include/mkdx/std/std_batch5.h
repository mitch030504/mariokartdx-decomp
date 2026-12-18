#pragma once
// ---------------------------------------------------------------------------
// std_batch5.h - shapes of the fifth std slice (B04-std continuation,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// 8-word record with a string at +0x20 (element size 0x3C).
class StringRecord3C {
public:
    std::uint32_t _W00;            // +0x00
    std::uint32_t _W04;            // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    std::uint32_t _W10;            // +0x10
    std::uint32_t _W14;            // +0x14
    std::uint32_t _W18;            // +0x18
    std::uint32_t _W1C;            // +0x1C
    void *_String;                 // +0x20
};
// Two embedded strings and their bookkeeping words.
class MsgPair {
public:
    void *_Field18;                // +0x18
    void *_Field30;                // +0x30
    std::uint32_t _Field40;        // +0x40
    std::uint32_t _Field44;        // +0x44
    std::uint32_t _Field60;        // +0x60
    std::uint32_t _Field70;        // +0x70
    std::uint32_t _Field74;        // +0x74
};
// Locale implementation header words reached by locale_init.
class Locimp {
public:
    std::uint32_t _Field10;       // +0x10
    void *_Field18;               // +0x18
};
// Map object: sentinel at +0x00, size at +0x04.
class TreeVal {
public:
    void *_Myhead;                 // +0x00
    std::uint32_t _Mysize;         // +0x04
};
// Map node whose value pointer sits at +0x08.
class MapNodeV {
public:
    MapNodeV *_Next;               // +0x00
    void *_Unk4;                   // +0x04
    void *_Value;                  // +0x08
};
// Globals.
extern void *g_msgGlobal;              // 0x00EC2A08
extern void *g_localeImpl;             // 0x00AAA5A0
extern void *g_localeImplB;            // 0x00AAA5A4
extern void *g_localeImplC;            // 0x00AAA5BC
extern void *g_localeCrtArg;           // 0x009F42A8
extern void *g_sehScopeTable_8F1CF8;   // 0x008F1CF8
// Helpers.
void *vector_release_range(void *self, void *end);                // 0x00415010
void *locimp_alloc_init(void *object, std::uint32_t arg);          // 0x00772AC0
void value_dtor(void *value);                                     // 0x0068D960
void helper_5FE020(void *field);                                  // 0x005FE020
void element_copy_410580(void *dst, void *src);                   // 0x00410580
void element_sub_413270(void *dst, void *src);                    // 0x00413270
void vector_reserve_244(void *self);                              // 0x00414630
void helper_485C10(void *sub);                                    // 0x00485C10
void seh_prolog(int scopeSize, void *scopeTable);                  // 0x008C6E5C
void set_global_locale(void *impl);                                // 0x008B3085
void uses_crt(void *field, void *argument);                        // 0x0074F790
void facet_incref(void *facet);                                    // 0x00429BC0
void security_check_cookie();                                     // 0x008C6EFB
void list_insert_finally(void *frame);                             // 0x005E84A1
void helper_4B5F60(void *self);                                   // 0x004B5F60
    }
}
