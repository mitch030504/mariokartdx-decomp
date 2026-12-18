#pragma once
// network - continuation of the B17-net `network` group: small free helpers
// and the minimal object views they touch. Every declaration carries its VA.
#include <stdint.h>
#include "mkdx/net/net.h"
namespace mkdx {
    namespace net {
// --- slice-local globals (not in net_globals.h) ----------------------------
extern char g_inetString[0x20];  // 0x00EC512C formatted dotted address
extern void *g_amcusSecondary;   // 0x00EC2A10 second AMCUS-related pointer
extern void *g_assetLoader;      // 0x00EC2A18 asset loader pointer
extern char *(*g_inet_ntoa)(uint32_t addr);  // 0x00943700 WS2_32!inet_ntoa
extern int (*g_strncpy_s)(char *dst, uint32_t size, const char *src,
                          uint32_t count);  // 0x009433C4 MSVCR100!strncpy_s
extern int (*g_winHttpCloseHandle)(void *handle);  // 0x009436A8 WINHTTP!WinHttpCloseHandle
extern int (*g_closeHandle)(void *handle);         // 0x009431A4 KERNEL32!CloseHandle
extern char *(*g_strncpy)(char *dst, const char *src, uint32_t count);  // 0x00943470 MSVCR100!strncpy
extern int (*g_memcpy_s)(void *dst, uint32_t size, const void *src, uint32_t count);  // 0x009434F8 MSVCR100!memcpy_s
// --- object views -----------------------------------------------------------
// Object of 0x00410100 (ECX): a pointer at +0 and a kind/count dword at +0x14.
class NetFieldObject {
public:
    // 0x00410100: the pointer when field_14 >= 8, otherwise this.
    uint32_t GetPointerOrSelf();

    uint32_t field_00; // +0x0
    uint32_t field_10; // +0x10
    uint32_t field_14; // +0x14
};
// Object of 0x00480730 (EAX): a state object with a nested pointer block.
class NetStateObject {
public:
    uint32_t field_294; // +0x294
    uint8_t byte_394;   // +0x394
};
// 0x00480730: 2 when the object's byte_394 is clear, otherwise field_294.
uint32_t NetStateGet(NetStateObject **object);
// Object of 0x006A2130 (ECX): a single clamped state dword.
class NetStateCounter {
public:
    // 0x006A2130: clamp field_8C into {<=1, 2..4 -> 5, >=5}.
    void ClampState();

    uint32_t field_8C; // +0x8C
};
// Object of 0x00484270 (ESI): a mutex and the slice it protects.
class NetMutexObject {
public:
    // 0x00484270: lock/unlock mutex_D4 and return this+0x24.
    void *LockedSlice();

    uint32_t field_24; // +0x24 protected slice start
    uint32_t mutex_D4; // +0xD4 mutex handle
};
// Object of 0x0046C1B0 (ESI): a request with an owned vtable object.
class NetRequestObject {
public:
    // 0x0046C1B0: clear field_00, release field_14 (slot 0, arg 1), clear.
    void Reset();

    uint32_t field_00; // +0x0
    uint32_t field_10; // +0x10
    void *field_14;    // +0x14 owned object
};
// --- free helpers -----------------------------------------------------------
// 0x0048113A: log then tail-call 0x00481113.
void SharekClientStartupLog();
// 0x0047D570: log the dword at object+4.
void NetworkLogObject(const void *object);
// 0x00717AD0: dispatch vtable slot 1 of the sync slot `index` (0..3).
bool DispatchSyncSlot(int index);
// 0x00802B60: true when the AMCUS wrapper and the secondary pointer exist.
bool AmcusInstancesReady();
// 0x0071DFA0: destroy the network singleton through slot 0 and clear it.
void DestroyNetworkSingleton();
// 0x00719D50: format the address at object+8 into the 0x20-byte buffer.
char *FormatInetAddress(const void *object);
// 0x00464670: empty body (only the /GS cookie).
void NetworkNoop();
// Shared offset view of the mutex-guarded accessors below: each function
// belongs to a different guest owner type, so only the offsets are common.
class NetLockedView {
public:
    // 0x00483650: close the WinHTTP handle at +0, install 0x00A111E8 at +4
    // and close the handle at +8.
    void ResetHandle();
    // 0x00483680: lock +8, return +0.
    uint32_t LockedGetField00();
    // 0x004841E0: lock +0xC4, return +0x1C.
    uint32_t LockedGetField1C();
    // 0x00484240: lock +0xFC, return +0x98.
    uint32_t LockedGetField98();
    // 0x00485670: lock +0xCC, return +0x20.
    uint32_t LockedGetField20();
    // 0x00484210: lock +0xFC, store the argument at +0x98.
    void LockedSetField98(uint32_t value);
    // 0x00484330: lock +0x114, store the low byte of the argument at +0xA1.
    void LockedSetByteA1(uint8_t value);
    // 0x004856D0: lock +0xF4, store the argument at +0x94.
    void LockedSetField94(uint32_t value);
    // 0x00484C10: lock +0x104, read +0x9C, unlock, lock again, increment and
    // store +0x9C, unlock.
    void IncrementField9C();
    // 0x00484C60: lock +0x134, zero and refill the 0x1000-byte buffer at
    // +0x148, unlock.
    void ResetBuffer(uint32_t arg);

    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4  (vtable constant 0x00A111E8)
    uint32_t mutex_08;  // +0x8
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    uint32_t field_94;  // +0x94
    uint32_t field_98;  // +0x98
    uint8_t byte_A1;    // +0xA1
    uint32_t mutex_C4;  // +0xC4
    uint32_t mutex_CC;  // +0xCC
    uint32_t mutex_F4;  // +0xF4
    uint32_t mutex_FC;  // +0xFC
    uint32_t mutex_104; // +0x104
    uint32_t mutex_114; // +0x114
    uint32_t mutex_134; // +0x134
    uint32_t field_9C;  // +0x9C
};
// 0x0046A390: probe one object through 0x00469B00; true when it reports 0.
// The first argument travels in EAX (or [eax] when its kind dword is >= 8),
// the second object is ECX and only its +0x10 dword is loaded into EAX.
bool ProbeObject(uint32_t *first, uint32_t *second);
// 0x0046A670: initialise `this` through 0x0046AD90(this? arg+4) and return it.
class NetInitTarget {
public:
    void *Init(uint32_t arg);
};
// Socket wrapper fields released by 0x00718BB0 (+4) and 0x00718C10 (+8).
class NetSocketHolder {
public:
    void ReleaseSocket4();  // 0x00718BB0
    void ReleaseSocket8();  // 0x00718C10

    Socket *field_04;  // +0x4
    Socket *field_08;  // +0x8
};
// 0x0071F530 / 0x0071F560: card-service flag bytes, gated on the sync
// controller and the HTTP administrator.
uint8_t GetCardServiceFlag58(const void *service);
uint8_t GetCardServiceFlag59(const void *service);
// 0x006FD9B0: true when the nested service state (+0x54 -> +0x1C) is 6.
bool CardServiceStateIs6(const void *service);
// WinHTTP request base destructor body (0x00483B50).
class HttpRequestBase {
public:
    HttpRequestBase *Dtor(bool freeObject);

    void SubDtor();  // 0x00483BF0
};
// MSVC std::string view: SSO buffer at +0, size at +0x10, capacity at +0x14.
class StdString {
public:
    StdString *Init(const void *source);  // 0x0047A280

    uint8_t sso_00;        // +0x0
    uint32_t size_10;      // +0x10
    uint32_t capacity_14;  // +0x14
};
// Object of 0x00719EC0 (EDI): four nested records then a cleared state tail.
class NetMemberBlock {
public:
    NetMemberBlock *Init();  // 0x00719EC0

    uint32_t field_AC0;  // +0xAC0
    uint32_t field_AC4;  // +0xAC4
    uint32_t field_AC8;  // +0xAC8
    uint32_t field_ACC;  // +0xACC
    uint32_t field_AD0;  // +0xAD0
    uint8_t byte_AD4;   // +0xAD4
};
// Object of 0x00480750 (ESI): reset hook over five subobject helpers.
class NetSubsystem {
public:
    void ResetSubobjects();  // 0x00480750
    void ResetIfActive();    // 0x0047E980
    void LogAssetState();    // 0x004806C0

    NetStateObject *field_00;  // +0x0
};
// 0x00469610: wcslen-like scan then 0x00469C50(s, length).
void WStringAssignFromPtr(uint16_t *text);
// 0x0047D330: log the asset loader state when it reports a live record.
void AssetLoaderLog();
// 0x00484290: re-init the slice at +0x24 and report whether 0x00485B50
// returned anything but -1.
bool ReinitProtectedSlice(NetMutexObject *object);
// Object of 0x005FE0E0 (EAX): +4 points to the timeout block.
struct NetTimeoutOwner {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
};
struct NetTimeoutBlock {
    uint32_t field_7B0;  // +0x7B0
};
// 0x005FE0E0: store the value and clamp the block's +0x7B0 to 0x05F5E0FF.
void ClampTimeout(NetTimeoutOwner *owner, uint32_t value);
// 0x0071AF60: card-service member flag byte (+0xAD0/+0xAD4), gated like
// 0x0071F530.
uint32_t GetMemberFlag9(const void *service);
// 0x0071D910: clear the five dwords of four records under the sync object.
void ClearNetworkStats();
// Object reached through NetSubsystem.field_00 by 0x004806C0.
class NetAssetState {
public:
    uint32_t field_294;  // +0x294
    uint8_t byte_394;    // +0x394
    uint16_t word_3A6;   // +0x3A6
};
// 0x00484D60: dispatch through 0x00484DA0; when it returns 1, call vtable
// slot 1 of the object with argument 1.
void NetworkDispatch(void *object, uint32_t a, uint32_t b, uint32_t c);
// 0x00720310: strncpy(dest+0x40, src, strlen(src)).
void CopyStringToOffset(char *dest, const char *src);
// Record table of 0x0060ACF0 (EDX): base at +0x178, two counts and a kind
// table.
struct RecordTable {
    void *base_178;      // +0x178
    uint32_t count_17C;  // +0x17C
    uint32_t *kinds_188; // +0x188
    uint32_t count_18C;  // +0x18C
};
// 0x0060ACF0: clamp index to [1, count_18C], take the low byte of
// kinds_188[index-1] as a kind, clamp it to [1, count_17C] and return
// base_178 + (kind-1)*0x24.
uint8_t *GetRecord(uint32_t index, const RecordTable *table);
// 0x0047E660: reset the state block and run 0x0047DF90(this, 0).
class NetStateReset {
public:
    NetStateReset *Reset();

    uint32_t field_00;   // +0x0
    uint32_t field_394;  // +0x394
    uint32_t field_398;  // +0x398
    uint8_t byte_39C;    // +0x39C
    uint32_t field_39E;  // +0x39E
    uint32_t field_3A2;  // +0x3A2
    uint32_t field_3A6;  // +0x3A6
    uint16_t word_3AA;   // +0x3AA
    uint32_t field_3B4;  // +0x3B4
    uint32_t field_3B8;  // +0x3B8
    uint32_t field_3BC;  // +0x3BC
    uint32_t field_3C0;  // +0x3C0
    uint16_t word_3C4;   // +0x3C4
};
    }
}
