// ---------------------------------------------------------------------------
// msg_batch45.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch45.h"
namespace mkdx {
    namespace stdx {
// @lift 00835AA0
// @this edi   (the source object arrives in edx and is copied to edi)
// @class RecordSource
// @branches 4
// @indirect 1
// @delegated 0x20   ([eax+0x20] where eax = source->_Field4, a second object)
bool check_record_00835AA0(char *text, bool *out, std::uint32_t row,
                           RecordSource *source)
{
    if (out == nullptr)                                    // 00835AD6: test ebx, ebx
        return false;                                      // 00835ADA: xor al, al

    DinkumStringView str;                                  // [ebp-0x2C]
    str._Capacity14 = 0xF;                                 // 00835AE3
    str._Size10 = 0;                                       // 00835AEA
    str._BufOrPtr0[0] = 0;                                 // 00835AF1
    const char *p = text;                                  // 00835AE1: eax = ecx
    while (*p != 0)                                        // 00835AF8 loop
        ++p;
    std_string_assign(&str, text,
                      static_cast<std::uint32_t>(p - text)); // 0x00404BA0

    // stack: source, &str, 0; ecx = &str
    std::int32_t index = record_vector_search_00834440(source, &str, 0); // 0x00834440

    if (str._Capacity14 >= 0x10) {                          // 00835B25: cmp, 0x10; jb
        void *block = *reinterpret_cast<void **>(&str._BufOrPtr0); // [ebp-0x2C]
        --g_liveBlockCount;                                // 00835B30
        g_opDelete(block);                                 // 00835B37: call [0x00943480]
    }
    str._Capacity14 = 0xF;                                 // 00835B40
    str._Size10 = 0;                                       // 00835B47
    str._BufOrPtr0[0] = 0;                                 // 00835B4E

    if (index < 0)                                         // 00835B54: js
        return false;                                      // 00835ADA

    void *tableOwner = source->_Field4;                     // +0x04
    std::uint32_t *table = *reinterpret_cast<std::uint32_t **>(
        reinterpret_cast<char *>(tableOwner) + 0x20);       // +0x20 (second object)
    std::uint32_t offset = row * 7u;                        // 00835B5F: edx = row*8 - row
    std::uint32_t entry = table[index * 2];                 // 00835B6A: [ecx + esi*8], esi = index*2
    void *record = reinterpret_cast<char *>(entry) + offset * 4; // 00835B6D: lea edi, [eax + edx*4]

    // ecx = 0x00A10230, edi = record; no stack arguments.
    std::int32_t result = stl_runtime_0047CC70(g_staticA10230, record); // 0x0047CC70

    *out = result == 0;                                    // 00835B7C: sete al
    __security_check_cookie();                             // 0x008C68A1 (scaffolding)
    return true;                                           // 00835B81: mov al, 1
}
    }
}
