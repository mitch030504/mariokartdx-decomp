// network_chunk4h - B17-net continuation slice 4c3.
// 0x005F game-server checkAlive poll and the bookkeeping record fillers.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void logMessage_00464670(const char *format);  // 00464670
extern void assetBootLimit_004681D0(uint32_t session, uint32_t flag, uint32_t mode);  // 004681D0
extern uint32_t networkSubsystemCheck_00483F50();  // 00483F50
extern uint32_t queryFalseMessage_006FDDE0(uint32_t root);  // 006FDDE0
extern void completePoll_005F9AC0(void *self);  // 005F9AC0
// @lift 005F98B0
// @this edi
// @class NetGameServerState
// @branches 13
// @indirect 2
//
// GameServerCheckAlive async poll: a four-state machine on self->field_1C0.
// State 0 arms the poll and later ticks the boot counter against
// min(g_raceSetting,3)*0x1A4+0x708; state 1 queries the server root; state 2
// waits on the session's +0xC4 handle, classifies the result code and updates
// the alive flags. Every state may log a format string and complete the poll
// through 0x005F9AC0 (ESI = self). The two indirect calls are the
// WaitForSingleObject/ReleaseMutex imports.
void checkAlivePoll_005F98B0(NetGameServerState *self)
{
    if (self->field_1C0 == 0) {
        if (self->field_1AC == 0) {
            logMessage_00464670(g_logCheckAlive);
            self->field_1BC = 0;
            self->field_1C0 = 3;
            self->field_1B0 = 0;
            return;
        }
        // clamp g_raceSetting to [0,3], then compare the tick against the limit
        uint32_t limit = g_raceSetting;
        if ((int32_t)limit > 3) {
            limit = 3;
        } else if ((int32_t)limit < 0) {
            limit = 0;
        }
        limit = limit * 0x1A4 + 0x708;
        self->field_1B0 += 1;
        if (self->field_1B0 <= limit)
            return;
        logMessage_00464670(g_logBootTimeout);
        self->field_1C0 = 1;
        self->field_1B0 = 0;
        return;
    }

    if (self->field_1C0 == 1) {
        if (queryFalseMessage_006FDDE0(g_serverRoot) != 0) {
            logMessage_00464670(g_logAliveOk);
            self->field_1C0 = 2;
            return;
        }
        logMessage_00464670(g_logAliveFail);
        completePoll_005F9AC0(self);
        return;
    }

    if (self->field_1C0 != 2)
        return;

    NetServerRoot *const root = reinterpret_cast<NetServerRoot *>(uintptr_t(g_serverRoot));
    NetServerSession *const session =
        reinterpret_cast<NetServerSession *>(uintptr_t(root->field_0C));
    NetWaitState *const wait = reinterpret_cast<NetWaitState *>(uintptr_t(session->waitSlot_54));
    g_waitForSingleObject(wait->field_C4, 0xFFFFFFFFu);
    g_releaseMutex(wait->field_C4);

    if (wait->field_1C == 6) {
        if (wait->field_114C == 0) {
            self->field_1AB = 1;
            self->field_1B4 = 0;
        } else {
            self->field_1AB = 0;
        }
        self->field_1B0 = 0;
        // setne dl; dec edx; and edx,3
        const uint32_t changed = self->field_1AC != 0 ? 1 : 0;
        self->field_1BC = 0;
        self->field_1C0 = (changed - 1) & 3;
        // sete al, overridden to 1 when the request state is below 3
        uint8_t flag = self->field_1AB == 0 ? 1 : 0;
        const NetRequestObject *const request =
            reinterpret_cast<NetRequestObject *>(uintptr_t(g_netRequest));
        if ((int32_t)request->field_2C >= 3)
            flag = 1;
        if (g_netSession == 0)
            return;
        assetBootLimit_004681D0(g_netSession, flag, 1);
        return;
    }

    if (networkSubsystemCheck_00483F50() != 0) {
        logMessage_00464670(g_logStateError);
        completePoll_005F9AC0(self);
        return;
    }
    if (self->field_1BC >= 0x1C20) {
        logMessage_00464670(g_logPollTimeout);
        completePoll_005F9AC0(self);
    }
    self->field_1BC += 1;
}
namespace {

// Fixed-layout record copies: the lift emits one dword move per field, so the
// reconstruction keeps the exact ranges instead of guessing field names.
void copyFields(uint32_t *dst, const uint32_t *src, uint32_t dstOffset,
                uint32_t srcOffset, int count)
{
    for (int i = 0; i < count; ++i)
        dst[dstOffset / 4 + i] = src[srcOffset / 4 + i];
}

void zeroFields(uint32_t *dst, uint32_t dstOffset, int count)
{
    for (int i = 0; i < count; ++i)
        dst[dstOffset / 4 + i] = 0;
}

}  // namespace
// @lift 005FA150
// @branches 3
// @indirect 0
//
// Bookkeeping record filler for tag 0x12 (5028-byte record). Destination
// record in EAX, live settings struct in EDX; no stack arguments. It writes
// the tag, copies the settings fields range by range (three 0x14-iteration
// rep-movsd table blocks of 10 dwords each are written as loops), and clears
// the 0x1F8-byte tail. Runs come from tools/normalize.py over the lift.
void bookkeeping_fill_record_0x12(uint32_t *dst, const uint32_t *src)
{
    dst[0] = 0x12;
    copyFields(dst, src, 0x4, 0x4, 16);
    copyFields(dst, src, 0x44, 0x808, 1);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #1: 10 dwords per entry
        copyFields(dst, src, 0x48 + i * 0x28, 0x48 + i * 0x28, 10);
    copyFields(dst, src, 0x368, 0x368, 18);
    copyFields(dst, src, 0x3B0, 0x3B0, 0x18);  // dword loop, same-offset
    copyFields(dst, src, 0x410, 0x410, 33);
    zeroFields(dst, 0x494, 19);
    copyFields(dst, src, 0x4E0, 0x494, 14);
    copyFields(dst, src, 0x51C, 0x4D0, 1);  // the lift copies 0x4D0 before 0x4CC
    copyFields(dst, src, 0x518, 0x4CC, 1);
    copyFields(dst, src, 0x520, 0x4D4, 7);
    zeroFields(dst, 0x53C, 2);
    copyFields(dst, src, 0x544, 0x4F0, 23);
    zeroFields(dst, 0x5A0, 5);
    copyFields(dst, src, 0x5B4, 0x54C, 68);
    zeroFields(dst, 0x6C4, 20);
    copyFields(dst, src, 0x714, 0x65C, 20);
    zeroFields(dst, 0x764, 10);
    copyFields(dst, src, 0x78C, 0x6AC, 70);
    zeroFields(dst, 0x8A4, 70);
    copyFields(dst, src, 0x9BC, 0x7C4, 17);
    zeroFields(dst, 0xA00, 10);
    copyFields(dst, src, 0xA28, 0x808, 16);
    zeroFields(dst, 0xA68, 10);
    copyFields(dst, src, 0xA90, 0x848, 18);
    zeroFields(dst, 0xAD8, 10);
    copyFields(dst, src, 0xB00, 0x890, 4);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #2: 10 dwords per entry
        copyFields(dst, src, 0xB10 + i * 0x28, 0x8A0 + i * 0x28, 10);
    copyFields(dst, src, 0xE30, 0xBC0, 8);  // rep movsd #3
    copyFields(dst, src, 0xE50, 0xBE0, 6);
    memset(reinterpret_cast<uint8_t *>(dst) + 0xE70, 0, 0x1F8);
}
// @lift 005FB500
// @branches 3
// @indirect 0
//
// Bookkeeping record filler for tag 0x10 (3888-byte record): same shape as
// 0x005FA150 with different field ranges, one float copy at +0xBFC and the
// 0x1F8-byte tail cleared at +0xC00.
void bookkeeping_fill_record_0x10(uint32_t *dst, const uint32_t *src)
{
    dst[0] = 0x10;
    copyFields(dst, src, 0x4, 0x4, 16);
    zeroFields(dst, 0x44, 1);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #1: 10 dwords per entry
        copyFields(dst, src, 0x48 + i * 0x28, 0x48 + i * 0x28, 10);
    copyFields(dst, src, 0x368, 0x368, 18);
    copyFields(dst, src, 0x410, 0x410, 24);
    zeroFields(dst, 0x470, 1);
    copyFields(dst, src, 0x474, 0x470, 7);
    zeroFields(dst, 0x490, 1);
    copyFields(dst, src, 0x494, 0x48C, 14);
    copyFields(dst, src, 0x4D0, 0x4C4, 1);
    zeroFields(dst, 0x4CC, 1);
    copyFields(dst, src, 0x4D4, 0x4C8, 6);
    zeroFields(dst, 0x4EC, 1);
    copyFields(dst, src, 0x4F0, 0x4E0, 198);
    zeroFields(dst, 0x808, 1);
    zeroFields(dst, 0x810, 20);
    zeroFields(dst, 0x864, 11);
    copyFields(dst, src, 0x890, 0x7F8, 4);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #2: 10 dwords per entry
        copyFields(dst, src, 0x8A0 + i * 0x28, 0x808 + i * 0x28, 10);
    copyFields(dst, src, 0xBC0, 0xB28, 8);  // rep movsd #3
    copyFields(dst, src, 0xBE0, 0xB48, 7);
    *reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(dst) + 0xBFC) =
        *reinterpret_cast<const float *>(reinterpret_cast<const uint8_t *>(src) + 0xB64);
    memset(reinterpret_cast<uint8_t *>(dst) + 0xC00, 0, 0x1F8);
}
// @lift 005FC430
// @branches 3
// @indirect 0
//
// Bookkeeping record filler for tag 0x0F (3411-byte record): same shape, but
// many source ranges are permuted into the destination (the negative deltas in
// the table), then the 0x1F8-byte tail is cleared at +0xB68.
void bookkeeping_fill_record_0x0F(uint32_t *dst, const uint32_t *src)
{
    dst[0] = 0xF;
    copyFields(dst, src, 0x4, 0x4, 16);
    zeroFields(dst, 0x44, 1);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #1: 10 dwords per entry
        copyFields(dst, src, 0x48 + i * 0x28, 0x48 + i * 0x28, 10);
    copyFields(dst, src, 0x368, 0x368, 18);
    zeroFields(dst, 0x410, 31);
    copyFields(dst, src, 0x48C, 0x448, 4);
    copyFields(dst, src, 0x49C, 0x468, 1);
    copyFields(dst, src, 0x4A0, 0x458, 1);
    copyFields(dst, src, 0x4A4, 0x464, 1);
    copyFields(dst, src, 0x4A8, 0x478, 1);
    copyFields(dst, src, 0x4AC, 0x46C, 1);
    copyFields(dst, src, 0x4B0, 0x45C, 2);
    copyFields(dst, src, 0x4B8, 0x484, 1);
    copyFields(dst, src, 0x4BC, 0x470, 2);
    zeroFields(dst, 0x4C4, 7);
    copyFields(dst, src, 0x4E0, 0x4A0, 23);
    copyFields(dst, src, 0x53C, 0x518, 28);
    copyFields(dst, src, 0x5AC, 0x678, 20);
    copyFields(dst, src, 0x5FC, 0x7B8, 20);
    copyFields(dst, src, 0x64C, 0x8F8, 20);
    copyFields(dst, src, 0x69C, 0x970, 40);
    copyFields(dst, src, 0x73C, 0xA88, 30);
    copyFields(dst, src, 0x7B4, 0xB78, 17);
    copyFields(dst, src, 0x7F8, 0xBE4, 4);
    for (int i = 0; i < 0x14; ++i)  // rep movsd #2: 10 dwords per entry
        copyFields(dst, src, 0x808 + i * 0x28, 0xBF8 + i * 0x28, 10);
    copyFields(dst, src, 0xB28, 0xF18, 8);  // rep movsd #3
    copyFields(dst, src, 0xB48, 0xF38, 6);
    memset(reinterpret_cast<uint8_t *>(dst) + 0xB68, 0, 0x1F8);
}
    }
}
