#pragma once
// chunk1_network - B17-net chunk1 slice: network singleton helpers.
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
class AllNetAuth;
// --- import pointers used by this slice (IAT slots) -----------------------
extern uint32_t (*g_inet_addr)(const char *text);  // 0x009436DC WS2_32!inet_addr
extern uint32_t (*g_GetRTTAndHopCount)(uint32_t dest, uint32_t *hops,
                                       uint32_t maxHops,
                                       uint32_t timeout);  // 0x0094305C IPHLPAPI!GetRTTAndHopCount
extern int32_t (*g_select)(int32_t nfds, void *readfds, void *writefds,
                           void *exceptfds, void *timeval);  // 0x009436E0 WS2_32!select
extern int32_t (*g_WSAFDIsSet)(uint32_t fd, void *set);      // 0x009436E4 WS2_32!__WSAFDIsSet
extern int32_t (*g_wmkdir)(const wchar_t *path);             // 0x0094343C MSVCR100!_wmkdir
extern int32_t (*g_lstrlenW)(const wchar_t *text);            // 0x009431D4 KERNEL32!lstrlenW
extern size_t (*g_wcstombs)(char *dst, const wchar_t *src,
                            size_t n);                        // 0x0094344C MSVCR100!wcstombs
extern char *(*g_strstr)(const char *hay, const char *needle);  // 0x00943434 MSVCR100!strstr
extern int (*g_snprintf)(char *dst, size_t n,
                         const char *fmt, ...);                // 0x009433DC MSVCR100!_snprintf
extern int (*g_sprintf)(char *dst, const char *fmt, ...);      // 0x009434CC MSVCR100!sprintf
extern size_t (*g_mbstowcs)(wchar_t *dst, const char *src,
                            size_t n);                        // 0x00943444 MSVCR100!mbstowcs
extern int (*g_wsprintfW)(wchar_t *dst, const wchar_t *fmt, ...);  // 0x0094366C USER32!wsprintfW
extern int (*g_sprintf_s)(char *dst, size_t n, const char *fmt, ...);  // 0x009434C4 MSVCR100!sprintf_s
extern uint32_t (*g_FindFirstFileW)(const wchar_t *pattern,
                                    void *data);              // 0x009431C8 KERNEL32!FindFirstFileW
extern int32_t (*g_FindNextFileW)(uint32_t handle,
                                  void *data);                // 0x009431CC KERNEL32!FindNextFileW
extern int32_t (*g_FindClose)(uint32_t handle);                // 0x009431D0 KERNEL32!FindClose
extern void (*g_free)(void *p);                                 // 0x00943480 MSVCR100!free
extern uint32_t g_liveBlockCount;  // 0x00EAF02C live guest block counter
// --- object views ----------------------------------------------------------
// Hop-number state (0x00463520/0x00463940/0x00463820 own it). The string at
// +0x15 is parsed as an IPv4 address; +0x118 receives the measured address.
class HopNumState {
public:
    void ParseAddress();  // 0x00463940

    char text_15[0x103];  // +0x15 numeric address text
    uint32_t field_118;  // +0x118 resolved address (0 when the probe failed)
};
// One entry of the 20-entry wide-string table at 0x00A9F8F0 (stride 0x14).
struct WideAuthEntry {
    const wchar_t *name;  // +0x0
    uint32_t value;      // +0x4
    uint32_t count;      // +0x8
    uint32_t pad[2];     // +0xC
};
extern WideAuthEntry g_wideAuthTable[20];  // 0x00A9F8F0 table, ends 0x00A9FA80
// Object released through vtable slot 0.
class NetOwnedObject {
public:
    void Release(bool destroying);

    void **vtable_00;  // +0x0
};
// One 0x18-stride slot of the 16-slot array in NetSlotOwner.
class NetSlot {
public:
    uint32_t field_00;            // +0x0
    uint32_t pad_04[3];           // +0x4
    uint32_t field_10;            // +0x10
    NetOwnedObject *object_14;    // +0x14
};
class NetSlotOwner {
public:
    void ReleaseSlots();  // 0x00464760

    NetSlot slots[16];   // +0x8
    uint32_t field_D88;  // +0xD88
};
// Winsock fd_set / timeval images used by the readability poll.
struct GuestFdSet {
    uint32_t fd_count;   // +0x0
    uint32_t fd_array[64];  // +0x4
};
struct GuestTimeval {
    int32_t tv_sec;   // +0x0
    int32_t tv_usec;  // +0x4
};
// Network-info object initialised by 0x0046C720.
class NetworkInfo {
public:
    void InitBuffers();  // 0x0046C720
    NetworkInfo *Construct();  // 0x0046C4B0
    void LoadConfig();         // 0x0046C820
    void PublishStats();       // 0x0046DD10
    void SetInfoStrings(const char *name, const char *text);  // 0x004711E0

    uint32_t field_00;   // +0x0
    uint32_t field_04;   // +0x4
    uint32_t field_08;   // +0x8
    uint32_t field_0C;   // +0xC
    uint32_t field_10;   // +0x10
    uint32_t field_14;   // +0x14
    uint32_t field_18;   // +0x18
    uint32_t field_1C;   // +0x1C
    uint32_t field_20;   // +0x20
    uint32_t field_28;   // +0x28
    uint32_t field_24;   // +0x24
    uint32_t field_2C;   // +0x2C
    uint32_t field_30;   // +0x30
    uint32_t field_34;   // +0x34
    uint32_t field_3C;   // +0x3C
    uint32_t field_40;   // +0x40
    uint32_t field_44;   // +0x44
    uint32_t field_4C;   // +0x4C
    uint32_t field_50;   // +0x50
    uint32_t field_54;   // +0x54
    uint32_t field_5C;   // +0x5C
    uint32_t field_60;   // +0x60
    uint32_t field_64;   // +0x64
    uint32_t field_70;   // +0x70
    uint32_t field_74;   // +0x74
    uint32_t field_78;   // +0x78
    uint32_t field_368;  // +0x368
    uint32_t field_36C;  // +0x36C
    uint32_t field_370;  // +0x370
    uint32_t field_380;  // +0x380
    uint32_t field_384;  // +0x384
    uint8_t byte_38C;    // +0x38C
    uint32_t field_39C;  // +0x39C
    uint32_t field_3A0;  // +0x3A0
    uint8_t byte_3A8;    // +0x3A8
    uint32_t field_3B8;  // +0x3B8
    uint32_t field_3BC;  // +0x3BC
    uint8_t byte_3C4;    // +0x3C4
    uint32_t field_3D4;  // +0x3D4
    uint32_t field_3D8;  // +0x3D8
    uint8_t byte_3E0;    // +0x3E0
    uint32_t field_3F0;  // +0x3F0
    uint32_t field_3F4;  // +0x3F4
    uint32_t field_480;  // +0x480
    uint32_t field_AF0;  // +0xAF0
};
// Range queue of 0x0046C7D0: three (begin, end) dword pairs and the record
// vector at 0x5C.
class NetRangeQueue {
public:
    bool HasPendingRange();  // 0x0046C7D0

    uint32_t field_2C;  // +0x2C
    uint32_t field_30;  // +0x30
    uint32_t field_5C;  // +0x5C begin of the record array
    uint32_t field_60;  // +0x60 end of the record array
};
// String slot of the network-info record (MSVC std::string image).
struct StringSlot {
    char small_00[0x10];  // +0x0
    uint32_t size_10;    // +0x10
    uint32_t capacity_14;  // +0x14
};
// Network-info record cloned by 0x004704F0.
class NetworkInfoRecord {
public:
    StringSlot name_00;      // +0x0
    StringSlot text_1C;      // +0x1C
    uint32_t block_38[28];   // +0x38 .. +0xA4
};
// Network singleton whose sub-objects are handed out by 0x004751D0.
class NetworkSingleton {
public:
    uint32_t field_08;    // +0x8
    uint32_t field_100;   // +0x100
    uint32_t field_110;   // +0x110
    uint32_t field_120;   // +0x120
    uint32_t field_130;   // +0x130
    uint32_t field_158;   // +0x158
    uint32_t field_448;   // +0x448
    uint32_t field_484;   // +0x484
    uint32_t field_494;   // +0x494
    uint32_t field_574;   // +0x574
    uint32_t field_590;   // +0x590
    uint32_t field_5C8;   // +0x5C8
    uint32_t field_5AC;   // +0x5AC
};
// Slot-bearing subsystem of 0x004676E0 / 0x00467B30: a 16-slot array at +8,
// an 0x80-slot array at +0x188 and the active-slot pointers.
// One 0x18-byte slot record (state dword first, object pointer last).
class NetSlot18 {
public:
    uint32_t field_00;          // +0x0 state
    uint8_t byte_04;            // +0x4
    uint8_t pad_05[3];          // +0x5
    uint32_t field_08;          // +0x8
    uint32_t field_0C;          // +0xC
    uint32_t field_10;          // +0x10
    NetOwnedObject *object_14;  // +0x14
};
// Slot-B record: same layout, payload in +8/+0xC.
class NetSlotB {
public:
    uint32_t field_00;          // +0x0 state
    uint8_t byte_04;            // +0x4
    uint8_t pad_05[3];          // +0x5
    uint32_t field_08;          // +0x8
    uint32_t field_0C;          // +0xC
    uint32_t field_10;          // +0x10
    NetOwnedObject *object_14;  // +0x14
};
class NetSubsystem {
public:
    NetSubsystem *Construct();   // 0x00463AC0
    void DestroyPart();          // 0x00463CE0
    void ReleaseParts();         // 0x004645B0

    uint32_t field_00;           // +0x0
    uint32_t field_04;           // +0x4
    NetSlot18 slots_08[16];    // +0x8 16 slots, 0x18 bytes each
    NetSlotB slots_188[0x80];  // +0x188 0x80 slots, 0x18 bytes each
    NetSlot18 *active_A;   // +0xD88 active slot A
    NetSlotB *active_B;   // +0xD8C active slot B
    uint32_t field_D9C;   // +0xD9C shared counter (mod 0x3C)
    uint8_t byte_DAE;     // +0xDAE
    uint8_t byte_EF9;     // +0xEF9
    uint8_t byte_EFA;     // +0xEFA
    uint32_t string_EFC_00;  // +0xEFC std::string data
    uint32_t string_EFC_10;  // +0xF0C size
    uint32_t string_EFC_14;  // +0xF10 capacity
    uint32_t string_F18_00;  // +0xF18 std::wstring data
    uint32_t string_F18_10;  // +0xF28 size
    uint32_t string_F18_14;  // +0xF2C capacity
    uint32_t field_ED0;   // +0xED0
    uint32_t field_ED4;   // +0xED4
    uint32_t field_ED8;   // +0xED8
    uint32_t field_EEC;   // +0xEEC
    uint32_t field_EF0;   // +0xEF0
    uint32_t field_EF4;   // +0xEF4
    uint32_t field_D90;   // +0xD90
    uint32_t field_DC0;   // +0xDC0
    uint32_t field_DC4;   // +0xDC4
    uint8_t buffer_DD0[0x100];  // +0xDD0
};
// Global objects probed by 0x00468F60 (two-pointer chains).
class NetGlobalObject {
public:
    uint32_t field_AD0;  // +0xAD0
    uint8_t byte_399;    // +0x399
    uint8_t byte_394;    // +0x394
    uint32_t field_3C0;  // +0x3C0
};
class NetObjectLink {
public:
    NetGlobalObject *object_00;  // +0x0
};
extern uint8_t g_netStatBlock[];  // 0x00EB8FE4 engine statistic block copied by 0x0046DD10
extern NetObjectLink *g_netConfig;       // 0x00EC2A18
extern NetObjectLink *g_netStateObject;  // 0x00EC2A20
// Container header of the 0x1C-stride record vector (begin/end/capacity).
struct RecordVector {
    uint32_t begin_00;     // +0x0
    uint32_t end_04;       // +0x4
    uint32_t capacity_08;  // +0x8
};
// Wide-string view (MSVC std::wstring image).
class StdWString {
public:
    uint32_t data_00;  // +0x0
    uint32_t size_10;  // +0x10
    uint32_t capacity_14;  // +0x14
};
// Object whose +0x14 getter is 0x00410100.
class NetFieldObject {
public:
    uint32_t GetPointerOrSelf();  // 0x00410100
    uint32_t field_14;  // +0x14
};
// ShareK error ring used by 0x0047CF20 (index at +0xC8, 0x28-byte records
// from +0x28).
class SharekErrorLog {
public:
    void EnqueueError(const char *name);  // 0x0047CF20
    void EnqueueErrorEx(const char *name, char *out, uint32_t extra);  // 0x0047CCC0

    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    uint32_t field_24;  // +0x24
    uint32_t field_C8;  // +0xC8 record index
};
// Log object created by 0x0047C620.
class SharekLogObject {
public:
    void Init();  // 0x0047C620
};
// Request-string builder of 0x004740C0.
class NetRequestBuilder {
public:
    uint32_t field_53C;  // +0x53C
    uint32_t field_550;  // +0x550
    uint32_t field_554;  // +0x554
};
void BuildRequestStrings(NetRequestBuilder *builder);  // 0x004740C0
void MapKeyInit(const wchar_t *key);   // 0x00893050
void MapEntryBegin(uint32_t key);      // 0x008938B0
void MapValueBegin();                 // 0x00893320
void MapEntryEnd();                   // 0x00893280
// --- free functions --------------------------------------------------------
bool FlushPendingEntryA(uint32_t owner);  // 0x0046CE00
bool FlushPendingEntryB(uint32_t owner);  // 0x0046D2C0
void WostreamInit(void *stream);          // 0x0046A670
void OstreamVtableInit(void *stream);     // 0x0046A5D0
void OstreamInsertCstr(void *stream, const char *text);  // 0x0046B0A0
void OstringstreamVtableInit(void *stream);  // 0x0046A4D0
void RequestAmidInfo(void *owner);           // 0x0046C1E0
void SharekErrorLogReset(SharekErrorLog *log);  // 0x0047D370
void SharekResolvePath(void *string, const char *separator, char *out);  // 0x0047D450
void NetStringFind(void *string, const void *value);  // 0x00428400
void AppendWideString(uint32_t unused, const wchar_t *text);  // 0x00469C50
void NetStringAppend2(void *stream, const char *text);  // 0x004BAE70
void ChkStkProbe();  // 0x008C70A0
void BuildPlayRecord(void *record);  // 0x0046DEB0
void SubsystemHelper471760(void *object);  // 0x00471760
void FastWriterInit(void *writer, void *value);  // 0x00485740
void StringSlotDtor(void *slot);  // 0x0046EDA0
void VectorAssign670(void *dst, void *src);  // 0x00469670
extern const char msg_9B226C[];  // 0x009B226C
extern const char msg_9B2284[];  // 0x009B2284
extern const char msg_9B29B8[];  // 0x009B29B8
void HttpReqLogRequest(AllNetAuth *self, uint32_t a, uint32_t b,
                       const char *tag);    // 0x00470E30
uint32_t RatioPercent(void *object);        // 0x00480660
uint32_t AmidInfoMember(uint32_t object);   // 0x006086C0
void WinHttpRequest(uint32_t handle, const wchar_t *text,
                    uint32_t length);       // 0x00484CB0
void VectorStringInsert(void *vector, void *value);  // 0x0047B370
int32_t StringFindChar(const char *text, int ch);  // 0x0047BCE0
void VectorElementDestroy(void *element);   // 0x004293E0
void FreeRecord(void *record);              // 0x00404690
void AssetLoaderLog(const char *tag, ...);  // 0x0071DDF0
extern const char msg_9B2398[];  // 0x009B2398
extern const char msg_9B239C[];  // 0x009B239C
extern const char msg_9B23A0[];  // 0x009B23A0
extern const wchar_t msg_9B23B8[];  // 0x009B23B8
extern const char msg_99C724[];  // 0x0099C724
extern const char msg_9B2340[];  // 0x009B2340
extern const char msg_9B2338[];  // 0x009B2338
extern const char msg_9B2AFC[];  // 0x009B2AFC
extern const char msg_9B2B90[];  // 0x009B2B90
extern const char msg_9B2490[];  // 0x009B2490
extern const char msg_9B2AF0[];  // 0x009B2AF0
extern const char msg_9B0C88[];  // 0x009B0C88
extern const char msg_9B2B0C[];  // 0x009B2B0C
extern const char msg_9B2B34[];  // 0x009B2B34
extern const char msg_9B2B58[];  // 0x009B2B58
extern const char msg_9B2264[];  // 0x009B2264
extern const char msg_9B2A0C[];  // 0x009B2A0C
extern const char msg_9B2954[];  // 0x009B2954
void CheckAuthSlotA(NetSubsystem *owner);  // 0x004693F0
void CheckAuthSlotB(NetSubsystem *owner);  // 0x00469500
void NetDebugLogA(void *owner);            // 0x00468D70
void NetErrorMsg(uint32_t owner, const char *message);  // 0x0046DE10
extern uint32_t g_netBootState_EC2A14;    // 0x00EC2A14 net boot state object
extern const wchar_t msg_9B07D8[];  // 0x009B07D8
extern const wchar_t msg_9B0E38[];  // 0x009B0E38
extern const wchar_t msg_9B0E60[];  // 0x009B0E60
extern const char msg_9B22C8[];  // 0x009B22C8
extern const char msg_9B22D8[];  // 0x009B22D8
void LookupWideAuthEntry(const wchar_t *key, uint32_t *value,
                         uint32_t *count);  // 0x00463A30
bool SocketReadable(uint32_t socket);       // 0x0046C070
NetworkInfoRecord *CopyNetworkInfoBlock(NetworkInfoRecord *dst,
                                        const NetworkInfoRecord *src);  // 0x004704F0
void std_string_assign(void *slot, uint32_t offset, uint32_t count);  // 0x00404BA0
void ContainerElementInit(void *slot, uint32_t offset, uint32_t count);  // 0x004047D0
void BuildNetworkInfoStrings(void *out, void *self, const void *src);  // 0x004712A0
void SingleCallLog(const char *a, const char *b);  // 0x00830EB0
void NetSlotNotify(uint32_t owner);          // 0x0046C1E0
void AllocateSlotA(NetSubsystem *owner);     // 0x004676E0
void AllocateSlotB(NetSubsystem *owner);     // 0x00467B30
void NotifyNetState();                      // 0x00468F60
void NetMutexSlice(uint32_t owner);          // 0x00484270
void ScanDirectoryEntries(void *vector, void *self);  // 0x00469260
void ContainerInsertAt(RecordVector *v, uint32_t position);  // 0x004696C0
void ContainerEraseRange(RecordVector *v, uint32_t *out,
                         uint32_t position);  // 0x004697A0
int32_t WStringSearch(const wchar_t *text, int32_t count,
                      const StdWString *needle);  // 0x00469A80
int32_t WStringCompareN(uint32_t limit, uint32_t count,
                        const StdWString *a, const wchar_t *b);  // 0x00469B00
void ArrayConstruct(void *array, uint32_t count, uint32_t stride,
                    void *ctor, void *dtor);  // 0x008C6920
void ArrayUnwind(void *array, uint32_t count, uint32_t stride,
                 void *dtor);  // 0x008C69E3
void ReleaseThreadHandle(uint32_t handle);  // 0x0046A560
void InitStringFromLiteral(void *slot, const char *text);  // 0x00404BA0
void StringArrayDefaultInit();  // 0x0046ED10
void PlayerAllVtableInit();  // 0x00474820
void JudgeDataAllVtableInit();  // 0x0047A0E0
void VectorDestroyRange();  // 0x00469B70
uint32_t NetworkHelper47C810();  // 0x0047C810
void PlayerAmidHelper();  // 0x0047C880
void StlRuntimeCall(uint32_t a, uint32_t b);  // 0x004287A0
void ApplyConfig(const char *name, const char *text);  // 0x00470AE0
void SerializePlayData(void *self);  // 0x0046F6F0
void SerializeJudgeData(void *self);  // 0x00470660
void StringTripleDtor();  // 0x00850B00
uint32_t SharekStringRelease();  // 0x00850B00
extern int64_t (*g_time64)(int64_t *out);  // 0x009433AC MSVCR100!_time64
void ArrayUnwindHelper(uint32_t owner, uint32_t element);  // 0x0046B410
void EraseRecord(uint32_t first, uint32_t element);  // 0x00469800
void ReserveVector(RecordVector *v);  // 0x00469BD0
void FrameUnionHelper(void *dst, const void *src, uint32_t n);  // 0x0040FFC0
void InvalidStringPosition(const void *s);  // 0x0040FBB0
void CompactSlotsA(NetSubsystem *owner);     // 0x004675D0
void CompactSlotsB(NetSubsystem *owner);     // 0x00467A00
bool NetMutexReinit(uint32_t slice);         // 0x00484290
    }
}
