// ---------------------------------------------------------------------------
// msg_batch56.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch56.h"
namespace mkdx {
    namespace stdx {
// @lift 008E5D00
// @this none   (the object arrives in ecx and is kept in ebp; every access is through ebp)
// @branches 9
// @indirect 0
std::uint32_t group_entry_get_008E5D00(GroupEntryOwner *self,
                                       std::uint32_t index,
                                       GroupEntry3C **out)
{
    if (index >= self->_Count14)                            // 008E5D08: jb 0x8e5d17
        return 0x80000011u;                                // 008E5D0E (invalid index)

    if (self->_Table20[index] == nullptr) {                 // 008E5D1A / 008E5D1E
        GroupEntry3C *rec =
            static_cast<GroupEntry3C *>(global_hook_dispatch(0x3C)); // 0x008ED5A0 at 008E5D26
        if (rec == nullptr)                                // 008E5D2E
            return 0x80000004u;                            // 008E5D33 (allocation failure)
        // rep movsd, 0xF dwords from the DefaultGroup template.
        std::uint32_t *dst = reinterpret_cast<std::uint32_t *>(rec);
        for (int i = 0; i < 0xF; ++i)                       // 008E5D4A
            dst[i] = g_defaultGroupTemplate_948A3C[i];

        GroupSourceDesc *desc = self->_Source04;           // 008E5D4F
        if (index < self->_RangeA0C) {                      // 008E5D54: jae 0x8e5d91
            std::uint32_t *rangeA = reinterpret_cast<std::uint32_t *>(
                reinterpret_cast<char *>(desc) + desc->_ArrayOff14); // 008E5D56 / 008E5D59
            rec->_Weight0C = reinterpret_cast<float *>(rangeA)[index * 4 + 1]; // 008E5D5F / 008E5D63
            if (index != 0) {                              // 008E5D68: je 0x8e5d7d
                rec->_Flags2C = rangeA[index * 4];          // 008E5D6A / 008E5D6D
                rec->_Id0 = self->_IdTable24 + index * 2;   // 008E5D70..008E5D76
                rec->_Encoded4 = index;                    // 008E5D78
            } else {
                rec->_Flags2C = 0xFFFFFFFFu;                // 008E5D7D
                rec->_Id0 = self->_IdTable24;               // 008E5D84..008E5D8A
                rec->_Encoded4 = 0;                        // 008E5D8C
            }
        } else if (index < self->_RangeA0C + self->_RangeB10) { // 008E5D94 / 008E5D96
            std::uint32_t *rangeB = reinterpret_cast<std::uint32_t *>(
                reinterpret_cast<char *>(desc) + desc->_ArrayOff2C); // 008E5D98 / 008E5D9B
            std::uint32_t j = index - self->_RangeA0C;      // 008E5D9F
            rec->_Value20 = rangeB[j * 4];                  // 008E5DA4 / 008E5DA7
            if (rangeB[j * 4 + 1] != 0)                     // 008E5DB1 / 008E5DB6
                rec->_Word24 = 0;                          // 008E5DB8
            rec->_Id0 = self->_IdTable24 + index * 2;       // 008E5DBF..008E5DC7
            rec->_Encoded4 = j + 0x10000000u;               // 008E5DC9..008E5DD2
        } else if (index == self->_RangeA0C + self->_RangeB10) { // 008E5DD7: jne 0x8e5de8
            rec->_Id0 = &g_groupStaticId_94887C;            // 008E5DD9
            rec->_Encoded4 = 0x20000000u;                   // 008E5DDF
        } else if (index == self->_RangeA0C + self->_RangeB10 + 1) { // 008E5DE9 / 008E5DEB
            rec->_Id0 = &g_groupStaticId_948884;            // 008E5DED
            rec->_Encoded4 = 0x20000001u;                   // 008E5DF3
        }
        rec->_Size8 = 0x3C;                                 // 008E5DFA
        self->_Table20[index] = rec;                        // 008E5E05
    }

    *out = self->_Table20[index];                          // 008E5E0C / 008E5E14
    return 0;                                              // 008E5E16
}
    }
}
