// ---------------------------------------------------------------------------
// msg_coin.cpp - see msg_coin.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/msg_coin.h"
#include "mkdx/card/clEventCoin.h"
// 0x0069C940 - copy 13 dwords. The guest ABI passes dst in EAX and src in ECX.
// @lift 0069C940
// @this none
// @branches 0
// @indirect 0
void CopyMessageEntry(uint32_t *dst, const uint32_t *src)
{
    for (int i = 0; i < 13; ++i)
        dst[i] = src[i];
}
// 0x0069DCE0 - spawn a coin event from a descriptor: create it through the
// owner's vtable slot 8, set event bit 13, copy the position (+0x30..0x38) and
// the second vector (+0x3C..0x44), forward the descriptor's +0x20 vector and
// the two dwords at +0x2C/+0x30 through the coin interface, then register it
// in the owner's array (count at +0x28, entries from +0x2C).
// @lift 0069DCE0
// @this edi   (descriptor register argument; the owner arrives on the stack)
// @class CoinSpawnParam
// @branches 1
// @indirect 3
// @extra 0x8,0xC,0x10,0x14,0x18,0x1C,0x20 (float loads and the vector address taken with lea)
clEventCoin *SpawnCoinEvent(void *owner, CoinSpawnParam *param)
{
    clEventCoin *coin = static_cast<clEventCoin *>(
        ((void *(*)(void *)) (*reinterpret_cast<void ***>(owner))[0x20 / 4])(owner));
    if (coin == nullptr)
        return nullptr;

    uint32_t bits = coin->bitset_bits_per_word;
    coin->bitset_words[13 / bits] |= 1u << (13 % bits);
    coin->vec_30[0] = param->field_08;
    coin->vec_30[1] = param->field_0C;
    coin->vec_30[2] = param->field_10;

    coin->bitset_words[13 / bits] |= 1u << (13 % bits);
    coin->rot_offset_3c[0] = param->field_14;
    coin->rot_offset_3c[1] = param->field_18;
    coin->rot_offset_3c[2] = param->field_1C;

    void **coinVtable = *reinterpret_cast<void ***>(coin);
    ((void (*)(clEventCoin *, const float *)) coinVtable[0x44 / 4])(coin, param->field_20);
    ((void (*)(clEventCoin *, uint32_t, uint32_t, int)) coinVtable[0x4C / 4])(
        coin, param->field_2C, param->field_30, 0);

    uint8_t *ownerBytes = static_cast<uint8_t *>(owner);
    int count = *reinterpret_cast<int *>(ownerBytes + 0x28);
    *reinterpret_cast<clEventCoin **>(ownerBytes + count * 4 + 0x2C) = coin;
    ++*reinterpret_cast<int *>(ownerBytes + 0x28);
    return coin;
}
