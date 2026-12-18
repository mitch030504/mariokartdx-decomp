// ---------------------------------------------------------------------------
// pack6.cpp - the packaged-entry decoder 0x008B0EE0 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/render/pack6.h"
namespace serial {
// ---------------------------------------------------------------------------
// 0x008B0EE0 - decode a bounded run of packaged entries
// ---------------------------------------------------------------------------
// 0x008B0EE0 - the counter at [ebp+0x20] is bumped once (unless it was
// already above 6), then for index = 1..[ebp+0x24]:
//   * memset the 0x16D scratch to 0, put the index in its first dword and
//     format a device name with the global helper [0x943080]
//     (edxArg, format 0x220448, scratch, 0x16D, &length, 0);
//   * on success allocate 0x16D bytes through [0x943374] (bumping the heap
//     counter 0xEAF02C), report failure through [0x94365C]/[0x9434CC]/
//     [0x943658] (the path falls through with a null block, exactly as the
//     original), zero it, store the index and format the second string
//     (format 0x22040C);
//   * a zero result frees the block and continues;
//   * otherwise the block's fields are copied over the scratch record (the
//     +0x17 byte becomes "== 0"), the heap counter is decremented and the
//     block is freed;
//   * then, in both the success and the first-format-failure path (the
//     record is the scratch itself, so its bytes are read either way):
//       - if the first format flag was clear, write the index into
//         [ecxArg + counter*4];
//       - when the record +0x1F is 1 and the two u16 filters ([ebp+0x14],
//         [ebp+0x18], each only when non-zero) match and argC equals
//         [arg8], store the record +0x0C/+0x0E words into the sink's +0x20/
//         +0x22, compact the sink array and call 0x8B0AD0; then ++[arg8];
//       - copy the zero-terminated u16 table 0x9B0EB4 into the name array,
//         and when the record +0x1F is non-zero run 0x8B0DD0 (then
//         0x8B1400 on success), or when the record +0x18 is non-zero run
//         0x8B0CC0 and 0x8B12A0 on success.
// At the end the counter is decremented back when it was not bumped.
// Original ABI: ECX and EDX are hidden register inputs; eight stack
// arguments at [ebp+8/0xC/0x10/0x14/0x18/0x1C/0x20/0x24]; plain ret.
// No this register (the two objects touched through EBX are different: the
// allocated 0x16D-byte entry first, the caller's sink later).
// @lift 008B0EE0
// @branches 21
// @indirect 8
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void DecodePackedEntries(GuestPtr edxArg, GuestPtr ecxArg, u32 arg8, u32 argC,
                         u32 arg10, u32 arg14, u32 arg18, EntrySink *arg1C,
                         EntryCounter *counter20, u32 limit24)
{
    bool entryFlag = counter20->count > 6;         // [ebp-0x590]
    if (!entryFlag)
        ++counter20->count;

    if (limit24 >= 1) {
        for (u32 index = 1; index <= limit24; ++index) { // [ebp-0x578]
            PackedEntry local;                     // [ebp-0x174] (shared slot)
            u16 name374[0x100];                     // [ebp-0x374]
            u16 name574[0x100];                     // [ebp-0x574]
            u32 len594;                             // [ebp-0x594]
            u32 len588 = 0x16D;                      // [ebp-0x588]

            // 0x008B0F50: first format.
            memset(&local, 0, 0x16D);
            len594 = 0x16D;
            local.field00 = index;                  // +0x00
            u32 r = reinterpret_cast<u32 (*)(GuestPtr, u32, void *, u32,
                                            u32 *, u32)>(AsPointer(
                g_fn943080))(edxArg, 0x220448, &local, 0x16D, &len594, 0);
            if (r == 0) {
                ++reinterpret_cast<u32 *>(AsPointer(g_heapCountEAF02C))[0];

                // 0x008B0FBB: allocate the entry.
                PackedEntry *entry = reinterpret_cast<PackedEntry *>(
                    AsPointer(reinterpret_cast<GuestPtr (*)(u32)>(
                        AsPointer(g_fn943374))(0x16D)));
                if (entry == nullptr) {
                    reinterpret_cast<void (*)(u32, u32)>(AsPointer(
                        g_fn94365C))(0, 0);
                    reinterpret_cast<void (*)(GuestPtr, GuestPtr, u32,
                                              u32)>(AsPointer(
                        g_fn9434CC))(g_pGlobalEAB8A0, g_strA10178, 0x16D,
                                     reinterpret_cast<u32 *>(AsPointer(
                                         g_heapCountEAF02C))[0]);
                    reinterpret_cast<void (*)(GuestPtr, GuestPtr, u32,
                                              GuestPtr)>(AsPointer(
                        g_fn943658))(g_pGlobalEAB8A0, g_strA10168, 0x51000,
                                     AsGuestPtr(entry));
                }

                // 0x008B1015: zero the entry and build it.
                memset(entry, 0, 0x16D);
                entry->field00 = index;            // +0x00
                r = reinterpret_cast<u32 (*)(GuestPtr, u32, void *, u32,
                                             void *, u32, u32)>(AsPointer(
                    g_fn943080))(edxArg, 0x22040C, entry, len588, entry,
                                 len588, 0);
                if (r == 0) {
                    --reinterpret_cast<u32 *>(
                        AsPointer(g_heapCountEAF02C))[0];
                    reinterpret_cast<void (*)(GuestPtr)>(AsPointer(
                        g_fn943480))(AsGuestPtr(entry));
                    continue;
                }

                // 0x008B106F: copy the entry over the local record.
                local.field00 = entry->field00;    // +0x00
                local.field04 = entry->field04;    // +0x04
                local.field08 = entry->field08;    // +0x08
                local.field0C = entry->field0C;    // +0x0C
                local.field10 = entry->field10;    // +0x10
                local.field14 = entry->field14;    // +0x14
                local.field16 = entry->field16;    // +0x16
                local.field17 = entry->field17 == 0 ? 1 : 0; // +0x17
                local.field18 = entry->field18;    // +0x18
                local.field19 = entry->field19;    // +0x19
                --reinterpret_cast<u32 *>(AsPointer(g_heapCountEAF02C))[0];
                local.field1B = entry->field1B;    // +0x1B
                local.field1F = entry->field1F;    // +0x1F
                memcpy(local.tail23, entry->tail23,
                       sizeof(local.tail23));       // +0x23, 0x14A bytes
                reinterpret_cast<void (*)(GuestPtr)>(AsPointer(
                    g_fn943480))(AsGuestPtr(entry));
            }

            // 0x008B1110: store the index when the counter was not already
            // above the limit.
            if (!entryFlag) {
                u32 slot = counter20->count;       // [ebp+0x20]+0x00
                reinterpret_cast<u32 *>(AsPointer(ecxArg))[slot] = index;
            }

            if (local.field1F == 1) {               // +0x1F
                u16 cx = static_cast<u16>(local.field0C);      // +0x0C
                u16 ax = static_cast<u16>(local.field0C >> 16); // +0x0E
                if ((static_cast<u16>(arg14) == 0 ||
                     cx == static_cast<u16>(arg14)) &&
                    (static_cast<u16>(arg18) == 0 ||
                     ax == static_cast<u16>(arg18)) &&
                    argC == reinterpret_cast<u32 *>(AsPointer(arg8))[0]) {
                    arg1C->field20 = cx;           // +0x20
                    arg1C->field22 = ax;           // +0x22
                    if (static_cast<s32>(counter20->count) >= 0) {
                        u32 *dst = reinterpret_cast<u32 *>(arg1C);
                        const u32 *src = reinterpret_cast<const u32 *>(
                            AsPointer(ecxArg));
                        for (u32 i = 0; i <= counter20->count; ++i)
                            dst[i] = src[i];
                    }
                    network__member_008B0AD0(arg10, AsGuestPtr(arg1C),
                                             AsGuestPtr(&local.field04),
                                             index); // 0x008B0AD0
                }
                ++reinterpret_cast<u32 *>(AsPointer(arg8))[0]; // 0x008B11B8
            }

            // 0x008B11BA: copy the zero-terminated u16 table.
            const u16 *table = reinterpret_cast<const u16 *>(
                AsPointer(g_u16Table9B0EB4));       // 0x009B0EB4
            u32 n = 0;
            do {
                name574[n] = table[n];
                ++n;
            } while (name574[n - 1] != 0);

            if (local.field1F != 0) {               // +0x1F
                if (uses_crt_008B0DD0(name374, index))     // 0x008B0DD0
                    uses_cabinet_008B1400(name574, name374); // 0x008B1400
            }
            if (local.field18 != 0) {               // +0x18
                if (uses_crt_008B0CC0(name374, index)) {   // 0x008B0CC0
                    d3d10_resource_helper_008B12A0(
                        arg8, argC, arg10, arg14, arg18,
                        AsGuestPtr(arg1C), AsGuestPtr(counter20), ecxArg,
                        AsGuestPtr(name374));      // 0x008B12A0
                }
            }
        }
    }
    if (!entryFlag)
        --counter20->count;
}
}
