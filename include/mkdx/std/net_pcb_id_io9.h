#pragma once
// ---------------------------------------------------------------------------
// net_pcb_id_io9.h - 0x0071BE49, fragment of the network row 0x0071BB70
// (B04-std cont-io9, num_put group by the parent MAPPING; the body is network
// logic - PCB-ID / roll-counter bookkeeping of the cabinet network slots).
//
// The row is an interior entry (the catalog records 106/106 instructions
// already inside 0071BB70).  It is entered with edi = a slot counter 0..3 and
// ebp = the enclosing frame; it ends with the enclosing row's SEH-less
// epilogue (pop edi/esi/ebx, cookie check, mov esp,ebp, pop ebp, ret).
//
// Only the slots the lifted extent touches are modelled.  Roles are CONFIRMED
// only where the fragment's own instructions show them.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace netx {
// Partial view of the enclosing frame; offsets are relative to ebp-0x90
// (field comments give the [ebp-0xNN] slot they were read from).
struct NetFrameBE49 {
    uint8_t pad00[4];     // [ebp-0x90] (read only in the un-lifted dead region)
    uint32_t pcbIdOffset; // [ebp-0x8C] base added to the PCB-ID table entry
                          //            passed as the %d argument
    char pcbText[0x84];   // [ebp-0x88] sprintf destination; exact size not
                          //            established (bounded by the cookie slot)
    uint32_t cookie;      // [ebp-0x04] security cookie, xor ebp
};
// Object at [0x00EC29C8]: only byte +0x03 is read.
struct NetStateObjIo9 {
    uint8_t pad00[3]; // +0x00
    uint8_t byte3;    // +0x03
};
// Slot object at [0x00EC373C]+0x12174+4*i: the row calls vtable slot 1 and
// keeps the byte result.
struct NetSlotObjIo9 {
    void **vptr; // +0x00
};
// Object at [0x00AAAC64]: only byte +0x141 is read.
struct NetSlotOwnerIo9 {
    uint8_t pad00[0x141]; // +0x000
    uint8_t byte141;     // +0x141
};
// --- guest globals (addresses from the PE image) ---------------------------
extern "C" int (*g_sprintf)(char *, const char *, ...); // 0x009434CC IAT, MSVCR100!sprintf
extern const char g_pcbTimeoutFmt[];     // 0x009EE3AC "PCB-ID%d[1~4]..." (Shift-JIS)
extern uint32_t g_ownSlotIndex;          // 0x00A7AF18 own slot index (symbol-map note)
extern uint32_t g_networkSlotCount;      // 0x00A7AF24 slot/state table value (2 or 4)
extern void *g_slotOwnerObj;             // 0x00AAAC3C
extern void *g_netSlotObj;              // 0x00AAAC64 object with a byte at +0x141
extern uint8_t g_pcbIdState[4];          // 0x00EAEEE0 per-slot PCB-ID flags/bytes
extern int32_t g_rollCounter;           // 0x00EAEF34 roll counter, clamped to 10
extern void *g_netStateObj;             // 0x00EC29C8 object with a byte at +0x03
extern void *g_netManager;              // 0x00EC373C network manager, slots at +0x12174
// --- callees ----------------------------------------------------------------
// Names are the parent symbol map's, verbatim (placeholders included).
void num_put__helper_0071BE05(NetFrameBE49 &f, uint32_t slot); // 0x0071BE05
void mid_entry_of_0071BB70_0071BD1B(NetFrameBE49 &f, uint32_t slot); // 0x0071BD1B
void msg_192_168_112_254_0071C0D0();                       // 0x0071C0D0
uint32_t clNBGameNet__mutex_transaction();                 // 0x0071D760
uint32_t num_put__helper_00604AF0();                       // 0x00604AF0
uint32_t uses_crt_00720340();                              // 0x00720340
void error_queue_emit(uint32_t message);                   // 0x006095C0
void __security_check_cookie(uint32_t cookie);             // 0x008C68A1
// --- this continuation ------------------------------------------------------
// Fragment: `slot` is the caller's edi (0..3), `f` the caller's ebp frame.
void net__member_0071BE49(NetFrameBE49 &f, uint32_t slot);
    }
}
