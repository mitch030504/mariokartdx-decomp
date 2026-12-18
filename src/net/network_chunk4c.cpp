// network_chunk4c - B17-net continuation slice 4c2.
// 0x006F/0x0070 network module helpers.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4.h"
namespace mkdx {
    namespace net {
extern int32_t uses_network_0046C070();
int32_t sendDatagram_006F8390(NetSocketObject *self, uint32_t destination, uint32_t buffer);
// @lift 006F8340
// @this edi
// @class NetSocketObject
// @branches 4
// @indirect 1
// @extra 0x0
//
// Sends one queued datagram. Bails out when the socket is invalid or the
// Winsock helper reports not-ready, forwards to the raw sender and maps
// WSAEWOULDBLOCK (errno 0xB) to a zero result.
int32_t sendPacket_006F8340(NetSocketObject *self, uint32_t destination, uint32_t buffer)
{
    if (self->handle_00 < 0)
        return 0;
    if (!uses_network_0046C070())
        return 0;
    const int32_t sent = sendDatagram_006F8390(self, destination, buffer);
    if (sent < 0 && *g_errno() == 0xB)
        return 0;
    return sent;
}
// @lift 006F8390
// @this edi
// @class NetSocketObject
// @branches 4
// @indirect 3
// @extra 0x0
//
// Raw datagram send: put the socket in non-blocking mode
// (ioctlsocket(socket, 1, NULL)) and sendto(socket, arg1, arg2, 0,
// arg0 + 4, 0x10). Returns the sendto result, or 0 for WSAEWOULDBLOCK.
int32_t sendDatagram_006F8390(NetSocketObject *self, uint32_t destination, uint32_t buffer)
{
    if (self->handle_00 < 0)
        return 0;
    if (!uses_network_0046C070())
        return 0;
    g_ioctlsocket((uintptr_t)self->handle_00, 1, nullptr);
    const int32_t sent =
        g_sendto((uintptr_t)self->handle_00, (const void *)(uintptr_t)buffer, (int)destination, 0,
                 (const void *)(uintptr_t)(destination + 4), 0x10);
    if (sent < 0 && *g_errno() == 0xB)
        return 0;
    return sent;
}
extern int32_t std_string_assign(void *self, const char *data, uint32_t length);
extern int32_t network_sync_float_update();
extern int32_t winhttp_request_00484AB0(uint32_t value);
int32_t network__helper_00707A60(void *session, uint32_t a3, uint32_t a4, uint32_t a5,
                                       uint32_t a8);
extern uint32_t (*g_waitForSingleObject)(void *handle, uint32_t ms);  // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(void *mutex);  // 0x00943180 KERNEL32!ReleaseMutex
// @lift 006A0B20
// @this esi
// @class NetStringObject
// @branches 1
// @indirect 0
// @delegatedGlobals 0x00A57ABC
// @extra 0x0
//
// Initialises a string-like object at ESI: capacity +0x14 = 0xF, length
// +0x10 = 0, first byte 0, then assigns the zeroed 0x14-byte stack buffer
// (its length is scanned up to the first NUL, so the assignment is empty).
void initEmptyString_006A0B20(NetStringObject *self)
{
    uint8_t buffer[0x14] = {0};
    self->field_14 = 0xF;
    self->field_10 = 0;
    self->field_00 = 0;
    uint32_t length = 0;
    while (buffer[length] != 0)
        ++length;
    std_string_assign(self, reinterpret_cast<const char *>(buffer), length);
}
// @lift 006FE420
// @this eax
// @class NetRequestContext
// @branches 2
// @indirect 2
//
// Posts a network request: takes the session object from
// ((ctx->field_0C)->field_48), waits on and releases its mutex at +0x11C,
// records the busy flags (+0xA2 set, +0xA3 = (arg8 == 0)), forwards the
// request through 0x00707A60 and, unless the sync update reports success,
// notifies the WinHTTP helper with 1. Returns true on success.
bool postRequest_006FE420(NetRequestContext *ctx, [[maybe_unused]] uint32_t a1,
                          [[maybe_unused]] uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
                          [[maybe_unused]] uint32_t a6, [[maybe_unused]] uint32_t a7, uint32_t a8)
{
    NetRequestInner *inner = reinterpret_cast<NetRequestInner *>(uintptr_t(ctx->field_0C));
    NetMutexOwner *session = reinterpret_cast<NetMutexOwner *>(uintptr_t(inner->field_48));
    g_waitForSingleObject(reinterpret_cast<void *>(uintptr_t(session->field_11C)), 0xFFFFFFFF);
    session->field_A2 = 1;
    g_releaseMutex(reinterpret_cast<void *>(uintptr_t(session->field_11C)));
    session->field_A3 = a8 == 0 ? 1 : 0;

    // args (session, a3, a4, a5, a8); also reads eax = a1, edx = a2, ecx = a6.
    const int32_t result = network__helper_00707A60(session, a3, a4, a5, a8);
    if (result == 1)
        return false;
    if (!network_sync_float_update())
        winhttp_request_00484AB0(1);
    return true;
}
extern int32_t net_state_active_3_8(uint32_t state);
extern int32_t clIJsonSerializer__member_006FC7B0(uint32_t arg);
extern int32_t sub_004047D0(void *stringBlock, uint32_t source, uint32_t zero, int32_t minusOne);
// @lift 006FE210
// @this esi
// @class NetMutexOwner
// @branches 5
// @indirect 2
// @delegatedGlobals 0x00A57ABC
//
// Extended request post with SEH frame (/GS cookie and fs:[0] chain elided,
// handler 0x009149A8). Returns false when the network state is active, the
// session object is missing or its +0xDB0 flag is set. Otherwise locks the
// session mutex at +0x11C, sets +0xA2/+0xA3, builds two 0x1C-byte string
// blocks from stack arguments through 0x004047D0, calls the JSON serializer
// member 0x006FC7B0 and returns false on result 1, else syncs and returns
// true.
bool postRequestEx_006FE210(NetRequestContext *ctx, uint32_t a1, [[maybe_unused]] uint32_t a2,
                            uint32_t a3, uint32_t a4, [[maybe_unused]] uint32_t a5,
                            [[maybe_unused]] uint32_t a6, [[maybe_unused]] uint32_t a7,
                            [[maybe_unused]] uint32_t a8, [[maybe_unused]] uint32_t a9)
{
    if (net_state_active_3_8(g_netState))
        return false;
    if (g_netSession == 0)
        return false;
    NetSession *session = reinterpret_cast<NetSession *>(uintptr_t(g_netSession));
    if (session->field_DB0 != 0)
        return false;

    NetRequestInner *inner = reinterpret_cast<NetRequestInner *>(uintptr_t(ctx->field_0C));
    NetMutexOwner *mutexOwner = reinterpret_cast<NetMutexOwner *>(uintptr_t(inner->field_48));
    g_waitForSingleObject(reinterpret_cast<void *>(uintptr_t(mutexOwner->field_11C)), 0xFFFFFFFF);
    mutexOwner->field_A2 = 1;
    g_releaseMutex(reinterpret_cast<void *>(uintptr_t(mutexOwner->field_11C)));
    mutexOwner->field_A3 = 1;

    // Two 0x1C-byte string temporaries (MSVC small-string layout):
    // +0x14 capacity 0xF, +0x10 length 0, first byte 0.
    uint8_t stringBlock1[0x1C];
    uint8_t stringBlock2[0x1C];
    sub_004047D0(stringBlock1, a4, 0, -1);
    sub_004047D0(stringBlock2, a3, 0, -1);

    // arg a1; also reads ecx = mutexOwner, edx = a9.
    if (clIJsonSerializer__member_006FC7B0(a1) == 1)
        return false;
    if (!network_sync_float_update())
        winhttp_request_00484AB0(1);
    return true;
}
extern int32_t gn_frame_parser_006F83F0(uint32_t frame);
extern int32_t clNBGPSyncClock__get_field_0x4_0071CEB0();
extern int32_t uses_crt_00854810(uint32_t *block, uint32_t zero);
extern int32_t clock_time_normalize(ClockParts *parts);
extern int32_t clock_time_arithmetic_008544C0(uint32_t *out, uint32_t value, uint32_t a,
                                              uint32_t b);
extern int32_t gn_frame_write_006FB760(void *frame);
extern int32_t log_printf_va(uint32_t level, uint32_t format /* eax */);
extern int32_t clock_set_local_time_00854890(uint32_t *block);
// @lift 006FAE60
// @branches 3
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// clNBGPSyncClock vtable init (constructor; the SEH frame with handler
// 0x008F6E60 and the /GS cookie are elided). Installs the 0x9ED6B4 vtable on
// a 0x90-byte local clock object, parses the GN frame argument through
// 0x006F83F0, and then either (a) reads the clock field with 0x0071CEB0 and,
// when it is -1 or the current race setting, normalises the time and logs the
// 0x9ED5BC format, or (b) normalises the time, logs the 0x9ED5DC format and
// sets the local time. The log calls are log_printf_va(3, format, ...).
void clNBGPSyncClock_init_006FAE60([[maybe_unused]] uint32_t arg0, uint32_t arg1)
{
    ClockTime time = {};
    time.vtable_00 = reinterpret_cast<void **>(uintptr_t(0x009ED6B4));
    time.field_04 = -1;
    time.field_08 = 0;
    time.field_14 = 0;
    time.field_18 = 0;
    time.field_1C = 0;
    time.field_1D = 0;
    time.field_1F = 0;
    time.field_AC = 0;

    gn_frame_parser_006F83F0(arg1);  // eax = arg0, esi = &time

    if (time.field_6C != 0) {
        const int32_t value = clNBGPSyncClock__get_field_0x4_0071CEB0();
        if (value != -1 && value != (int32_t)g_raceSetting)
            return;
        // The frame object is the local clock object (EAX) and the pushed
        // argument is the 0xEC373C root.
        gn_frame_write_006FB760(reinterpret_cast<void *>(uintptr_t(g_syncClockRoot)));
        uint32_t block[8];
        uses_crt_00854810(block, 0);
        ClockParts parts;
        clock_time_normalize(&parts);
        // Log arguments are the block entries and the normalised parts, in
        // the order pushed by the lift:
        //   (parts+0x20, parts+0x24, parts+0x28, block+0x10, block+8,
        //    block+4, block+0, esi, ebx)
        log_printf_va(3, 0x009ED5BC);
        return;
    }

    ClockParts parts;
    parts.field_00 = time.field_64;
    parts.field_04 = time.field_68;
    clock_time_normalize(&parts);
    uint32_t block[8];
    clock_time_arithmetic_008544C0(block, parts.field_10, parts.field_14, parts.field_08);
    // Log arguments in push order: (esi, ebx, block+0x10, block+8, block+4,
    // block+0, parts+4, parts+0).
    log_printf_va(3, 0x009ED5DC);
    clock_set_local_time_00854890(block);
}
    }
}
