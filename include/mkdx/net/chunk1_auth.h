#pragma once
// chunk1_auth - B17-net chunk1 slice: ALL.Net authentication cluster.
// Objects, IAT slots and declarations for the reconstructed functions.
// Every member carries its object offset; every global its guest address.
#include <stddef.h>
#include <stdint.h>
namespace mkdx {
    namespace net {
class AllNetAuth;
// --- import pointers used by this slice (IAT slots) -----------------------
extern int (*g_strncpy)(char *dst, const char *src, size_t n);  // 0x00943470 MSVCR100!strncpy
extern void (*g_free)(void *p);                                 // 0x00943480 MSVCR100!free
extern int (*g_atoi)(const char *s);                            // 0x00943468 MSVCR100!atoi
extern char *(*g_strchr)(const char *s, int ch);                // 0x0094346C MSVCR100!strchr
extern int (*g_strcpy_s)(char *dst, size_t size, const char *src);  // 0x00943464 MSVCR100!strcpy_s
extern int (*g_getaddrinfo)(const char *node, const char *service,
                            const void *hints, void **result);  // 0x009436D0 WS2_32!getaddrinfo
extern void (*g_freeaddrinfo)(void *result);                    // 0x009436CC WS2_32!freeaddrinfo
extern int (*g_getnameinfo)(const void *addr, uint32_t addrlen, char *host,
                            uint32_t hostlen, char *serv, uint32_t servlen,
                            int flags);                         // 0x009436D8 WS2_32!getnameinfo
// --- direct callees implemented outside this batch -------------------------
int log_printf_va(const char *fmt, ...);                          // 0x00830E90
void log_enabled(int count);                                             // 0x00830D10
void *string_slot_reset(void *dst, const char *src);             // 0x004BAA80
void *memset(void *dst, int value, size_t n);                    // 0x008C6F7E
void *thunk_memcpy_008C6E50(void *dst, const void *src, size_t n);  // 0x008C6E50
bool net_state_active_3_8(void *state);                          // 0x004015C0
bool allnet_auth_state_get(void *state);                         // 0x00401660
void network_wsa_startup_0071BB10();                             // 0x0071BB10
void LogShellExecuteError();                                    // 0x0071C770
// --- guest data ------------------------------------------------------------
extern uint32_t g_liveBlockCount;  // 0x00EAF02C live guest block counter
extern void *g_messageSystem;      // 0x00AAAC3C error/message queue owner
extern uint32_t g_netBootSlot;     // 0x00EC2A00 boot/net slot object
extern uint32_t g_netAux;         // 0x00EC2A04 auxiliary net object
extern uint32_t g_netAux2;        // 0x00EC2A0C auxiliary net object 2
extern uint32_t (*g_waitForSingleObject)(uint32_t handle, uint32_t ms);  // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(uint32_t mutex);  // 0x00943180 KERNEL32!ReleaseMutex
extern AllNetAuth *g_allNetAuth;  // 0x00EC29FC ALL.Net auth singleton
// Boot/network state object behind 0x00EC2A08 (fields by offset only; the
// owning class is outside this batch).
class NetworkBootState {
public:
    uint8_t byte_198;  // +0x198
};
extern NetworkBootState *g_networkBootState;  // 0x00EC2A08
// Sequence-manager view used for the auth tick throttle.
class SequenceManagerView {
public:
    uint32_t sequenceId_3C;  // +0x3C current sequence id
};
extern SequenceManagerView *g_sequenceManager;  // 0x00EAEE58
// --- object views ----------------------------------------------------------
// Connection object at AllNetAuth::connection_04. Its vtable slots are the
// only things this batch reaches; slot byte offset = vtable index * 4.
class AllNetAuthConnection {
public:
    uint32_t Query(uint32_t *buffer) const;      // slot +0x24 (9): fills the 0xD0-byte buffer
    void Slot30() const;                        // slot +0x30 (12)
    void Slot34() const;                        // slot +0x34 (13)
    uint32_t Slot38(uint32_t *buffer) const;     // slot +0x38 (14): result code + buffer
    void Slot3C() const;                        // slot +0x3C (15)
    uint32_t Slot28(uint32_t arg) const;         // slot +0x28 (10)
    uint32_t Slot48() const;                    // slot +0x48 (18)

    void **vtable_00;  // +0x0
};
// ALL.Net auth object (extends the base batch's allnet_auth.h view).
// Buffers are named by offset; string blocks are char storage that the
// constructors zero as dwords (words_* views).
class AllNetAuth {
public:
    void InitState();              // 0x004615E0
    void InitFromArg(uint8_t arg);  // 0x00461810
    void Update();                 // 0x00461890
    void RefreshStrings();         // 0x004619D0
    uint32_t DispatchPlaceIdState();  // 0x00461EE0
    void HandlePlaceIdStep1();      // 0x00462130
    void HandlePlaceIdStep2();      // 0x00462360
    void HandlePlaceIdStep3();      // 0x00462510
    void HandlePlaceIdStep4();      // 0x004626E0
    bool IsResultPending();         // 0x00462040 (base batch)
    bool GetHopNumReady();         // 0x00463820
    char *buf_57A_chars();         // +0x57A dword block viewed as characters
    char *buf_99A_chars();         // +0x99A dword block viewed as characters
    bool CompareAuthString30();    // 0x00462890
    bool CompareAuthString40();    // 0x00462900
    char *SelectAuthString();      // 0x00462AF0
    bool AuthStringMatches();      // 0x00462DD0
    uint32_t ResolveAddress();     // 0x00462BB0

    uint8_t byte_00;                      // +0x0 active flag
    uint32_t state_00;                    // +0x0 auth state id (dword view of byte_00)
    AllNetAuthConnection *connection_04;  // +0x4 connection object
    uint32_t result_04;                   // +0x4 result code (dword view of connection_04)
    uint16_t word_08;                     // +0x8 low byte is a state flag
    uint8_t flag_08;                      // +0x8 byte view of word_08
    uint8_t byte_0A;                      // +0xA
    uint32_t field_0C;                    // +0xC tick counter
    uint32_t field_10;                    // +0x10
    uint32_t field_14;                    // +0x14
    uint32_t field_1C;                    // +0x1C
    uint32_t field_20;                    // +0x20 previous state
    uint32_t field_24;                    // +0x24
    uint32_t field_28;                    // +0x28
    uint32_t field_2C;                    // +0x2C
    uint32_t field_30;                    // +0x30
    uint32_t field_38;                    // +0x38
    uint32_t field_3C;                    // +0x3C
    uint8_t byte_60;                      // +0x60
    uint32_t field_64;                    // +0x64
    char buf_078[0x101];                  // +0x78
    char buf_179[0x101];                  // +0x179
    char buf_27A[0x100];                  // +0x27A
    char buf_37A[0x100];                  // +0x37A
    char buf_47A[0x80];                   // +0x47A
    char buf_4FA[0x80];                   // +0x4FA
    uint32_t words_57A[8];                // +0x57A (0x20 bytes)
    char buf_59A[0x100];                  // +0x59A
    char buf_69A[0x100];                  // +0x69A
    char buf_79A[0x100];                  // +0x79A
    char buf_89A[0x100];                  // +0x89A
    char buf_4C[0x10];                    // +0x4C
    char buf_9A6[0x20];                   // +0x9A6
    uint32_t words_99A[15];               // +0x99A (0x3C bytes)
    char buf_9C6[0x10];                   // +0x9C6
    uint8_t byte_9D5;                    // +0x9D5
    char buf_9D6[0x100];                  // +0x9D6
    char buf_AD6[0x100];                  // +0xAD6
    uint32_t field_BD8;                   // +0xBD8
};
// Guest-side address-info records (Windows 32-bit layout).
struct GuestAddrinfo {
    int32_t ai_flags;       // +0x0
    int32_t ai_family;      // +0x4
    int32_t ai_socktype;    // +0x8
    int32_t ai_protocol;    // +0xC
    uint32_t ai_addrlen;    // +0x10
    char *ai_canonname;     // +0x14
    void *ai_addr;          // +0x18
    GuestAddrinfo *ai_next; // +0x1C
};
struct GuestSockaddrIn {
    uint16_t sin_family;  // +0x0
    uint16_t sin_port;    // +0x2
    uint8_t sin_addr[4];  // +0x4
    uint8_t sin_zero[8];  // +0x8
};
// --- helpers of the auth string block --------------------------------------
void *AmuUpdaterCopyRecord(AllNetAuth *target);   // 0x00462A90
void *AmuUpdaterCopyRecord2(AllNetAuth *target);  // 0x00462B50
bool LastAuthFileReady(uint32_t owner);           // 0x00462E60
// --- AMCUS result getters (other slices' names, kept for consistency) ------
uint32_t AmcusQueryResult0();  // 0x004629D0
uint32_t AmcusQueryResult1();  // 0x00462A30
uint32_t AmcusQueryResult2();  // 0x00462970
// --- hop-number helper pair ------------------------------------------------
bool GetHopNumState(AllNetAuth *self);   // 0x00463520
// Object waited on and released by 0x00463820 (vtable slot 0).
class NetHopObject {
public:
    void Release(bool destroying);  // vtable slot 0

    uint32_t handle_04;  // +0x4
    uint32_t field_08;   // +0x8
    uint8_t byte_11;     // +0x11
    uint8_t byte_14;     // +0x14
    uint32_t field_118;  // +0x118
};
void NetAuxRun(uint32_t object, uint32_t a, uint32_t b);  // 0x004681D0
// Slot target reached through the active-slot +0x10 pointer.
class NetSlotTarget {
public:
    uint32_t field_24;  // +0x24 wide-string image
    uint32_t field_34;  // +0x34 count of valid units
    uint32_t handle_D4;  // +0xD4 mutex handle
};
// --- auth polling ----------------------------------------------------------
void PollAuthState();                       // 0x004614B0
void ErrorQueueEmit(void *queue, uint32_t code);  // 0x006095C0
// --- clFileSaveSystem auth-file helpers -----------------------------------
class FileSaveSystemView {
public:
    uint32_t slot_00;  // +0x0 vtable or first handle
};
void FileSaveVtableInitA(FileSaveSystemView *fs);   // 0x008504D0
void FileSaveVtableInitB(FileSaveSystemView *fs);   // 0x00850560
void StringResetSmall(void *string);                // 0x00850650
uint32_t AssetLoaderHelper();                      // 0x00850AA0
void LoadAuthFile(FileSaveSystemView *fs);          // 0x00850920
void SaveAuthBlocks(FileSaveSystemView *fs);        // 0x00850A20
void FileSaveSystemUpdate(uint32_t object);  // 0x00852F20
void StlRuntimePair(uint32_t a, uint32_t b);        // 0x004B6870
void InitStringFromLiteral(void *slot, const char *text);  // 0x00404BA0
extern int64_t (*g_time64)(int64_t *out);           // 0x009433AC MSVCR100!_time64
extern uint32_t g_fileSystemObject;                 // 0x00EC29F8
uint32_t AmidInfoMember2(uint32_t object);  // 0x00608840
void SaveAuthFileA(void *owner);  // 0x00462E60
void SaveAuthFileB(void *owner);  // 0x004630F0
void ResetAuthFile();            // 0x00463320
// --- string literals used as format/message sources ------------------------
extern const char msg_99BFA0[];  // 0x0099BFA0
extern const char msg_99BFC8[];  // 0x0099BFC8
extern const char msg_9B0810[];  // 0x009B0810
extern const char msg_9B0818[];  // 0x009B0818
extern const char msg_9B0820[];  // 0x009B0820
extern const char msg_9B0828[];  // 0x009B0828
extern const char msg_9B0834[];  // 0x009B0834
extern const char msg_9B0840[];  // 0x009B0840
extern const char msg_9B0850[];  // 0x009B0850
extern const char msg_9B0860[];  // 0x009B0860
extern const char msg_9B0870[];  // 0x009B0870
extern const char msg_9B0880[];  // 0x009B0880
extern const char msg_9B088C[];  // 0x009B088C
extern const char msg_9B0898[];  // 0x009B0898
extern const char msg_9B08A8[];  // 0x009B08A8
extern const char msg_9B0918[];  // 0x009B0918
extern const char msg_9B0960[];  // 0x009B0960
extern const char msg_9B09D0[];  // 0x009B09D0
extern const char msg_9B0A40[];  // 0x009B0A40
extern const char msg_9B0A88[];  // 0x009B0A88
extern const char msg_9B0AD0[];  // 0x009B0AD0
extern const char msg_9B0B18[];  // 0x009B0B18
extern const char msg_9B0B88[];  // 0x009B0B88
extern const char msg_9B0DE4[];  // 0x009B0DE4
extern const char msg_99BFF4[];  // 0x0099BFF4
extern const char msg_9B0BD0[];  // 0x009B0BD0
extern const char msg_9B0BD8[];  // 0x009B0BD8
extern const char msg_9B0C04[];  // 0x009B0C04
extern const char msg_9B0C44[];  // 0x009B0C44
extern const char msg_9B0C54[];  // 0x009B0C54
extern const char msg_9B0C64[];  // 0x009B0C64
extern const char msg_99BF50[];  // 0x0099BF50
extern const char msg_99BF78[];  // 0x0099BF78
    }
}
