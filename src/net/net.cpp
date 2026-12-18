// net - continuation of the B17-net `net` group.
#include "mkdx/net/net.h"
#include <string.h>
#include "mkdx/net/socket.h"
namespace mkdx {
    namespace net {
// --- externals of this slice (VAs outside cont-network) --------------------
int32_t clNBGameNet__mutex_transaction(clNBGameNet *self);  // externals: 0x0071D760
int32_t network_subsystem_00467C30(void *controller, void *self,
                                   uint32_t value, int zero);  // externals: 0x00467C30
int log_printf_va(uint32_t message);                        // externals: 0x00830E90
void clHttpReq_EventInfo__array_dtor_0071E1C0(void *p);    // externals: 0x0071E1C0
void net_send_queue_grow_006F8340(uint32_t source, void *buffer,
                                  uint32_t used);  // externals: 0x006F8340
void thunk_memcpy_008C6E50(void *dst, const void *src,
                           uint32_t size);  // externals: 0x008C6E50
bool uses_network_0046C0F0();                             // externals: 0x0046C0F0
void *operator_new(uint32_t size);                        // externals: 0x00830CA0
void bad_alloc__vtable_init_00894AA7();                   // externals: 0x00894AA7
void DefaultValueAllocator__vtable_init_00892E40(void *self);  // externals: 0x00892E40
void clPlayData_Bookkeep__create(void *self, int arg);    // externals: 0x00893120
// @lift 00401660
// @branches 1
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 4`. Argument at [ebp+8]: object with a state byte at +0 and an inner
// object at +4. When the state byte is clear it returns 0. Otherwise it takes
// the inner object's vtable, calls slot 9 (vtable+0x24) with ECX = the vtable
// pointer and two stack arguments (inner object, local frame), and returns the
// dword at frame+0xC. The callee's stack cleanup is outside the lift; frame+0xC
// assumes the usual 8-byte stdcall cleanup. The SEH cookie is elided.
int32_t AuthStateGet(AuthStateView *auth)
{
    if (auth->state_00 == 0)
        return 0;
    void *inner = auth->field_04;
    void **vtable = *reinterpret_cast<void ***>(inner);
    uint32_t frame[0x34] = {};  // 0xD0-byte caller frame; filled by the callee
    using Fn = void (*)(void *inner, void *frame);
    Fn fn = reinterpret_cast<Fn>(vtable[9]);
    fn(inner, frame);
    return static_cast<int32_t>(frame[3]);
}
// @lift 00462830
// @branches 1
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Same shape as 0x00401660 but the object is g_pAmcus (0x00EC29FC) and the
// result is the frame's first dword compared with 8 (sete). A clear state
// byte yields state 0, which is not 8.
bool AmcusStateIs8()
{
    int32_t state = 0;
    AuthStateView *amcus = static_cast<AuthStateView *>(g_pAmcus);
    if (amcus->state_00 != 0) {
        void *inner = amcus->field_04;
        void **vtable = *reinterpret_cast<void ***>(inner);
        uint32_t frame[0x34] = {};  // 0xD0-byte caller frame; filled by the callee
        using Fn = void (*)(void *inner, void *frame);
        Fn fn = reinterpret_cast<Fn>(vtable[9]);
        fn(inner, frame);
        state = static_cast<int32_t>(frame[0]);
    }
    return state == 8;
}
// @lift 0046C020
// @branches 4
// @indirect 2
//
// `ret`. ECX = message object, EAX = available bytes, ESI = output buffer.
// An uninitialised message (type -1) or a total above 0xFFFF calls exit(1);
// the guest never returns from there, so the jump back to the exit call is a
// dead loop and is not reproduced. Otherwise: needs 3 bytes, writes the type
// byte, lets the message object's slot 2 (offset +8) write the payload after
// it, then stores the total (payload + 3) big-endian in bytes 1-2.
int32_t WriteFrameHeader(NetMessage *msg, int available, uint8_t *out)
{
    if (msg->field_04 == -1)
        g_exit(1);
    if (available < 3)
        return available - 3;
    out[0] = static_cast<uint8_t>(msg->field_04);
    int32_t room = available - 3;
    using PayloadFn = int32_t (*)(uint8_t *dst, int32_t size);
    PayloadFn write = *reinterpret_cast<PayloadFn *>(
        static_cast<uintptr_t>(msg->object_00) + 8);
    int32_t written = write(out + 3, room);
    if (written < 0)
        return written;
    int32_t total = written + 3;
    if (total > 0xFFFF)
        g_exit(1);
    out[1] = static_cast<uint8_t>(total >> 8);
    out[2] = static_cast<uint8_t>(total);
    return total;
}
// @lift 00715E00
// @this esi
// @class clNBGameNet
// @branches 1
// @indirect 0
// @extra 0x2A4 (memset destination reached through lea, not a rd/wr)
//
// `ret 4`, object in EAX (moved to ESI), argument at [ebp+8]. Clears the
// 0x70-byte option block, clears byte +5 of g_netOptionOwner, publishes the
// mutex transaction result in field_328, and when it changed since field_324
// reads byte +0x41 of record field_328 (0x48-byte stride) from the argument
// and keeps it in byte_349. Finally four XOR-derived words are published and
// the option counter is cleared.
void clNBGameNet::SyncOptionBlock(int tableIndexBase)
{
    memset(optionBlock_2A4, 0, 0x70);
    static_cast<uint8_t *>(g_netOptionOwner)[5] = 0;
    field_328 = static_cast<uint32_t>(clNBGameNet__mutex_transaction(this));
    if (field_324 != field_328) {
        const uint8_t *table = reinterpret_cast<const uint8_t *>(tableIndexBase);
        byte_349 = table[field_328 * 0x48 + 0x41];
    }
    uint32_t value = byte_349;
    g_netOptionKey2 = value ^ 0x1F123BB5u;
    g_netOptionKey0 = value ^ 0x075BCD15u;
    g_netOptionKey1 = value ^ 0x159A55E5u;
    g_netOptionKey3 = value ^ 0x05491333u;
    g_netOptionCounter = 0;
}
// @lift 0071DA30
// @this esi
// @class clNetworkSync
// @branches 1
// @indirect 2
//
// `ret`. When g_netSyncController (0x00EC2A0C) is null it logs the message at
// 0x9EE7A0 ("cannot communicate with the game server") and returns 0.
// Otherwise it takes mutex_11C, latches byte_A2 into the low byte of a dword,
// releases the mutex and passes that dword to 0x00467C30 together with the
// controller and this object; the callee's result is returned. Only the low
// byte of the passed dword is written by the guest (the upper bytes are stack
// residue); it is initialised to zero here so the read is defined.
int32_t clNetworkSync::SynchronizeFloat()
{
    if (g_netSyncController == nullptr) {
        log_printf_va(0x9EE7A0u);
        return 0;
    }
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_11C));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = 0;
    *reinterpret_cast<uint8_t *>(&value) = byte_A2;
    g_releaseMutex(mutex);
    return network_subsystem_00467C30(g_netSyncController, this, value, 0);
}
// @lift 0071FD70
// @this eax
// @class NetObjectOwner
// @branches 1
// @indirect 1
// @extra 0x0 (field 0 is reached as [eax] with no displacement)
//
// `ret`. Releases the owned object: destroys it (0x0071E1C0), decrements the
// live block counter and frees it through g_free. The field is not cleared.
void NetObjectOwner::ReleaseOwned()
{
    void *obj = owned;
    if (obj) {
        clHttpReq_EventInfo__array_dtor_0071E1C0(obj);
        --g_liveBlockCount;
        g_free(obj);
    }
}
// @lift 007BDCF0
// @branches 1
// @indirect 0
//
// `ret`. Returns the clSequenceManager selector (+0x3C), or -1 when the
// singleton is absent.
int32_t GetSequenceSelector()
{
    void *manager = g_sequenceManager;
    if (manager == nullptr)
        return -1;
    return *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(manager) + 0x3C);
}
// @lift 00892F00
// @branches 5
// @indirect 0
//
// `ret`. String views in EDX (a) and ECX (b): byte-wise equality; when a's
// data pointer is null the sizes are compared instead.
bool StringEqual(const StringRef *a, const StringRef *b)
{
    const char *p = a->data;
    if (p == nullptr)
        return a->size == b->size;
    const char *q = b->data;
    for (;;) {
        char c = *p;
        if (c != *q)
            return false;
        if (c == 0)
            return true;
        char d = p[1];
        if (d != q[1])
            return false;
        p += 2;
        q += 2;
        if (d != 0)
            continue;
        return true;
    }
}
// @lift 008947A0
// @branches 5
// @indirect 0
//
// `ret`. Strict less-than of the two string views (EDX a, ECX b): byte-wise
// signed comparison; on a common terminator, or when a's data is null, the
// sizes decide.
bool StringLess(const StringRef *a, const StringRef *b)
{
    const char *p = a->data;
    if (p == nullptr)
        return a->size < b->size;
    const char *q = b->data;
    for (;;) {
        char c = *p;
        if (c != *q)
            return static_cast<int8_t>(c) < static_cast<int8_t>(*q);
        if (c == 0)
            return false;
        char d = p[1];
        if (d != q[1])
            return static_cast<int8_t>(d) < static_cast<int8_t>(q[1]);
        p += 2;
        q += 2;
        if (d != 0)
            continue;
        return false;
    }
}
// @lift 00719E20
// @branches 3
// @indirect 2
//
// `ret 4`. The slot pointer is the stack argument ([ebp+8]); the replacement
// object arrives in EDI (register ABI). When *slot already equals it nothing
// happens. Otherwise the old object is destroyed: a non-negative socket
// descriptor is closed, the live block counter is decremented, the descriptor
// is set to -1 and the object is freed. Finally the slot receives the new
// object.
void ReplaceSocket(Socket **slot, Socket *newSocket)
{
    Socket *old = *slot;
    if (newSocket == old)
        return;
    if (old != nullptr) {
        if (old->handle >= 0)
            g_closesocket(old->handle);
        --g_liveBlockCount;
        old->handle = -1;
        g_free(old);
    }
    *slot = newSocket;
}
// @lift 006F8210
// @branches 4
// @indirect 2
//
// `ret 0xC` (three stack arguments) plus EDI as a register argument (frame
// size). owner = [ebp+8], index = [ebp+0xC], message = [ebp+0x10].
// Rejects index > 3. The slot object at owner+0x12174+index*4 must answer
// vtable slot 1 with true. The message's vtable slot 3 (offset +0xC) then
// returns the payload size for EDI; total = size + 3 must be below 0x2000.
// The frame is written at owner+0x12184 (0x0046C020: type byte + big-endian
// total + payload) and appended to the send queue of owner+4 with EDI bytes.
// The index >= 4 test after the write is unreachable (index was already
// bounded) and returns false in the guest; it is kept for shape.
bool NBGPWriteFrame(void *owner, int index, NetMessage *msg, int32_t size)
{
    if (index > 3)
        return false;
    uint8_t *base = static_cast<uint8_t *>(owner);
    uint32_t slot = *reinterpret_cast<uint32_t *>(base + 0x12174 + index * 4);
    void **slotVtable = *reinterpret_cast<void ***>(slot);
    using SlotFn = bool (*)(void *self);
    SlotFn ready = reinterpret_cast<SlotFn>(slotVtable[1]);
    if (!ready(reinterpret_cast<void *>(slot)))
        return false;
    void **msgVtable = *reinterpret_cast<void ***>(msg);
    using SizeFn = int32_t (*)(void *self, int32_t arg);
    SizeFn payloadSize = reinterpret_cast<SizeFn>(msgVtable[3]);
    int32_t total = payloadSize(msg, size) + 3;
    if (total >= 0x2000)
        return false;
    uint8_t *frame = base + 0x12184;
    WriteFrameHeader(msg, total, frame);
    if (index >= 4)
        return false;
    return AppendSendQueue(index, reinterpret_cast<NetSendObject *>(base + 4),
                           frame, total) >= 0;
}
// @lift 006F82A0
// @branches 2
// @indirect 2
//
// `ret 8`. EAX = slot index, [ebp+8] = send object (the port + 4),
// [ebp+0xC] = source bytes, EDI = size. Locks the mutex at +0xA10C, and when
// the block is active: flushes the ring through 0x006F8340 when the free room
// is smaller than the size (then used = 0 and resetValue = 0x168), copies the
// bytes in with memcpy and advances the used counter. The return value is the
// size when the block was active, 0 otherwise. The mutex is always released.
int32_t AppendSendQueue(int index, NetSendObject *object, const void *src,
                        int32_t size)
{
    NetSendBlock *block = &object->blocks[index];
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(object->mutex_A10C));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    int32_t appended = 0;
    if (block->active_00 != 0) {
        appended = size;
        uint32_t room = 0x2000u - block->used_2010;
        if (static_cast<int32_t>(room) < size) {
            net_send_queue_grow_006F8340(block->flushSource_08, block->buffer_10,
                                         block->used_2010);
            block->used_2010 = 0;
            block->resetValue_0C = 0x168;
        }
        thunk_memcpy_008C6E50(block->buffer_10 + block->used_2010, src,
                              static_cast<uint32_t>(size));
        block->used_2010 += static_cast<uint32_t>(size);
    }
    g_releaseMutex(mutex);
    return appended;
}
// @lift 00894650
// @branches 8
// @indirect 0
//
// `ret`. EAX = map object, EDI = search key (register ABI). Standard MSVC
// map lower_bound: start at the root (head+4); per node compare the node key
// with the search key (byte-wise, sizes when the node key data is null); go
// right when the node key is smaller, otherwise remember the node and go
// left; stop at the nil node. Returns the last remembered node (EAX is not
// updated on the right branch). The byte compare is inlined, so it is not a
// call edge.
StlTreeNode *StlMapLowerBound(StlMapObject *map, const StringRef *key)
{
    StlTreeNode *node = map->head_04->parent_04;
    if (node->isNil_29 != 0)
        return map->head_04;
    StlTreeNode *result = nullptr;
    for (;;) {
        const char *p = node->keyData_10;
        bool nodeLess;
        if (p == nullptr) {
            nodeLess = node->keySize_14 < key->size;
        } else {
            const char *q = key->data;
            for (;;) {
                char c = *p;
                if (c != *q) {
                    nodeLess = static_cast<int8_t>(c) < static_cast<int8_t>(*q);
                    break;
                }
                if (c == 0) {
                    nodeLess = false;
                    break;
                }
                char d = p[1];
                if (d != q[1]) {
                    nodeLess = static_cast<int8_t>(d) < static_cast<int8_t>(q[1]);
                    break;
                }
                p += 2;
                q += 2;
                if (d == 0) {
                    nodeLess = false;
                    break;
                }
            }
        }
        if (nodeLess) {
            node = node->right_08;
        } else {
            result = node;
            node = node->left_00;
        }
        if (node->isNil_29 != 0)
            break;
    }
    return result;
}
// @lift 00719C80
// @this ecx
// @class Socket
// @branches 6
// @indirect 2
// @extra 0x0 (handle is reached as [edi] after edi = ecx, no displacement)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 8`. ECX = socket wrapper, [ebp+8] = address record, [ebp+0xC] = buffer.
// A closed socket (handle < 0) or an inactive network subsystem (0x0046C0F0
// returns false) yields 0. Otherwise recvfrom(handle, buffer, 0x2003, 0,
// &from, &fromLen) with a 0x10-byte from buffer; a negative result returns 0
// when errno is 0xB (EAGAIN-like) but still falls through otherwise. A
// fromLen different from 0x10 returns -1. When the address record's first
// dword is negative the 16 address bytes are copied to +4..+0x10 and the first
// dword is set to -1. Returns the recvfrom result.
int32_t RecvFrom(Socket *socket, int32_t *outAddr, void *buffer)
{
    int32_t handle = socket->handle;
    if (handle < 0)
        return 0;
    if (!uses_network_0046C0F0())
        return 0;
    uint8_t from[0x10] = {};
    int32_t fromLen = 0x10;
    int32_t received = g_recvfrom(handle, buffer, 0x2003u, 0, from, &fromLen);
    if (received < 0) {
        if (*g_errno() == 0xB)
            return 0;
    }
    if (fromLen != 0x10)
        return -1;
    if (outAddr[0] < 0) {
        const int32_t *words = reinterpret_cast<const int32_t *>(from);
        outAddr[1] = words[0];
        outAddr[2] = words[1];
        outAddr[3] = words[2];
        outAddr[4] = words[3];
        outAddr[0] = -1;
    }
    return received;
}
// @lift 00719D80
// @branches 5
// @indirect 5
//
// `ret 0xC`. owner = [ebp+8], new socket = [ebp+0xC], index = [ebp+0x10].
// The slot lives at owner + index*0x2018 + 0x9C; an already-active slot
// (byte 0 != 0) returns immediately. Otherwise the slot is marked active,
// its +0x2014 dword becomes 0x1680 and its +4 socket pointer is replaced with
// the same destroy-old/free logic as 0x00719E20 (inlined here). Then
// bind(handle, socket+4, 0x10); on a non-zero result _errno() is called and
// discarded. Finally the port object at [owner] gets vtable slot 2 with the
// index (this = that object).
void InitSocketSlot(uint8_t *owner, Socket *socket, int index)
{
    uint8_t *slot = owner + index * 0x2018 + 0x9C;
    if (slot[0] != 0)
        return;
    slot[0] = 1;
    *reinterpret_cast<uint32_t *>(slot + 0x2014) = 0x1680;
    Socket *old = *reinterpret_cast<Socket **>(slot + 4);
    if (socket != old) {
        if (old != nullptr) {
            if (old->handle >= 0)
                g_closesocket(old->handle);
            --g_liveBlockCount;
            old->handle = -1;
            g_free(old);
        }
        *reinterpret_cast<Socket **>(slot + 4) = socket;
    }
    int bound = g_bind(socket->handle, reinterpret_cast<uint8_t *>(socket) + 4, 0x10);
    if (bound != 0)
        g_errno();
    void *port = *reinterpret_cast<void **>(owner);
    void **vtable = *reinterpret_cast<void ***>(port);
    using Fn = void (*)(void *self, int index);
    reinterpret_cast<Fn>(vtable[2])(port, index);
}
// @lift 008949F0
// @branches 1
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 4`. ECX = source record, [ebp+8] = first construction argument.
// Allocates 0x30 bytes; on failure it tail-calls the bad_alloc vtable init
// (0x00894AA7) and returns nothing. Otherwise the three head dwords receive
// source+4, the word at +0x28 is zeroed and the member at +0x10 is built by
// 0x00892E40 (with arg0) and 0x00893120 (this = member+8, arg = arg0+8).
// The SEH state machine around the two constructions is compiler scaffolding
// and is not reproduced.
void *NewBookkeepRecord(void *arg0, const void *source)
{
    uint8_t *obj = static_cast<uint8_t *>(operator_new(0x30));
    if (obj == nullptr) {
        bad_alloc__vtable_init_00894AA7();
        return nullptr;
    }
    uint32_t src = *reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(source) + 4);
    *reinterpret_cast<uint32_t *>(obj + 0) = src;
    *reinterpret_cast<uint32_t *>(obj + 4) = src;
    *reinterpret_cast<uint32_t *>(obj + 8) = src;
    *reinterpret_cast<uint16_t *>(obj + 0x28) = 0;
    uint8_t *sub = obj + 0x10;
    DefaultValueAllocator__vtable_init_00892E40(arg0);
    clPlayData_Bookkeep__create(sub + 8, static_cast<int>(reinterpret_cast<uintptr_t>(arg0) + 8));
    return obj;
}
// @lift 00868D60
// @this esi
// @class NetworkLogWriter
// @branches 2
// @indirect 5
// @extra 0x0 (vtable is stored as [esi], no explicit displacement)
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC`. Takes mutex_08 (WaitForSingleObject -1); when byte_0C is clear it
// calls vtable slot 1 with this and sets byte_0C when that returns true. Then
// vtable slot 4 is called with this and the three stack arguments (a1, a2, a3),
// the mutex is released and the slot's boolean result is returned.
bool NetworkLogWriter::Write(uint32_t a1, uint32_t a2, uint32_t a3)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_08));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    void **vt = reinterpret_cast<void **>(static_cast<uintptr_t>(vtable));
    if (byte_0C == 0) {
        using StartFn = bool (*)(void *self);
        StartFn start = reinterpret_cast<StartFn>(vt[1]);
        if (start(this))
            byte_0C = 1;
    }
    using WriteFn = bool (*)(void *self, uint32_t a1, uint32_t a2, uint32_t a3);
    WriteFn write = reinterpret_cast<WriteFn>(vt[4]);
    bool result = write(this, a1, a2, a3);
    g_releaseMutex(mutex);
    return result;
}
// @lift 00715E90
// @this esi
// @class clNBGameNet
// @branches 21
// @indirect 0
// @extra 0x2A4 (memset destination reached through lea, not a rd/wr)
//
// `ret 4`, object in EAX (moved to ESI), target record in [ebp+8], record
// table in EDI (register ABI). For the four slots the record at table+i*0x48
// is inspected only when byte_354[i] is set: a byte at +0x40 equal to the
// running flag takes the word at +0x42 as a candidate minimum; a smaller byte
// clears the flag (for slot 3 it skips the tail instead). The tail clamps the
// target word at +0x42 to 0x78 and to the candidate minimum, then either
// resets the option state (+0x344 = 2, +0x314 = 0, byte +0x320 = 1) when the
// word became 0 or decrements it. Finally the option block is cleared and the
// four option keys are republished from byte_349.
void clNBGameNet::PackOptionBlock(uint8_t *target, const void *recordTable)
{
    const uint8_t *records = static_cast<const uint8_t *>(recordTable);
    uint16_t *targetWord = reinterpret_cast<uint16_t *>(target + 0x42);
    const uint8_t active[4] = {byte_354, byte_355, byte_356, byte_357};
    uint8_t flag = 1;
    uint16_t maxValue = 0xFFFF;
    bool skipTail = false;
    for (int i = 0; i < 4; ++i) {
        if (active[i] == 0)
            continue;
        uint8_t value = records[i * 0x48 + 0x40];
        if (value == flag) {
            uint16_t word = *reinterpret_cast<const uint16_t *>(records + i * 0x48 + 0x42);
            if (word < maxValue)
                maxValue = word;
        } else if (value < flag) {
            if (i == 3) {
                skipTail = true;
                break;
            }
            flag = 0;
        }
    }
    if (!skipTail && flag != 0) {
        if (0x78u < maxValue)
            *targetWord = 0x78u;
        else if (maxValue < *targetWord)
            *targetWord = maxValue;
    }
    if (!skipTail) {
        uint16_t word = *targetWord;
        if (word == 0) {
            field_344 = 2;
            field_314 = 0;
            byte_320 = 1;
        } else {
            *targetWord = static_cast<uint16_t>(word - 1);
        }
    }
    memset(optionBlock_2A4, 0, 0x70);
    if (field_324 != field_328)
        byte_349 = records[field_328 * 0x48 + 0x41];
    uint32_t key = byte_349;
    g_netOptionKey2 = key ^ 0x1F123BB5u;
    g_netOptionKey0 = key ^ 0x075BCD15u;
    g_netOptionKey1 = key ^ 0x159A55E5u;
    g_netOptionKey3 = key ^ 0x05491333u;
    g_netOptionCounter = 0;
}
// @lift 00602190
// @this ecx
// @class AllNetCheckPage
// @branches 7
// @indirect 0
// @extra 0x7C (queue base reached through the scaled index, not [ecx+disp])
//
// `ret`. ECX = page object, EDX = argument (multiplied by 0x1A). The queue
// count at +0xA7C is incremented and one entry is filled (timeout 0x1F4,
// opcode 0x3A, param = arg*0x1A, sentinel -1); it is incremented again and a
// second entry gets timeout 0x276/0x2A8/0x28A depending on g_allNetRetryState
// (-2 then -1, else the first), the same param, opcode -1, sentinel -1 and a
// progress text chosen by ((0x88888889 * field_70) >> 32) >> 3 & 3:
// 0x9B57F8 (ideographic space), 0x9B5800 (one katakana middle dot), 0x9B5808
// (two), 0x9B5810 (three).
void AllNetCheckPage::EmitPage(int32_t arg)
{
    ++field_A7C;
    int32_t scaled = arg * 0x1A;
    AllNetEntry *first = &entries[field_A7C];
    first->timeout = 0x1F4;
    first->param = scaled;
    first->opcode = 0x3A;
    first->sentinel = -1;
    ++field_A7C;
    AllNetEntry *second = &entries[field_A7C];
    int32_t remaining = g_allNetRetryState - 2;
    if (remaining == 0) {
        second->timeout = 0x28A;
    } else {
        --remaining;
        second->timeout = remaining == 0 ? 0x2A8 : 0x276;
    }
    second->param = scaled;
    second->opcode = -1;
    second->sentinel = -1;
    uint32_t selector = ((static_cast<uint64_t>(0x88888889u) * field_70) >> 32) >> 3;
    switch (selector & 3) {
    case 0:
        second->text = reinterpret_cast<const wchar_t *>(0x009B57F8);
        break;
    case 1:
        second->text = reinterpret_cast<const wchar_t *>(0x009B5800);
        break;
    case 2:
        second->text = reinterpret_cast<const wchar_t *>(0x009B5808);
        break;
    default:
        second->text = reinterpret_cast<const wchar_t *>(0x009B5810);
        break;
    }
}
    }
}
