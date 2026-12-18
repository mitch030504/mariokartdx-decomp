// clNBGPKouraParadice - NBGP "Koura Paradise" packet object.
#include "mkdx/net/clNBGPKouraParadice.h"
#include <string.h>
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
// @lift 006F8CA0
// @this ecx
// @class clNBGPKouraParadice
// @branches 2
// @indirect 0
// @extra 0xC (payload copied through rep movsd from a lea base)
//
// vtable slot 1, `ret 8` (object + two stack arguments).
//   if (available < 0xD4) return available - 0xD4;
//   if (field_04 != 0x13) return 0;
//   memcpy(payload, src, 0xD4); return 0xD4;
// The compare is signed (`jge`), so a negative `available` takes the early
// return too. `rep movsd` of 0x35 dwords is the memcpy.
int clNBGPKouraParadice::ImportPayload(const void *src, int available)
{
    if (available < 0xD4)
        return available - 0xD4;
    if (field_04 != 0x13)
        return 0;
    memcpy(payload, src, 0xD4);
    return 0xD4;
}
// @lift 006F8CE0
// @this ecx
// @class clNBGPKouraParadice
// @branches 2
// @indirect 0
// @extra 0xC (payload copied through rep movsd to a lea base)
//
// vtable slot 2, `ret 8`. Same guard as slot 1 with the copy reversed:
//   if (available < 0xD4) return available - 0xD4;
//   if (field_04 != 0x13) return 0;
//   memcpy(dst, payload, 0xD4); return 0xD4;
int clNBGPKouraParadice::ExportPayload(void *dst, int available)
{
    if (available < 0xD4)
        return available - 0xD4;
    if (field_04 != 0x13)
        return 0;
    memcpy(dst, payload, 0xD4);
    return 0xD4;
}
// @lift 006F8D20
// @this ecx
// @class clNBGPKouraParadice
// @branches 0
// @indirect 0
//
// vtable slot 3: returns the payload size 0xD4. Plain `ret`; ECX is not
// touched, so it is a constant getter.
int clNBGPKouraParadice::PayloadSize()
{
    return 0xD4;
}
// @lift 006FB2F0
// @this ecx
// @class clNBGPKouraParadice
// @branches 0
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
// @extra 0x140 (slot base reached with lea)
//
// Constructor-shaped body (`ret 0xC`, three stack arguments). It builds a
// 0xD4-byte local frame at [esp+0x14] - first dword set to the vtable
// 0x009ED6F0, then -1 and 0 - calls gn_frame_parser_006F83F0(arg3), and copies
// 0xD4 bytes from the frame payload at [esp+0x20] into slots[index]
// (this+0x140+index*4). The /GS prologue and cookie epilogue
// (__security_check_cookie 0x008C68A1) are compiler scaffolding and are not
// reproduced. EAX is not written back, so the function returns nothing.
void clNBGPKouraParadice::ConstructSlot(int index, int unused, uint32_t arg)
{
    (void)unused;
    uint32_t frame[0x35];
    frame[0] = 0x009ED6F0;  // local vftable, [esp+0x14]
    frame[1] = 0xFFFFFFFFu; // [esp+0x18]
    frame[2] = 0;          // [esp+0x1C]
    gn_frame_parser_006F83F0(arg);
    memcpy(slots[index], &frame[3], 0xD4);  // [esp+0x20] == frame + 0xC
}
    }
}
