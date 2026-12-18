// clNBGPGNDataDistriReceiver - NBGP GN data-distribution receiver.
#include "mkdx/net/clNBGPGNDataDistriReceiver.h"
#include <string.h>
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
void sub_006F8210(void *owner, int index, void *frame);  // externals: 0x006F8210
// @lift 006F8EE0
// @this ecx
// @class clNBGPGNDataDistriReceiver
// @branches 2
// @indirect 0
//
// `ret 8` (object + two stack arguments).
//   if (available < 0x14) return available - 0x14;
//   if (field_04 != 0xE) return 0;
//   field_0C = src[0]; field_10 = src[1]; field_14 = src[2];
//   field_18 = src[3]; field_1C = src[4];
//   return 0x14;
int clNBGPGNDataDistriReceiver::ImportRecord(const void *src, int available)
{
    if (available < 0x14)
        return available - 0x14;
    if (field_04 != 0xE)
        return 0;
    const uint32_t *words = static_cast<const uint32_t *>(src);
    field_0C = words[0];
    field_10 = words[1];
    field_14 = words[2];
    field_18 = words[3];
    field_1C = words[4];
    return 0x14;
}
// @lift 006F8F30
// @this ecx
// @class clNBGPGNDataDistriReceiver
// @branches 2
// @indirect 0
//
// `ret 8`: same guard with the five dwords copied out.
int clNBGPGNDataDistriReceiver::ExportRecord(void *dst, int available)
{
    if (available < 0x14)
        return available - 0x14;
    if (field_04 != 0xE)
        return 0;
    uint32_t *words = static_cast<uint32_t *>(dst);
    words[0] = field_0C;
    words[1] = field_10;
    words[2] = field_14;
    words[3] = field_18;
    words[4] = field_1C;
    return 0x14;
}
// Frame shared by the 0x9ED754 record stores: vtable, status, one dword,
// then five payload words at +0xC.
struct GnRecordFrame {
    uint32_t vtable;  // 0x009ED754
    int32_t status;   // -1
    uint32_t a2;      // 0
    uint32_t words[5];
};
// @lift 006FAD10
// @this edi
// @class clNBGPGNDataDistriReceiver
// @branches 0
// @indirect 0
// @extra 0x104 (slot table base reached with EBX as index)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments). Builds a GnRecordFrame, fills it from
// arg2 with gn_frame_parser_006F83F0, then copies its five payload words into
// slots[index][0..4]. The SEH registration is compiler scaffolding and is not
// reproduced.
void clNBGPGNDataDistriReceiver::StoreSlot(int index, int unused, uint32_t value)
{
    (void)unused;
    GnRecordFrame frame = {0x009ED754, -1, 0, {0}};
    gn_frame_parser_006F83F0(value);
    uint32_t *dest = static_cast<uint32_t *>(slots[index]);
    for (int i = 0; i < 5; ++i)
        dest[i] = frame.words[i];
}
// @lift 006FBD60
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Free function, no stack arguments; the record index arrives in ECX and the
// record array is the stack argument [ebp+8] (both modelled as parameters).
// When g_netSyncFlag and g_netSyncObject are non-zero it builds a
// GnRecordFrame with byte 0xE at +4, copies the five dwords of
// records[index] (at records+0x800+index*0x14) into frame.words, and calls
// sub_006F8210(g_netSyncOwner, index, &frame). The SEH registration is
// compiler scaffolding and is not reproduced.
void QueueRecord(int index, void *records)
{
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    GnRecordFrame frame = {0x009ED754, 0, 0, {0}};
    *reinterpret_cast<uint16_t *>(reinterpret_cast<uint8_t *>(&frame) + 4) = 0xE;
    const uint32_t *record = reinterpret_cast<const uint32_t *>(
        static_cast<uint8_t *>(records) + 0x800 + index * 0x14);
    for (int i = 0; i < 5; ++i)
        frame.words[i] = record[i];
    sub_006F8210(g_netSyncOwner, index, &frame);
}
    }
}
