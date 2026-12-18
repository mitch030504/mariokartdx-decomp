// ---------------------------------------------------------------------------
// card.cpp - see include/mkdx/card/card.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/card.h"
// 0x00601450 - run the Banapass reader command and validate the two command
// entries. Returns true only when the command succeeded and entry 0 is idle.
// @lift 00601450
// @this none  (entries pointer in EBX, index in ESI)
// @branches 10
// @indirect 2
bool BanapassExecuteCommand(uint32_t index, CardCommandEntry *entries,
                            uint8_t flag)
{
    if (g_bangRwExecute() != 0)
        return false;

    CardCommandEntry &entry = entries[index];
    if (entry.status == 0 && entry.slot == static_cast<int32_t>(index)) {
        if (index == 0)
            g_bangRwNotify(0, 0, 5);     // 0x00943738
        return true;
    }

    if (entry.status == -301 /* 0xFFFFFED3 */ &&
        entry.slot == static_cast<int32_t>(index)) {
        if (entry.slot == 0) {
            PushErrorRecord(flag != 0 ? 0x44 : 0x43, *g_banapassSession);
            entry.status = -1;
            entry.slot = 2;
            g_arcadeSys[0x194] = 0;
            return false;
        }
        if (entry.slot == 1) {
            PushErrorRecord(flag != 0 ? 0x46 : 0x45, *g_banapassSession);
            entry.status = -1;
            entry.slot = 2;
            g_arcadeSys[0x195] = 0;
        }
    }
    return false;
}
