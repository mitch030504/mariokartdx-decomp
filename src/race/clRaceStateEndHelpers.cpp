// ---------------------------------------------------------------------------
// clRaceStateEndHelpers.cpp - result-table builder called by clRaceStateEnd.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x0074AE70 build_result_table_0074AE70
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x0074AE70 - build the per-race result table. Clears the six finish-order
// slots, reads the mode object's rank, fills the order from the eight racers
// (rank = racer +0x1D4 when its +0xCC block exists, else 1; value = racer
// +0x388), and when [0xEAD0D0] == 1 copies the result template four times and
// compacts the table from the source block at 0xEB92D0.
// @lift 0074AE70
// @this none
// @branches 16
// @indirect 2
void build_result_table_0074AE70()
{
    if (g_racerList == nullptr)                            // 0x00EAEE90
        return;

    // Six finish-order slots reset to -1 (lift 0074AE87..0074AEA3).
    for (int i = 0; i < 6; ++i)
        g_finishOrder[i] = -1;                      // 0x00EB90B8

    void **listVtable = *reinterpret_cast<void ***>(g_racerList);
    void *scene = reinterpret_cast<void *(*)(void *)>(listVtable[0x20 / 4])(g_racerList);
    int32_t rank;
    if (*reinterpret_cast<void **>(static_cast<char *>(scene) + 0xCC) == nullptr)
        rank = 1;
    else
        rank = *reinterpret_cast<int32_t *>(
            static_cast<char *>(*reinterpret_cast<void **>(static_cast<char *>(scene) + 0xCC)) + 0x1D4);

    int32_t mode = g_gameMode;                             // 0x00EB8F88
    bool skipFill = false;
    if (mode < 3 || (mode > 6 && mode != 8)) {
        if (rank < 1 || rank > 3)
            skipFill = true;
    }
    if (!skipFill) {
        for (int i = 0; i < 8; ++i) {
            void *racer = reinterpret_cast<void *(*)(void *, int)>(listVtable[0x18 / 4])(g_racerList, i);
            if (racer == nullptr)
                continue;
            char *r = static_cast<char *>(racer);
            int32_t racerRank;
            void *block = *reinterpret_cast<void **>(r + 0xCC);
            if (block == nullptr)
                racerRank = 1;
            else
                racerRank = *reinterpret_cast<int32_t *>(static_cast<char *>(block) + 0x1D4);
            --racerRank;
            if (racerRank > 5)
                continue;
            g_finishOrder[racerRank] = *reinterpret_cast<int32_t *>(r + 0x388);
        }
    }

    if (g_resultMode != 1)                                 // 0x00EAD0D0
        return;

    // Result template: eight zero dwords, two zero dwords, -1, zero, byte 1
    // (lift 0074AF3F..0074AF6A).
    uint32_t template_[13] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFFFFFFFFu, 0, 1 };
    // The last two dwords hold a byte: [12] is the byte 1.
    uint32_t *table = g_resultTable;                       // 0x00EB9160
    for (int copy = 0; copy < 4; ++copy) {                  // 0xEB9160/94/C8/FC
        for (int i = 0; i < 13; ++i)
            table[copy * 0xD + i] = template_[i];
    }
    g_resultCount = 0;                                    // 0x00EB9240
    g_resultOrder[0] = 0xFF;                              // 0x00EB9230..0x00EB923C
    g_resultOrder[1] = 0xFF;
    g_resultOrder[2] = 0xFF;
    g_resultOrder[3] = 0xFF;

    for (int i = 0; i < 6; ++i) {
        int32_t finish = g_finishOrder[i];
        if (finish == -1)
            break;
        if (finish >= 4) {
            ++g_resultCount;                             // 0x00EB9240
            continue;
        }
        g_resultOrder[finish] = i;                        // 0x00EB9230 + finish*4
        uint16_t *src = reinterpret_cast<uint16_t *>(
            reinterpret_cast<char *>(g_resultSource) + finish * 0x34); // 0x00EB92D0
        uint16_t *dst = reinterpret_cast<uint16_t *>(
            reinterpret_cast<char *>(g_resultTable) + finish * 0x34);
        uint16_t word;
        do {
            word = *src;
            *dst = word;
            ++src;
            ++dst;
        } while (word != 0);
    }
    ++g_resultFlag;                                      // 0x00EB9244
    g_resultPair = 0x0101;                                // 0x00EB9248 (word)
}
}
