#pragma once
// ---------------------------------------------------------------------------
// std_batch24.h - shapes of the cont-msg16 std slice (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_containers.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00867BE0 - map<string, shared_ptr<T>> lookup that copies the mapped
// shared_ptr (empty when the key is absent) into the caller's slot.
// The owner object holds the map subobject at +0x18; the map's _Myhead (the
// end iterator) is at +0x1C.
// ---------------------------------------------------------------------------
class StringSharedMapOwner {
public:
    char _Reserved00[0x18];   // +0x00
    std::uint32_t _MapUnk0;   // +0x18  first word of the map subobject (not read here)
    void *_MapHead;          // +0x1C  _Myhead == end iterator
};
// Shared-owner pair stored as the mapped value (node +0x28 / +0x2C).
class SharedPtrPair24 {
public:
    void *_Ptr;              // +0x00
    void *_Ctrl;             // +0x04
};
// Control block behind the pair: object slot and use count.
class SharedCount24 {
public:
    void *_Object0;          // +0x00
    std::uint32_t _Uses4;     // +0x04
};
// Char string local (Dinkumware layout): SSO buffer, size, capacity.
class LocalString24 {
public:
    union {
        char *_Ptr;          // +0x00
        char _Buf[16];       // +0x00
    } _Bx;
    std::uint32_t _Size;     // +0x10
    std::uint32_t _Cap;      // +0x14
};
// Map node as this lift sees it: links, char key at +0x0C (size +0x1C,
// capacity +0x20), mapped pair at +0x28 and the nil flag at +0x31.
class SharedMapNode24 {
public:
    void *_Next;             // +0x00
    void *_Parent;           // +0x04
    void *_Left;             // +0x08
    union {
        char *_Ptr;          // +0x0C
        char _Buf[16];       // +0x0C
    } _Bx;
    std::uint32_t _Mysize;   // +0x1C
    std::uint32_t _Myres;    // +0x20
    void *_Value;            // +0x28
    void *_Control;          // +0x2C
    unsigned char _Isnil;    // +0x31
};
// Callees (names resolve through the MAPPING / state registries).
void std_string_assign(void *self, const char *text,
                       std::uint32_t length);            // 0x00404BA0
int memcmp_429D30(const void *left, const void *right,
                  std::uint32_t count);                  // 0x00429D30
SharedMapNode24 *lower_bound_8683D0(MapTree *self,
                                    const void *key);    // 0x008683D0
SharedPtrPair24 *map_lookup_or_insert(MapTree *self,
                                      const void *key);  // 0x00868070
void refpair_assign(void *dst, const void *src);          // 0x00868140
void __security_check_cookie();                          // 0x008C68A1
SharedPtrPair24 *map_string_sharedptr_find_copy_00867BE0(
    StringSharedMapOwner *owner, const char *key, SharedPtrPair24 *out);
    }
}
#pragma pack(pop)
