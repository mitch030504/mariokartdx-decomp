// chunk4d_network_i - 0089AF70, the relocated-record pointer fixup.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// One field: -1 is the "null" sentinel and becomes 0, anything else gets the
// base delta added. Kept exactly in that order (compare before add).
static inline void rebase_field(uint32_t *field, uint32_t delta)
{
    if (*field == 0xFFFFFFFFu)
        *field = 0;
    else
        *field += delta;
}
// ---------------------------------------------------------------------------
// @lift 0089AF70
// @branches 28
// @indirect 0
// ---------------------------------------------------------------------------
// network__member_0089AF70: rebases the 28 pointer fields of one relocated
// record. The record is [ebp+8] (EBX), deltaB is [ebp+0xC] (ECX) and deltaA
// arrives in EAX (ESI). Every field follows the same -1 -> 0 sentinel rule.
// 0x89A690 is called on record+0x58 first; the tail calls
// clSkinMeshTest__task_schedule(record, deltaB, deltaA) and adds the saved
// record->field_04 to its result. stdcall, ret 8.
uint32_t network__member_0089AF70(uint32_t deltaA, RelocRecord *record,
                                  uint32_t deltaB)
{
    rebase_field(&record->field_18, deltaB);      // 0x89AF7A..90
    helper_clSkinMeshTest_0089A690(&record->field_58); // 0x89AF93

    rebase_field(&record->field_6C, deltaB);      // 0x89AF98..A8
    rebase_field(&record->field_AC, deltaA);      // 0x89AFAB..BC
    rebase_field(&record->field_B8, deltaB);      // 0x89AFC2..D3
    rebase_field(&record->field_BC, deltaB);      // 0x89AFD9..EA
    rebase_field(&record->field_12C, deltaA);     // 0x89AFF0..B01
    rebase_field(&record->field_154, deltaA);     // 0x89B007..18
    rebase_field(&record->field_1A0, deltaA);     // 0x89B01E..2F
    rebase_field(&record->field_1C8, deltaA);     // 0x89B035..46
    rebase_field(&record->field_218, deltaA);     // 0x89B04C..5D
    rebase_field(&record->field_240, deltaA);     // 0x89B063..74
    rebase_field(&record->field_294, deltaA);     // 0x89B07A..8B
    rebase_field(&record->field_2C0, deltaA);     // 0x89B091..A2
    rebase_field(&record->field_2EC, deltaA);     // 0x89B0A8..B9
    rebase_field(&record->field_318, deltaA);     // 0x89B0BF..D0
    rebase_field(&record->field_330, deltaA);     // 0x89B0D6..E7
    rebase_field(&record->field_350, deltaB);     // 0x89B0ED..FE
    rebase_field(&record->field_354, deltaB);     // 0x89B104..115
    rebase_field(&record->field_370, deltaB);     // 0x89B11B..12C
    rebase_field(&record->field_374, deltaB);     // 0x89B132..143
    rebase_field(&record->field_3A4, deltaA);     // 0x89B149..15A
    rebase_field(&record->field_3A8, deltaB);     // 0x89B160..171
    rebase_field(&record->field_3AC, deltaB);     // 0x89B177..188
    rebase_field(&record->field_3DC, deltaA);     // 0x89B18E..19F
    rebase_field(&record->field_408, deltaA);     // 0x89B1A5..1B6
    rebase_field(&record->field_4A0, deltaB);     // 0x89B1BC..1CD
    rebase_field(&record->field_4A4, deltaB);     // 0x89B1D3..1E4
    rebase_field(&record->field_14, deltaA);      // 0x89B1EA..1F8

    uint32_t saved = record->field_04;            // 0x89B1FD
    uint32_t result = clSkinMeshTest__task_schedule((uint32_t)record, deltaB,
                                                   deltaA); // 0x89B201
    return result + saved;                       // 0x89B209
}
    }
}
