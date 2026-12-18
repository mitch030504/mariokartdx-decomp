// chunk4d_network_a - 0071BB70, the network sync/update tick.
// The body is a state machine over several guest singletons; it is written
// with the guest's own control flow, and the pieces that repeat (the bit-set
// scan over a hash container) are factored into helpers.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
extern uint32_t import_00943188(); // IAT 0x00943188 (role not established)
// One element of the container walked by the bit-set loops: three pointer
// hops reach an object with a bit array at +0x48 and a capacity at +0x4C.
static void bitset_apply(HashContainer *container, bool set)
{
    for (uint32_t *it = container->begin_00; it != container->end_04; ++it) {
        uint32_t *p = (uint32_t *)*it;       // 0x737E50 mov eax, [ebx]
        uint32_t *q = (uint32_t *)*p;        // 0x737E52 mov ecx, [eax]
        BitsetOwner *owner = (BitsetOwner *)*q; // 0x737E54 mov edi, [ecx]
        // The lift zeroes edx:eax before the div, so both the quotient and the
        // remainder are 0 - the original always touches bit 0 of word 0.
        uint32_t index = 0u / owner->capacity_4C;      // 0x737E5A div
        uint32_t bit = 1u << (0u % owner->capacity_4C); // 0x737E6D shl
        if (set)
            owner->bits_48[index] |= bit;              // 0x737EA2 or
        else
            owner->bits_48[index] &= ~bit;             // 0x737E71 and
    }
}
// The scan-then-apply pair used twice: when any word of the array at +0x64 is
// non-zero the bits are set, otherwise they are cleared (the loop's first
// non-zero word jumps to the "or" path, an all-zero array falls through to the
// "and not" path).
void bitset_scan_and_apply(MapObj *obj, HashContainer *container)
{
    uint32_t count = obj->count_6C;
    uint32_t *array = obj->array_64;
    uint32_t i = 0;
    while (i < count && array[i] == 0) // 0x737E36
        ++i;
    bitset_apply(container, i < count); // non-zero found -> set, else clear
}
// ---------------------------------------------------------------------------
// @lift 0071BB70
// @branches 55
// @indirect 10
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_0071BB70: per-frame network sync/update. ECX is the map
// object on entry (kept in EBX); the two stack arguments are a float delta at
// ebp+8 and a byte gate at ebp+0xC (ret 8). The guest singletons are named in
// the header. The long tail walks the four sync slots, refreshing bit arrays
// and the four slot bytes at 0xEAEEE0.
void network__member_0071BB70(MapObject *self, float delta, uint8_t active)
{
    uint32_t state;
    char scratchString[0x88];                     // [ebp-0x88] sprintf buffer
    if (g_pauseFlag_EAEED5 != 0) {                 // 0x71BB8D
        if (g_authSession != 0)                    // 0x71BB95
            boot_subsystem_004646C0();             // 0x71BB9E
        if (g_EC2A14 != 0)                         // 0x71BBA3
            *(uint32_t *)(g_EC2A14 + 0x20) += 1;   // 0x71BBAC
    }
    if (g_EC2A18 != 0)                             // 0x71BBB4
        sharekmanager__0047ECD0(g_EC2A18);         // 0x71BBB9

    if (g_syncFlag_EAEED4 == 0)                    // 0x71BBBE
        goto netStateCommon;
    if ((int32_t)g_syncCounter_EAEEDC > 0) {       // 0x71BBD1
        --g_syncCounter_EAEEDC;                    // 0x71BBD5
        if ((int32_t)g_syncCounter_EAEEDC <= 0) {  // 0x71BBDC
            g_syncCounter_EAEEDC = 0;              // 0x71BBDE
            asset_netconfig_csv_0071B300();        // 0x71BBE4
        }
    }
    if (g_netSyncObject == 0)                      // 0x71BBEF
        goto done;
    if (g_syncRequest_EAEED8 != 0) {               // 0x71BBF5
        uint32_t child = g_netObject + 4;          // 0x71BC05
        g_syncRequest_EAEED8 = 0;                  // 0x71BC10
        *(uint8_t *)(child + 0x19) = 1;            // 0x71BC16
        *(uint32_t *)(child + 0x1C) = import_00943188(); // 0x71BC1A
        if (g_syncFlag_EAEED4 != 0 && g_netSyncObject != 0) // 0x71BC23
            clNBGPGNRequestRoom__vtable_init_00717C40(g_netSyncObject); // 0x71BC35
        alias_of_clNBGPGNRequestRoom__vtable_init_00717F80_0071D560(); // 0x71BC3A
    }

    {   // 0x71BC3F: cache the owning slot index
        uint32_t ecx = 0;
        if (g_EC29C8->byte_03 != 0) {     // 0x71BC46
            ecx = g_EC2A08;                       // 0x71BC4B
            uint32_t eax = *(uint32_t *)(ecx + 0x190); // 0x71BC51
            eax = *(uint32_t *)(eax + 0x34);       // 0x71BC57
            uint32_t edx = *(uint32_t *)(eax + 0x70); // 0x71BC5A
            ecx = *(uint32_t *)(eax + 0x6C);       // 0x71BC5D
            g_slotOwnerIndex = edx;                // 0x71BC60
        }
        if (!clNBGPGNAppInfo__vtable_init_0071B520(ecx, g_slotOwnerIndex)) // 0x71BC6F
            goto done;
    }

    if ((int32_t)g_timer_EAEF2C > 0) {              // 0x71BC85
        g_timer_EAEF2C -= 1;                       // 0x71BD58 (edi = 1)
        g_timer2_EAEF30 = 0;                       // 0x71BD5E
        goto netStatePost;
    }
    if (!num_put__helper_00604AF0())               // 0x71BC91
        goto noCoroutine;
    {   // 0x71BCA0: scan the four slots for a free one
        uint32_t index = 0;                        // 0x71BC9A
        uint32_t bitOffset = 0x18;                  // 0x71BC9C
        for (;;) {
            if (alias_of_clNBGPAttractSync__helper_00717B40_0071CFA0(g_slotOwnerIndex)) // 0x71BCA6
                break;
            if (index <= 3) {                      // 0x71BCB2
                uint32_t inner = *(uint32_t *)(g_netSyncObject + 4); // 0x71BCB4
                if ((*(uint8_t *)(inner + bitOffset + g_slotOwnerIndex) & 2) != 0) // 0x71BCC4
                    break;
            }
            if (get_field_0x4_007181C0(g_netSyncObject, g_slotOwnerIndex, index)) // 0x71BCD9
                break;
            bitOffset += 4;                        // 0x71BCE2
            if (++index < 10)                      // 0x71BCE9 (esi < 0x28)
                continue;
            g_timer2_EAEF30 = 0x12C;               // 0x71BCEB
            goto netStatePost;
        }
        Coroutine__member_00716D60(g_netSyncObject); // 0x71BCFD
        g_timer2_EAEF30 = 0;                      // 0x71BD5E
        goto netStatePost;
    }

noCoroutine:                                      // 0x71BD04
    if ((int32_t)g_timer2_EAEF30 > 0) {            // 0x71BD0A
        g_timer2_EAEF30 -= 0;                      // 0x71BD50 (edi = 0 here)
        goto netStatePost;
    }
    if (Coroutine__member_00716D60(g_netSyncObject)) // 0x71BD12
        goto netStatePost;
    network_destroy_0071DFA0();                    // 0x71BD1B
    clNetwork__create_00716B50(g_slotOwnerIndex, g_A7AF1C); // 0x71BD2D
    g_timer_EAEF2C = 0x258;                        // 0x71BD35
    return;

netStatePost:                                     // 0x71BD64
    if (g_EC2A3C != 0) {                           // 0x71BD64
        uint32_t owner = g_slotOwnerIndex;         // 0x71BD6C
        uint32_t value = clNBGameNet__mutex_transaction(); // 0x71BD72
        *(uint8_t *)(g_EC2A3C + 0x152F) = (value == owner); // 0x71BD82
    }

netStateCommon:                                   // 0x71BD88
    state = g_A7AF24;                             // 0x71BD88
    if (state != 2 && state != 0xC && state != 1 && state != 0xE) // 0x71BD8D..9C
        goto netState2;
    if (g_syncFlag_EAEED4 == 0)                    // 0x71BDA1
        goto netState2;
    if (g_netSyncObject == 0)                      // 0x71BDA9
        goto afterSlotLoop;
    {
        SyncObject *sync = (SyncObject *)g_netSyncObject; // 0x71BDB5
        SyncInner *inner = (SyncInner *)sync->child_04;   // 0x71BDBB
        WaitForSingleObject((void *)inner->mutex_10, 0xFFFFFFFFu); // 0x71BDC4
        uint32_t mutex = inner->mutex_10;          // 0x71BDCA
        int32_t slot = (int32_t)inner->field_28;   // 0x71BDCD
        ReleaseMutex((void *)mutex);              // 0x71BDD1
        if (slot >= 0)                            // 0x71BDDB
            alias_of_clNBGPGNRequestRoom__vtable_init_00717F80_0071D560(); // 0x71BDDD
        state = g_A7AF24;                         // 0x71BDE2
    }

netState2:                                        // 0x71BDE7
    if (g_netSyncObject == 0)                      // 0x71BDE7
        goto afterSlotLoop;
    {
        // The biased base is the lift's own arithmetic: 1 - 0xEAEEE0 added
        // back to 0xEAEEE0 + index yields index + 1.
        uint32_t biasedBase = 1 - 0xEAEEE0;        // 0x71BDFA
        for (uint32_t i = 0; i < 4; ++i) {         // 0x71BE05 loop
            SyncObject *sync = (SyncObject *)g_netSyncObject; // 0x71BE05
            SyncInner *inner = (SyncInner *)sync->child_04;   // 0x71BE0B
            WaitForSingleObject((void *)inner->mutex_10, 0xFFFFFFFFu); // 0x71BE14
            uint32_t mutex = inner->mutex_10;      // 0x71BE1A
            uint32_t slot = inner->field_28;       // 0x71BE1D
            ReleaseMutex((void *)mutex);           // 0x71BE27
            if (slot != 0xFFFFFFFFu) {             // 0x71BE34
                // 0x71BF6D: this slot is live
                uint32_t obj = sync->child_04;     // 0x71BF6D
                WaitForSingleObject((void *)*(uint32_t *)(obj + 0x10), 0xFFFFFFFFu); // 0x71BF76
                uint32_t slotArg = i + biasedBase + 0xEAEEE0; // 0x71BF82 (= i - 1)
                uint32_t found = 0xFFFFFFFFu;      // 0x71BFA2 or esi, -1
                if (slotArg <= 3) {                // 0x71BF8C
                    uint32_t n = 0;               // 0x71BF8E
                    uint32_t *p = (uint32_t *)(obj + i + 0x18); // 0x71BF90
                    do {
                        if ((*p & 1) != 0) { found = n; goto releaseSlotMutex; } // 0x71BF97 / 0x71C000
                        ++n; p += 1;               // 0x71BF99
                    } while (n < 4);              // 0x71BFA0
                }
releaseSlotMutex:                                 // 0x71BFA5
                ReleaseMutex((void *)*(uint32_t *)(obj + 0x10)); // 0x71BFA9
                if (found == slot)                // 0x71BFAF
                    goto slotMarked;
            } else {
                uint32_t obj = sync->child_04; // 0x71BE3A
                if (*(uint32_t *)(obj + 0x150) == i) // 0x71BE3D
                    goto slotMarked;
            }
            // 0x71BE49: clear the slot byte, with the sprintf trail
            if (g_slotBytes_EAEEE0[i] != 0) {      // 0x71BE49
                uint32_t slotArg = i + biasedBase + 0xEAEEE0; // 0x71BE58
                sprintf((char *)&scratchString, (const char *)0x9EE3AC, slotArg); // 0x71BE6C
            }
            g_slotBytes_EAEEE0[i] = 0;             // 0x71BE75
            continue;

slotMarked:                                       // 0x71BFC0
            if (g_slotBytes_EAEEE0[i] == 0) {      // 0x71BFC0
                uint32_t slotArg = i + biasedBase + 0xEAEEE0; // 0x71BFDA
                sprintf((char *)&scratchString, (const char *)0x9EE380, slotArg); // 0x71BFEB
            }
            g_slotTable_A7AEF8[i] = 0x5A0;         // 0x71BFC7
            g_slotBytes_EAEEE0[i] = 1;             // 0x71BFF4
        }
        state = g_A7AF24;                         // 0x71BE82
    }

afterSlotLoop:                                    // 0x71BE87
    if (g_EC29C8->byte_03 == 0)           // 0x71BE87
        goto done;
    if (state != 2 && state != 4)                  // 0x71BE97/9C
        goto done;
    if (g_netObject == 0)                         // 0x71BEAA
        goto emitError;
    {
        uint32_t count = 0;                       // 0x71BEB2
        uint32_t *table = (uint32_t *)(g_netObject + 0x12174); // 0x71BEB4
        for (int i = 0; i < 4; ++i) {              // 0x71BEBD edi = 4
            uint32_t *entry = (uint32_t *)*table;  // 0x71BEC0
            uint32_t *vtbl = (uint32_t *)*entry;   // 0x71BEC2
            uint32_t fn = *(uint32_t *)((uint8_t *)vtbl + 4); // 0x71BEC4
            if (((uint32_t (*)())fn)())           // 0x71BEC7 call eax
                ++count;                          // 0x71BECD
            ++table;                              // 0x71BECE
        }
        if ((int32_t)count > 1)                    // 0x71BED4
            goto done;
        if (g_AAAC64 == 0)                        // 0x71BEDD
            goto done;
        if ((int32_t)g_EAEF34 < 0)                 // 0x71BEF1 (edi = 0)
            goto bumpCounter;
        if (!uses_crt_00720340())                  // 0x71BEF7
            goto done;
        if (*(uint8_t *)(g_AAAC64 + 0x141) == 0) { // 0x71BF0A
            g_EAEF34 = 0xFFFFFF4C;                 // 0x71C02E (-180)
            msg_192_168_112_254_0071C0D0();        // 0x71C038
            return;
        }
        ++g_EAEF34;                               // 0x71BF22
        if ((int32_t)g_EAEF34 < 10) {              // 0x71BF2A
            msg_192_168_112_254_0071C0D0();        // 0x71BF30
            if (g_EAEF34 == 9) {                  // 0x71BF3C
                if (clNBGameNet__mutex_transaction() != g_slotOwnerIndex) // 0x71BF4E/53
                    goto done;
                if (num_put__helper_00604AF0())    // 0x71BF5B
                    goto done;
                goto restartNetwork;
            }
            goto done;
        }
        g_EAEF34 = 10;                            // 0x71C004
        goto emitError;
    }

bumpCounter:                                      // 0x71C04E
    ++g_EAEF34;                                   // 0x71C051
    goto done;

restartNetwork:                                   // 0x71BD1B
    network_destroy_0071DFA0();
    clNetwork__create_00716B50(g_slotOwnerIndex, g_A7AF1C);
    g_timer_EAEF2C = 0x258;
    return;

emitError:                                        // 0x71C00E
    {
        uint32_t owner = *(uint32_t *)g_AAAC3C;    // 0x71C00E
        (void)owner;
        error_queue_emit(0x14);                   // 0x71C018
    }

done:                                             // 0x71C01D
    __security_check_cookie(g_securityCookie);    // 0x71C025
    (void)self; (void)delta; (void)active;
}
    }
}
