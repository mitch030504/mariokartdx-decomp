// ---------------------------------------------------------------------------
// std_batch20.cpp - continuation B04-std (cont-msg14), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch20.h"
namespace mkdx {
    namespace stdx {
// @lift 005E7450
// @this ecx
// @class ListInsertSelf
// @branches 3
// @indirect 1
void *std_list_length_error_005E7450(ListInsertSelf *self, ListHeader *list)
{
    // `self` arrives in ecx, `list` in edi; eax carries the return value.
    std::uint32_t at64 = 0;                                    // [ebp-0x64]
    helper_5E7690(self, &at64);                                // 0x005E7690

    std::uint32_t node = at64;                                 // ebx
    if (node != (std::uint32_t)(std::uintptr_t)list->_End4)    // 005E748C cmp ebx,[edi+4]
        return (void *)(std::uintptr_t)(node + 0x24);          // 005E7569 lea eax,[ebx+0x24]

    LocalBlock9C block9C;                                     // [ebp-0x9C]
    void *found = bad_alloc__vtable_init_005E6B70(&block9C);   // 0x005E6B70, returns eax

    LocalString20 text;                                       // [ebp-0x60]
    text._Myres = 7;                                          // 005E74B1
    text._Mysize = 0;                                         // 005E74B8
    text._Bx._Word0 = 0;                                      // 005E74BB mov word ptr, 0
    wstring_assign_range(&text, self, 0, -1);                  // 0x0040FBB0 (role not established)

    LocalIter44 iter44;                                       // [ebp-0x44]
    helper_5E7870(found, &iter44);                             // 0x005E7870

    // Splice the new node in front of the end node.
    ListNode20 *sentinel = (ListNode20 *)list->_End4;         // ecx = [edi+4]
    ListNode20 *pos = (ListNode20 *)sentinel->_Back0;          // esi = [ecx]
    ListNode20 *next = (ListNode20 *)pos->_Next4;              // eax = [esi+4]
    helper_5E9590(pos, next, &text);                           // 0x005E9590

    std::uint32_t count = list->_Size8;                        // ecx = [edi+8]
    std::uint32_t room = 0x3333332 - count;                    // 005E74F2
    if (room < 1)                                             // 005E74F7 jae skips
        length_error_throw(g_str99C778);                      // 0x008B2BC6
    list->_Size8 = count + 1;                                  // 005E7504

    pos->_Next4 = next;                                       // 005E7507 [esi+4] = eax
    ListNode20 *back = (ListNode20 *)next->_Next4;            // ecx = [eax+4]
    back->_Back0 = next;                                      // 005E750D [ecx] = eax

    ListNode20 *head = (ListNode20 *)list->_End4;             // edx = [edi+4]
    ListNode20 *first = (ListNode20 *)head->_Back0;           // eax = [edx]
    void *at68 = nullptr;                                     // [ebp-0x68]
    helper_5E7E00(list, &at68, first->_Payload8, first);       // 0x005E7E00

    void *result = at68;                                      // ebx = [ebp-0x68]
    helper_5E7590(&iter44, &iter44);                           // 0x005E7590

    if (text._Myres >= 8) {                                    // 005E7530
        char *block = text._Bx._Ptr;
        g_liveBlockCount -= 1;                                 // 0x00EAF02C
        g_opDelete(block);                                    // 0x00943480
    }

    // The string header is reset again right before the block teardown; the
    // guest frame places it at block9C+0x3C (containment not established).
    text._Myres = 7;                                          // 005E7552
    text._Mysize = 0;                                         // 005E7559
    text._Bx._Word0 = 0;                                      // 005E7560
    helper_5E7590(&block9C, &block9C);                         // 0x005E7590

    security_check_cookie();                                  // 0x008C68A1
    return (void *)(std::uintptr_t)((std::uint32_t)(std::uintptr_t)result + 0x24);
}
    }
}
