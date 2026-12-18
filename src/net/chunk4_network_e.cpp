// chunk4_network_e - B17-net continuation, chunk 4 (record sort, render
// update, ECC-style table walk).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
bool shape__helper_0074B8D0(const void *left, const void *right);  // 0x0074B8D0 (this chunk)
void error_queue_emit(void *owner, uint32_t code);                 // 0x006095C0
void crt_vsprintf_s_256_00607A30(char *buffer, const char *format);  // 0x00607A30
void screen_label_append(uint32_t regEcx, uint32_t regEdx, const char *label,
                         uint32_t zero, float a, float b, float c,
                         float d);                                // 0x00849910
// @lift 0074F350
// @branches 3
// @indirect 0
//
// Sorts three 0x30-byte records with the comparator 0x0074B8D0: compare-swap
// (a,b), then (b,c), then (a,b) again - a three-element bubble pass.
void network__helper_0074F350(NetRecord30 *a, NetRecord30 *b, NetRecord30 *c)
{
    NetRecord30 tmp;
    if (shape__helper_0074B8D0(a, b)) {
        tmp = *b;
        *b = *a;
        *a = tmp;
    }
    if (shape__helper_0074B8D0(b, c)) {
        tmp = *c;
        *c = *b;
        *b = tmp;
    }
    if (shape__helper_0074B8D0(a, b)) {
        tmp = *b;
        *b = *a;
        *a = tmp;
    }
}
// @lift 00756EE0
// @this ecx
// @class UpdateCounterObject
// @branches 5
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// Per-frame update: advances field_2C and, when the update object is active,
// reacts to its state (3 -> flag, 6 -> state 3 and clear +0x11A, then reset
// the counter and state 6 on the counter object). Past 0x1E0 frames it emits
// error code 0x64. Finally it formats a type descriptor into a 256-byte
// buffer and appends a label with four 1.0f values. The /GS cookie is elided.
void network__member_00756EE0(UpdateCounterObject *counter)
{
    NetUpdateObject *update = static_cast<NetUpdateObject *>(g_netUpdateObject);
    if (update->byte_118 != 0) {
        uint32_t state = update->field_04;
        uint8_t flag = 0;
        if (state == 3)
            flag = 1;
        if (state == 6) {
            update->field_04 = 3;
            update->byte_11A = 0;
            counter->field_2C = 0;
            counter->field_44 = 6;
        } else if (flag == 0) {
            goto advance;
        } else {
            counter->field_2C = 0;
            counter->field_44 = 6;
        }
    }
advance:
    ++counter->field_2C;
    if (static_cast<int32_t>(counter->field_2C) > 0x1E0) {
        void *owner = *static_cast<void **>(g_netErrorOwner);
        error_queue_emit(owner, 0x64);
    }
    {
        void *stringOwner = g_netStringOwner;
        (void)stringOwner;  // loaded by the lift, not consumed before the call
        char buffer[256];
        crt_vsprintf_s_256_00607A30(buffer, g_netRenderType);
        screen_label_append(0xAA, 0x64, buffer, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}
// @lift 008D08F0
// @branches 2
// @indirect 0
//
// Table-driven forward-error-correction pass: copies the first six dwords of
// src to dst, then walks 46 four-byte symbols. Every sixth symbol also mixes
// in the parity index table at 0xEABED7; each step xors the symbol bytes into
// the four output bytes at p+0x16..p+0x19 (the last one after p advances).
bool network__member_008D08F0(uint8_t *dst, uint8_t *src)
{
    for (int i = 0; i < 6; ++i)
        reinterpret_cast<uint32_t *>(dst)[i] =
            reinterpret_cast<const uint32_t *>(src)[i];
    uint32_t index = 6;
    uint8_t *p = dst + 2;
    do {
        uint8_t b0 = p[0x13];
        uint8_t b1 = p[0x14];
        uint8_t b2 = p[0x15];
        uint32_t quotient = index / 6;
        uint32_t remainder = index % 6;
        uint8_t bl = p[0x12];
        uint8_t dl;
        if (remainder == 0) {
            uint8_t original = bl;
            bl = static_cast<uint8_t>(g_eccLogTable[b0] ^ g_eccParityIndex[quotient]);
            uint8_t nextB0 = g_eccLogTable[b1];
            dl = g_eccLogTable[b2];
            b0 = nextB0;
            b2 = g_eccLogTable[original];
        } else {
            dl = b1;
        }
        p[0x16] = static_cast<uint8_t>(p[-2] ^ bl);
        p[0x17] = static_cast<uint8_t>(p[-1] ^ b0);
        p[0x18] = static_cast<uint8_t>(p[0] ^ dl);
        uint8_t tail = static_cast<uint8_t>(p[1] ^ b2);
        p += 4;
        p[0x15] = tail;
        ++index;
    } while (static_cast<int32_t>(index) < 0x34);
    return false;
}
    }
}
