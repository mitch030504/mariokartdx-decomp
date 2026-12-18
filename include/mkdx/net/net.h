#pragma once
// net - continuation of the B17-net `net` group: free network helpers plus
// the shared object views they walk. Every declaration carries its VA.
#include <stdint.h>
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class Socket;
// --- slice-local globals (not in net_globals.h) ----------------------------
extern void *g_sequenceManager;      // 0x00EAEE58 clSequenceManager singleton
extern void *g_pAmcus;               // 0x00EC29FC AMCUS COM wrapper (0x30 bytes)
extern void *g_netSyncController;    // 0x00EC2A0C guard object of the sync lock
extern void *g_netOptionOwner;       // 0x00EAD0AC object whose byte +5 is cleared
extern uint32_t g_netOptionKey0;     // 0x00A9F294 byte_349 ^ 0x075BCD15
extern uint32_t g_netOptionKey1;     // 0x00A9F298 byte_349 ^ 0x159A55E5
extern uint32_t g_netOptionKey2;     // 0x00A9F29C byte_349 ^ 0x1F123BB5
extern uint32_t g_netOptionKey3;     // 0x00A9F2A0 byte_349 ^ 0x05491333
extern uint32_t g_netOptionCounter;  // 0x00EAF480 zeroed by the packer
extern void (*g_exit)(int status);   // 0x00943448 MSVCR100!exit
extern int (*g_bind)(int s, const void *name, int namelen);  // 0x009436F4 WS2_32!bind
extern int (*g_recvfrom)(int s, void *buf, uint32_t len, int flags,
                         void *from, int *fromlen);  // 0x009436FC WS2_32!recvfrom
extern int *(*g_errno)();                        // 0x00943350 MSVCR100!_errno
extern int32_t g_allNetRetryState;               // 0x00EAEC58 All.Net retry/state counter
// --- shared object views ---------------------------------------------------
// (state byte at +0, object pointer at +4): the shape read by 0x00401660
// (argument) and 0x00462830 (the AMCUS wrapper). The owners differ; the
// layout is the only thing shared.
struct AuthStateView {
    uint8_t state_00;  // +0x0
    uint8_t pad_01[3];  // +0x1
    void *field_04;    // +0x4
};
// Message object written by 0x0046C020. `object_00` is an object whose
// vtable slot 2 (offset +8) writes the payload; `field_04` is the frame type
// byte and -1 marks an uninitialised message.
struct NetMessage {
    uint32_t object_00;  // +0x0
    int32_t field_04;    // +0x4
};
// Object handled by 0x0071DA30 (address in ESI). Only the touched fields are
// named; the owner type is not established.
class clNetworkSync {
public:
    uint8_t byte_A2;     // +0xA2 flag byte read under the lock
    uint32_t mutex_11C;  // +0x11C mutex handle

    // 0x0071DA30: publish byte_A2 through 0x00467C30 when the controller
    // object exists, 0 otherwise.
    int32_t SynchronizeFloat();
};
// Object handled by 0x00715E00 (address in EAX, moved to ESI). Only the
// touched fields are named; it is the NBGameNet object 0x0071D760 operates on.
class clNBGameNet {
public:
    uint8_t optionBlock_2A4[0x70];  // +0x2A4 cleared option block
    uint32_t field_314;             // +0x314
    uint8_t byte_320;              // +0x320
    uint32_t field_324;             // +0x324 previous option value
    uint32_t field_328;             // +0x328 current option value
    uint32_t field_344;             // +0x344
    uint8_t byte_349;              // +0x349 option byte from the record table
    uint8_t byte_354;              // +0x354 slot 0 option active
    uint8_t byte_355;              // +0x355 slot 1 option active
    uint8_t byte_356;              // +0x356 slot 2 option active
    uint8_t byte_357;              // +0x357 slot 3 option active

    // 0x00715E00: reset the option block and republish the option keys.
    void SyncOptionBlock(int tableIndexBase);

    // 0x00715E90: pack the four slot option records into `target`.
    void PackOptionBlock(uint8_t *target, const void *recordTable);
};
// Owner of one heap object released by 0x0071FD70 (address in EAX).
class NetObjectOwner {
public:
    void *owned;  // +0x0

    // 0x0071FD70: destroy and free `owned` (the field is not cleared).
    void ReleaseOwned();
};
// --- NBGP message port ------------------------------------------------------
// One 0x2014-byte send block. 0x006F82A0 receives the port object + 4, so the
// block base is port+0xA110 and these offsets are relative to it.
struct NetSendBlock {
    uint8_t active_00;         // +0x0   block in use
    uint8_t pad_01[7];         // +0x1
    uint32_t flushSource_08;   // +0x8   first argument of 0x006F8340
    uint32_t resetValue_0C;    // +0xC   set to 0x168 after a flush
    uint8_t buffer_10[0x2000]; // +0x10  ring buffer
    uint32_t used_2010;        // +0x2010 bytes buffered
};
// View of the send port as seen by 0x006F82A0 (the caller passes owner+4).
struct NetSendObject {
    uint32_t mutex_A10C;     // +0xA10C mutex handle
    NetSendBlock blocks[4]; // +0xA110 one block per message slot
};
// (data pointer, size) string view walked by 0x00892F00 / 0x008947A0. The
// guest passes the two views in EDX and ECX (register ABI), not on the stack.
struct StringRef {
    const char *data;  // +0x0
    int32_t size;      // +0x4
};
// --- std::map<string, T> node ----------------------------------------------
// MSVC red-black node: children at +0/+8, key string at +0x10 (data) and
// +0x14 (size), nil marker at +0x29. Only the fields the lookup touches.
struct StlTreeNode {
    StlTreeNode *left_00;    // +0x0
    StlTreeNode *parent_04;  // +0x4
    StlTreeNode *right_08;   // +0x8
    uint32_t pad_0C;         // +0xC
    const char *keyData_10;  // +0x10
    int32_t keySize_14;      // +0x14
    uint32_t pad_18[4];      // +0x18
    uint8_t isNil_29;        // +0x29
};
struct StlMapObject {
    uint32_t pad_00;         // +0x0
    StlTreeNode *head_04;    // +0x4  map header; its +4 is the root
};
// 0x00719E20: replace *slot with newSocket, destroying the old socket.
void ReplaceSocket(Socket **slot, Socket *newSocket);
// 0x006F8210: write a frame for slot `index` and append it to the send queue.
bool NBGPWriteFrame(void *owner, int index, NetMessage *msg, int32_t size);
// 0x006F82A0: append `size` bytes to send block `index`; returns the appended
// size (0 when the block is inactive).
int32_t AppendSendQueue(int index, NetSendObject *object, const void *src,
                        int32_t size);
// 0x00894650: std::map<string, T> lower_bound (root at head_04->parent_04).
StlTreeNode *StlMapLowerBound(StlMapObject *map, const StringRef *key);
// Object written by 0x00868D60: a mutex-guarded log/stream object.
class NetworkLogWriter {
public:
    // 0x00868D60: lock, lazily start, forward (a1, a2, a3) to vtable slot 4.
    bool Write(uint32_t a1, uint32_t a2, uint32_t a3);

    uint32_t vtable;   // +0x0
    uint32_t field_04; // +0x4
    uint32_t mutex_08; // +0x8  mutex handle
    uint8_t byte_0C;   // +0xC  set once the stream was started
};
// 0x00719C80: receive one datagram into `buffer`; returns the byte count, 0
// when the socket is closed/inactive, -1 on an address-length mismatch.
int32_t RecvFrom(Socket *socket, int32_t *outAddr, void *buffer);
// 0x00719D80: initialise one 0x2018-stride socket slot and notify the port.
void InitSocketSlot(uint8_t *owner, Socket *socket, int index);
// 0x008949F0: allocate and construct a 0x30-byte bookkeeping record.
void *NewBookkeepRecord(void *arg0, const void *source);
// One 0x14-byte command entry of the All.Net check page queue (+0x7C).
struct AllNetEntry {
    const wchar_t *text;  // +0x0
    int32_t opcode;       // +0x4
    int32_t timeout;      // +0x8
    int32_t param;        // +0xC
    int32_t sentinel;     // +0x10
};
// Object handled by 0x00602190 (ECX). Only the touched fields are named.
class AllNetCheckPage {
public:
    // 0x00602190: append two command entries and select the page text.
    void EmitPage(int32_t arg);

    uint32_t field_70;    // +0x70 value hashed into the page selector
    AllNetEntry entries[1];  // +0x7C queue, 0x14 stride
    uint32_t field_A7C;  // +0xA7C queue count
};
// 0x00401660: state dword of an auth object, 0 when its state byte is clear.
int32_t AuthStateGet(AuthStateView *auth);
// 0x00462830: true when the AMCUS wrapper reports virtual state 8.
bool AmcusStateIs8();
// 0x0046C020: write the frame type byte and the big-endian 16-bit total.
int32_t WriteFrameHeader(NetMessage *msg, int available, uint8_t *out);
// 0x007BDCF0: clSequenceManager selector, or -1 without a manager.
int32_t GetSequenceSelector();
// 0x00892F00: equality of two string views (byte-wise, then size).
bool StringEqual(const StringRef *a, const StringRef *b);
// 0x008947A0: strict less-than of two string views (byte-wise, then size).
bool StringLess(const StringRef *a, const StringRef *b);
    }
}
