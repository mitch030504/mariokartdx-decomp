// ---------------------------------------------------------------------------
// LogBasic.cpp - xelib logging core, reconstructed from the lift.
//
// Group LogBasic (11 functions): 00401100, 00625A00, 00625A60, 0076EEE0,
// 0076F843, 0076F845, 007702E0, 00854B40, 00867180, 00868C70, 00868CB0.
// Each function carries its guest VA; the lift stays in ../lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "LogBasic.h"
namespace mkdx {
int32_t g_liveBlockCount = 0;             // 0x00EAF02C
    namespace xelib {
void *const g_vtableLogBasic = reinterpret_cast<void *>(0x00A11DF4);
void *const g_vtableLogWinDebugger = reinterpret_cast<void *>(0x00A11D64);
void *const g_vtableMutex = reinterpret_cast<void *>(0x00A111E8);
void *g_logInitMutex = nullptr;           // 0x00EAEF5C
void *g_logFileName = nullptr;            // 0x00EAEF58
uint8_t g_logInitFlag = 0;                // 0x00EC5124
int32_t g_logSubsystemInit = 0;           // 0x00EC3858
LogWindowsDebugger *g_logDebugger = nullptr; // 0x00EC3860
int32_t g_debugOutputInit = 0;            // 0x00EC51DC
void *g_debugOutputObject = nullptr;      // 0x00EC5104
uint8_t g_debugOutputState = 0;           // 0x00EC5108
uint8_t g_shutdownFlag = 0;               // 0x00EAEF4A
void *g_objEAD0AC = nullptr;              // 0x00EAD0AC
// Teardown globals (see the header for the release mechanism of each).
void *g_objEED0 = nullptr;      // 0x00EAEED0
void *g_objEC3834 = nullptr;    // 0x00EC3834
void *g_objEC3758 = nullptr;    // 0x00EC3758
void *g_objEEC4 = nullptr;      // 0x00EAEEC4
void *g_sceneManager = nullptr; // 0x00EAEE6C
void *g_objEAEE70 = nullptr;    // 0x00EAEE70
void *g_objEAEEB8 = nullptr;    // 0x00EAEEB8
void *g_objEAEE5C = nullptr;    // 0x00EAEE5C
void *g_objEAED9C = nullptr;    // 0x00EAED9C
void *g_objEAEDA0 = nullptr;    // 0x00EAEDA0
void *g_objEAEDA4 = nullptr;    // 0x00EAEDA4
void *g_objEC2A40 = nullptr;    // 0x00EC2A40
void *g_objEC387C = nullptr;    // 0x00EC387C
void *g_objEC2A34 = nullptr;    // 0x00EC2A34
void *g_objEC29F4 = nullptr;    // 0x00EC29F4
void *g_objEC372C = nullptr;    // 0x00EC372C
void *g_objEC3744 = nullptr;    // 0x00EC3744
void *g_objEC29C8 = nullptr;    // 0x00EC29C8
void *g_objEC2A04 = nullptr;    // 0x00EC2A04
void *g_objEC2A10 = nullptr;    // 0x00EC2A10
void *g_objEC29FC = nullptr;    // 0x00EC29FC
void *g_objEC3880 = nullptr;    // 0x00EC3880
void *g_objEC3844 = nullptr;    // 0x00EC3844
void *g_objEC29F8 = nullptr;    // 0x00EC29F8
void *g_taskManager = nullptr;  // 0x00EC3740
void *g_stateGate = nullptr;    // 0x00EC374C
void *g_netSyncObject = nullptr; // 0x00EC3750
void *g_objEC375C = nullptr;    // 0x00EC375C
void *g_objEAF49C = nullptr;    // 0x00EAF49C
void *g_objEC29D4 = nullptr;    // 0x00EC29D4
void *g_objEC29BC = nullptr;    // 0x00EC29BC
void *g_objEC29C0 = nullptr;    // 0x00EC29C0
void *g_objEAF4DC = nullptr;    // 0x00EAF4DC
void *g_objEAF4E0 = nullptr;    // 0x00EAF4E0
void *g_objEAF4E4 = nullptr;    // 0x00EAF4E4
void *g_objEAEE7C = nullptr;    // 0x00EAEE7C
void *g_objEAEEA4 = nullptr;    // 0x00EAEEA4
void *g_objEAEE68 = nullptr;    // 0x00EAEE68
void *g_objEAEE9C = nullptr;    // 0x00EAEE9C
void *g_objEC29D0 = nullptr;    // 0x00EC29D0
void *g_objEC2A08 = nullptr;    // 0x00EC2A08
void *g_objEC3728 = nullptr;    // 0x00EC3728
void *g_objEC3738 = nullptr;    // 0x00EC3738
void *g_objEC3734 = nullptr;    // 0x00EC3734
void *g_objEC2A14 = nullptr;    // 0x00EC2A14
void *g_objEC2A20 = nullptr;    // 0x00EC2A20
void *g_objEC2A24 = nullptr;    // 0x00EC2A24
void *g_objEC2A28 = nullptr;    // 0x00EC2A28
void *g_objAAAC64 = nullptr;    // 0x00AAAC64
void *g_objEC2A0C = nullptr;    // 0x00EC2A0C
void *g_objEC2A1C = nullptr;    // 0x00EC2A1C
void *g_objEC2A18 = nullptr;    // 0x00EC2A18
void *g_objEC2A00 = nullptr;    // 0x00EC2A00
void *g_objEC3730 = nullptr;    // 0x00EC3730
void *g_objAAAC3C = nullptr;    // 0x00AAAC3C
void *g_objEC29F0 = nullptr;    // 0x00EC29F0
void *g_objEC29EC = nullptr;    // 0x00EC29EC
void *g_objEAEF44 = nullptr;    // 0x00EAEF44
// ---------------------------------------------------------------------------
// xelib::Mutex (vtable 0x00A111E8)
// ---------------------------------------------------------------------------
Mutex::Mutex() : handle(nullptr) {}
Mutex::~Mutex() { if (handle) CloseHandle(handle); }
void Mutex::Lock() { if (handle) WaitForSingleObject(handle, 0xFFFFFFFF); }
void Mutex::Unlock() { if (handle) ReleaseMutex(handle); }
void Mutex::Slot0() {}
// ===========================================================================
// OLE-backed log sink (owner of 0x00401100's fields)
// ===========================================================================
// The object released by 0x00401100 keeps a COM object at +0x04 (released
// through its vtable), a COM-initialisation flag at +0x00 and two heap blocks
// at +0x28/+0x2C. The class name is descriptive: no RTTI was recovered.
class LogSinkOle {
public:
    ~LogSinkOle();                    // 0x00401100

    uint8_t comInitialized;           // +0x00  CoUninitialize when == 1
    uint8_t pad01[3];
    void *stream;                     // +0x04  COM object (vtable slot 2 released)
    uint8_t pad08[0x20];
    void *buffer28;                   // +0x28
    void *buffer2C;                   // +0x2C
};
// 0x00401100 - destructor of the OLE log sink. Releases the COM object,
// uninitialises COM when the object owns the initialisation, then frees the
// two heap blocks. ABI: the object is the only stack argument (ret 4).
// @lift 00401100
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class LogSinkOle
// @branches 4
// @indirect 4
// @extra 0x00 (the lift reads [esi] with no explicit +0x00 displacement)
LogSinkOle::~LogSinkOle()
{
    if (stream != nullptr)
        VCall(stream, 2); // vtable +0x08
    if (comInitialized == 1)
        CoUninitialize();              // 0x0094386C
    if (buffer2C != nullptr) {
        --g_liveBlockCount;            // 0x00EAF02C
        GameFreeNoCount(buffer2C);     // 0x00943480
    }
    if (buffer28 != nullptr) {
        --g_liveBlockCount;
        GameFreeNoCount(buffer28);
    }
}
// ===========================================================================
// Stream object with two heap buffers (0x00625A00) and the record-slot
// block it owns (0x00625A60)
// ===========================================================================
class StreamObject {
public:
    void *Destroy();                  // 0x00625A00

    uint8_t pad00[0x1DC];
    void *buffer1DC;                  // +0x1DC
    void *buffer1E0;                  // +0x1E0
};
// 0x00625A00 - release both buffers and the object itself. ABI: this in ESI,
// no stack argument, returns this (like a deleting destructor without the
// delete flag).
// @lift 00625A00
// @this esi
// @class StreamObject
// @branches 2
// @indirect 3
void *StreamObject::Destroy()
{
    if (buffer1DC != nullptr) {
        --g_liveBlockCount;
        GameFreeNoCount(buffer1DC);    // 0x00943480
        buffer1DC = nullptr;
    }
    if (buffer1E0 != nullptr) {
        --g_liveBlockCount;
        GameFreeNoCount(buffer1E0);
        buffer1E0 = nullptr;
    }
    --g_liveBlockCount;
    GameFreeNoCount(this);
    return this;
}
// 0x00625A60 - free a 0x14 x 2 block of pointers. The live-block counter is
// cached in a register for the whole loop and written back once (the lift
// keeps ebx across both loops). ABI: block in EAX.
// @lift 00625A60
// @this none   (eax = the block; it is not a class object)
// @branches 3
// @indirect 1
void ReleasePointerBlock(void **slots)
{
    int32_t live = g_liveBlockCount;   // 0x00EAF02C cached in ebx
    for (int row = 0x14; row != 0; --row) {
        for (int i = 0; i < 2; ++i) {
            void *p = *slots;
            if (p != nullptr) {
                --live;
                GameFreeNoCount(p);    // 0x00943480
                *slots = nullptr;
            }
            ++slots;
        }
    }
    g_liveBlockCount = live;
}
// ===========================================================================
// Log initialisation (0x0076EEE0) and its tail (0x0076F843/0x0076F845)
// ===========================================================================
void fn_0076EE90();   // 0x0076EE90
void fn_0076EDE0(void *); // 0x0076EDE0
void fn_0076F8CE();   // 0x0076F8CE
void fn_0076F900();   // 0x0076F900
void *fn_0076FAC0(void *); // 0x0076FAC0
void fn_00770600(const char *); // 0x00770600
// 0x0076EEE0 builds the process-wide logger: it allocates the 0x10-byte
// LogWindowsDebugger (mutex at +4), stores it in [0x00EC3860], creates the
// named mutex whose handle is [0x00EAEF5C], derives the log path from the
// module path (std::string temporaries on a 0x226C-byte frame), registers the
// atexit hook 0x00942600 and opens the log file.
// The inlined std::string plumbing is folded into named string operations
// here; the exact frame-slot dance stays in the lift.
// @lift 0076EEE0
// @this none   (several objects are built; there is no single this register)
// @branches 46
// @indirect 28
void InitializeLogSubsystem(const char *modulePath)
{
    StackProbe(0x226C);                        // 0x008C70A0

    g_logInitFlag = 1;                         // 0x00EC5124
    LogWindowsDebugger *debugger =
        static_cast<LogWindowsDebugger *>(GameNew(0x10)); // 0x00830CA0
    if (debugger != nullptr) {
        // Inlined LogBasic + LogWindowsDebugger ctor (corpus: factory 0076EEE0).
        *(void **)debugger = g_vtableLogBasic;  // 0x00A11DF4
        MutexConstruct(&debugger->mutex);       // 0x0084BCC0
        debugger->pending = 0;                 // +0x0C
        *(void **)debugger = g_vtableLogWinDebugger; // 0x00A11D64
    }
    g_logInitFlag = 0;

    // Debugger singleton with its atexit hook (0x00942600).
    if ((g_logSubsystemInit & 1) == 0) {
        g_logSubsystemInit |= 1;               // 0x00EC3858
        g_logDebugger = nullptr;               // 0x00EC3860
        FsRegisterFunction(Fn942600);          // 0x008C6AED
    }
    if (g_logDebugger != debugger) {
        if (g_logDebugger != nullptr)
            VCallDelete(g_logDebugger, 0); // slot 0
        g_logDebugger = debugger;
    }

    // Log mutex (named, already-existing is not an error).
    GuestString logPath = {};
    StringAssign(&logPath, "", 0);             // 0x00404BA0 (empty literal)
    g_logFileName = &logPath;                 // 0x00EAEF58 = the path string
    // Inlined std::string destructor: free the heap block and reset to SSO.
    auto releaseString = [](GuestString &str) {
        if (str.hasHeapStorage()) {
            --g_liveBlockCount;               // 0x00EAF02C
            GameFreeNoCount(str.heapData());   // 0x00943480
        }
        str.reset();
    };
    g_logInitMutex = CreateMutexW(nullptr, 1, L""); // 0x00943184
    if (GetLastError() == 0xB7) {              // ERROR_ALREADY_EXISTS
        ReleaseMutex(g_logInitMutex);          // 0x00943180
        CloseHandle(g_logInitMutex);          // 0x009431A4
        fn_0076EE90();                        // 0x0076EE90
        fn_0076F8CE();                        // 0x0076F8CE
        return;
    }

    // Module path and its directory (the two shared_ptr-style temporaries).
    GuestString module = {};
    BuildModulePath(&module);                 // 0x00771F30
    {
        int32_t slash = PathFindLast(&module, '\\'); // 0x00772B00
        GuestString dir = {};
        StringOp4285C0(&dir, &module);         // 0x004285C0
        StringCompare(&dir, &module);          // 0x008B3B8E
        SharedPtrCopy(&dir, &module);          // 0x008B2F71
        SharedPtrRelease(&dir);               // 0x008B2F99
        (void)slash;
    }

    // Fixed buffers for the path, widened for the Win32 file APIs.
    char narrowPath[0x103];
    strncpy(narrowPath, module.c_str(), 0x103); // 0x00943470
    wchar_t widePath[0x104];
    MultiByteToWideChar(0xFDE9, 0, narrowPath, -1, widePath, 0x104); // 0x009431EC
    wcstombs_s(nullptr, narrowPath, 0x104, widePath, 0);            // 0x00943354

    // Log file name.
    GuestString logName = {};
    strncpy(narrowPath, modulePath, 0x1FFF);   // 0x00943470
    StringAppend(&logName, "", 0);             // 0x00404690
    StringAssign(&logName, "", 0);             // 0x00404BA0
    StringAssign(&logName, "", 0);             // 0x00404BA0
    FormatString(&logName, "");                // 0x008C6F7E
    StringAppend(&logName, "", 0);             // 0x00404690
    StringAppendChar(&logName, '\0');          // 0x004BBB80
    StringSearch47BCE0(&logName, "", 0);       // 0x0047BCE0
    StringSubstr47D450(&logName, 0, 0);        // 0x0047D450
    StringAssignRange4BC560(&logName, nullptr, 0); // 0x004BC560
    fn_0076EDE0(&logName);                    // 0x0076EDE0

    // Final path and the container destructors.
    GuestString finalPath = {};
    StringAssign(&finalPath, "", 0);           // 0x00404BA0
    ModuleNameGet(&finalPath);                // 0x00806010
    StringAppend(&finalPath, "", 0);           // 0x00404690

    fn_0076F900();
    signal(0x16, reinterpret_cast<void *>(Fn625D90));  // 0x00943338
    signal(8, reinterpret_cast<void *>(Fn625D90));
    signal(4, reinterpret_cast<void *>(Fn625D90));
    signal(0xB, reinterpret_cast<void *>(Fn625D90));

    StreamObject *stream = static_cast<StreamObject *>(GameNew(0x20)); // 0x00830CA0
    if (stream != nullptr)
        stream = static_cast<StreamObject *>(fn_0076FAC0(stream));
    fn_00770600(modulePath);                  // 0x00770600

    releaseString(finalPath);
    releaseString(logName);
    ReleaseLogDebugger(stream, &logPath);    // tail jump 0x0076F845
}
// 0x0076F843 - two-byte entry (xor ebx, ebx) that falls into 0x0076F845.
// @lift 0076F843
// @this none
// @fragment 0076F845   (the extent continues inside 0x0076F845; checked by hand)
void ReleaseLogDebuggerInit()
{
    uint32_t zero = 0;                        // xor ebx, ebx
    (void)zero;
    // Falls into 0076F845, which continues on the caller's frame.
    ReleaseLogDebugger(nullptr, nullptr);
}
// 0x0076F845 - release the global log mutex and the logger object, then
// destroy the path string on the shared frame. Ends by tail-jumping into
// 0x0076F8CE.
// @lift 0076F845
// @this none   (releases globals plus frame locals of 0x0076EEE0)
// @branches 2
// @indirect 4
void ReleaseLogDebugger(StreamObject *logger, GuestString *path)
{
    void *mutex = g_logInitMutex;              // 0x00EAEF5C
    g_logFileName = nullptr;                  // 0x00EAEF58
    ReleaseMutex(mutex);                      // 0x00943180
    CloseHandle(g_logInitMutex);              // 0x009431A4

    // Logger object at [ebp-0x21A4] (last allocation of 0x0076EEE0).
    if (logger != nullptr) {
        LogFlushHelper();                     // 0x007702E0
        --g_liveBlockCount;
        GameFreeNoCount(logger);              // 0x00943480
    }
    // Path string at [ebp-0x2030]: free the heap block when not SSO.
    if (path != nullptr && path->hasHeapStorage()) {
        --g_liveBlockCount;
        GameFreeNoCount(path->heapData());
    }
    fn_0076EE90();
    fn_0076F8CE();
}
// ===========================================================================
// Global teardown (0x007702E0) and the release pass it calls (0x00867180)
// ===========================================================================
void fn_007BD8C0(void *);  // 0x007BD8C0  clSceneManager::ReleaseResources (pilot)
void fn_0069EA20(void *);  // 0x0069EA20
void fn_007721A0(void *);  // 0x007721A0
void fn_0076ED40(void *);  // 0x0076ED40
void fn_00802900(void *);  // 0x00802900
void fn_007720C0(void *);  // 0x007720C0
void fn_00772030(void *);  // 0x00772030
void fn_00771E70(void);    // 0x00771E70
void fn_00404E60(void);    // 0x00404E60
void fn_00847280(void *);  // 0x00847280
void fn_0084A630(void *);  // 0x0084A630
void fn_00852E70(void);    // 0x00852E70
void fn_008672F0(void *); // 0x008672F0
void fn_00855660(void *); // 0x00855660
void fn_00873650(void *); // 0x00873650
void fn_00867330(void *); // 0x00867330
void fn_008673B0(void *); // 0x008673B0
// 0x007702E0 releases the process-wide singletons in a fixed order and sets
// the shutdown flag [0x00EAEF4A] = 1 at the end.
// @lift 007702E0
// @this none
// @branches 30
// @indirect 22
void LogFlushHelper()
{
    if (g_objEED0 != nullptr) {                // 0x00EAEED0
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_objEED0) + 0x18) = 1;
        VCallDelete(g_objEED0, 0); // vtable slot 0
    }
    if (g_objEC3834 != nullptr)
        VCallDelete(g_objEC3834, 0); // not nulled (preserved)
    if (g_objEC3758 != nullptr)
        VCallDelete(g_objEC3758, 0);

    if (g_objEEC4 != nullptr) {                // 0x00EAEEC4: {inner}
        void *inner = *static_cast<void **>(g_objEEC4);
        if (inner != nullptr) {
            GameFree(inner);
            *static_cast<void **>(g_objEEC4) = nullptr;
        }
        GameFree(g_objEEC4);
        g_objEEC4 = nullptr;
    }

    if (g_sceneManager != nullptr) {          // 0x00EAEE6C
        fn_007BD8C0(g_sceneManager);          // 0x007BD8C0
        GameFree(g_sceneManager);
        g_sceneManager = nullptr;
    }
    if (g_objEAEE70 != nullptr) {             // 0x00EAEE70
        VCallDelete(g_objEAEE70, 0);
        g_objEAEE70 = nullptr;
    }
    if (g_objEAEEB8 != nullptr) {             // 0x00EAEEB8
        --g_liveBlockCount;                   // 0x00EAF02C
        GameFreeNoCount(g_objEAEEB8);
        g_objEAEEB8 = nullptr;
    }
    if (g_objEAEE5C != nullptr) {             // 0x00EAEE5C
        fn_0069EA20(g_objEAEE5C);
        GameFree(g_objEAEE5C);
        g_objEAEE5C = nullptr;
    }
    if (g_objEAED9C != nullptr) {             // 0x00EAED9C
        static_cast<StreamObject *>(g_objEAED9C)->Destroy(); // 0x00625A00
        g_objEAED9C = nullptr;
    }
    if (g_objEAEDA0 != nullptr) {             // 0x00EAEDA0
        GameFree(g_objEAEDA0);
        g_objEAEDA0 = nullptr;
    }
    if (g_objEAEDA4 != nullptr) {             // 0x00EAEDA4
        ReleasePointerBlock(static_cast<void **>(g_objEAEDA4)); // 0x00625A60
        GameFree(g_objEAEDA4);
        g_objEAEDA4 = nullptr;
    }
    if (g_objEC2A40 != nullptr) {             // 0x00EC2A40
        fn_007721A0(g_objEC2A40);
        g_objEC2A40 = nullptr;
    }
    if (g_objEC387C != nullptr) {             // 0x00EC387C
        fn_0076ED40(g_objEC387C);
        GameFree(g_objEC387C);
        g_objEC387C = nullptr;
    }
    if (g_objEC2A34 != nullptr) {             // 0x00EC2A34
        VCallDelete(*reinterpret_cast<void **>(g_objEC2A34), 0);
        g_objEC2A34 = nullptr;
    }
    if (g_objEC29F4 != nullptr) {             // 0x00EC29F4
        VCallDelete(*reinterpret_cast<void **>(g_objEC29F4), 3);
        g_objEC29F4 = nullptr;
    }
    if (g_objEC372C != nullptr) {             // 0x00EC372C
        void *inner = *reinterpret_cast<void **>(g_objEC372C);
        if (inner != nullptr) {
            VCall(inner, 2);     // slot 2
            inner = *reinterpret_cast<void **>(g_objEC372C);
            if (inner != nullptr)
                VCallDelete(inner, 0);
        }
        GameFree(g_objEC372C);
        g_objEC372C = nullptr;
    }
    if (g_objEC3744 != nullptr) {             // 0x00EC3744
        VCallDelete(*reinterpret_cast<void **>(g_objEC3744), 0);
        g_objEC3744 = nullptr;
    }

    if (g_objEC29C8 != nullptr &&
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_objEC29C8) + 0x35) != 0) {
        if (g_objEC2A04 != nullptr &&
            *reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(*reinterpret_cast<void **>(g_objEC2A04)) + 0xCDC) == 0) {
            if (g_objEC2A10 != nullptr) {
                fn_00802900(g_objEC2A10);    // 0x00802900
                GameFree(g_objEC2A10);
                g_objEC2A10 = nullptr;
            }
        }
    }
    if (g_objEC29FC != nullptr) {             // 0x00EC29FC
        LogSinkOle *sink = static_cast<LogSinkOle *>(g_objEC29FC);
        sink->~LogSinkOle();                 // 0x00401100
        GameFree(sink);
    }
    if (g_objEC3880 != nullptr) {             // 0x00EC3880
        fn_007720C0(g_objEC3880);
        g_objEC3880 = nullptr;
    }
    if (g_objEC29C8 != nullptr) {             // 0x00EC29C8
        fn_00772030(g_objEC29C8);
        g_objEC29C8 = nullptr;
    }
    fn_00404E60();                           // 0x00404E60 render teardown
    if (g_objEC3844 != nullptr) {             // 0x00EC3844
        VCallDelete(g_objEC3844, 0);
        g_objEC3844 = nullptr;
    }
    ShutdownLogObjects();                    // 0x00867180
    if (g_objEC29F8 != nullptr) {             // 0x00EC29F8
        fn_00852E70();
        GameFree(g_objEC29F8);
        g_objEC29F8 = nullptr;
    }
    fn_00771E70();                           // 0x00771E70
    g_objEAD0AC = nullptr;                   // 0x00EAD0AC
    g_shutdownFlag = 1;                      // 0x00EAEF4A
}
// 0x00867180 - second release pass: logging mutex, signal handlers and the
// remaining debug objects. Returns 1 (al = 1).
// @lift 00867180
// @this none
// @branches 13
// @indirect 10
bool ShutdownLogObjects()
{
    if (g_taskManager != nullptr)             // 0x00EC3740
        VCallDelete(g_taskManager, 0);
    if (g_objEC375C != nullptr)               // 0x00EC375C
        VCallDelete(g_objEC375C, 0);
    g_taskManager = nullptr;

    void *block = g_objEAF49C;                // 0x00EAF49C
    g_objEC375C = nullptr;
    if (block != nullptr) {
        fn_00847280(block);                  // 0x00847280
        --g_liveBlockCount;                  // 0x00EAF02C
        GameFreeNoCount(block);
        g_objEAF49C = nullptr;
    }
    if (g_objEC29D4 != nullptr) {             // 0x00EC29D4
        void *inner = *static_cast<void **>(g_objEC29D4);
        if (inner != nullptr)
            fn_0084A630(inner);              // 0x0084A630
        GameFree(g_objEC29D4);
    }
    if (g_stateGate != nullptr) {             // 0x00EC374C
        void *obj = *static_cast<void **>(g_stateGate);
        if (obj != nullptr)
            VCall(obj, 4);         // slot at +0x10
        obj = *static_cast<void **>(g_stateGate);
        if (obj != nullptr)
            VCallDelete(obj, 0);
        GameFree(g_stateGate);
    }
    g_objEC29D4 = nullptr;
    g_stateGate = nullptr;

    if (g_objEC29BC != nullptr) {
        fn_00855660(g_objEC29BC);            // 0x00855660
        GameFree(g_objEC29BC);
        g_objEC29BC = nullptr;
    }
    if (g_objEC29C0 != nullptr) {
        fn_008672F0(g_objEC29C0);            // 0x008672F0
        g_objEC29C0 = nullptr;
    }
    if (g_objEAF4DC != nullptr) {
        fn_00873650(g_objEAF4DC);            // 0x00873650
        GameFree(g_objEAF4DC);
        g_objEAF4DC = nullptr;
    }
    if (g_objEAF4E0 != nullptr) {
        fn_00867330(g_objEAF4E0);            // 0x00867330
        g_objEAF4E0 = nullptr;
    }
    if (g_objEAF4E4 != nullptr) {
        fn_008673B0(g_objEAF4E4);            // 0x008673B0
        g_objEAF4E4 = nullptr;
    }
    return true;                              // mov al, 1
}
// ===========================================================================
// Generic list of releaseable objects (0x00854B40)
// ===========================================================================
// The container is {count at +4, array at +8}; each array entry is a pointer
// to a linked node {vtable, ..., next at +0x10, flag byte at +0x18}. Nodes
// with the flag byte set are destroyed through vtable slot 0 with the delete
// argument 1.
struct ListNode {
    void *vtable;                         // +0x00
    uint8_t pad04[0x0C];
    ListNode *next;                       // +0x10
    uint8_t flagged;                      // +0x18
};
struct ObjectList {
    uint8_t pad00[4];
    uint32_t count;                       // +0x04
    void *entries;                        // +0x08
};
// @lift 00854B40
// @this none   (the container is [ebp+8])
// @branches 5
// @indirect 1
void DestroyObjectList(ObjectList *list)
{
    for (uint32_t i = 0; i < list->count; ++i) {       // +0x04
        ListNode *node = static_cast<ListNode **>(list->entries)[i]; // +0x08
        if (node == nullptr)
            continue;
        do {
            uint8_t flagged = node->flagged;           // +0x18
            ListNode *next = node->next;              // +0x10
            if (flagged != 0)
                VCallDelete(node, 0);         // deleting dtor
            node = next;
        } while (node != nullptr);
    }
}
// ===========================================================================
// LogBasic vtable bodies
// ===========================================================================
// 0x00868CB0 - destructor body without the delete flag (this in ECX).
// @lift 00868CB0
// @this ecx
// @class LogBasic
// @branches 0
// @indirect 1
// @delegated 0x08 (mutex.handle inside the inlined Mutex destructor)
// @extra 0x04 (the source names `mutex`; the lift's access is its +0x08 handle)
LogBasic::~LogBasic()
{
    vtable = g_vtableLogBasic;                 // +0x00, 0x00A11DF4
    *(void **)&mutex = g_vtableMutex;          // 0x00A111E8
    CloseHandle(mutex.handle);                // +0x08, 0x009431A4
}
// 0x00868C70 - scalar deleting destructor (slot 0). Runs the destructor
// body inline, then frees the object when the delete flag is set. ABI:
// this in ECX, flag on the stack (ret 4).
// @lift 00868C70
// @this esi   (esi = ecx at entry)
// @class LogBasic
// @branches 1
// @indirect 2
// @delegated 0x08 (mutex.handle inside the inlined Mutex destructor)
// @extra 0x04 (the source names `mutex`; the lift's access is its +0x08 handle)
void *LogBasicScalarDelete(LogBasic *self, int flags)
{
    self->vtable = g_vtableLogBasic;           // +0x00, 0x00A11DF4
    *(void **)&self->mutex = g_vtableMutex;    // 0x00A111E8
    CloseHandle(self->mutex.handle);           // +0x08
    if ((flags & 1) != 0) {
        --g_liveBlockCount;
        GameFreeNoCount(self);
    }
    return self;
}
    }
}
