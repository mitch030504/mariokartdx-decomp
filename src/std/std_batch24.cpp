// ---------------------------------------------------------------------------
// std_batch24.cpp - continuation B04-std (cont-msg16), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch24.h"
namespace mkdx {
    namespace stdx {
// @lift 00867BE0
// @this edi   (the owner arrives in edx and is copied to edi; the out slot is [ebp+8]; ret 4)
// @class StringSharedMapOwner
// @extra 0x18   (map subobject address, reached by lea only)
// @branches 14
// @indirect 2
SharedPtrPair24 *map_string_sharedptr_find_copy_00867BE0(
    StringSharedMapOwner *owner, const char *key, SharedPtrPair24 *out)
{
    LocalString24 keyCopy;                                 // [ebp-0x30]
    keyCopy._Cap = 0xF;                                    // 00867C1D
    keyCopy._Size = 0;                                     // 00867C24
    keyCopy._Bx._Buf[0] = 0;                               // 00867C27

    const char *scan = key;                                // 00867C18: eax = ecx
    while (*scan != 0)                                     // 00867C30: mov dl, [eax]
        ++scan;                                            // 00867C32: inc eax
                                                           // 00867C35: jne 0x867c30
    std_string_assign(&keyCopy, key,
                      static_cast<std::uint32_t>(scan - key)); // 0x00404BA0 at 00867C3E

    MapTree *map = reinterpret_cast<MapTree *>(&owner->_MapUnk0); // 00867C47
    SharedMapNode24 *it = lower_bound_8683D0(map, &keyCopy);      // 0x008683D0 at 00867C4D
    void *end = owner->_MapHead;                                  // 00867C52

    void *selected;
    if (it == end) {                                       // 00867C5A: je 0x867cba
        selected = end;                                    // 00867CBA
    } else {
        std::uint32_t nodeSize = it->_Mysize;              // 00867C5C
        const char *nodeKey = (it->_Myres < 0x10)          // 00867C62 / 00867C6D
                                  ? it->_Bx._Buf
                                  : it->_Bx._Ptr;
        std::uint32_t ourSize = keyCopy._Size;             // 00867C71
        std::uint32_t cmpLen = ourSize < nodeSize ? ourSize : nodeSize; // 00867C76
        const char *ourKey = (keyCopy._Cap < 0x10)         // 00867C7D / 00867C82
                                 ? keyCopy._Bx._Buf
                                 : keyCopy._Bx._Ptr;
        int cmp = memcmp_429D30(nodeKey, ourKey, cmpLen);  // 0x00429D30 at 00867C88
        if (cmp == 0) {                                    // 00867C90: test eax, eax
            if (ourSize < nodeSize)
                cmp = -1;                                  // 00867C9E: or eax, -1
            else
                cmp = (ourSize != nodeSize) ? 1 : 0;        // 00867CA3..00867CAA
        }
        selected = (cmp < 0) ? end : it;                    // 00867CAE: sets al from sf
    }

    SharedPtrPair24 result;                                // [ebp-0x38] / [ebp-0x34]
    result._Ptr = nullptr;                                  // 00867CC4
    result._Ctrl = nullptr;                                 // 00867CC7
    if (selected != end) {                                  // 00867CD1: cmp eax, [ecx+0x1C]
        SharedPtrPair24 *mapped = map_lookup_or_insert(map, &keyCopy); // 0x00868070 at 00867CDD
        result._Ptr = static_cast<SharedPtrPair24 *>(mapped)->_Ptr;      // 00867CE5
        result._Ctrl = static_cast<SharedPtrPair24 *>(mapped)->_Ctrl;    // 00867CE2
        if (result._Ctrl != nullptr)                        // 00867CE7
            ++static_cast<SharedCount24 *>(result._Ctrl)->_Uses4; // 00867CEB
    }

    refpair_assign(out, &result);                           // 0x00868140 at 00867CFC

    if (result._Ctrl != nullptr) {                          // 00867D07
        SharedCount24 *count = static_cast<SharedCount24 *>(result._Ctrl);
        --count->_Uses4;                                   // 00867D0B
        if (count->_Object0 == nullptr && count->_Uses4 == 0) { // 00867D0E / 00867D13
            --g_liveBlockCount;                            // 00867D19
            g_opDelete(count);                             // 00867D20: call edi
        }
    }
    if (keyCopy._Cap >= 0x10) {                             // 00867D25
        --g_liveBlockCount;                                // 00867D2E
        g_opDelete(keyCopy._Bx._Ptr);                       // 00867D35: call edi
    }
    __security_check_cookie();                             // 0x008C68A1 at 00867D4F
    return out;                                            // 00867D3A: eax = [ebp+8]
}
    }
}
