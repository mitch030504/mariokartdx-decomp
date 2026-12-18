#pragma once
// network_cont2 - continuation of the B17-net `network` group: second slice.
// Every declaration carries its VA; field comments give the object offset.
#include <stdint.h>
#include "mkdx/net/network.h"
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// --- slice-local globals (not in net_globals.h) ----------------------------
extern uint8_t g_netBootState;        // 0x00EAEECF set to 1 by 0x0071BAB0
extern uint32_t g_netSyncStateWord;   // 0x00EAEEDC dword tested before netconfig load
extern void *g_netSyncHolder;         // 0x00EC2A04 holder of the sync owner pointer
extern void *(*g_copyBytes)(void *dst, const void *src, uint32_t count);  // 0x00943464 IAT slot used for the 16-byte block copy; import identity not established
extern void *g_netHandleOwner;  // 0x00EC2A34 object passed to 0x004B75D0 by 0x007909B0
extern void *g_netHandleTable;  // 0x00EAEE70 object whose +0x90 dword is passed to 0x004B75D0
extern void *g_netStateHolder;   // 0x00EC2A20 holder of the owner tested by 0x00468F60
extern uint32_t (*g_netImport_943704)(uint32_t arg);  // 0x00943704 IAT slot used by 0x00719210; import identity not established
extern uint32_t (*g_netImport_9436DC)(uint32_t value);  // 0x009436DC IAT slot used by 0x00719210; import identity not established
extern int32_t (*g_netImport_9436E0)(uint32_t a, uint32_t b, void *query,
                                    uint32_t d,
                                    void *out);  // 0x009436E0 IAT slot used by 0x0046C070
extern int32_t (*g_netImport_9436E4)(uint32_t handle,
                                    void *query);  // 0x009436E4 IAT slot used by 0x0046C070
extern int32_t (*g_netImport_9436EC)(uint32_t socket, int32_t level,
                                    int32_t option);  // 0x009436EC IAT slot used by 0x006F8390
extern int32_t (*g_netImport_9436F0)(uint32_t socket, void *buffer,
                                    uint32_t length, int32_t flags,
                                    void *address,
                                    uint32_t addressLength);  // 0x009436F0 IAT slot used by 0x006F8390
// --- object views -----------------------------------------------------------
// Inner object of g_netSyncObject (0x00EC3750), reached through its +4 field.
// 0x0071D9E0 locks mutex_10 and reads one per-connection flag byte at +0x3C.
class NetworkSyncInner {
public:
    uint32_t mutex_10;            // +0x10 mutex handle
    uint8_t pad_14[0x28];          // +0x14
    uint8_t connectionFlags_3C[];  // +0x3C per-connection flag bytes
};
// Object pointed at by *g_netSyncHolder; 0x0071BAB0 tests its byte_CDC.
class NetSyncOwner {
public:
    uint8_t pad_00[0xCDC];  // +0x0
    uint8_t byte_CDC;      // +0xCDC
};
// AMCUS wrapper (g_pAmcus, 0x00EC29FC): the state byte and inner object of
// AuthStateView plus the record pointer at +0x2C read by 0x00462A90.
struct AmcusView : AuthStateView {
public:
    void *field_2C;  // +0x2C
};
// --- functions -------------------------------------------------------------
// 0x0071D9E0: mutex-guarded per-connection flag byte, 0 when the sync object
// is inactive.
uint8_t GetConnectionFlag(uint32_t index);
// 0x0071BAB0: one-shot network boot step. Marks the boot state, starts the
// task base, loads netconfig when the sync state word is clear, and asks the
// boot-limit asset loader to run when the owner byte is set.
bool NetworkConfigInit();
// 0x00464760: release the 16 pointer slots of a 0x18-byte array starting at
// owner+0x1C (each slot calls vtable slot 0 with argument 1), clearing the
// dwords at slot+0 and slot+0x10, then clear owner+0xD88.
void NetSlotArray_Release(void *owner);
// 0x00462A90: when the AMCUS wrapper is up, call inner vtable slot 10 and log
// one message if it reports nonzero; then copy 12 bytes of the +0x2C record
// (+0x10) to dest+0x99A and return the record pointer.
void *AmuUpdaterCopyRecord(char *dest);
// 0x00462B50: same AMCUS guard and log, then copy 16 bytes of the +0x2C
// record (+0x30) to dest+0x9C6 and return the record pointer.
void *AmuUpdaterCopyRecord2(char *dest);
// Object of 0x007909B0 (EDI): a callback pointer at +0x64 and a state byte
// at +0xA2.
class NetSequenceObject {
public:
    uint8_t pad_00[0x64];  // +0x0
    void *callback_64;    // +0x64 object whose +0x14 function is called
    uint8_t pad_68[0x3A];  // +0x68
    uint8_t state_A2;     // +0xA2 set to 1 at the end
};
// 0x007909B0: update the sequence object. Calls 0x0078EC70(this, 1), then
// twice calls the callback at [this+0x64]+0x14 with (&this->+0x64, 0, key)
// for keys 0xFF7F6F76 and 0x752E7037, forwards the handle pair to 0x004B75D0
// when 0x00EC2A34 is set, and marks +0xA2 = 1.
void NetSequenceUpdate(NetSequenceObject *self);
// 0x005FD290: zero 20 records of 0x28 bytes at owner+0x50 and 20 more at
// owner+0x458 (eight dwords plus one byte each).
void ZeroNetworkArrays(void *owner);
// Object of 0x00483F50 (ESI): a state dword guarded by a mutex handle.
class NetMutexState {
public:
    uint32_t state_1C;  // +0x1C
    uint32_t mutex_C4;  // +0xC4
};
// 0x00483F50: true when the mutex-guarded state is 8 or 9, or when
// 0x00483E50 reports a nonzero byte.
bool NetStateIsReady(NetMutexState *self);
// Object of 0x00484080 (ESI): two mutexes and one buffer field.
class NetFlushState {
public:
    uint32_t field_98;  // +0x98
    uint32_t mutex_D4;  // +0xD4
    uint32_t mutex_FC;  // +0xFC
};
// 0x00484080: reset through 0x004840F0, clear +0x98 under +0xFC, lock and
// unlock +0xD4, then log the list node at +0x24 (or its head when the count
// at +0x14 is at least 8).
void NetFlushBuffers(NetFlushState *self);
// Object of 0x005EE810 (EAX, the stack argument): two stored pointers and two
// five-dword record blocks copied from caller-supplied sources.
class NetRecordOwner {
public:
    uint32_t field_28C;  // +0x28C
    uint32_t field_290;  // +0x290
    uint32_t field_294;  // +0x294
    uint32_t field_298;  // +0x298
    uint32_t field_29C;  // +0x29C
    uint32_t field_2A0;  // +0x2A0
    uint32_t field_2A4;  // +0x2A4
    uint32_t field_2A8;  // +0x2A8
    uint32_t field_2AC;  // +0x2AC
    uint32_t field_2B0;  // +0x2B0
    uint32_t field_2B4;  // +0x2B4
    uint32_t field_2B8;  // +0x2B8
};
// 0x005EE810: store the two register-supplied pointers at +0x28C/+0x290 and
// copy the two five-dword blocks when pointer and source are both nonzero.
// Register order in the guest: EDX, EDI = stored pointers; ECX, ESI = their
// sources. One stack argument (the owner).
void NetSetRecordBlocks(NetRecordOwner *owner, uint32_t *storedA,
                        uint32_t *storedB, uint32_t *sourceA,
                        uint32_t *sourceB);
// Socket holder initialised by 0x00719210 (EDI): a socket word pair at +4.
class NetSocketHolder2 {
public:
    uint32_t field_00;  // +0x0
    uint16_t family_04; // +0x4
    uint16_t port_06;   // +0x6
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
};
// 0x00719210: initialise the holder (-1 at +0, zeros, family 2, the +6 word
// from 0x00943704) and set +8 from ESI (or 0 when ESI is null) before calling
// 0x00719E60 with the stack argument. Returns the holder.
NetSocketHolder2 *InitSocketHolder2(NetSocketHolder2 *self, uint32_t arg,
                                    uint32_t esiValue, uint32_t ecxValue);
// Object of 0x0046C7D0 (EAX): two range pairs compared by the predicate.
class NetRangeOwner {
public:
    uint32_t field_2C;  // +0x2C
    uint32_t field_30;  // +0x30
    uint32_t field_5C;  // +0x5C
    uint32_t field_60;  // +0x60
};
// 0x0046C7D0: true when the +0x2C/+0x30 pair differs, or when any 0x10-byte
// entry of the +0x5C/+0x60 range has a nonzero (entry[1]-entry[0])/0x1C.
bool NetRangesDiffer(NetRangeOwner *self);
// Object of 0x00887F40 (ESI): a state machine object.
class NetUpdateState {
public:
    uint8_t state_00;     // +0x0
    uint8_t pad_01[0x3B];  // +0x1
    void *field_3C;      // +0x3C
    uint8_t pad_40[0x118]; // +0x40
    void *field_158;     // +0x158
    uint8_t pad_15C[0x3C]; // +0x15C
    uint32_t field_198;  // +0x198
    uint32_t field_19C;  // +0x19C
    uint8_t pad_1A0[0x18]; // +0x1A0
    void *field_1B8;     // +0x1B8
    void *field_1BC;     // +0x1BC
};
// 0x00887F40: drive one state-machine step: notify +0x1B8, select +0x198
// from state_00 and +0x19C, then call three chained virtual functions and
// mark +0x19C = 2.
void NetStateMachineUpdate(NetUpdateState *self);
// 0x00887EB0: same step as 0x00887F40 but the notification argument is
// field_158 and the final mark is +0x19C = 1.
void NetStateMachineUpdate2(NetUpdateState *self);
// 0x00887FD0: same step again, notifying +0x1BC with argObject+0x10C and
// with no final mark write.
void NetStateMachineUpdate3(NetUpdateState *self, void *argObject);
// Object of 0x005C6A50 (EAX): a render-list node initialised from a source
// object (ECX) and three stack arguments.
class NetRenderNode {
public:
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    float field_24;     // +0x24
};
// 0x005C6A50: initialise a render-list node and append it to the list at
// arg2+0x148 when that list has storage.
void InitRenderNode(NetRenderNode *self, void *source,
                    uint32_t arg1, uint32_t *arg2, void *arg3);
// 0x004697A0: erase the range [first+0x1C, end) of a 0x1C-stride container by
// shifting entries one slot down (0x00469800), destroy the last entry
// (0x0046B410), decrement the count at +4 and store `first` through `out`.
void NetEraseRange(void *container, void **out, uint8_t *first);
// 0x00462AF0: return the string at +0x9A6 when non-empty; otherwise log and
// return +0x4C when 0x00462E60 reports success, else log again and return
// +0x9A6.
char *GetAmcuStringOrAlt(void *self);
// 0x00468F60: poll the asset loader / state holder pair and run
// 0x0046C1E0 with an implicit ESI argument (the mode when 1 or 2, else 0).
void NetServicePoll();
// 0x00604980: format a value as exactly two decimal digits at out[0..1]
// with a terminator at out[2]; false (nothing written) when it has more
// than two digits.
bool FormatTwoDigitDecimal(uint32_t value, char *out);
// 0x0046C070: query a handle through 0x009436E0 and, when it reports a
// positive result, re-query through 0x009436E4; false otherwise.
bool NetQueryHandle(uint32_t handle);
// Object of 0x006F8340 (EDI): the send-queue head, a signed status dword.
class NetSendQueueHead {
public:
    int32_t status_00;  // +0x0
};
// 0x006F8340: grow/append the send queue. Returns 0 when the status is
// negative or the handle query fails; otherwise forwards to 0x006F8390 and
// returns its result, or 0 when it is negative and errno is 0xB.
int32_t NetSendQueueGrow(NetSendQueueHead *self, uint32_t stack08,
                         uint32_t stack0C);
// 0x006F8390: send from the queue. Same status/query guard, then a socket
// option call and a six-argument send call; a negative result with errno
// 0xB returns 0.
int32_t NetSendQueueSend(NetSendQueueHead *queue, void *bufferBase,
                         uint32_t length, uint32_t flags);
// 0x004751D0: store self+offset for 13 sub-object offsets into the supplied
// out-pointers (first in EDX, twelve on the stack); `ret 0x30`.
void NetSubobjectTable(void *self, uint32_t **outEdx, uint32_t **out08,
                       uint32_t **out100, uint32_t **out110,
                       uint32_t **out120, uint32_t **out130,
                       uint32_t **out158, uint32_t **out448,
                       uint32_t **out484, uint32_t **out494,
                       uint32_t **out574, uint32_t **out590,
                       uint32_t **out5C8, uint32_t **out5AC);
    }
}
