// allnet_auth - All.Net authentication object.
#include "mkdx/net/allnet_auth.h"
namespace mkdx {
    namespace net {
void error_queue_emit(void *queue, uint32_t message_id);  // externals: 0x006095C0
bool allnet_auth__connect_state_machine_00401AB0(AllNetAuth *self);  // externals: 0x00401AB0
// Virtual-call receiver: the first dword of the connection is its vtable.
// Slots are called as fn(object, &buffer) for slot 0x24 and 0x4C.
static uint32_t CallSlot24(void *connection, void *buffer)
{
    void *vt = *reinterpret_cast<void **>(connection);
    using Fn = uint32_t (*)(void *, void *);
    Fn fn = *reinterpret_cast<Fn *>(static_cast<uint8_t *>(vt) + 0x24);
    return fn(connection, buffer);
}
// @lift 004018A0
// @branches 8
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 4`, one stack argument (the object). If its byte at +0 is zero:
// nothing. Otherwise it calls virtual slot 0x24 on object+4 with a 0xD0-byte
// buffer, then switches on the result code + 0xE (0..0xD, unsigned) using
// the PE jump table at 0x0040191C:
//   case 0,3,6,12,13 -> message 0x32   case 7 -> 0x2F   case 9 -> 0x31
//   case 10 -> 0x1A                   case 11 -> 0x52  default -> nothing
// and emits the chosen message through error_queue_emit.
void AllNetAuth::EmitResultMessage(void *object)
{
    uint8_t *obj = static_cast<uint8_t *>(object);
    if (obj[0] == 0)
        return;
    void *connection = *reinterpret_cast<void **>(obj + 4);
    uint32_t buffer[0x34] = {0};
    uint32_t code = CallSlot24(connection, buffer);
    uint32_t index = code + 0xE;
    if (index > 0xD)
        return;
    uint32_t message;
    switch (index) {
    case 0: case 3: case 6: case 12: case 13: message = 0x32; break;
    case 7: message = 0x2F; break;
    case 9: message = 0x31; break;
    case 10: message = 0x1A; break;
    case 11: message = 0x52; break;
    default: return;
    }
    error_queue_emit(*reinterpret_cast<void **>(g_messageSystem), message);
}
// @lift 00401960
// @this esi
// @class AllNetAuth
// @branches 7
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// No stack arguments. Calls virtual slot 0x24 on field_04 with a 0xD0-byte
// buffer. When the result is -1, -2, -4, -6 or -7, or the buffer's dword at
// +0x1C is -1, it increments field_1C and, when that exceeds 0x4650, sets
// field_20 = 1 and clears field_18/field_1C and byte_24 = 1.
void AllNetAuth::Poll()
{
    uint32_t buffer[0x34] = {0};
    uint32_t code = CallSlot24(field_04, buffer);
    bool retry = code == 0xFFFFFFFFu || code == 0xFFFFFFFEu ||
                 code == 0xFFFFFFFCu || code == 0xFFFFFFFAu ||
                 code == 0xFFFFFFF9u || buffer[7] == 0xFFFFFFFFu;
    if (retry) {
        ++field_1C;
        if (field_1C > 0x4650) {
            field_20 = 1;
            field_18 = 0;
            field_1C = 0;
            byte_24 = 1;
        }
    }
}
// @lift 004019E0
// @this esi
// @class AllNetAuth
// @branches 7
// @extra 0x0 0xC 0x10 (byte_00 read as [esi]; floats stored with wrf32)
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// No stack arguments (plain `ret`). When byte_00 is set: polls, runs the
// connection state machine, decrements field_14 (clamped at 0), reads the
// connection's virtual slot 0x4C into a buffer and, when the result code is
// non-zero, stores a timing ratio in field_0C (code 1 uses the constant at
// 0xA176E8, otherwise the ratio of two 64-bit buffer values scaled by the
// double at 0xA178D0) and in field_10 (another two 64-bit ratios scaled by
// the same constant). Finally, if byte_00 is still set, it calls slot 0x24
// again and emits message 0x32 when the buffer's code is -0xB.
void AllNetAuth::Update()
{
    if (byte_00 == 0)
        return;
    Poll();
    if (!allnet_auth__connect_state_machine_00401AB0(this))
        return;
    --field_14;
    if (field_14 < 0)
        field_14 = 0;
    uint32_t buffer[0x42] = {0};
    uint32_t code = CallSlot24(field_04, buffer);
    if (code == 0)
        return;
    if (code == 1) {
        field_0C = *reinterpret_cast<const float *>(
            reinterpret_cast<const void *>(0x00A176E8u));
    } else {
        int64_t q1 = *reinterpret_cast<int64_t *>(&buffer[6]);
        int64_t q2 = *reinterpret_cast<int64_t *>(&buffer[8]);
        field_0C = static_cast<float>(
            (static_cast<double>(q1) / static_cast<double>(q2)) *
            *reinterpret_cast<const double *>(reinterpret_cast<const void *>(0x00A178D0u)));
        int64_t q3 = *reinterpret_cast<int64_t *>(&buffer[2]);
        int64_t q4 = *reinterpret_cast<int64_t *>(&buffer[4]);
        field_10 = static_cast<float>(
            *reinterpret_cast<const double *>(reinterpret_cast<const void *>(0x00A178D0u)) *
            (static_cast<double>(q3) / static_cast<double>(q4)));
    }
    if (byte_00 == 0)
        return;
    void *conn = field_04;
    void *vt = *reinterpret_cast<void **>(conn);
    using Fn = uint32_t (*)(void *, void *);
    Fn fn = *reinterpret_cast<Fn *>(static_cast<uint8_t *>(vt) + 0x24);
    uint32_t tail[0x42] = {0};
    fn(conn, tail);
    if (tail[0] == 0xFFFFFFF5u)
        error_queue_emit(*reinterpret_cast<void **>(g_messageSystem), 0x32);
}
// @lift 00462040
// @branches 6
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// No stack arguments, boolean result in AL. Returns false when
// g_allNetAuth's byte at +0 is zero. Otherwise calls virtual slot 0x24 on
// g_allNetAuth->field_04 and returns false for result -1, -2, -3, -4, -9,
// and true only when the result differs from -0xA.
bool AllNetAuth::IsResultPending()
{
    uint8_t *obj = reinterpret_cast<uint8_t *>(g_allNetAuth);
    if (obj[0] == 0)
        return false;
    void *connection = *reinterpret_cast<void **>(obj + 4);
    uint32_t buffer[0x34] = {0};
    uint32_t code = CallSlot24(connection, buffer);
    if (code == 0xFFFFFFFFu)
        return false;
    if (code == 0xFFFFFFFEu || code == 0xFFFFFFFDu ||
        code == 0xFFFFFFFCu || code == 0xFFFFFFF7u)
        return false;
    return code != 0xFFFFFFF6u;
}
    }
}
