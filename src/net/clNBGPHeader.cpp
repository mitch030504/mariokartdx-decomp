// clNBGPHeader - NBGP header/record helpers.
#include "mkdx/net/clNBGPHeader.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace net {
void gn_frame_write_006FB760(void *owner);  // externals: 0x006FB760
// @lift 006FA910
// @this eax
// @class clNBGPHeader
// @branches 0
// @indirect 0
// @extra 0x0 (vtable is stored as [eax], no explicit displacement)
//
// Stores the vtable 0x009ED34C at [EAX]; plain `ret`.
void clNBGPHeader::InstallVtable_009ED34C()
{
    vtable = 0x009ED34C;
}
// @lift 006FA920
// @this ecx
// @class clNBGPHeader
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Object in ECX, one stack argument (`ret 4`), object returned in EAX.
// Stores the vtable 0x009ED34C; when bit 0 of the flag is set it decrements
// the live block counter and frees the object through 0x00943480.
clNBGPHeader *clNBGPHeader::VtableInit(bool freeObject)
{
    vtable = 0x009ED34C;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 006F9A20
// @this esi
// @class clNBGPHeader
// @branches 4
// @indirect 3
// @extra 0x74 (record base indexed by field_04)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xA4` (41 stack arguments; only arg1 at [ebp+8] and arg8 at
// [ebp+0x20] are read). It locks the mutex field_10 (WaitForSingleObject -1),
// reads records[field_04] and remembers whether it equals arg8, unlocks
// (ReleaseMutex), writes the frame through gn_frame_write_006FB760 with
// g_netSyncOwner, and when field_08 is positive probes up to four objects at
// g_netSyncOwner+0x12174+i*4: i > 3 or a false vtable-slot-1 result returns
// false. Otherwise it returns the remembered match. The three indirect sites
// are the two import calls and the slot probe.
bool clNBGPHeader::CheckRecord(uint32_t arg1, uint32_t arg8)
{
    (void)arg1;
    g_waitForSingleObject(reinterpret_cast<void *>(field_10), 0xFFFFFFFFu);
    uint32_t record = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(this) + 0x74 + field_04 * 0x14);
    bool matched = record == arg8;
    g_releaseMutex(reinterpret_cast<void *>(field_10));
    gn_frame_write_006FB760(g_netSyncOwner);
    if (static_cast<int32_t>(field_08) <= 0)
        return matched;
    for (int32_t i = 0; i < static_cast<int32_t>(field_08); ++i) {
        if (i > 3)
            return false;
        uint32_t obj = *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(g_netSyncOwner) + 0x12174 + i * 4);
        void *vt = *reinterpret_cast<void **>(obj);
        using Fn = bool (*)(void *);
        Fn fn = *reinterpret_cast<Fn *>(static_cast<uint8_t *>(vt) + 4);
        if (!fn(reinterpret_cast<void *>(obj)))
            return false;
    }
    return matched;
}
// @lift 00717B70
// @branches 0
// @indirect 0
//
// ret 0xA8. Builds a 0xA4-byte NBGP application-info message on the stack:
//   +0x00 vtable 0x009ED34C, then the derived vtable 0x009ED664
//   +0x04 p2   +0x08 p3   +0x0C p4
//   +0x10..+0x13 the four bytes of p5
//   +0x14 low byte of p6
//   +0x18 p7
//   +0x1C..+0x1E the low three bytes of p8
//   +0x1F p9 (an unaligned dword read)
//   +0x24 0x80 bytes copied from p10
// then calls 0x006F9A20 with the object at [owner + 4] (kept in ESI).
void clNBGPGNAppInfo__build_00717B70(void *owner, uint32_t p1, uint32_t p2,
                                     uint32_t p3, uint32_t p4, uint32_t p5,
                                     uint32_t p6, uint32_t p7, uint32_t p8,
                                     uint32_t p9, const void *p10)
{
    (void)p1;
    uint8_t frame[0xA4];
    uint32_t *words = reinterpret_cast<uint32_t *>(frame);
    words[0] = 0x009ED34C;
    words[1] = p2;
    words[2] = p3;
    words[3] = p4;
    words[0] = 0x009ED664;
    words[4] = p5;
    frame[0x14] = static_cast<uint8_t>(p6);
    words[6] = p7;
    frame[0x1C] = static_cast<uint8_t>(p8);
    frame[0x1D] = static_cast<uint8_t>(p8 >> 8);
    frame[0x1E] = static_cast<uint8_t>(p8 >> 16);
    *reinterpret_cast<uint32_t *>(frame + 0x1F) = p9;
    memcpy(frame + 0x24, p10, 0x80);
    clNBGPHeader__helper_006F9A20(*reinterpret_cast<void **>(static_cast<uint8_t *>(owner) + 4));
}
    }
}
#include <string.h>
