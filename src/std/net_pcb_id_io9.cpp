// ---------------------------------------------------------------------------
// net_pcb_id_io9.cpp - 0x0071BE49, fragment of the 0x0071BB70 network row
// (B04-std cont-io9).
//
// The parent MAPPING puts this VA in the num_put group, but the body is
// network/cabinet logic: it keeps the per-slot PCB-ID strings and the roll
// counter of the network slots.  It is an interior entry of 0x0071BB70 (the
// catalog records all 106 instructions already inside that row), entered with
// edi = a slot counter 0..3 and ebp = the enclosing frame.
//
// The lifted extent [0x0071BE49,0x0071C065) is not one connected block: the
// disassembly also contains 0x0071BF6D-0x0071BFFB, which is only reachable
// from outside the extent, so the lift drops it and this reconstruction
// follows the lift.
//
// Jumps out of the extent are modelled as calls to the named entry followed
// by return, exactly as the lift does (DCALL + return).
// ---------------------------------------------------------------------------
#include "mkdx/std/net_pcb_id_io9.h"
namespace mkdx {
    namespace netx {
// ===========================================================================
// 0x0071BE49
// ===========================================================================
// @lift 0071BE49
// @this none (the row drives the caller's edi/ebp, no this-object)
// @class NetFrameBE49
// @branches 16
// @indirect 2
void net__member_0071BE49(NetFrameBE49 &f, uint32_t slot)
{
    // 0x0071BE49-0x0071BE72: a pending PCB-ID message for this slot is
    // printed and cleared.  The %d argument is the *address* of the table
    // entry, not an integer - kept literal.
    if (g_pcbIdState[slot] != 0) {              // 0x0071BE50 je
        g_sprintf(f.pcbText, g_pcbTimeoutFmt,
                  &g_pcbIdState[slot] + f.pcbIdOffset); // 0x0071BE6C
    }
    g_pcbIdState[slot] = 0;                     // 0x0071BE75
    ++slot;                                    // 0x0071BE7C
    if (static_cast<int32_t>(slot) < 4) {       // 0x0071BE80 jl 0x0071BE05
        num_put__helper_0071BE05(f, slot);      // the enclosing loop head
        return;
    }

    // 0x0071BE82-0x0071BED7: count the active network slot objects.
    uint32_t state = g_networkSlotCount;        // eax, 0x0071BE82
    NetStateObjIo9 *netState =
        static_cast<NetStateObjIo9 *>(g_netStateObj); // ecx, 0x0071BE87
    if (netState->byte3 == 0)                   // 0x0071BE91 je
        goto done;
    if (state != 2 && state != 4)               // 0x0071BE9A / 0x0071BE9F
        goto done;
    {
        void *manager = g_netManager;           // 0x0071BEA5
        if (manager == nullptr)                 // 0x0071BEAC je
            goto emitError;
        int active = 0;                        // ebx
        uint32_t remaining = 4;                // edi
        NetSlotObjIo9 **slots = reinterpret_cast<NetSlotObjIo9 **>(
            static_cast<char *>(manager) + 0x12174); // 0x0071BEB4
        do {
            NetSlotObjIo9 *obj = *slots;       // 0x0071BEC0
            typedef uint8_t (*SlotFn)(void *);
            SlotFn fn = reinterpret_cast<SlotFn>(obj->vptr[1]); // 0x0071BEC2-C4
            if (fn(obj) != 0)                  // 0x0071BEC7-C9
                ++active;                      // 0x0071BECD
            ++slots;                           // 0x0071BECE
        } while (--remaining != 0);            // 0x0071BED1-D2
        if (active > 1)                        // 0x0071BED7 jg
            goto done;
    }

    // 0x0071BEDD-0x0071BEF1: the roll counter must not be negative.
    if (g_netSlotObj == nullptr)                // 0x0071BEE5 je
        goto done;
    if (g_rollCounter < 0)                      // 0x0071BEF1 jl (signed)
        goto rollOverflow;
    if (uses_crt_00720340() == 0)               // 0x0071BEFE je
        goto done;
    if (static_cast<NetSlotOwnerIo9 *>(g_netSlotObj)->byte141 != 0)
        goto negativeRoll;                     // 0x0071BF16 je 0x0071C02E
    if (++g_rollCounter >= 10) {                // 0x0071BF21-2A jge
        g_rollCounter = 10;                    // 0x0071C004
        goto emitError;
    }
    msg_192_168_112_254_0071C0D0();             // 0x0071BF30
    if (g_rollCounter != 9)                     // 0x0071BF3C jne
        goto done;
    if (clNBGameNet__mutex_transaction() != g_ownSlotIndex) // 0x0071BF4E-55
        goto done;
    if (num_put__helper_00604AF0() != 0)        // 0x0071BF62 jne
        goto done;
    mid_entry_of_0071BB70_0071BD1B(f, slot);    // 0x0071BF68 jmp 0x71BD1B
    return;

emitError:
    // 0x0071C00E-18: report through the error queue.  The load of
    // [0x00AAAC3C]'s first word is dead (edi is restored by the epilogue).
    {
        void *owner = *static_cast<void **>(g_slotOwnerObj); // 0x0071C014
        (void)owner;
    }
    error_queue_emit(0x14);                    // 0x0071C018

done:
    // 0x0071C01D-2D: enclosing epilogue.  The guest xors the stored cookie
    // with ebp before the check; the frame bundle is anchored at ebp-0x90, so
    // only the stored word is available here.
    __security_check_cookie(f.cookie);         // 0x0071C025
    return;

negativeRoll:
    // 0x0071C02E-38: the counter is forced negative and reported.
    g_rollCounter = 0xFFFFFF4C;
    msg_192_168_112_254_0071C0D0();             // 0x0071C038
    return;

rollOverflow:
    // 0x0071C04E-51: saturate upward and leave.
    ++g_rollCounter;
    return;
}
    }
}
