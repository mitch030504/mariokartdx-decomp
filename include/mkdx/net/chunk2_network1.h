// B17-net chunk2, part 1: shared views for the ShareK / WinHTTP cluster.
// Reconstructed from the lift only; every offset is the one the lift accesses.
#pragma once

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// MSVC std::string SSO layout as built inline by the lifted code (buffer,
// size, capacity; capacity 0xF means the 16-byte inline buffer is in use).
struct MsvcString {
    char buffer[16]; // +0x0
    u32 size;        // +0x10
    u32 capacity;    // +0x14
};

// Inner COM object reached through SharekObject::inner.
struct SharekInner {
    void** vtable; // +0x0
};

// Object owned by the ShareK manager; destroyed by ReleaseContentObject.
struct SharekObject {
    SharekInner* inner; // +0x0
    u8 flag_394;        // +0x394
};

// The manager singleton the ShareK methods run on (ECX is the manager).
struct ShareKManager {
    void ReportContentSyncResult(const char* name);
    bool ReplaceContentFile(const wchar_t* destPath, const wchar_t* sourcePath);
    void** CreateContentObject(void** out);
    void ReleaseContentObject(SharekObject** holder); // guest __stdcall, ret 4
    void InitializeHttpRequest();
    bool RemoveContentArchive();
    int ComputePercent();
    void PrepareComConnection();
    bool ReleaseComConnection();
    void NotifyModeChange(u16 mode);
    bool ClearContentValue();
    bool ReleaseContentString();
    long ConnectHttpSession(void** handle, const wchar_t* server);
    static void InitComStrings(ShareKManager* holder);
    static void InitComStringsAlt(ShareKManager* holder);
};

// ShareK network state object: mutexes plus the flags and counters they guard.
struct SharekNetworkState {
    void* handle_8;  // +0x8
    void* handle_78; // +0x78
    void* handle_84; // +0x84
    void* mutex_10;  // +0x10
    u32 mode_1C;     // +0x1C
    void* block_20;  // +0x20
    void* block_90;  // +0x90
    u32 field_94;    // +0x94
    u32 field_98;    // +0x98
    u32 field_9C;    // +0x9C
    u8 byte_A1;      // +0xA1
    u8 byte_A2;      // +0xA2
    u8 byte_A4;      // +0xA4
    void* mutex_C4;  // +0xC4
    void* mutex_CC;  // +0xCC
    void* mutex_D4;  // +0xD4
    void* mutex_DC;  // +0xDC
    void* mutex_E4;  // +0xE4
    void* mutex_EC;  // +0xEC
    void* mutex_F4;  // +0xF4
    void* mutex_FC;  // +0xFC
    void* mutex_104; // +0x104
    void* mutex_114; // +0x114
    void* mutex_11C; // +0x11C
    void* mutex_124; // +0x124

    bool CheckTestModeEvent();
    bool IsNetworkReady();
    void TraceModeChange(int mode);
    void Shutdown(int flag);
    bool SendHttpRequest(const wchar_t* headers, unsigned headersLength);
};

// WinHTTP session object used by ConnectHttpSession (EAX convention).
struct SharekHttpSession {
    void* session_0; // +0x0
    void* field_4;   // +0x4
    void* mutex_8;   // +0x8

    long Open(unsigned receiveTimeout, unsigned resolveTimeout);
};

// View of the object a ShareK manager method reads through ECX.
struct ShareKEngine {
    void* com;          // +0x0
    u32 divisor_28C;    // +0x28C
    u32 value_290;      // +0x290
    u8 flag_394;        // +0x394
    u8 byte_39B;        // +0x39B
    u16 word_39E;       // +0x39E
    u16 word_3C4;       // +0x3C4
};

// Import thunks, named after the PE import they hold (docs/validation/C12).
extern int (*g_waccess_s)(const wchar_t*, int);           // 0x009433D0
extern int (*g_wrename)(const wchar_t*, const wchar_t*);  // 0x009433CC
extern int (*g_wremove)(const wchar_t*);                  // 0x00943460
extern int (*g_sprintf)(char*, const char*, ...);         // 0x009434CC
extern unsigned int (*g_sysStringLen)(void*);            // 0x0094353C
extern void* (*g_sysAllocString)(const wchar_t*);        // 0x00943540
extern void (*g_sysFreeString)(void*);                    // 0x00943538
extern unsigned long (*g_waitForSingleObject)(void*, unsigned long); // 0x009431C0
extern long (*g_releaseMutex)(void*);                     // 0x00943180
extern void* (*g_winHttpConnect)(void*, const wchar_t*, unsigned short, void*); // 0x009436AC
extern int (*g_winHttpCloseHandle)(void*);                // 0x009436A8
extern void* (*g_winHttpOpen)(const wchar_t*, unsigned, const wchar_t*, const wchar_t*, unsigned); // 0x009436A4
extern int (*g_winHttpSetOption)(void*, unsigned, void*, unsigned); // 0x00943694
extern int (*g_winHttpSendRequest)(void*, const wchar_t*, unsigned, void*, unsigned, unsigned, void*); // 0x00943698
extern unsigned long (*g_getLastError)();                 // 0x009431DC
extern void (*g_free)(void*);                             // 0x00943480
extern void (*g_coUninitialize)();                        // 0x0094386C
extern int (*g_coInitialize)(void*);                      // 0x00943874
extern long (*g_coCreateInstance)(const void*, const void*, unsigned long, void*, void**); // 0x00943870
extern int g_liveBlockCount;                              // 0x00EAF02C
extern unsigned char* g_networkErrorLog;                  // 0x00EC2A0C
extern const char* g_msgNameTable[];                       // 0x00A94BC4
extern void* g_sharekErrorLog;                            // 0x00EC2A1C
extern float g_uint32ToFloatCorrection;                   // 0x00A17688 (4294967296.0f)
extern double g_percentFactor;                            // 0x00A178D0 (100.0)
