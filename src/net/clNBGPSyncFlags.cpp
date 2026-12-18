// clNBGPSyncFlags - per-slot network sync flags.
#include "mkdx/net/clNBGPSyncFlags.h"
namespace mkdx {
    namespace net {
void gn_frame_parser_006F83F0(uint32_t arg);  // externals: 0x006F83F0
void sub_006F8210(void *owner, int index, void *frame);  // externals: 0x006F8210
// View of the network sync object's head; only the field read here is named.
struct NetSyncHead {
    uint32_t field_00;
    uint32_t slot_table;  // pointer to a table of per-slot objects
};
// @lift 006F8BA0
// @this ecx
// @class clNBGPSyncFlags
// @branches 2
// @indirect 0
//
// `ret 8` (object + two stack arguments).
//   if (available < 4) return available - 4;
//   if (field_04 != 0x11) return 0;
//   field_0C = src[0]; return 4;
int clNBGPSyncFlags::ImportState(const void *src, int available)
{
    if (available < 4)
        return available - 4;
    if (field_04 != 0x11)
        return 0;
    field_0C = *static_cast<const int32_t *>(src);
    return 4;
}
// @lift 006F8BD0
// @this ecx
// @class clNBGPSyncFlags
// @branches 2
// @indirect 0
//
// `ret 8`: the reverse of ImportState.
int clNBGPSyncFlags::ExportState(void *dst, int available)
{
    if (available < 4)
        return available - 4;
    if (field_04 != 0x11)
        return 0;
    *static_cast<int32_t *>(dst) = field_0C;
    return 4;
}
// Local frame built by gn_frame_parser_006F83F0.
struct GnSyncFrame {
    uint32_t vtable;  // 0x009ED6C8
    int32_t status;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t payload;
    uint32_t a6;
    uint32_t a7;
    uint32_t a8;
};
// @lift 006FB0B0
// @this ecx
// @class clNBGPSyncFlags
// @branches 0
// @indirect 0
// @extra 0x124 (slot table base reached through EDI = ECX)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments). Builds a local frame (vtable
// 0x009ED6C8) and fills it from arg2 with gn_frame_parser_006F83F0, then
// stores the frame payload in table_124[index]:
//   this->table_124[index][0] = frame.payload;
// The SEH registration is compiler scaffolding and is not reproduced.
void clNBGPSyncFlags::StoreSlot(int index, int unused, uint32_t value)
{
    (void)unused;
    GnSyncFrame frame = {0x009ED6C8, -1, 0, 0, 0, 0, 0, 0, 0};
    gn_frame_parser_006F83F0(value);
    *static_cast<uint32_t *>(table_124[index]) = frame.payload;
}
// @lift 00715B10
// @this edi
// @class clNBGPSyncFlags
// @branches 13
// @indirect 2
// @extra 0x124 0x354 (slot table base reached as [eax + edx]; slot bytes indexed by ECX)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Object arrives in EDI (not ECX; ECX is loaded with g_netSyncObject).
// Returns immediately when g_netSyncObject is null. Otherwise it first
// mirrors byte_33D into bit 0 of dword_340 when the flag byte changed
// (changed = 1). When byte_33E is zero it locks the sync mutex, scans the
// four active slots (byte_354[i] != 0) for one whose target word has bit 0
// clear - the target is g_netSyncObject->field_04's table entry at
// +0x124+i*4, or dword_340 itself when the test-mode singleton equals i -
// stores the "all ready" result in byte_33E and releases the mutex. Finally,
// when the flag changed, it queues a sync frame (vtable 0x009ED6C8, word
// 0x11, dword_340) for every active slot except the test-mode singleton's.
void clNBGPSyncFlags::UpdateSlots()
{
    if (g_netSyncObject == nullptr)
        return;
    uint8_t changed = 0;
    if (byte_33E != byte_33D) {
        if (byte_33D)
            dword_340 |= 1;
        else
            dword_340 &= ~1u;
        changed = 1;
    }
    NetSyncHead *sync = static_cast<NetSyncHead *>(g_netSyncObject);
    if (byte_33E == 0) {
        void *head = reinterpret_cast<void *>(sync->slot_table);
        void *mutex = reinterpret_cast<void *>(*reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(head) + 0x10));
        g_waitForSingleObject(mutex, 0xFFFFFFFFu);
        uint8_t ready = 1;
        for (int i = 0; i < 4; ++i) {
            if (byte_354[i] == 0)
                continue;
            uint32_t base = *reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(head) + 0x124 + i * 4);
            uint32_t *slot = reinterpret_cast<uint32_t *>(base);
            if (g_testModeNetwork == reinterpret_cast<void *>(i))
                slot = &dword_340;
            if (slot == nullptr)
                continue;
            if ((*slot & 1) == 0) {
                ready = 0;
                break;
            }
        }
        byte_33E = ready;
        g_releaseMutex(mutex);
    }
    if (changed) {
        GnSyncFrame frame = {0x009ED6C8, 0x11, dword_340, 0, 0, 0, 0, 0, 0};
        for (int i = 0; i < 4; ++i) {
            if (byte_354[i] == 0)
                continue;
            if (g_testModeNetwork == reinterpret_cast<void *>(i))
                continue;
            sub_006F8210(g_netSyncOwner, i, &frame);
        }
    }
}
    }
}
