// ---------------------------------------------------------------------------
// msg_batch20.cpp - continuation B04-std (cont-msg11), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch20.h"
namespace mkdx {
    namespace stdx {
// @lift 00676170
// @this esi   (this arrives in ecx)
// @class MsgStringState
// @extra 0x00   (offset 0 is written [esi] / [eax] in the lift)
// @branches 7
// @indirect 1
void build_entry_list(MsgStringState *self, const std::uint32_t *entries)
{
    self->_Size10 = 0;                                      // +0x10
    char *buffer = self->_Capacity14 >= 0x10                 // +0x14
                       ? self->_Ptr0
                       : reinterpret_cast<char *>(self);
    *buffer = 0;
    std::uint32_t size = self->_Size10;
    if (size <= 0x32 && self->_Capacity14 != 0x32 &&
        self->_Capacity14 < 0x32)
        resize_404910(self, 0x32, size);                     // 0x00404910
    self->_Size10 = size;
    buffer = self->_Capacity14 >= 0x10
                 ? self->_Ptr0
                 : reinterpret_cast<char *>(self);
    buffer[size] = 0;
    const std::uint32_t *entry = entries + 0x33;             // argument + 0xCC
    for (int i = 0x32; i != 0; --i) {
        char text[4] = {0, 0, 0, 0};                         // [ebp-4], only 4 bytes
        g_sprintf(text, g_format9BEE84, *entry);             // 0x009434CC
        const char *end = text + 1;
        const char *p = text;
        unsigned char ch;
        do {
            ch = static_cast<unsigned char>(*p);
            ++p;
        } while (ch != 0);
        append_403860(self, text, static_cast<std::size_t>(p - end)); // 0x00403860
        ++entry;
    }
}
    }
}
