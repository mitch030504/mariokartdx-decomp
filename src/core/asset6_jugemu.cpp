// asset6_jugemu.cpp - cont-asset6 jugemu texture/model setup (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept, and the comments name the guest labels of merged regions.
#include "mkdx/core/asset_cont6.h"
namespace mkdx {
void Sub836AD0(void *object);   // 0x00836AD0
// [cont-asset6: next function]
// 0x006F71A3 - jugemu model texture init (symbol map
// asset_jugemu_model_bin_006F71A3). Object in EDI, fallback callback in EBX,
// destination cursor in ESI and the loop count at [esp+8] on entry.
//
// First the allocation loop: 0x138 bytes from the CRT malloc slot
// ([0x00943374], g_malloc), falling back to the callback and the CRT
// out-of-memory helper pair ([0x009434CC], [0x00943658]) when malloc returns
// null; the loop bottom (the 006F71FA label) stores the block, advances the
// cursor and counts down. Then four texture entries are created from the
// descriptors 0x009ECC90 / 0x009ECCBC / 0x009ECCE4 / 0x009ECD14 into the
// object's +0x38/+0x3C/+0x40/+0x44 fields, the float fields +0x70..+0x7C are
// seeded, and - when the item table is usable - the two 3-entry arrays at
// +0x80/+0x84 are allocated and filled, each entry getting a vtable call.
// Finally one bit of the +0x5C bit array (indexed by the +0x60 count) is set.
// Returns AL = 1.
// @lift 006F71A3
// @this edi
// @class JugemuTextureOwner
// @branches 8
// @indirect 17
// @extra 0x70 0x74 0x78 0x7C (x87 float stores, invisible to the integer field check)
bool JugemuModelInit(JugemuTextureOwner *self, JugemuFallback fallback,
                     u32 *cursor, s32 count)
{
    // ---- 006F71A3: allocation loop; 006F71FA is its bottom -----------------
    u32 value;
    do {
        g_liveBlockCount++;                              // 0x00EAF02C
        value = (u32)(uintptr_t)g_malloc(0x138);          // [0x00943374]
        if (value == 0) {
            fallback(0, 0);                              // 006F71C1 (call ebx)
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x138,
                        (int)0x00A10178, g_liveBlockCount);   // [0x009434CC]
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                        0x51000);                       // [0x00943658]
            value = 0;                                  // 006F71F8
        } else {
            Sub68C940((void *)(uintptr_t)value);         // 006F7409 (object in EAX)
        }
        // 006F71FA: store, advance, count down.
        *cursor = value;                                // [esi]
        cursor++;
        count--;                                        // [esp+8]
    } while (count != 0);                               // 006F7203

    // ---- 006F7205: the four texture entries --------------------------------
    // The guest indexes a stack scratch area as [esp + k]; the exact slot
    // mapping shifts with every push and is not established.
    u32 frame[16] = {0};
    Sub68CD70((void *)(uintptr_t)self->field38, 0x009ECC90, &frame[0], 3, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field3C, 0x009ECCBC, &frame[2], 1, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field40, 0x009ECCE4, &frame[4], 1, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field44, 0x009ECD14, &frame[6], 1, 0x46, 1);

    // ---- 006F7269: float defaults ------------------------------------------
    self->field70 = 0.0f;
    self->field74 = 0.0f;
    self->field78 = *(float *)(uintptr_t)0x00993134;
    self->field7C = *(float *)(uintptr_t)0x00996E80;

    // ---- 006F7283: only when the item table is usable -----------------------
    if (g_itemTableIndexB >= 3 ||
        *(u32 *)(uintptr_t)0x00EB8F8C == 2) {            // g_itemTableIndexB 0x00EB8FA8

        // 006F7298: 3 x 8-byte table (0x18 bytes).
        g_liveBlockCount++;
        self->field88 = 3;                              // +0x88
        u32 table = (u32)(uintptr_t)g_malloc(0x18);      // [0x00943374]
        if (table == 0) {
            fallback(0, 0);                             // call ebx
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x18,
                        (int)0x00A10178, g_liveBlockCount);
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168, 0x51000);
        }
        self->field84 = table;                          // 006F72F3
        self->field80 = table;                          // 006F733D

        // 006F7345: fill the two parallel arrays.
        for (u32 i = 0; i < 3; i++) {
            u32 entry = frame[i * 2];                    // [esp + esi*8 + 0x24]
            g_liveBlockCount++;
            *(u32 *)(uintptr_t)(self->field84 + i * 8 + 4) = i;
            *(u32 *)(uintptr_t)(self->field84 + i * 8) = entry;
            u32 block = (u32)(uintptr_t)g_malloc(0x144); // [0x00943374]
            if (block == 0) {
                fallback(0, 0);                         // call ebx
                g_iat9434CC((void *)0x00EAB8A0, (void *)0x144,
                            (int)0x00A10178, g_liveBlockCount);
                g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168, 0x51000);
            } else {
                Sub836AD0((void *)(uintptr_t)block);     // 006F7413 (ecx = eax)
            }
            // 006F73B4: publish and run the entry's vtable slot 4.
            *(u32 *)(uintptr_t)(self->field80 + i * 4) = block;
            u32 holder = *(u32 *)(uintptr_t)(self->field80 + i * 4);
            void **vtable = *(void ***)(uintptr_t)holder;
            u32 argument = frame[i * 2 + 1];             // [esp + esi*8 + 0x28]
            ((void (*)(void *, u32))vtable[4])((void *)(uintptr_t)holder, argument);
        }
    }

    // ---- 006F73DE: set one bit of the +0x5C bit array -----------------------
    // The guest divides EDX:EAX = 0 by [edi+0x60]; the volatile keeps the
    // division (and its fault on a zero divisor) in the generated code.
    volatile u32 slots = self->field60;
    u32 quotient = 0u / slots;
    u32 remainder = 0u % slots;
    u32 bit = 1u << (remainder & 31);                   // shl edx, cl
    *(u32 *)(uintptr_t)(self->field5C + quotient * 4) |= bit;
    return true;                                       // al = 1
}
// 0x006F71FA - the shared loop label L_006F71FA of 006F71A3 (the symbol map
// lists it as a function because the region is entered from two places).
//
// It is not an independent function: after the store it either jumps back to
// the head (allocation) or falls through into the head's remaining setup. The
// whole region is reconstructed once in JugemuModelInit; this entry records
// the split with its measured shape.
// @lift 006F71FA
// @check manual
// @note shared code region reconstructed in JugemuModelInit (006F71A3)
// @branches 6
// @indirect 13
void JugemuModelTail()
{
    // The loop bottom is: *cursor = value; cursor++; --count;
    // if (count != 0) goto 006F71A3; see JugemuModelInit.
}
// 0x006F7100 - jugemu parts texture init (symbol map
// asset_jugemu_parts_col_dds_006F7100). Object in EDI, fallback callback in
// EBX. It first tests one bit of the +0x5C bit array (index from the +0x60
// count): when set, the parts are already built and it returns AL = 1. It then
// allocates four 0x138-byte blocks into +0x38..+0x44, creates the four texture
// entries from the descriptors 0x009ECC90 / 0x009ECCBC / 0x009ECCE4 /
// 0x009ECD14, seeds the float fields, fills the two 3-entry arrays at
// +0x80/+0x84 from a 12-value descriptor table, and sets the bit.
// @lift 006F7100
// @this edi
// @class JugemuTextureOwner
// @branches 9
// @indirect 17
// @extra 0x70 0x74 0x78 0x7C (x87 float stores, invisible to the integer field check)
bool JugemuPartsInit(JugemuTextureOwner *self, JugemuFallback fallback)
{
    // 006F7118: already-built bit test (the guest divides 0 by +0x60).
    volatile u32 slots = self->field60;
    u32 quotient = 0u / slots;
    u32 remainder = 0u % slots;
    u32 mask = 1u << (remainder & 31);
    if ((*(u32 *)(uintptr_t)(self->field5C + quotient * 4) & mask) != 0)
        return true;                     // 006F73F6 (al = 1)

    // 006F7132: the fallback callback is the CRT slot at [0x94365C].
    fallback = (JugemuFallback)(uintptr_t)g_iat94365C;

    // 006F7132: twelve descriptor values written to the stack slots the
    // later loop reads as [esp + esi*8 + 0x24] / +0x28 (exact slot mapping
    // not established).
    u32 descriptors[12] = {
        0x009ECA8C, 0x009ECAC0, 0x009ECAF8, 0x009ECB2C, 0x009ECB5C,
        0x009ECB8C, 0x009ECBB8, 0x009ECBD0, 0x009ECC00, 0x009ECC18,
        0x009ECC48, 0x009ECC60,
    };

    // 006F7198: four 0x138-byte blocks into +0x38..+0x44 (loop bottom at
    // 006F71FA).
    u32 *cursor = &self->field38;
    u32 remaining = 4;
    do {
        g_liveBlockCount++;                              // 0x00EAF02C
        void *block = g_malloc(0x138);                    // [0x00943374]
        if (block == nullptr) {
            fallback(0, 0);                              // call ebx
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x138,
                        (int)0x00A10178, g_liveBlockCount);   // [0x009434CC]
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                        0x51000);                       // [0x00943658]
            block = nullptr;
        } else {
            Sub68C940(block);                           // 006F7409 (object in EAX)
        }
        *cursor = (u32)(uintptr_t)block;
        cursor++;
        remaining--;
    } while (remaining != 0);

    // 006F7205: the four texture entries.
    u32 frame[16] = {0};
    Sub68CD70((void *)(uintptr_t)self->field38, 0x009ECC90, &frame[0], 3, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field3C, 0x009ECCBC, &frame[2], 1, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field40, 0x009ECCE4, &frame[4], 1, 0x46, 1);
    Sub68CD70((void *)(uintptr_t)self->field44, 0x009ECD14, &frame[6], 1, 0x46, 1);

    // 006F7269: float defaults.
    self->field70 = 0.0f;
    self->field74 = 0.0f;
    self->field78 = *(float *)(uintptr_t)0x00993134;
    self->field7C = *(float *)(uintptr_t)0x00996E80;

    // 006F7283: only when the item table is usable.
    if (g_itemTableIndexB >= 3 ||
        *(u32 *)(uintptr_t)0x00EB8F8C == 2) {            // g_itemTableIndexB 0x00EB8FA8

        // 006F7298: 3 x 8-byte table.
        g_liveBlockCount++;
        self->field88 = 3;
        u32 table = (u32)(uintptr_t)g_malloc(0x18);
        if (table == 0) {
            fallback(0, 0);
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x18,
                        (int)0x00A10178, g_liveBlockCount);
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168, 0x51000);
        }
        self->field84 = table;                          // 006F72F3
        self->field80 = table;                          // 006F733D

        // 006F7345: fill the two parallel arrays.
        for (u32 i = 0; i < 3; i++) {
            u32 entry = descriptors[i * 2];              // [esp + esi*8 + 0x24]
            g_liveBlockCount++;
            *(u32 *)(uintptr_t)(self->field84 + i * 8 + 4) = i;
            *(u32 *)(uintptr_t)(self->field84 + i * 8) = entry;
            u32 block = (u32)(uintptr_t)g_malloc(0x144);
            if (block == 0) {
                fallback(0, 0);
                g_iat9434CC((void *)0x00EAB8A0, (void *)0x144,
                            (int)0x00A10178, g_liveBlockCount);
                g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168, 0x51000);
            } else {
                Sub836AD0((void *)(uintptr_t)block);     // 006F7413 (ecx = eax)
            }
            // 006F73B4: publish and run the entry's vtable slot 4.
            *(u32 *)(uintptr_t)(self->field80 + i * 4) = block;
            u32 holder = *(u32 *)(uintptr_t)(self->field80 + i * 4);
            void **vtable = *(void ***)(uintptr_t)holder;
            u32 argument = descriptors[i * 2 + 1];       // [esp + esi*8 + 0x28]
            ((void (*)(void *, u32))vtable[4])((void *)(uintptr_t)holder, argument);
        }
    }

    // 006F73DE: set the bit (volatile keeps the division and its fault).
    volatile u32 slots2 = self->field60;
    u32 quotient2 = 0u / slots2;
    u32 remainder2 = 0u % slots2;
    *(u32 *)(uintptr_t)(self->field5C + quotient2 * 4) |= 1u << (remainder2 & 31);
    return true;
}
}
