#pragma once
// chunk1b_network - B17-net chunk1 continuation (cont-network4-a2).
//
// Object views, import pointers and guest globals for the 20 functions left
// open by cont-network4-a. Every offset comment is the guest offset from the
// lift; the host types are a documentation view, not an ABI-exact layout
// (the guest uses MSVC's 0x1C-byte std::string, the host libstdc++ another).
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>
#include <string>
namespace mkdx {
    namespace net {
// --- import pointers used by this slice (IAT slots) -----------------------
extern uint32_t (*g_getaddrinfo)(const char *node, const char *service,
                                const void *hints, void **result);  // 0x009436D0 WS2_32!getaddrinfo
extern void (*g_freeaddrinfo)(void *result);                        // 0x009436CC WS2_32!freeaddrinfo
extern int32_t (*g_getnameinfo)(const void *addr, int32_t addrlen,
                               char *host, uint32_t hostlen, char *serv,
                               uint32_t servlen, int32_t flags);    // 0x009436D8 WS2_32!getnameinfo
extern void (*g_free)(void *p);                                     // 0x00943480 MSVCR100!free
extern uint32_t (*g_WaitForSingleObject)(void *handle, uint32_t ms);  // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_ReleaseMutex)(void *mutex);                     // 0x00943180 KERNEL32!ReleaseMutex
extern int32_t (*g_lstrlenW)(const wchar_t *text);                  // 0x009431D4 KERNEL32!lstrlenW
extern size_t (*g_wcstombs)(char *dst, const wchar_t *src, size_t n);  // 0x0094344C MSVCR100!wcstombs
extern size_t (*g_mbstowcs)(wchar_t *dst, const char *src, size_t n);  // 0x00943444 MSVCR100!mbstowcs
extern int (*g_sprintf_s)(char *dst, size_t n, const char *fmt, ...);  // 0x009434C4 MSVCR100!sprintf_s
extern int64_t (*g_time64)(int64_t *out);                           // 0x009433AC MSVCR100!_time64
extern int32_t (*g_strcmp)(const char *a, const char *b);           // 0x00943438 MSVCR100!strcmp
extern uint32_t (*g_FindFirstFileW)(const wchar_t *pattern, void *data);  // 0x009431C8 KERNEL32!FindFirstFileW
extern int32_t (*g_FindNextFileW)(uint32_t handle, void *data);     // 0x009431CC KERNEL32!FindNextFileW
extern int32_t (*g_FindClose)(uint32_t handle);                     // 0x009431D0 KERNEL32!FindClose
extern int32_t (*g_import_943458)(const void *text);                // 0x00943458 import slot (role not established)
extern int32_t (*g_import_943460)(const void *text);                // 0x00943460 import slot (role not established)
// --- guest data ------------------------------------------------------------
extern uint32_t g_liveBlockCount;            // 0x00EAF02C live guest block counter
extern uint32_t g_securityCookie;            // 0x00A57ABC /GS stack cookie
extern void *g_messageSystem;               // 0x00AAAC3C error/message queue owner
extern uint32_t g_netBootSlot;              // 0x00EC2A00 boot/net slot object
extern uint32_t g_netAux;                   // 0x00EC2A04 auxiliary net object
extern uint32_t g_netAux2;                  // 0x00EC2A08 auxiliary net object
extern uint32_t g_netAux3;                  // 0x00EC2A0C auxiliary net object
extern uint32_t g_netAux4;                  // 0x00EC2A14 auxiliary net object
extern uint32_t g_netAux5;                  // 0x00EC2A18 auxiliary net object
extern uint32_t g_netAux6;                  // 0x00EC2A1C auxiliary net object
extern uint32_t g_netAux7;                  // 0x00EC2A20 auxiliary net object
extern uint32_t g_netAux8;                  // 0x00EC2A24 auxiliary net object
extern uint32_t g_netAux9;                  // 0x00EC2A28 auxiliary net object
// --- object views ----------------------------------------------------------
// Hop-number state built by 0x00463520 (size 0x11C, vtable 0x009B0DDC).
// The text at +0x15 is the numeric address; +0x118 is the resolved address
// stored by 0x00463940.
class HopNumState {
public:
    void *vtable;             // +0x0  (0x009B0DDC)
    char field_04[0x10];       // +0x4
    uint8_t field_14;         // +0x14 active flag cleared on entry
    char text_15[0x103];       // +0x15 numeric address text
    uint32_t field_118;       // +0x118 resolved address

    bool IsSet() const { return field_14 != 0; }
    void *field_BD8;         // +0xBD8 owned hop state
};
// 0x10-byte nested block copied by 0x0047B1E0 (inside the playdata record).
struct NestedBlock {
    uint32_t words[4];  // +0x0 .. +0xC
};
// Playdata record copied by 0x00471760. Guest size 0x2EC. Embedded MSVC
// strings are 0x1C bytes each; the host std::string only documents them.
struct PlayDataRecord {
    uint32_t field_0000;     // +0x0
    std::string text_0004;   // +0x4
    std::string text_0020;   // +0x20
    std::string text_003C;   // +0x3C
    std::string text_0058;   // +0x58
    std::string text_0074;   // +0x74
    std::string text_0090;   // +0x90
    std::string text_00AC;   // +0xAC
    uint8_t raw_00C8[0x34];  // +0xC8 .. +0xFB
    std::string text_00FC;   // +0xFC
    uint8_t raw_0118[0xB8];  // +0x118 .. +0x1CF
    NestedBlock nested_01D0; // +0x1D0 .. +0x1DF
    uint8_t raw_01E0[0x108]; // +0x1E0 .. +0x2E7
    uint32_t field_02E8;     // +0x2E8
};
// MSVC 0x1C-byte std::string as laid out in the guest: data at +0, size at
// +0x10, capacity at +0x14. Used where the lift reads those words directly.
struct MsString {
    char *data;          // +0x0
    uint32_t field_04;   // +0x4
    uint32_t field_08;   // +0x8
    uint32_t field_0C;   // +0xC
    uint32_t size;       // +0x10
    uint32_t capacity;   // +0x14
    uint32_t field_18;   // +0x18
};
// The 0x244-byte file-save object built on the stack by 0x00470F60.
struct FileSaveSystem {
    uint8_t raw[0x244];  // +0x0 .. +0x243
};
// Request record polled by 0x00467750: state dword, byte counter, signed
// remaining count and an owned peer object.
struct RequestPeer {
    uint32_t state_1C;   // +0x1C
    uint8_t field_A3;    // +0xA3
    void *mutex_C4;      // +0xC4
};
struct RequestSlot {
    uint32_t state_00;   // +0x0
    uint8_t count_04;    // +0x4
    uint32_t remaining_08;  // +0x8
    RequestPeer *object_10;  // +0x10
};
// Owner of the request slot walked by 0x00467750 (the large `this` at EDI).
class NetRequestOwner {
public:
    void Poll();               // 0x00467750

    RequestSlot *request_0D8C;  // +0xD8C current request
    uint32_t retryCount_0EE8;    // +0xEE8 retry counter
};
// Asset record owner walked by 0x00468FD0. The mutex at +0xD4 guards the
// record; the byte at +0xA5 is copied into the request message.
class AssetRecordOwner {
public:
    void ReleaseSelected();   // 0x00468FD0

    uint32_t field_24;        // +0x24 sub-object passed to 0x0046A3B0
    uint8_t field_A5;         // +0xA5 message byte
    void *mutex_D4;           // +0xD4 record mutex
};
// PlayData bookkeeping object dispatched by 0x0046C910. The command text is
// converted into two stack buffers and compared against the 0x009B25xx table.
class PlayDataBookkeep {
public:
    bool PlayDataDispatch();  // 0x0046C910
    bool SaveSelected();      // 0x0046CEA0
    bool SaveSelectedAlt();   // 0x0046D880
    bool SaveSelectedThird(); // 0x0046D360

    uint32_t field_0C;        // +0xC
    uint32_t field_10;        // +0x10
    uint32_t field_18;        // +0x18
    uint32_t field_20;        // +0x20
    uint32_t field_9BC;       // +0x9BC
    uint32_t field_9D0;       // +0x9D0
    uint32_t field_9D4;       // +0x9D4
    uint32_t field_4C;        // +0x4C
    uint32_t field_50;        // +0x50
    uint32_t field_54;        // +0x54
    uint32_t count_20;        // +0x20
    uint32_t field_70;        // +0x70 (lea-only)
    uint32_t field_78;        // +0x78 (lea-only)
    uint32_t field_140;       // +0x140
    uint32_t field_144;       // +0x144
};
// JudgeData aggregate initialised by 0x0047A2B0 (this in ECX).
class JudgeDataAll {
public:
    void Init();  // 0x0047A2B0
    uint32_t field_00;  // +0x0
};
// ALL.Net auth object walked by 0x00465410 (this in ECX).
class AllNetAuth {
public:
    void Dispatch();
    void DispatchBoot();
    uint32_t field_00;    // +0x0
    uint32_t field_0C;    // +0xC
    uint32_t field_28;    // +0x28
    uint32_t field_2C;    // +0x2C
    uint32_t field_24;    // +0x24
    uint32_t field_40;    // +0x40
    uint32_t field_54;    // +0x54
    uint32_t field_150;   // +0x150
    uint32_t field_190;   // +0x190
    uint32_t field_450;   // +0x450
    uint32_t field_AC4;   // +0xAC4
};
// Network subsystem walked by 0x00466FC0 (this in ECX).
class NetworkSubsystem {
public:
    void UpdatePeer();  // 0x00466FC0
    bool Step(void *peerArg, int32_t a, int32_t b);  // 0x00467C30

    uint32_t state_00;   // +0x0
    uint8_t flag_04;     // +0x4
    uint32_t field_10;   // +0x10
    uint32_t field_A8;   // +0xA8
    uint32_t field_B0;   // +0xB0
    void *request_0D8C;  // +0xD8C current request slot
};
// Peer state object walked through EDI by 0x00466FC0 (offsets from the lift).
struct PeerState {
    uint32_t field_D88;  // +0xD88
    uint8_t field_DAE;   // +0xDAE
    uint8_t field_DB0;   // +0xDB0
    uint32_t field_DBC;  // +0xDBC
    uint32_t field_EE0;  // +0xEE0
    uint32_t field_EE4;  // +0xEE4
};
// Directory scanner walked by 0x0047D590.
class AssetDirScanner {
public:
    void DeleteMatching(const wchar_t *pattern);  // 0x0047D590

    uint16_t field_00;  // +0x0
    uint16_t field_02;  // +0x2
};
// Directory scanner walked by 0x00470AE0 (recursive).
class DirScanner {
public:
    void Scan(const wchar_t *pattern);  // 0x00470AE0

    uint32_t field_24;   // +0x24
    uint32_t count_28;   // +0x28
    void *list_4C;       // +0x4C (lea-only)
    void *list_5C;       // +0x5C (lea-only)
};
// Big HTTP request/CommonInfo object built by 0x0046F6F0. The lift reads
// members from +0x8C to +0x275C; they are documented by offset only.
class HttpReqCommonInfo {
public:
    void Init();             // 0x0046F6F0
    uint8_t raw[0x2760];     // +0x0 .. +0x275F
};
// Request record written by 0x00470660 (offsets from the lift).
struct NetRecordTarget {
    uint32_t field_AF0;       // +0xAF0
    uint32_t field_AF8;       // +0xAF8
    uint32_t field_AFC;       // +0xAFC
    uint32_t field_B00;       // +0xB00
    uint32_t field_B04;       // +0xB04
    uint32_t field_B08;       // +0xB08
    uint32_t field_B0C;       // +0xB0C
    uint32_t field_B1C;       // +0xB1C
    uint32_t field_B2C;       // +0xB2C
};
// Boot object behind g_netAux9 (0x00EC2A28), fields by offset only.
struct NetBootPeer {
    uint8_t raw_00[0x34];     // +0x0 .. +0x33
    void *field_34;          // +0x34 peer object
};
struct NetBootAux {
    uint8_t raw_00[0x04];     // +0x0
    NetBootPeer *field_04;    // +0x4
    uint8_t raw_08[0x30];     // +0x8 .. +0x37
    wchar_t text_38[0x100];   // +0x38 wide text used for the file name
};
// --- helpers reconstructed in other slices (declared by VA) ---------------
void StringAssign(std::string *self, const std::string &source);   // 0x004047D0
void NestedBlockCopy(NestedBlock *self, const NestedBlock *source);  // 0x0047B1E0
void MemCopy(void *dst, const void *src, size_t n);                 // 0x008C6E50
void InitString(MsString *self, const char *text, size_t n);        // 0x00404BA0
void SaveFileInitA(FileSaveSystem *self);                           // 0x008504D0
void SaveFileInitB(FileSaveSystem *self);                           // 0x00850560
uint8_t SaveFileFormat(MsString *first, MsString *second, FileSaveSystem *fs,
                       const char *text, int32_t flag);             // 0x00850650
uint32_t SaveFileAssetLoader(FileSaveSystem *self);                 // 0x00850AA0
uint32_t SaveFileCommit(void *target, FileSaveSystem *fs, int32_t one,
                        uint32_t loaded);                          // 0x00850A20
uint32_t SaveFileLoadAuth(FileSaveSystem *self);                    // 0x00850920
void StlPairInit(int32_t value, void *block);                       // 0x004B6870
void sub_00484C10(void *object);                                   // 0x00484C10
void sub_00469500(void *owner);                                    // 0x00469500
void msg_status_ls_s_004840F0(void *peer, int32_t value);           // 0x004840F0
void log_enabled(int32_t count, const char *text);                  // 0x00830D10
void sub_00464670(const char *text);                               // 0x00464670
bool msg_totaltimeout_dframe_00483FB0(void *peer);                  // 0x00483FB0
uint32_t mutex_guarded_get_field_0x1c_004841E0(void *peer);         // 0x004841E0
void sub_00484210(void *peer, int32_t value);                       // 0x00484210
uint32_t sub_00484240(void *peer);                                  // 0x00484240
void sub_00484AB0(int32_t value);                                   // 0x00484AB0
bool NetStateMachine_Step(void *owner, void *peer, int32_t a, int32_t b);  // 0x00467C30
bool sub_0046C7D0(void *self);                                    // 0x0046C7D0
void sub_004712A0(void *self, char *text, char *key);              // 0x004712A0
bool sub_0046CC60(void *self);                                    // 0x0046CC60
bool sub_0046CE00(void *self);                                    // 0x0046CE00
bool sub_0046CEA0(void *self);                                    // 0x0046CEA0
bool sub_0046D2C0(void *self);                                    // 0x0046D2C0
bool sub_0046D360(void *self);                                    // 0x0046D360
bool sub_0046D880(void *self);                                    // 0x0046D880
void crt_alloca_probe(uint32_t size);                              // 0x008C70A0
bool sub_00483E50(void *object);                                   // 0x00483E50
void sub_00484080(void *peer);                                     // 0x00484080
void sub_00484C60(void *peer, const char *path);                   // 0x00484C60
int32_t sub_00485850(const char *path, void *target, int32_t one);  // 0x00485850
void sub_004711E0(void *object, void *a);                          // 0x004711E0
void sub_004716B0(void *object);                                   // 0x004716B0
bool sub_006FD870(void *object, int32_t code);                     // 0x006FD870
void sub_006FE1A0(void *object, int32_t one);                      // 0x006FE1A0
void sub_0047BA50(void *object);                                   // 0x0047BA50
void sub_0047B910(void *vector, const void *value);                // 0x0047B910
uint32_t *sub_007A27E0(void *vector, uint32_t count);              // 0x007A27E0
void sub_007D00C0(void *vector, const void *value);                // 0x007D00C0
void sub_00485740(void *object, void *string);                     // 0x00485740
void sub_00470E30(const char *tag, uint32_t a, const char *text, uint32_t b, uint32_t c);  // 0x00470E30
void std_string_dtor(void *string);                                  // 0x00404710
void sub_0047A280(void *object);                                   // 0x0047A280
void sub_006FE420(void *object, int32_t value);                    // 0x006FE420
void sub_004751D0(void *object, void *value);                      // 0x004751D0
void sub_00475260(void *object, void *value);                      // 0x00475260
void sub_006FE350(void *object, int32_t value);                    // 0x006FE350
void sub_00469B00(void *object, void *value);                       // 0x00469B00
void sub_00484290(void *peer, int32_t value);                       // 0x00484290
void sub_0046A390(void *object, void *value);                       // 0x0046A390
void sub_0046C1B0(void *object);                                   // 0x0046C1B0
intptr_t sub_0046ED10(...);  // 0x0046ED10
intptr_t sub_0047C5C0(...);  // 0x0047C5C0
intptr_t sub_0071DD60(...);  // 0x0071DD60
intptr_t sub_004BA8F0(...);  // 0x004BA8F0
intptr_t sub_00404690(...);  // 0x00404690
intptr_t sub_006088C0(...);  // 0x006088C0
intptr_t sub_00608840(...);  // 0x00608840
intptr_t sub_00403860(...);  // 0x00403860
intptr_t sub_00676250(...);  // 0x00676250
intptr_t sub_008915C0(...);  // 0x008915C0
intptr_t sub_0047B580(...);  // 0x0047B580
intptr_t sub_0047BE40(...);  // 0x0047BE40
intptr_t sub_00401F80(...);  // 0x00401F80
intptr_t sub_00868D60(...);  // 0x00868D60
intptr_t sub_0047B850(...);  // 0x0047B850
intptr_t sub_004704F0(...);  // 0x004704F0
intptr_t sub_00675E60(...);  // 0x00675E60
intptr_t sub_00474E60(...);  // 0x00474E60
intptr_t sub_0047C7C0(...);  // 0x0047C7C0
intptr_t sub_0046EDA0(...);  // 0x0046EDA0
intptr_t sub_00470410(...);  // 0x00470410
intptr_t sub_00468610(...);  // 0x00468610
intptr_t sub_004686A0(...);  // 0x004686A0
intptr_t sub_00894AD0(...);  // 0x00894AD0
intptr_t sub_008C6E44(...);  // 0x008C6E44
intptr_t sub_008930B0(...);  // 0x008930B0
intptr_t sub_00462830(...);  // 0x0000462830
intptr_t sub_0071F4C0(...);  // 0x000071F4C0
intptr_t sub_006FD950(...);  // 0x00006FD950
intptr_t sub_006FD910(...);  // 0x00006FD910
intptr_t sub_00480730(...);  // 0x0000480730
intptr_t sub_0071AF60(...);  // 0x000071AF60
intptr_t sub_0047CCC0(...);  // 0x000047CCC0
intptr_t sub_006FE120(...);  // 0x00006FE120
intptr_t sub_00480280(...);  // 0x0000480280
intptr_t sub_00480EB0(...);  // 0x0000480EB0
intptr_t sub_004806C0(...);  // 0x00004806C0
intptr_t sub_0071B050(...);  // 0x000071B050
intptr_t sub_0071AFA0(...);  // 0x000071AFA0
intptr_t sub_00468430(...);  // 0x0000468430
void error_queue_emit(void *queue, int32_t code);                   // 0x006095C0
intptr_t sub_00853610(...);                                         // 0x00853610
intptr_t sub_008536B0(...);                                         // 0x008536B0
intptr_t sub_00853730(...);                                         // 0x00853730
void copy_text(char *dst, const char *src);                          // inline copy at 0x00463787
intptr_t sub_008938B0(...);  // 0x00008938B0
intptr_t sub_00893320(...);  // 0x0000893320
intptr_t sub_00893280(...);  // 0x0000893280
intptr_t sub_00893050(...);  // 0x0000893050
intptr_t sub_00893120(...);  // 0x0000893120
intptr_t bad_alloc__vtable_init_00893FD0(...);  // 0x0000893FD0
intptr_t utf16_pair_copy_00468730(...);  // 0x0000468730
intptr_t msg_01x_00676170(...);  // 0x0000676170
intptr_t SaveAuthFileA(...);  // 0x0000462E60
void sub_004630F0(void *object);                                   // 0x004630F0
intptr_t asset_boot_limit_bin_004681D0(...);                            // 0x004681D0
void *operator_new(size_t size);                                    // 0x00830CA0
intptr_t sub_004627C0(...);  // 0x00004627C0
intptr_t time_diff_004BDFF0(...);  // 0x00004BDFF0
intptr_t sub_00462970(...);  // 0x0000462970
intptr_t sub_004629D0(...);  // 0x00004629D0
intptr_t msg_false_006FDDE0(...);  // 0x00006FDDE0
intptr_t msg_false_00463A00(...);  // 0x0000463A00
intptr_t sub_006FD9B0(...);  // 0x00006FD9B0
intptr_t sub_00469260(...);  // 0x0000469260
intptr_t wstring_triple_move_00469640(...);  // 0x0000469640
intptr_t std_vector_wstring_destroy_00469670(...);  // 0x0000469670
intptr_t sub_006FD8D0(...);  // 0x00006FD8D0
intptr_t sub_00468E30(...);  // 0x0000468E30
intptr_t sub_004697A0(...);  // 0x00004697A0
intptr_t sub_00468990(...);  // 0x0000468990
intptr_t sub_00462AF0(...);  // 0x0000462AF0
intptr_t sub_00462DD0(...);  // 0x0000462DD0
intptr_t sub_006FE4B0(...);  // 0x00006FE4B0
intptr_t sub_0046C820(...);  // 0x000046C820
intptr_t sub_0071F530(...);  // 0x000071F530
intptr_t sub_0071F560(...);  // 0x000071F560
intptr_t sub_006FE0D0(...);  // 0x00006FE0D0
intptr_t sub_006FE170(...);  // 0x00006FE170
intptr_t sub_00720190(...);  // 0x0000720190
intptr_t sub_00720310(...);  // 0x0000720310
intptr_t sub_00720340(...);  // 0x0000720340
intptr_t sub_005FE0E0(...);  // 0x00005FE0E0
intptr_t sub_005FE120(...);  // 0x00005FE120
intptr_t sub_0046A370(...);  // 0x000046A370
intptr_t sub_005FE170(...);  // 0x00005FE170
bool LookupWideAuthEntry(const wchar_t *key, uint32_t *value, uint32_t *count);  // 0x00463A30
void length_error__vtable_init_008B2BC6();                         // 0x008B2BC6
void sub_0040FFC0(void *vector, const void *value, uint32_t count);  // 0x0040FFC0
void sub_004696C0(void *object, void *a, void *b);                  // 0x004696C0
void sub_00469A80(void *object, void *a, void *b);                  // 0x00469A80
int32_t sub_00469890(void *object, int32_t one, const wchar_t *text);  // 0x00469890
void sub_00469C50(void *object, void *a, uint32_t b, uint32_t c);   // 0x00469C50
void sub_0047BB80(void *object, void *a);                           // 0x0047BB80
void sub_0047BAF0(void *vector);                                    // 0x0047BAF0
void sub_0046B410(void *object);                                    // 0x0046B410
void sub_004693F0(void *object, void *value);                       // 0x004693F0
void sub_00468F60(void *object);                                   // 0x00468F60
void sub_00802B60(void *object);                                   // 0x00802B60
void amcus_update_gate_00802B80(void *object);                      // 0x00802B80
int log_printf_va(int32_t level, const char *fmt, ...);          // 0x00830E90
void std_wstring_assign_0046A3B0(void *self, const void *source);      // 0x0046A3B0
void *DynamicCast(void *object, const void *sourceType, const void *targetType);  // 0x008F1CD2
void *sub_00484270(void *object);                                   // 0x00484270
void sub_00484360(void *sub, const char *text, int32_t a, uint8_t flag, int32_t b);  // 0x00484360
// --- this slice -----------------------------------------------------------
void PlayDataCopyFrom(PlayDataRecord *self, const PlayDataRecord *other);  // 0x00471760
uint32_t SaveAssetFile(void *saveTarget, void *assetOwner, const char *path);  // 0x00470F60
    }
}
