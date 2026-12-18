// clNBGPGNSelect - NBGP GN "select" packet record.
#include "mkdx/net/clNBGPGNSelect.h"
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
void gn_submit_006FB760(void *owner);           // externals: 0x006FB760
// @lift 006F8910
// @this ecx
// @class clNBGPGNSelect
// @branches 2
// @indirect 0
//
// `ret 8` (object + two stack arguments).
//   if (available < 4) return available - 4;
//   if (field_04 != 7) return 0;
//   field_0C = (int8_t)src[0];
//   field_10 = (int8_t)src[1];
//   field_14 = src[2];
//   field_15 = src[3] != 0;
//   return 4;
int clNBGPGNSelect::ImportRecord(const uint8_t *src, int available)
{
    if (available < 4)
        return available - 4;
    if (field_04 != 7)
        return 0;
    field_0C = static_cast<int8_t>(src[0]);
    field_10 = static_cast<int8_t>(src[1]);
    field_14 = src[2];
    field_15 = src[3] != 0;
    return 4;
}
// @lift 006F8960
// @this ecx
// @class clNBGPGNSelect
// @branches 1
// @indirect 0
//
// `ret 8`: the reverse of ImportRecord. Bytes are taken from the low byte of
// each field:
//   if (available < 4) return available - 4;
//   dst[0] = (uint8_t)field_0C; dst[1] = (uint8_t)field_10;
//   dst[2] = field_14;         dst[3] = field_15;
//   return 4;
int clNBGPGNSelect::ExportRecord(uint8_t *dst, int available)
{
    if (available < 4)
        return available - 4;
    dst[0] = static_cast<uint8_t>(field_0C);
    dst[1] = static_cast<uint8_t>(field_10);
    dst[2] = field_14;
    dst[3] = field_15;
    return 4;
}
// @lift 006F8C00
// @this ecx
// @class clNBGPGNSelect
// @branches 0
// @indirect 0
//
// vtable slot: record size 4. Plain `ret`; ECX unused.
int clNBGPGNSelect::RecordSize()
{
    return 4;
}
// @lift 006FA870
// @this ecx
// @class clNBGPGNSelect
// @branches 0
// @indirect 0
// @delegated 0x74 0x78 0x7C 0x7D (record base reached through EDI = ECX; the
// checker's delegated escape covers offsets named only in the header)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments). Builds a 0x1C-byte frame with the vtable
// 0x009ED678 at [esp+0xC], fills it from arg2/arg3 through
// gn_frame_parser_006F83F0(arg3), then copies six dwords of the frame into
// the record at this + 0x74 + index*0x14:
//   record[0x00] = frame[1]; record[0x04] = frame[2];
//   record[0x08] = frame[3] (byte); record[0x09] = frame[4] (byte);
// The SEH registration is compiler scaffolding and is not reproduced.
void clNBGPGNSelect::StoreRecord(int index, int unused, uint32_t a, uint32_t b)
{
    (void)unused;
    uint32_t frame[7] = {0x009ED678, 0, 0, 0, 0, 0, 0};
    gn_frame_parser_006F83F0(b);
    uint8_t *record = records + index * 0x14;
    *reinterpret_cast<uint32_t *>(record + 0x00) = frame[1];
    *reinterpret_cast<uint32_t *>(record + 0x04) = frame[2];
    record[0x08] = static_cast<uint8_t>(frame[3]);
    record[0x09] = static_cast<uint8_t>(frame[4]);
    (void)a;
}
// @lift 0071B980
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Free function, no stack arguments. The state comes in ESI and the time in
// EDX (modelled as parameters). When g_netSyncFlag and g_netSyncObject are
// both non-zero:
//   builds a local sync frame (vtable 0x009ED678) with the object at
//   [0xEC373C] pushed as its argument,
//   publishes g_testModeNetworkState = state, g_netTime = time,
//   sets g_netSyncActive = 1 and calls gn_submit_006FB760(frame).
// The SEH registration is compiler scaffolding and is not reproduced.
void PublishNetworkSyncState(uint32_t state, uint32_t time)
{
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    uint32_t frame[7] = {0x009ED678, 0, 7, 0, state, time, 0};
    g_testModeNetworkState = state;
    g_netTime = time;
    g_netSyncActive = 1;
    g_netSyncByte2 = 0;
    // receiver (EAX) = frame, stack argument = g_netSyncOwner
    (void)frame;
    gn_submit_006FB760(g_netSyncOwner);
}
    }
}
