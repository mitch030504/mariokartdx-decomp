// ---------------------------------------------------------------------------
// msg_batch17.cpp - continuation B04-std (cont-msg11), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch17.h"
namespace mkdx {
    namespace stdx {
// @lift 0085E460
// @this edi
// @class MsgSlotTable
// @extra 0x521   (lea-only: the base text address)
// @branches 7
// @indirect 1
void fill_slot_table(MsgSlotTable *self, std::uint32_t context)
{
    SlotArray *source = self->_Source3D0 ? self->_Source3D0->_Array30 : 0;
    if (source == 0 || source->_Count8 <= 0 || source->_ItemsC == 0)
        return;
    std::uint32_t *items = static_cast<std::uint32_t *>(source->_ItemsC);
    for (std::int32_t i = 0; i < self->_Count3D8; ++i) {
        if (self->_Slots3DC[i] != 0)
            continue;
        char buffer[0x104];
        const char *base = self->_Override828
                               ? static_cast<const char *>(self->_Override828)
                               : self->_PathText521;              // +0x521
        g_snprintf(buffer, 0x104, g_formatA119A0, base, 0x2F, items[i]); // 0x009434C4
        std::uint32_t parsed;                                    // written by the callee
        void *parser = *static_cast<void **>(g_refListHead);      // [0x00EC29D4]
        bool ok = parse_84AF40(parser, &parsed, buffer, context); // 0x0084AF40
        // the lift negates the zero-extended al and does sbb eax,eax: a
        // non-zero result keeps the parsed word, zero clears the slot
        self->_Slots3DC[i] = parsed & (ok ? 0xFFFFFFFFu : 0u);
    }
    __security_check_cookie();                                  // 0x008C68A1
}
    }
}
