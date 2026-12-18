// clNBGPGNRacingData - NBGP GN race-setting packet record.
#include "mkdx/net/clNBGPGNRacingData.h"
#include <string.h>
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
bool sub_0071D700();                                     // externals: 0x0071D700
void sub_006F8210(void *owner, int index, void *frame);  // externals: 0x006F8210
// @lift 006F8D30
// @this ecx
// @class clNBGPGNRacingData
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8` (object + two stack arguments).
//   if (available < 0x48) return available - 0x48;
//   if (field_04 != 9) return 0;
//   memcpy(payload, src, 0x48); return 0x48;
int clNBGPGNRacingData::ImportRecord(const void *src, int available)
{
    if (available < 0x48)
        return available - 0x48;
    if (field_04 != 9)
        return 0;
    memcpy(payload, src, 0x48);
    return 0x48;
}
// @lift 006F8D70
// @this ecx
// @class clNBGPGNRacingData
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8`: same guard as ImportRecord with the copy reversed.
int clNBGPGNRacingData::ExportRecord(void *dst, int available)
{
    if (available < 0x48)
        return available - 0x48;
    if (field_04 != 9)
        return 0;
    memcpy(dst, payload, 0x48);
    return 0x48;
}
// @lift 006F8DB0
// @class clNBGPGNRacingData
// @branches 0
// @indirect 0
//
// Returns the payload size 0x48; ECX is unused.
int clNBGPGNRacingData::RecordSize()
{
    return 0x48;
}
// @lift 00721250
// @branches 5
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Free function, no stack arguments, source data in EDX (modelled as the
// parameter). When g_netSyncFlag and g_netSyncObject are both non-zero it
// builds a local frame (vtable 0x009ED718, word field at frame[1] = 9,
// payload = 0x12 dwords copied from the source at frame[3]) and loops
// i = 0..3: while sub_0071D700() reports true and g_testModeNetwork != i,
// it calls sub_006F8210(g_netSyncOwner, i, frame). The loop compare is
// signed (`jl`). The SEH registration is compiler scaffolding and is not
// reproduced.
void PublishRacingData(const uint32_t *data)
{
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    uint32_t frame[0x16] = {0x009ED718, 9, 0};
    memcpy(&frame[3], data, 0x48);
    for (int32_t i = 0; i < 4; ++i) {
        if (!sub_0071D700())
            break;
        if (g_testModeNetwork == reinterpret_cast<void *>(i))
            continue;
        sub_006F8210(g_netSyncOwner, i, frame);
    }
}
// Local frame built by gn_frame_parser_006F83F0 for the 0x9ED718 object.
struct RacingFrame {
    uint32_t vtable;   // 0x009ED718
    int32_t status;    // -1
    uint32_t a2;       // 0
    uint32_t words[0x12];
};
// @lift 006FAA40
// @this edi
// @class clNBGPGNRacingData
// @branches 0
// @indirect 0
// @extra 0xC4 (slot table base reached with EBX as index)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments). Builds a RacingFrame, fills it from arg2
// with gn_frame_parser_006F83F0, then writes it into slots[index]:
//   slots[index][2] = frame.status;  slots[index][3] = frame.a2;
//   memcpy(slots[index] + 4, frame.words, 0x48);
// The SEH registration is compiler scaffolding and is not reproduced.
void clNBGPGNRacingData::StoreSlot(int index, int unused, uint32_t value)
{
    (void)unused;
    RacingFrame frame = {0x009ED718, -1, 0, {0}};
    gn_frame_parser_006F83F0(value);
    uint32_t *dest = static_cast<uint32_t *>(slots[index]);
    dest[2] = static_cast<uint32_t>(frame.status);
    dest[3] = frame.a2;
    memcpy(dest + 4, frame.words, 0x48);
}
    }
}
