// asset_cont2.cpp - see include/mkdx/core/asset_cont2.h.
#include "mkdx/core/asset_cont2.h"
namespace mkdx {
// 0x007A0520 - kart-colour list lookup. Key in EDI, index in ESI; the object
// base arrives in ECX and is only used as `key` here.
//   * key == 0: index == 0 returns 0, else index + 0x16 (the table is not
//     touched);
//   * otherwise: the 0x30-byte table at [ebp-0x4C] is cleared, loaded by
//     0x00433F80 (this = 0x009A461C, table in EDX), the block pointer is
//     table+0x30 when the +0x1C word is set, the result is
//     *(u32 *)(block + (key + index*6) * 4) and the table is released with
//     0x008494D0.
// @lift 007A0520
// @this edi   (edi = ecx at entry; index in ESI/EDX)
// @class none (no field of the object is read)
// @branches 3
// @indirect 0
void *KartColorListLookup(u32 key, u32 index)
{
    if (key == 0) {
        if (index == 0)
            return nullptr;
        return (void *)(uintptr_t)(index + 0x16);
    }
    u8 table[0x30] = {};
    Memset(table, 0, 0x30);                          // 0x008C6F7E
    AssetBinLoadString((void *)0x009A461C, table);   // 0x00433F80
    u32 block = *(u32 *)(table + 0x1C);
    void *base = nullptr;
    if (block != 0)
        base = (void *)(uintptr_t)(block + 0x30);
    u32 offset = key + index * 6;
    u32 result = *(u32 *)((u8 *)base + offset * 4);
    WorkerThreadTeardown(table);                    // 0x008494D0
    return (void *)(uintptr_t)result;
}
// 0x0071F1B0 - key pair initialiser: calls the two object helpers, then opens
// two (path, base) pairs. Each pair is a by-value std::string pair on the
// stack: the strings are built with StringAssign from the literals at
// 0x009EE7F8 (0x13 bytes) / 0x009B0C88 (0xA bytes) and 0x009EE80C (0x16) /
// 0x009B0C88 (0xA), and handed to 0x00850B00. Object in ECX.
// @lift 0071F1B0
// @this ecx
// @class GuestString
// @branches 0
// @indirect 0
void AssetKeyPairInit(u32 self)
{
    AssetKeyInit(self);                             // 0x0071F060
    AssetKeyFlush(self);                            // 0x0071FCA0

    GuestString a = {};                             // first pair, argument 1
    a.capacity = 0xF;
    a.size = 0;
    StringAssign(&a, (const char *)0x009EE7F8, 0x13);   // 0x00404BA0
    GuestString b = {};                             // first pair, argument 2
    b.capacity = 0xF;
    b.size = 0;
    StringAssign(&b, (const char *)0x009B0C88, 0xA);    // 0x00404BA0
    FileOpenPair(&a, &b);                            // 0x00850B00

    GuestString c = {};                             // second pair, argument 1
    c.capacity = 0xF;
    c.size = 0;
    StringAssign(&c, (const char *)0x009EE80C, 0x16);   // 0x00404BA0
    GuestString d = {};                             // second pair, argument 2
    d.capacity = 0xF;
    d.size = 0;
    StringAssign(&d, (const char *)0x009B0C88, 0xA);    // 0x00404BA0
    FileOpenPair(&c, &d);                            // 0x00850B00
}
}
