// network - continuation of the B17-net `network` group.
#include "mkdx/net/network.h"
#include <string.h>
#include "mkdx/net/clHttpAdministrator.h"  // VtableObject
#include "mkdx/net/socket.h"
namespace mkdx {
    namespace net {
int log_printf_va(uint32_t message, ...);          // externals: 0x00830E90
void sharek_client_exit();                          // externals: 0x00481113
// @lift 0048113A
// @branches 0
// @indirect 0
//
// `ret`. Logs the fixed message 0x9B2E28 (EAX = 3 is a register argument) and
// tail-jumps to 0x00481113, so its return value is the callee's.
void SharekClientStartupLog()
{
    log_printf_va(0x9B2E28u);
    sharek_client_exit();
}
// @lift 0047D570
// @branches 0
// @indirect 0
//
// `ret`. Logs 0x9B2BCC with the dword at object+4 as the single argument
// (EAX = 1).
void NetworkLogObject(const void *object)
{
    log_printf_va(0x9B2BCCu, *reinterpret_cast<const uint32_t *>(
                                 static_cast<const uint8_t *>(object) + 4));
}
// @lift 00410100
// @this eax
// @class NetFieldObject
// @branches 1
// @indirect 0
// @extra 0x0 (field 0 is read as [eax], no explicit displacement)
//
// `ret`. Returns this when field_14 is below 8 (unsigned), otherwise field_00.
uint32_t NetFieldObject::GetPointerOrSelf()
{
    if (field_14 < 8)
        return reinterpret_cast<uint32_t>(this);
    return field_00;
}
// @lift 00480730
// @branches 1
// @indirect 0
//
// `ret`. The argument (EAX) points to a pointer to the state object. A clear
// byte at +0x394 yields 2, otherwise the dword at +0x294 is returned.
uint32_t NetStateGet(NetStateObject **object)
{
    NetStateObject *state = *object;
    if (state->byte_394 == 0)
        return 2;
    return state->field_294;
}
// @lift 006A2130
// @this ecx
// @class NetStateCounter
// @branches 2
// @indirect 0
//
// `ret`. Leaves field_8C alone unless it is strictly between 1 and 5, in
// which case it becomes 5.
void NetStateCounter::ClampState()
{
    uint32_t value = field_8C;
    if (static_cast<int32_t>(value) >= 5)
        return;
    if (static_cast<int32_t>(value) <= 1)
        return;
    field_8C = 5;
}
// @lift 00484270
// @this esi
// @class NetMutexObject
// @branches 0
// @indirect 2
// @extra 0x24 (slice address is reached through lea)
//
// `ret`. Locks mutex_D4 (WaitForSingleObject -1), releases it and returns
// this+0x24. The two import calls are the only indirect sites.
void *NetMutexObject::LockedSlice()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_D4));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    g_releaseMutex(mutex);
    return reinterpret_cast<uint8_t *>(this) + 0x24;
}
// @lift 00717AD0
// @branches 1
// @indirect 0
//
// `ret`. EAX = index. Out of range (above 3) returns false in AL. Otherwise
// the sync owner's slot table entry at +0x12174+index*4 is taken as this and
// its vtable slot 1 is tail-called (jmp edx), so the slot's result is ours.
bool DispatchSyncSlot(int index)
{
    void *owner = g_netSyncOwner;
    if (index > 3)
        return false;
    void *slot = *reinterpret_cast<void **>(static_cast<uint8_t *>(owner) +
                                            0x12174 + index * 4);
    void **vtable = *reinterpret_cast<void ***>(slot);
    using Fn = bool (*)(void *self);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    return fn(slot);
}
// @lift 00802B60
// @branches 1
// @indirect 0
//
// `ret`. False without the AMCUS wrapper; otherwise true when the second
// AMCUS-related pointer (0x00EC2A10) is non-null.
bool AmcusInstancesReady()
{
    if (g_pAmcus == nullptr)
        return false;
    return g_amcusSecondary != nullptr;
}
// @lift 0071DFA0
// @branches 1
// @indirect 1
//
// `ret`. When g_netSyncObject exists, its vtable slot 0 is called with
// argument 1 (this = the object); the global is then cleared.
void DestroyNetworkSingleton()
{
    if (g_netSyncObject != nullptr)
        static_cast<VtableObject *>(g_netSyncObject)->Destroy(1);
    g_netSyncObject = nullptr;
}
// @lift 00719D50
// @branches 0
// @indirect 2
//
// `ret`. Formats the address dword at object+8 with inet_ntoa, copies it into
// the 0x20-byte buffer at 0x00EC512C with strncpy_s(dst, 0x20, src, 0x20) and
// returns that buffer.
char *FormatInetAddress(const void *object)
{
    uint32_t address = *reinterpret_cast<const uint32_t *>(
        static_cast<const uint8_t *>(object) + 8);
    char *text = g_inet_ntoa(address);
    g_strncpy_s(g_inetString, 0x20, text, 0x20);
    return g_inetString;
}
// @lift 00464670
// @branches 0
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret`. The body only sets up and checks the /GS cookie; there is no source
// work to reproduce.
void NetworkNoop()
{
}
// @lift 0046C1B0
// @this esi
// @class NetRequestObject
// @branches 1
// @indirect 1
// @extra 0x0 (field 0 is stored as [esi], no explicit displacement)
//
// `ret`. Clears field_00; when field_14 is non-null its vtable slot 0 is
// called with argument 1 and the field is cleared; field_10 is cleared.
void NetRequestObject::Reset()
{
    field_00 = 0;
    if (field_14 != nullptr) {
        static_cast<VtableObject *>(field_14)->Destroy(1);
        field_14 = nullptr;
    }
    field_10 = 0;
}
void crt_helper_0046AD90(void *p);  // externals: 0x0046AD90
uint32_t network_seen_in_caller_cluster_00469B00(uint32_t inEax, uint32_t onStack,
                                                uint32_t inEdi);  // externals: 0x00469B00
// @lift 00483650
// @this esi
// @class NetLockedView
// @branches 1
// @indirect 2
// @extra 0x0 (field 0 is stored as [esi], no explicit displacement)
//
// `ret`. Closes the WinHTTP handle in field_00 when present and clears it,
// installs the vtable constant 0x00A111E8 at +4 and closes the handle at +8.
void NetLockedView::ResetHandle()
{
    if (field_00 != 0) {
        g_winHttpCloseHandle(reinterpret_cast<void *>(static_cast<uintptr_t>(field_00)));
        field_00 = 0;
    }
    void *handle = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_08));
    field_04 = 0x00A111E8;
    g_closeHandle(handle);
}
// @lift 00483680
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
// @extra 0x0 (field 0 is read as [esi], no explicit displacement)
//
// `ret`. Locks +8 (WaitForSingleObject -1), reads +0, unlocks and returns it.
uint32_t NetLockedView::LockedGetField00()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_08));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = field_00;
    g_releaseMutex(mutex);
    return value;
}
// @lift 004841E0
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret`. Locks +0xC4, reads +0x1C, unlocks and returns it.
uint32_t NetLockedView::LockedGetField1C()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_C4));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = field_1C;
    g_releaseMutex(mutex);
    return value;
}
// @lift 00484240
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret`. Locks +0xFC, reads +0x98, unlocks and returns it.
uint32_t NetLockedView::LockedGetField98()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_FC));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = field_98;
    g_releaseMutex(mutex);
    return value;
}
// @lift 00485670
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret`. Locks +0xCC, reads +0x20, unlocks and returns it.
uint32_t NetLockedView::LockedGetField20()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_CC));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = field_20;
    g_releaseMutex(mutex);
    return value;
}
// @lift 00484210
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret 4`. Locks +0xFC, stores the argument at +0x98, unlocks.
void NetLockedView::LockedSetField98(uint32_t value)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_FC));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    field_98 = value;
    g_releaseMutex(mutex);
}
// @lift 00484330
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret 4`. Locks +0x114, stores the argument's low byte at +0xA1, unlocks.
void NetLockedView::LockedSetByteA1(uint8_t value)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_114));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    byte_A1 = value;
    g_releaseMutex(mutex);
}
// @lift 004856D0
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 2
//
// `ret 4`. Locks +0xF4, stores the argument at +0x94, unlocks.
void NetLockedView::LockedSetField94(uint32_t value)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_F4));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    field_94 = value;
    g_releaseMutex(mutex);
}
// @lift 0046A390
// @branches 1
// @indirect 0
//
// `ret`. First object in EAX, second in ECX. The first object's +0x14 kind
// dword selects whether the probe argument is the object itself or its +0
// pointer; the second object's +0x10 dword goes to EAX and the first object's
// +0x10 dword to EDI (register ABI, only one stack argument). True when
// 0x00469B00 returns 0.
bool ProbeObject(NetFieldObject *first, uint32_t *second)
{
    uint32_t probe = reinterpret_cast<uint32_t>(first);
    if (first->field_14 >= 8)
        probe = first->field_00;
    return network_seen_in_caller_cluster_00469B00(second[4], probe,
                                                   first->field_10) == 0;
}
// @lift 0046A670
// @this ecx
// @class NetInitTarget
// @branches 0
// @indirect 0
//
// `ret`. EAX = object to initialise plus 4: 0x0046AD90 is called with that
// pointer and `this` is returned.
void *NetInitTarget::Init(uint32_t arg)
{
    crt_helper_0046AD90(reinterpret_cast<void *>(static_cast<uintptr_t>(arg + 4)));
    return this;
}
void clHttpRequestBase__vtable_init_00483BF0(void *self);  // externals: 0x00483BF0
// @lift 0071F530
// @branches 3
// @indirect 0
//
// `ret`, service object in ECX. Returns false when the sync controller
// (0x00EC2A0C) exists, its byte +0xF3C is clear and the HTTP administrator's
// byte +9 is set. Otherwise returns the byte at [+0x58] of the object pointed
// to by service[0]. Only AL is defined.
uint8_t GetCardServiceFlag58(const void *service)
{
    if (g_netSyncController != nullptr) {
        const uint8_t *controller = static_cast<const uint8_t *>(g_netSyncController);
        if (controller[0xF3C] == 0) {
            const uint8_t *admin = reinterpret_cast<const uint8_t *>(g_httpAdministrator);
            if (admin[9] != 0)
                return 0;
        }
    }
    const uint8_t *object = *static_cast<const uint8_t *const *>(service);
    return object[0x58];
}
// @lift 0071F560
// @branches 3
// @indirect 0
//
// Same gate as 0x0071F530; reads byte +0x59 instead of +0x58.
uint8_t GetCardServiceFlag59(const void *service)
{
    if (g_netSyncController != nullptr) {
        const uint8_t *controller = static_cast<const uint8_t *>(g_netSyncController);
        if (controller[0xF3C] == 0) {
            const uint8_t *admin = reinterpret_cast<const uint8_t *>(g_httpAdministrator);
            if (admin[9] != 0)
                return 0;
        }
    }
    const uint8_t *object = *static_cast<const uint8_t *const *>(service);
    return object[0x59];
}
// @lift 00483B50
// @this ecx
// @class HttpRequestBase
// @branches 1
// @indirect 1
//
// `ret 4`. Runs the base teardown (0x00483BF0), then when bit 0 of the
// argument is set decrements the live block counter and frees this. Returns
// this.
HttpRequestBase *HttpRequestBase::Dtor(bool freeObject)
{
    clHttpRequestBase__vtable_init_00483BF0(this);
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 006FD9B0
// @branches 0
// @indirect 2
//
// `ret`. service ([eax]) -> +0xC -> +0x54 gives the mutex owner; its +0xC4
// mutex is taken, +0x1C is read, the mutex is released, and the read dword is
// compared with 6.
bool CardServiceStateIs6(const void *service)
{
    const uint8_t *outer = *static_cast<const uint8_t *const *>(service);
    void *inner = *reinterpret_cast<void *const *>(outer + 0xC);
    NetLockedView *view = *reinterpret_cast<NetLockedView **>(
        static_cast<uint8_t *>(inner) + 0x54);
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(view->mutex_C4));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t state = view->field_1C;
    g_releaseMutex(mutex);
    return state == 6;
}
// @lift 00718BB0
// @this ecx
// @class NetSocketHolder
// @branches 2
// @indirect 2
//
// `ret`. Releases field_04: closes a non-negative handle, decrements the live
// block counter, writes -1 into the handle and frees the wrapper. The field
// is not cleared.
void NetSocketHolder::ReleaseSocket4()
{
    Socket *socket = field_04;
    if (socket == nullptr)
        return;
    if (socket->handle >= 0)
        g_closesocket(socket->handle);
    --g_liveBlockCount;
    socket->handle = -1;
    g_free(socket);
}
// @lift 00718C10
// @this ecx
// @class NetSocketHolder
// @branches 2
// @indirect 2
//
// Same as 0x00718BB0 for field_08.
void NetSocketHolder::ReleaseSocket8()
{
    Socket *socket = field_08;
    if (socket == nullptr)
        return;
    if (socket->handle >= 0)
        g_closesocket(socket->handle);
    --g_liveBlockCount;
    socket->handle = -1;
    g_free(socket);
}
void msg_invalid_string_position_004047D0(void *self, const void *arg1,
                                           int arg2);  // externals: 0x004047D0
void asset_boot_limit_load(uint32_t ecxArg, uint32_t edxArg, uint32_t arg,
                           uint32_t a, uint32_t b);  // externals: 0x0071DDF0
void update_record_ctor(void *self);                  // externals: 0x00711040
void stl_string_runtime_00469C50(const uint16_t *text,
                                 int32_t length);  // externals: 0x00469C50
void _com_error__vtable_init_00481C50(void *self);     // externals: 0x00481C50
void _com_error__vtable_init_00481EA0(void *self);     // externals: 0x00481EA0
void _com_error__vtable_init_00482300(void *self, int zero);  // externals: 0x00482300
void _com_error__vtable_init_004817E0(uint32_t ecxArg,
                                      void *edxArg);  // externals: 0x004817E0
void _com_error__vtable_init_00482870(uint32_t ecxArg,
                                      void *edxArg);  // externals: 0x00482870
int32_t network__helper_00485B50(void *arg, int inEdi);  // externals: 0x00485B50
void clCSVObject__vtable_init_0047DF90(void *self, uint32_t arg);  // externals: 0x0047DF90
// @lift 0047A280
// @this esi
// @class StdString
// @branches 0
// @indirect 0
// @extra 0x0 (the SSO byte is stored as [esi], no explicit displacement)
//
// `ret 4`. standard-string constructor body: size 0, capacity 0xF, first byte
// 0, then 0x004047D0(this, source+0x58, -1). Returns this.
StdString *StdString::Init(const void *source)
{
    size_10 = 0;
    capacity_14 = 0xF;
    sso_00 = 0;
    msg_invalid_string_position_004047D0(
        this, static_cast<const uint8_t *>(source) + 0x58, -1);
    return this;
}
// @lift 0047D330
// @branches 2
// @indirect 0
//
// `ret`, ECX = argument forwarded to 0x0071DDF0. The loader object at
// 0x00EC2A18 (when set) is dword-dereferenced and its byte +0x394 is tested;
// the branch jumps to the block that follows either way, so the log always
// runs: 0x0071DDF0 with ECX/EDX = two string addresses and (arg, 0xCC, 0x13)
// on the stack, then log_printf_va(0x9B2B78).
void AssetLoaderLog(uint32_t arg)
{
    uint8_t *loader = static_cast<uint8_t *>(g_assetLoader);
    if (loader != nullptr) {
        const uint8_t *inner = *reinterpret_cast<const uint8_t *const *>(loader);
        if (inner[0x394] != 0) {
            // the guest jumps to the same block either way
        }
    }
    asset_boot_limit_load(0x9B2AFC, 0x9B0C88, arg, 0xCC, 0x13);
    log_printf_va(0x9B2B78u);
}
// @lift 00719EC0
// @this edi
// @class NetMemberBlock
// @branches 0
// @indirect 0
//
// `ret`. Initialises the four nested records at this, +0x2B0, +0x560 and
// +0x810 with 0x00711040, clears the five dwords at +0xAC0..+0xAD0 and the
// byte at +0xAD4, and returns this.
NetMemberBlock *NetMemberBlock::Init()
{
    update_record_ctor(this);
    update_record_ctor(reinterpret_cast<uint8_t *>(this) + 0x2B0);
    update_record_ctor(reinterpret_cast<uint8_t *>(this) + 0x560);
    update_record_ctor(reinterpret_cast<uint8_t *>(this) + 0x810);
    field_AC0 = 0;
    field_AC4 = 0;
    field_AC8 = 0;
    field_ACC = 0;
    field_AD0 = 0;
    byte_AD4 = 0;
    return this;
}
// @lift 00469610
// @branches 1
// @indirect 0
//
// `ret 4`. EDX = UTF-16 text. Scans 16-bit units until a terminator (starting
// the count pointer one unit in), computes the unit length and calls
// 0x00469C50(text, length).
void WStringAssignFromPtr(uint16_t *text)
{
    const uint16_t *p = text;
    const uint16_t *start = text + 1;
    uint16_t value;
    do {
        value = *p++;
    } while (value != 0);
    int32_t length = static_cast<int32_t>(
        (reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(start)) >> 1);
    stl_string_runtime_00469C50(text, length);
}
// @lift 00480750
// @this esi
// @class NetSubsystem
// @branches 1
// @indirect 0
// @extra 0x0 (field 0 is read as [esi], no explicit displacement)
//
// `ret`. Returns early when the object at field_00 has a clear byte +0x394.
// Otherwise runs five helpers on this: 0x00481C50, 0x00481EA0,
// 0x00482300(this, 0), 0x004817E0(ECX=0, EDX=this) and 0x00482870(ECX=0,
// EDX=this).
void NetSubsystem::ResetSubobjects()
{
    if (field_00->byte_394 == 0)
        return;
    _com_error__vtable_init_00481C50(this);
    _com_error__vtable_init_00481EA0(this);
    _com_error__vtable_init_00482300(this, 0);
    _com_error__vtable_init_004817E0(0, this);
    _com_error__vtable_init_00482870(0, this);
}
// @lift 00484290
// @this esi
// @class NetMutexObject
// @branches 0
// @indirect 2
// @extra 0x24 (slice address is reached through add, not a displacement)
//
// `ret`. Locks and releases mutex_D4, then calls 0x00485B50 with the address
// of field_24 (stack) and EDI = 2; true when the result is not -1.
bool ReinitProtectedSlice(NetMutexObject *object)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(object->mutex_D4));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    g_releaseMutex(mutex);
    int32_t result = network__helper_00485B50(&object->field_24, 2);
    return result != -1;
}
// @lift 0047E660
// @this esi
// @class NetStateReset
// @branches 0
// @indirect 0
// @extra 0x0 (field 0 is stored as [esi], no explicit displacement)
//
// `ret`. Clears the packed state fields at +0x394..+0x3C4 and the dword at
// +0, then calls 0x0047DF90(this, 0) and returns this.
NetStateReset *NetStateReset::Reset()
{
    field_39E = 0;
    field_3A2 = 0;
    field_3A6 = 0;
    word_3AA = 0;
    field_00 = 0;
    field_394 = 0;
    field_398 = 0;
    byte_39C = 0;
    field_3B4 = 0;
    field_3B8 = 0;
    field_3BC = 0;
    field_3C0 = 0;
    word_3C4 = 0;
    clCSVObject__vtable_init_0047DF90(this, 0);
    return this;
}
// @lift 005FE0E0
// @branches 1
// @indirect 0
//
// `ret`, owner in EAX. Stores the ECX value in owner->field_04's +0x7B0 and
// clamps that field to at most 0x05F5E0FF. EAX holds the inner pointer on
// return; no value is produced.
void ClampTimeout(NetTimeoutOwner *owner, uint32_t value)
{
    NetTimeoutBlock *block = static_cast<NetTimeoutBlock *>(
        reinterpret_cast<void *>(static_cast<uintptr_t>(owner->field_04)));
    block->field_7B0 = value;
    if (block->field_7B0 > 0x5F5E0FF)
        block->field_7B0 = 0x5F5E0FF;
}
// @lift 0071AF60
// @branches 5
// @indirect 0
//
// `ret`, service in ECX. Same gate as 0x0071F530: false when the sync
// controller exists, its +0xF3C byte is clear and the HTTP administrator's +9
// byte is set. Otherwise true only when the block at service[0] has a set
// +0xAD4 byte and +0xAD0 equal to 1.
uint32_t GetMemberFlag9(const void *service)
{
    if (g_netSyncController != nullptr) {
        const uint8_t *controller = static_cast<const uint8_t *>(g_netSyncController);
        if (controller[0xF3C] == 0) {
            const uint8_t *admin = reinterpret_cast<const uint8_t *>(g_httpAdministrator);
            if (admin[9] != 0)
                return 0;
        }
    }
    NetMemberBlock *block = *static_cast<NetMemberBlock *const *>(service);
    if (block->byte_AD4 != 0 && block->field_AD0 == 1)
        return 1;
    return 0;
}
// @lift 0071D910
// @branches 3
// @indirect 0
//
// `ret`. Only when the sync flag and the sync object exist: the object's +4
// pointer leads to a four-entry table at +0xF4; each entry is zeroed as five
// dwords (0x0..0x10).
void ClearNetworkStats()
{
    if (g_netSyncFlag == 0)
        return;
    if (g_netSyncObject == nullptr)
        return;
    uint8_t *net = static_cast<uint8_t *>(g_netSyncObject);
    uint8_t *inner = *reinterpret_cast<uint8_t **>(net + 4);
    uint32_t *slots = reinterpret_cast<uint32_t *>(inner + 0xF4);
    for (int i = 0; i < 4; ++i) {
        uint32_t *record = reinterpret_cast<uint32_t *>(static_cast<uintptr_t>(slots[i]));
        record[0] = 0;
        record[1] = 0;
        record[2] = 0;
        record[3] = 0;
        record[4] = 0;
    }
}
// @lift 00484C10
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 4
//
// `ret`. Two lock/unlock sections on mutex_104 around an increment of
// field_9C (the value is read in the first section and stored in the second).
void NetLockedView::IncrementField9C()
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_104));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint32_t value = field_9C;
    g_releaseMutex(mutex);
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    field_9C = value + 1;
    g_releaseMutex(mutex);
}
// @lift 0047E980
// @this esi
// @class NetSubsystem
// @branches 2
// @indirect 0
// @extra 0x0 (field 0 is read as [esi], no explicit displacement)
//
// `ret`. Returns while the byte +0x394 of field_00 is clear; otherwise runs
// 0x0047DF90(this, 1), re-checks the same byte, then the five helpers (see
// 0x00480750).
void NetSubsystem::ResetIfActive()
{
    if (field_00->byte_394 == 0)
        return;
    clCSVObject__vtable_init_0047DF90(this, 1);
    if (field_00->byte_394 == 0)
        return;
    _com_error__vtable_init_00481C50(this);
    _com_error__vtable_init_00481EA0(this);
    _com_error__vtable_init_00482300(this, 0);
    _com_error__vtable_init_004817E0(0, this);
    _com_error__vtable_init_00482870(0, this);
}
int32_t msg_httprequestbase_oncallback_00484DA0(void *object, uint32_t a,
                                                uint32_t b,
                                                uint32_t c);  // externals: 0x00484DA0
// @lift 00484C60
// @this esi
// @class NetLockedView
// @branches 0
// @indirect 3
// @extra 0x148 (buffer address is reached through lea)
//
// `ret 4`. Locks mutex_134, zeroes the 0x1000-byte buffer at +0x148, copies
// the argument into it with memcpy_s(dst, 0x1000, src, 0x1000), unlocks.
void NetLockedView::ResetBuffer(uint32_t arg)
{
    void *mutex = reinterpret_cast<void *>(static_cast<uintptr_t>(mutex_134));
    g_waitForSingleObject(mutex, 0xFFFFFFFFu);
    uint8_t *buffer = reinterpret_cast<uint8_t *>(this) + 0x148;
    memset(buffer, 0, 0x1000);
    g_memcpy_s(buffer, 0x1000, reinterpret_cast<const void *>(static_cast<uintptr_t>(arg)),
               0x1000);
    g_releaseMutex(mutex);
}
// @lift 00484D60
// @branches 2
// @indirect 1
//
// `ret 0x14` (five stack arguments; only +0xC, +0x10, +0x14 and +0x18 are
// read). When the object is null nothing happens. Otherwise 0x00484DA0 is
// called with the object and the three following arguments; if it returns 1
// the object's vtable slot 1 is called with argument 1.
void NetworkDispatch(void *object, uint32_t a, uint32_t b, uint32_t c)
{
    if (object == nullptr)
        return;
    if (msg_httprequestbase_oncallback_00484DA0(object, a, b, c) != 1)
        return;
    void **vtable = *reinterpret_cast<void ***>(object);
    using Fn = void (*)(void *self, int one);
    reinterpret_cast<Fn>(vtable[1])(object, 1);
}
// @lift 00720310
// @branches 2
// @indirect 1
//
// `ret 4`. EDX = source string, [ebp+8] = destination. When the source is
// non-null its length is measured (scan to the terminator, pointer started one
// byte in) and strncpy(dest+0x40, src, length) is called.
void CopyStringToOffset(char *dest, const char *src)
{
    if (src == nullptr)
        return;
    const char *p = src;
    const char *start = src + 1;
    char ch;
    do {
        ch = *p++;
    } while (ch != 0);
    uint32_t length = static_cast<uint32_t>(p - start);
    g_strncpy(dest + 0x40, src, length);
}
// @lift 0060ACF0
// @branches 4
// @indirect 0
//
// `ret`. EAX = index, EDX = record table. Both clamps are signed. The kind is
// the low byte of the dword at kinds_188[index-1] and selects a 0x24-byte
// record from base_178.
uint8_t *GetRecord(uint32_t index, const RecordTable *table)
{
    if (static_cast<int32_t>(index) < 1)
        index = 1;
    else if (static_cast<int32_t>(index) > static_cast<int32_t>(table->count_18C))
        index = table->count_18C;
    uint32_t kind = table->kinds_188[index - 1] & 0xFF;
    if (static_cast<int32_t>(kind) < 1)
        kind = 1;
    else if (static_cast<int32_t>(kind) > static_cast<int32_t>(table->count_17C))
        kind = table->count_17C;
    return static_cast<uint8_t *>(table->base_178) + (kind - 1) * 0x24;
}
// @lift 004806C0
// @this esi
// @class NetSubsystem
// @branches 2
// @indirect 0
// @extra 0x0 (field 0 is read as [esi], no explicit displacement)
//
// `ret`. Returns when the state object's byte +0x394 is clear. Otherwise
// logs through 0x0071DDF0 (ECX = 0x9B2D44, EDX = 0x9B0C88, stack =
// state+0x284, 0x110, sign-extended word +0x3A6), increments that word,
// wraps it to 0xA at 0x14, and logs 0x9B32F4 with the dword at state+0x294.
void NetSubsystem::LogAssetState()
{
    NetAssetState *state = reinterpret_cast<NetAssetState *>(field_00);
    if (state->byte_394 == 0)
        return;
    asset_boot_limit_load(
        0x9B2D44, 0x9B0C88,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            reinterpret_cast<uint8_t *>(state) + 0x284)),
        0x110, static_cast<uint32_t>(static_cast<int16_t>(state->word_3A6)));
    ++state->word_3A6;
    if (static_cast<int16_t>(state->word_3A6) >= 0x14)
        state->word_3A6 = 0xA;
    log_printf_va(0x9B32F4u, state->field_294);
}
    }
}
