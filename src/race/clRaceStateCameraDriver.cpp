// ---------------------------------------------------------------------------
// clRaceStateCameraDriver.cpp - camera driver object reset and per-slot update.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00715C50 reset  (called by 0x00715510)
// 0x00716010 update (called by the LiveWait camera path)
// ---------------------------------------------------------------------------
#include "clRaceStateHelpers.h"
#include "clRaceStateCommon.h"
namespace mkdx {
// 0x00715C50 - reset the camera object: sentinel words, zeroed counters, the
// four 0x48-byte embedded entries, the four 0x60-byte blocks at +0x120, the
// 0x70-byte block at +0x2A4 and the two arrays of the object at [0xEC3750].
// @lift 00715C50
// @this esi
// @class clCameraObject
// @extra 0x3A0
// @branches 4
// @indirect 0
void camera_object_reset_00715C50(clCameraObject *o)
{
    o->field_32C = 0xFFFFu;                                // +0x32C
    o->field_32E = 0xFFFFu;                                // +0x32E
    o->field_330 = 0xFFFFu;                                // +0x330
    o->field_380 = 0xFFFFFFFFu;                            // +0x380
    o->field_344 = 0;                                     // +0x344
    o->field_314 = 0;                                     // +0x314
    o->field_318 = 0;                                     // +0x318
    *reinterpret_cast<uint16_t *>(&o->field_34A) = 0;      // +0x34A (word)
    o->field_34C = 0;                                     // +0x34C
    o->field_333 = 0;                                     // +0x333
    o->field_337 = 0;                                     // +0x337
    *reinterpret_cast<uint16_t *>(&o->field_33B) = 0;      // +0x33B (word)
    o->field_368 = 0;                                     // +0x368
    *reinterpret_cast<uint16_t *>(&o->field_36C) = 0;      // +0x36C (word)
    o->field_370 = 0;                                     // +0x370
    o->field_374 = 0;                                     // +0x374
    o->field_378 = 0;                                     // +0x378
    *reinterpret_cast<uint16_t *>(&o->field_37C) = 0;      // +0x37C (word)
    o->field_2A0 = 0;                                     // +0x2A0
    o->field_340 = 0;                                     // +0x340
    o->field_33D = 0;                                     // +0x33D

    uint8_t *entry = reinterpret_cast<uint8_t *>(o);       // edi
    uint8_t *cursor = reinterpret_cast<uint8_t *>(o) + 0x354; // eax
    float *floatCursor = reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(o) + 0x358); // ecx
    uint8_t *block = reinterpret_cast<uint8_t *>(o) + 0x120; // [ebp-4]
    for (int i = 0; i < 4; ++i) {
        memset_008C6F7E(entry, 0, 0x48);                    // 0x008C6F7E
        memset_008C6F7E(entry, 0, 0x40);                    // 0x008C6F7E
        memset_008C6F7E(block, 0, 0x60);                    // 0x008C6F7E
        cursor[-4] = 0;                                    // +0x350 + i
        cursor[0] = 0;                                     // +0x354 + i
        *floatCursor = 0.0f;                               // +0x358 + 4i
        ++cursor;
        ++floatCursor;
        entry += 0x48;
        block += 0x60;
    }
    memset_008C6F7E(reinterpret_cast<uint8_t *>(o) + 0x2A4, 0, 0x70); // 0x008C6F7E

    clCameraDriverGlobal *global = g_cameraDriverGlobal;    // 0x00EC3750
    o->field_384 = 0;                                     // +0x384
    o->field_388 = 0;                                     // +0x388
    o->field_38C = 0;                                     // +0x38C
    o->field_390 = 0;                                     // +0x390
    o->field_394 = 0;                                     // +0x394
    o->field_398 = 0;                                     // +0x398
    o->field_39C = 0;                                     // +0x39C
    if (global != nullptr) {
        uint8_t *p = reinterpret_cast<uint8_t *>(
            global->field_04) + 0xC4;
        for (int i = 0; i < 4; ++i) {
            uint32_t *target = *reinterpret_cast<uint32_t **>(p);
            memset_008C6F7E(target + 4, 0, 0x48);          // 0x008C6F7E
            p += 4;
        }
        uint32_t *q = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(global->field_04) + 0x124);
        for (int i = 0; i < 4; ++i) {
            uint32_t *target = reinterpret_cast<uint32_t *>(*q);
            ++q;
            *target = 0;
        }
    }
    o->field_3A0 = 0.0f;                                   // +0x3A0
}
// 0x00716010 - per-slot camera update: matches the 12-entry table at +0x120
// against +0x318, accumulates per-slot floats, refreshes the +0x34C / +0x34A /
// +0x34B timers, decodes the packed records of the matching slots into
// +0x2A4 and recomputes the +0x334 / +0x336 / +0x338 / +0x33A / +0x33C gates.
// Object in EBX, table argument at [ebp+0xC].
// @lift 00716010
// @this ebx
// @class clCameraObject
// @extra 0x350,0x2A4,0x358
// @delegated 0x354,0x355,0x356,0x357,0x334,0x336,0x338,0x33A,0x33C,0x2B6,0x2D2,0x2EE,0x30A
// @branches 62
// @indirect 0
void camera_slot_update_00716010(clCameraObject *o, void *tableArg)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(o);
    uint8_t *tableEntry = static_cast<uint8_t *>(tableArg) + 0x40; // [ebp-0x10]
    uint8_t anyActive = 1;                                 // [ebp+0xB]
    void *slotMatches[4] = { nullptr, nullptr, nullptr, nullptr }; // [ebp-0x20]
    float *accum = &o->field_358;                          // [ebp-8]
    uint8_t *slotBase = o->slot_350;                       // +0x350
    uint8_t *slotState = o->slotState_2A4;                 // +0x2A4
    uint8_t *searchBase = base + 0x120;                    // [ebp-0xC]

    // Main 4-slot loop (lift 0071604F..007160D4). The x87 stack keeps the
    // constants 1.0 and 0.0 alive across the loop.
    for (int i = 0; i < 4; ++i) {
        bool skip = false;
        if (slotBase[i] == 0)                             // +0x350 + i
            skip = false;                                // falls into the block
        else if (o->field_37D == 0)
            skip = true;
        if (!skip) {
            if (*tableEntry != 3) {
                *accum += 1.0f;                           // x87 fadd st(2), st(1) = 1.0
                anyActive = 0;
            }
            uint32_t *entry = reinterpret_cast<uint32_t *>(searchBase);
            uint32_t target = o->field_318;
            int index = 0;
            do {
                uint32_t value = *entry & 0x7FFFFFFFu;
                if (value == target)
                    break;
                ++index;
                entry += 2;
            } while (index < 12);
            if (index == 12)
                entry = nullptr;
            slotMatches[i] = entry;
            if (entry == nullptr) {
                if (o->field_344 == 3) {
                    *accum += 1.0f;
                } else {
                    anyActive = 0;
                    *accum = 0.0f;                        // x87 st(0) (0.0 constant)
                }
            } else {
                *accum = 1.0f;                            // x87 fst of the 1.0 constant
            }
        }
        tableEntry += 0x48;                               // [ebp-0x10]
        searchBase += 0x60;                               // [ebp-0xC]
        ++accum;                                          // [ebp-8]
    }

    // +0x380 countdown (lift 007160DA..007160F3).
    if (o->field_380 > 0) {
        --o->field_380;
        if (o->field_380 <= 0)
            o->field_37D = 0;
    }

    if (anyActive == 0) {
        // Early out when the +0x34C / +0x34B / +0x37C gates are all clear and
        // +0x37D is clear (lift 007160FA..0071612E).
        if (o->field_34C <= 0 && o->field_34B == 0 && o->field_37C == 0) {
            reinterpret_cast<uint8_t *>(&g_cameraUpdateFlags)[5] = 1; // 0x00EAD0AC
            goto afterFlagBlock;
        }
        if (o->field_37D != 0) {
            reinterpret_cast<uint8_t *>(&g_cameraUpdateFlags)[5] = 1;
            goto afterFlagBlock;
        }
    }

    // Decode the matching slots into +0x2A4 (lift 00716133..00716179).
    {
        uint32_t *dst = reinterpret_cast<uint32_t *>(slotState);
        for (int i = 0; i < 4; ++i) {
            void *record = slotMatches[i];
            if (record != nullptr) {
                uint8_t decoded[0x1C];                     // [ebp-0x3C]
                decode_packed_record_00721470(decoded, reinterpret_cast<const uint8_t *>(record)); // 0x00721470
                uint32_t *src = reinterpret_cast<uint32_t *>(decoded);
                for (int w = 0; w < 7; ++w)
                    dst[w] = src[w];                      // rep movsd 7 dwords
            }
            dst += 7;
        }
        ++o->field_318;
        reinterpret_cast<uint8_t *>(&g_cameraUpdateFlags)[5] = 0;
    }

    // +0x34A gate recomputed from the four slot flags and their +0x2A4 bytes
    // (lift 0071617D..007161D8).
    if (o->field_34A == 0) {
        uint8_t active = 1;
        if (slotBase[4] != 0 && slotState[0x12] == 0)     // +0x354, +0x2B6
            active = 0;
        if (slotBase[5] != 0 && slotState[0x2E] == 0)     // +0x355, +0x2D2
            active = 0;
        if (slotBase[6] != 0 && slotState[0x4A] == 0)     // +0x356, +0x2EE
            active = 0;
        if (slotBase[7] != 0 && slotState[0x66] == 0)     // +0x357, +0x30A
            active = 0;
        o->field_34A = active;
    }
    if (o->field_34A != 0) {
        ++o->field_378;
        if (o->field_378 > 0x168)                          // 360 frames
            o->field_34B = 1;
    }

    // +0x34C latch (lift 00716200..00716280).
    if (o->field_34C == 0) {
        uint8_t matched = 1;                              // [ebp-1]
        uint8_t *entry = base + 0x178;
        for (int i = 0; i < 4; ++i) {
            if (slotBase[i] == 0)
                continue;
            uint8_t decoded[0x1C];                         // [ebp-0x3C]
            decode_packed_record_00721470(decoded, entry); // 0x00721470
            entry += 0x60;
            if (decoded[0x14] == 0 && slotBase[i] == 0) {  // +0x350 + i
                matched = 0;
                continue;
            }
            if (o->field_324 == static_cast<uint32_t>(i))
                continue;                                  // i is never negative
            slotBase[i] = 1;                               // +0x350 + i
        }
        if (matched != 0)
            ++o->field_34C;
    } else {
        uint32_t previous = o->field_34C;
        o->field_34C = previous + 1;
        if (previous >= 0x1E)
            o->field_34B = 1;
    }

afterFlagBlock:
    if (anyActive == 0)
        return;

    // Current +0x32C/+0x32E/+0x370 selection (lift 0071628B..007162F0).
    uint32_t selected = o->field_328;
    uint16_t wordValue;
    uint8_t byteValue;
    if (o->field_324 == selected) {
        byteValue = o->field_332;
        wordValue = o->field_330;
        o->field_332 = 0;
    } else {
        uint32_t stride = selected + selected * 8;          // 9 dwords per row
        uint8_t *table = static_cast<uint8_t *>(tableArg);
        wordValue = *reinterpret_cast<uint16_t *>(table + stride * 8 + 0x44);
        byteValue = *reinterpret_cast<uint8_t *>(table + stride * 8 + 0x46);
    }
    if (o->field_32E == wordValue && byteValue == 0) {
        ++o->field_370;
        o->field_32C = 0xFFFFu;
    } else {
        o->field_32C = wordValue;
        o->field_370 = 0;
    }
    o->field_32E = wordValue;

    // The four per-slot gates +0x334 / +0x336 / +0x338 / +0x33A: each is
    // recomputed only while zero, by scanning the slot flags against a byte
    // of the +0x2A4 block at a fixed stride of 0x1C (lift 007162F0..00716423).
    struct GateScan { uint8_t *flag; uint8_t *state; };
    GateScan gates[] = {
        { base + 0x334, slotState + 0x13 }, // +0x2B7
        { base + 0x336, slotState + 0x15 }, // +0x2B9
        { base + 0x338, slotState + 0x16 }, // +0x2BA
        { base + 0x33A, slotState + 0x17 }, // +0x2BB
        { base + 0x33C, slotState + 0x18 }, // +0x2BC
    };
    // +0x334, +0x336, +0x338, +0x33C use the "clear on first match" form and
    // +0x33A uses the inverted form; the lift order is 334, 33C, 336, 338, 33A.
    uint8_t order[5] = { 0, 4, 1, 2, 3 };
    for (int g = 0; g < 5; ++g) {
        GateScan &scan = gates[order[g]];
        if (*scan.flag != 0)
            continue;
        uint8_t value = 1;
        for (int i = 0; i < 4; ++i) {
            if (slotBase[i] != 0 && scan.state[i * 0x1C] != 0) {
                value = 0;
                break;
            }
        }
        *scan.flag = value;
    }
}
}
