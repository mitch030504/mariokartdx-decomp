// network_cont3 - continuation of the B17-net `network` group (third slice).
#include "mkdx/net/network_cont3.h"
namespace mkdx {
    namespace net {
// --- externals of this slice (VAs outside cont-network3) ------------------
void Mat4x3Copy(void *state);  // 0x004BEAE0 identity-init of a 0xF8-byte block
void guest_memset(void *dst, int32_t value, uint32_t count);  // 0x008C6F7E guest memset
void clDrawCarObjVtableInit(NetMessageRecord *self, uint32_t owner);  // 0x00620540 self in ECX, owner on the stack
void NetEraseRange(void *container, void *out, uint32_t value);  // 0x004697A0 reconstructed in cont-network2
void NetTrace(uint32_t regEcx, uint32_t regEdx, void *data, uint32_t size,
              uint32_t count);  // 0x0071DDF0 ECX/EDX are register arguments
namespace {

typedef void (*AmcusSlot9Fn)(void *self, void *outBuffer);

// Guest layouts of the two stack objects built by 0x0046C0F0.
struct GuestTimeval {
    uint32_t seconds;       // +0x0
    uint32_t microseconds;  // +0x4
};

struct GuestFdSet {
    uint32_t count;   // +0x0
    uint32_t fds[1];  // +0x4 first SOCKET
};

}  // namespace
// @lift 00462970
// @this eax
// @class AmcusWrapper
// @branches 1
// @indirect 1
// @extra 0x0
// @delegatedGlobals 0x00A57ABC
//
// Calls AMCUS interface vtable slot 9 with a 0xD0-byte out buffer and returns
// the buffer dword at +8. Returns 8 when the wrapper state byte is clear.
// (The /GS cookie check is compiler scaffolding and is elided.)
uint32_t AmcusQueryResult2()
{
    AmcusWrapper *wrapper = static_cast<AmcusWrapper *>(g_pAmcus);
    if (wrapper->state_00 == 0)
        return 8;
    uint32_t buffer[0x34];
    AmcusSlot9Fn slot9 = reinterpret_cast<AmcusSlot9Fn>(wrapper->inner_04->vtable_00[9]);
    slot9(wrapper->inner_04, buffer);
    return buffer[2];
}
// @lift 004629D0
// @this eax
// @class AmcusWrapper
// @branches 1
// @indirect 1
// @extra 0x0
// @delegatedGlobals 0x00A57ABC
//
// Same slot-9 query as 0x00462970 but returns the first out-buffer dword, and
// 0 when the wrapper state byte is clear.
uint32_t AmcusQueryResult0()
{
    AmcusWrapper *wrapper = static_cast<AmcusWrapper *>(g_pAmcus);
    if (wrapper->state_00 == 0)
        return 0;
    uint32_t buffer[0x34];
    AmcusSlot9Fn slot9 = reinterpret_cast<AmcusSlot9Fn>(wrapper->inner_04->vtable_00[9]);
    slot9(wrapper->inner_04, buffer);
    return buffer[0];
}
// @lift 00462A30
// @this eax
// @class AmcusWrapper
// @branches 1
// @indirect 1
// @extra 0x0
// @delegatedGlobals 0x00A57ABC
//
// Same slot-9 query as 0x00462970 but returns the second out-buffer dword, and
// 0xFFFFFFFF when the wrapper state byte is clear.
uint32_t AmcusQueryResult1()
{
    AmcusWrapper *wrapper = static_cast<AmcusWrapper *>(g_pAmcus);
    if (wrapper->state_00 == 0)
        return 0xFFFFFFFFu;
    uint32_t buffer[0x34];
    AmcusSlot9Fn slot9 = reinterpret_cast<AmcusSlot9Fn>(wrapper->inner_04->vtable_00[9]);
    slot9(wrapper->inner_04, buffer);
    return buffer[1];
}
// @lift 00719E60
// @this edi
// @class NetSocketRef
// @branches 2
// @indirect 2
// @extra 0x0
//
// Opens the socket once the handle dword is non-negative: socket(port_04, 2, 0),
// then a 4-byte option valued 1 - option name 0x20 when the argument is set, 4
// otherwise, level 0xFFFF in both cases. Stores the socket and reports whether
// it is non-negative. The API meaning of the two option numbers is not
// established here; they are kept as the lift's constants.
bool NetSocketRef::Open(uint8_t useOption20)
{
    if (handle_00 < 0)
        return false;
    int32_t s = g_socket(port_04, 2, 0);
    int32_t one = 1;
    if (useOption20)
        g_setsockopt(s, 0xFFFF, 0x20, &one, 4);
    else
        g_setsockopt(s, 0xFFFF, 4, &one, 4);
    handle_00 = s;
    return s >= 0;
}
// @lift 0071B2A0
// @this eax
// @class HostEnt
// @branches 4
// @indirect 2
// @delegatedGlobals 0x00A57ABC
//
// Reads the local host name (0x80 bytes) and resolves it. On success it walks
// the null-terminated address list at +0xC and returns the address of its
// first null entry; the early exits return EAX as the last call left it
// (0xFFFFFFFF from the name call, 0 from a failed lookup).
uint32_t ScanHostAddressList()
{
    char name[0x80];
    uint32_t result = static_cast<uint32_t>(g_gethostname(name, 0x80));
    if (result == 0xFFFFFFFFu)
        return result;
    HostEnt *host = static_cast<HostEnt *>(g_gethostbyname(name));
    if (host == nullptr)
        return 0;
    uint32_t *addr = host->addrList_0C;
    if (addr[0] == 0)
        return reinterpret_cast<uint32_t>(addr);
    while (addr[0] != 0)
        ++addr;
    return reinterpret_cast<uint32_t>(addr);
}
// @lift 004842D0
// @this esi
// @class NetSyncGate
// @branches 1
// @indirect 4
//
// Mutex-guarded flag setter. Locks mutex_10C, stores the argument at byte_A0;
// when the value is non-zero it also locks mutex_114, clears byte_A1 and
// unlocks mutex_114. Always unlocks mutex_10C last.
void NetSyncGate::SetFlagA0(uint8_t value)
{
    g_waitForSingleObject(reinterpret_cast<void *>(mutex_10C), 0xFFFFFFFF);
    byte_A0 = value;
    if (value != 0) {
        g_waitForSingleObject(reinterpret_cast<void *>(mutex_114), 0xFFFFFFFF);
        byte_A1 = 0;
        g_releaseMutex(reinterpret_cast<void *>(mutex_114));
    }
    g_releaseMutex(reinterpret_cast<void *>(mutex_10C));
}
// @lift 005FDD30
// @this eax
// @class SharekManagerView
// @branches 0
// @indirect 1
// @extra 0x4
//
// State snapshot of the object at substate_04: marks byte_9C8, samples the
// performance counter into the two dwords at 0x9D0/0x9D4, then copies the
// dwords at 0x370 and +8 into 0x9D8 and 0x9DC.
void SharekManagerView::CaptureSnapshot()
{
    substate_04->byte_9C8 = 1;
    int64_t counter = 0;
    g_queryPerformanceCounter(&counter);
    SharekRuntimeState *runtime = reinterpret_cast<SharekRuntimeState *>(substate_04);
    runtime->field_9D0 = static_cast<uint32_t>(counter);
    runtime->field_9D4 = static_cast<uint32_t>(counter >> 32);
    substate_04->field_9D8 = substate_04->field_370;
    runtime->field_9DC = runtime->field_08;
}
// @lift 008A5270
// @this esi
// @class VfxTrailState
// @branches 0
// @indirect 0
// @extra 0xFC 0x110 0x114 0x118 0x11C 0x120 0x124 0x128 0x12C
//
// Resets the trail state: the shared identity init at 0x004BEAE0 runs first,
// every integer field is cleared, the scalar block 0x110..0x11C and 0xFC is set
// to 1.0 and 0x120..0x128 to 0.0.
void VfxTrailState::Reset()
{
    Mat4x3Copy(this);
    field_F8 = 0;
    field_FC = 1.0f;
    field_104 = 0;
    field_108 = 0;
    field_110 = 1.0f;
    field_114 = 1.0f;
    field_118 = 1.0f;
    field_11C = 1.0f;
    field_120 = 0.0f;
    field_124 = 0.0f;
    field_128 = 0.0f;
    field_12C = 1.0f;
    field_130 = 0;
    field_13C = 0;
    field_140 = 0;
    field_144 = 0;
    field_148 = 0;
    field_14C = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_15C = 0;
    field_160 = 0;
}
// @lift 0046C0F0
// @branches 1
// @indirect 2
// @delegatedGlobals 0x00A57ABC
//
// Non-blocking readability poll of one socket (received in ESI): builds a
// fd_set holding the socket plus a zero timeval, runs the select import with
// socket+1, and reports whether __WSAFDIsSet then sees the socket ready.
bool SocketReadable(uint32_t socket)
{
    GuestTimeval timeout = {0, 0};
    GuestFdSet set = {1, {socket}};
    if (g_select(static_cast<int32_t>(socket + 1), &set, nullptr, nullptr, &timeout) <= 0)
        return false;
    return g_WSAFDIsSet(socket, &set) != 0;
}
// @lift 006204E0
// @branches 0
// @indirect 0
//
// Fills a 0x2C-byte message record from five stack arguments and the incoming
// ESI value, then forwards it to the clDrawCarObj vtable-init routine with the
// first stack argument. ESI is a register argument, not a stack one; the guest
// cleans the five stack arguments (ret 0x14).
void BuildDrawCarRecord(uint32_t owner, uint32_t arg1, uint32_t arg2,
                        uint32_t arg3, uint32_t arg4, uint32_t esiValue)
{
    NetMessageRecord record;
    guest_memset(&record, 0, sizeof(record));
    record.field_00 = arg1;
    record.field_04 = arg2;
    record.field_08 = 0;
    record.field_0C = arg4;
    record.field_14 = esiValue;
    record.byte_18 = 0;
    record.byte_19 = esiValue != 0 ? 1 : 0;
    record.field_1A = 0;
    record.field_20 = arg3;
    clDrawCarObjVtableInit(&record, owner);
}
// @lift 004716B0
// @this eax
// @class NetRangeQueue
// @branches 4
//
// Drops a pending byte range: when the first pair (0x2C/0x30) differs it erases
// from 0x2C and returns; otherwise, when the second pair (0x4C/0x50) differs and
// the third (0x5C/0x60) differs, it erases from 0x5C. The second pair is
// compared twice, as in the lift.
void NetRangeQueue::ClearPendingRange()
{
    if (field_2C != field_30) {
        uint32_t out;
        NetEraseRange(&field_2C, &out, field_2C);
        return;
    }
    if (field_4C == field_50)
        return;
    if (field_5C == field_60)
        return;
    if (field_4C == field_50)
        return;
    uint32_t out;
    NetEraseRange(&field_5C, &out, field_5C);
}
// @lift 0047DEE0
// @this eax
// @class NetStateOwner
// @branches 1
// @extra 0x2B0 0x560
//
// Publishes the value received in ECX into owner+0xAC0 and traces the four
// bytes there, then mirrors the 0xAC-dword block at +0x2B0 into +0x560 and
// traces that block. Does nothing when the holder is null. The trace routine
// takes its first two arguments in ECX/EDX; the 0x009B.... arguments are
// string-literal addresses kept as numbers.
void PublishNetState(uint32_t value)
{
    if (g_netStateHolder == nullptr)
        return;
    void **holder = static_cast<void **>(g_netStateHolder);
    NetStateOwner *owner = static_cast<NetStateOwner *>(holder[0]);
    owner->field_AC0 = value;
    NetTrace(0x009B2E58, 0x009B0C88, &owner->field_AC0, 4, 0xC);
    for (int i = 0; i < 0xAC; ++i)
        owner->field_560[i] = owner->field_2B0[i];
    NetTrace(0x009B2E98, 0x009B0C88, owner->field_560, 0x2B0, 0x10);
}
    }
}
