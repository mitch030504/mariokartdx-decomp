// ---------------------------------------------------------------------------
// LogBasic.h - xelib logging core: LogBasic, LogWindowsDebugger, log globals
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Source : lifted bodies in games/mariokartdx/generated/recomp_funcs_*.c,
//          the type corpus (mkdx_types.h: mkdx_xelib_log_basic,
//          mkdx_xelib_log_windows_debugger) and the import table
//          (docs/validation/C12/imports.tsv).
//
// Layout comments (+0xNN) are guest byte offsets.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>
#include "runtime_support.h"

namespace mkdx {
namespace xelib {

class LogWindowsDebugger;

// Installed vtable addresses (guest .rdata).
extern void *const g_vtableLogBasic;          // 0x00A11DF4
extern void *const g_vtableLogWinDebugger;    // 0x00A11D64
extern void *const g_vtableMutex;             // 0x00A111E8

// ---------------------------------------------------------------------------
// Logging globals
// ---------------------------------------------------------------------------
extern void *g_logInitMutex;          // 0x00EAEF5C  HANDLE created by CreateMutexW
extern void *g_logFileName;            // 0x00EAEF58  GuestString* (module log path)
extern uint8_t g_logInitFlag;          // 0x00EC5124  set while the log system boots
extern int32_t g_logSubsystemInit;     // 0x00EC3858  bit 0: debugger object created
extern LogWindowsDebugger *g_logDebugger; // 0x00EC3860
extern int32_t g_debugOutputInit;      // 0x00EC51DC  bit 0: debug output registered
extern void *g_debugOutputObject;      // 0x00EC5104  vtable 0x00A13ADC
extern uint8_t g_debugOutputState;     // 0x00EC5108
extern uint8_t g_shutdownFlag;         // 0x00EAEF4A  set to 1 at the end of teardown
extern void *g_objEAD0AC;              // 0x00EAD0AC  zeroed at the end of teardown

// Globals released by the logging teardown (0x007702E0 / 0x00770970). The
// role of each is not established beyond "released here"; the release
// mechanism is in the comment.
extern void *g_objEED0;      // 0x00EAEED0  vtable slot 0 (flag byte +0x18 set first)
extern void *g_objEC3834;    // 0x00EC3834  vtable slot 0 at [obj+4]
extern void *g_objEC3758;    // 0x00EC3758  vtable slot 0; +0x308 byte set
extern void *g_objEEC4;      // 0x00EAEEC4  {inner} both freed
extern void *g_sceneManager; // 0x00EAEE6C  clSceneManager (pilot)
extern void *g_objEAEE70;    // 0x00EAEE70  vtable slot 0
extern void *g_objEAEEB8;    // 0x00EAEEB8  freed
extern void *g_objEAEE5C;    // 0x00EAEE5C  released via 0x0069EA20, freed
extern void *g_objEAED9C;    // 0x00EAED9C  released via 0x00625A00
extern void *g_objEAEDA0;    // 0x00EAEDA0  freed
extern void *g_objEAEDA4;    // 0x00EAEDA4  released via 0x00625A60, freed
extern void *g_objEC2A40;    // 0x00EC2A40  released via 0x007721A0
extern void *g_objEC387C;    // 0x00EC387C  released via 0x0076ED40, freed
extern void *g_objEC2A34;    // 0x00EC2A34  inner vtable slot 0
extern void *g_objEC29F4;    // 0x00EC29F4  inner vtable slot 3
extern void *g_objEC372C;    // 0x00EC372C  inner slots 2 then 0, freed
extern void *g_objEC3744;    // 0x00EC3744  inner vtable slot 0
extern void *g_objEC29C8;    // 0x00EC29C8  released via 0x00772030; +0x35/+3 bytes tested
extern void *g_objEC2A04;    // 0x00EC2A04  released via 0x00772150; inner +0xCDC tested
extern void *g_objEC2A10;    // 0x00EC2A10  released via 0x00802900, freed
extern void *g_objEC29FC;    // 0x00EC29FC  OLE log sink (0x00401100)
extern void *g_objEC3880;    // 0x00EC3880  released via 0x007720C0
extern void *g_objEC3844;    // 0x00EC3844  vtable slot 0
extern void *g_objEC29F8;    // 0x00EC29F8  released via 0x00552E70, freed
extern void *g_taskManager;  // 0x00EC3740  xelib::clTaskManager (pilot)
extern void *g_stateGate;    // 0x00EC374C  (pilot)
extern void *g_netSyncObject; // 0x00EC3750 (pilot)
extern void *g_objEC375C;    // 0x00EC375C  vtable slot 0
extern void *g_objEAF49C;    // 0x00EAF49C  released via 0x00847280, freed
extern void *g_objEC29D4;    // 0x00EC29D4  inner released via 0x0084A630, freed
extern void *g_objEC29BC;    // 0x00EC29BC  vtable slot 0
extern void *g_objEC29C0;    // 0x00EC29C0  released via 0x008672F0
extern void *g_objEAF4DC;    // 0x00EAF4DC  released via 0x00873650, freed
extern void *g_objEAF4E0;    // 0x00EAF4E0  released via 0x00867330
extern void *g_objEAF4E4;    // 0x00EAF4E4  released via 0x008673B0
extern void *g_objEAEE7C;    // 0x00EAEE7C  vtable slot 0
extern void *g_objEAEEA4;    // 0x00EAEEA4  released via 0x00672F50, freed
extern void *g_objEAEE68;    // 0x00EAEE68  released via 0x00690C70/0x007728D0
extern void *g_objEAEE9C;    // 0x00EAEE9C  inner vtable slot 0
extern void *g_objEC29D0;    // 0x00EC29D0  inner freed, outer freed
extern void *g_objEC2A08;    // 0x00EC2A08  inner vtable slot 0
extern void *g_objEC3728;    // 0x00EC3728  released via 0x007721F0
extern void *g_objEC3738;    // 0x00EC3738  released via [0x00943730], freed
extern void *g_objEC3734;    // 0x00EC3734  inner vtable slot 0
extern void *g_objEC2A14;    // 0x00EC2A14  released via 0x0046C600, freed
extern void *g_objEC2A20;    // 0x00EC2A20  inner freed, outer freed
extern void *g_objEC2A24;    // 0x00EC2A24  inner via 0x0071E1C0, both freed
extern void *g_objEC2A28;    // 0x00EC2A28  inner vtable slot 0
extern void *g_objAAAC64;    // 0x00AAAC64  released via 0x0046A560
extern void *g_objEC2A0C;    // 0x00EC2A0C  released via 0x00463CE0, freed
extern void *g_objEC2A1C;    // 0x00EC2A1C  released via 0x00772070
extern void *g_objEC2A18;    // 0x00EC2A18  released via 0x0047E730, freed
extern void *g_objEC2A00;    // 0x00EC2A00  freed (after 0x009436D4 when [EC29C8+3])
extern void *g_objEC3730;    // 0x00EC3730  inner vtable slot 0
extern void *g_objAAAC3C;    // 0x00AAAC3C  released via 0x00772240
extern void *g_objEAEE7C_2;  // 0x00EAEE7C  (kept distinct from the teardown pass)
extern void *g_objEC29F0;    // 0x00EC29F0  inner vtable slot 0
extern void *g_objEC29EC;    // 0x00EC29EC  released via 0x00771FF0
extern void *g_objEAEF44;    // 0x00EAEF44  inner vtable slot 1

// ---------------------------------------------------------------------------
// xelib::NonCopyable - base of LogBasic (corpus mkdx_xelib_non_copyable)
// ---------------------------------------------------------------------------
class NonCopyable {
protected:
    NonCopyable() {}
    ~NonCopyable() {}
private:
    NonCopyable(const NonCopyable &);
    NonCopyable &operator=(const NonCopyable &);
};

// ---------------------------------------------------------------------------
// Mutex - embedded Win32 mutex subobject, vtable 0x00A111E8.
// ---------------------------------------------------------------------------
class Mutex {
public:
    Mutex();                          // 0x0084BCC0
    ~Mutex();                         // CloseHandle (0x009431A4)
    void Lock();                      // WaitForSingleObject(h, INFINITE)
    void Unlock();                    // ReleaseMutex(h)
    virtual void Slot0();             // vtable 0x00A111E8 (slot 0)

    void *handle;                     // +0x04  (object +0x00 is the vtable)
};

// ---------------------------------------------------------------------------
// xelib::LogBasic - vtable 0x00A11DF4, 5 slots, base NonCopyable.
// 0x10 bytes: vptr, mutex (+0x04), pending flag (+0x0C).
// ---------------------------------------------------------------------------
class LogBasic : public NonCopyable {
public:
    LogBasic() : pending(0) {}
    virtual ~LogBasic();              // 0x00868CB0 body, 0x00868C70 deleting

    void Flush();                     // 0x00868CD0  drains one queued record

    void *vtable;                     // +0x00  installed vtable
    Mutex mutex;                      // +0x04
    uint8_t pending;                  // +0x0C  a record is queued
};

void *LogBasicScalarDelete(LogBasic *self, int flags);  // 0x00868C70

// ---------------------------------------------------------------------------
// xelib::LogWindowsDebugger - vtable 0x00A11D64, 5 slots, base LogBasic.
// ---------------------------------------------------------------------------
class LogWindowsDebugger : public LogBasic {
public:
    LogWindowsDebugger() {}
    ~LogWindowsDebugger();            // 0x00866BF0 deleting dtor

    bool OutputA(int level, const char *text, int length);     // slot 4, 0x00866C70
    bool OutputW(int level, const wchar_t *text, int length);  // slot 3, 0x00866D30
};

void *LogWindowsDebuggerScalarDelete(LogWindowsDebugger *self, int flags); // 0x00866BF0

// ---------------------------------------------------------------------------
// External helpers referenced by name (VA in the comment). Each is declared
// here and resolved by VA in notes/externals.tsv; bodies are outside this
// batch. fn_<VA> means the role was not established.
// ---------------------------------------------------------------------------
void MutexConstruct(Mutex *m);                        // 0x0084BCC0
void Fn942600();                                      // 0x00942600  atexit hook
void Fn942D50();                                      // 0x00942D50  atexit hook
void Fn625D90();                                      // 0x00625D90  signal handler
void Fn9436D4();                                      // 0x009436D4  import slot call
void ReleaseMutexViaSlot(void *handle);                // 0x00943730  import slot call

void StringAssign(GuestString *self, const char *text, uint32_t len); // 0x00404BA0
void StringAppend(GuestString *self, const char *text, uint32_t len); // 0x00404690
void StringAppendChar(GuestString *self, char ch);                    // 0x004BBB80
void StringOp4285C0(GuestString *a, GuestString *b);                  // 0x004285C0
int32_t StringSearch47BCE0(GuestString *s, const char *set, int32_t n); // 0x0047BCE0
void StringSubstr47D450(GuestString *out, int32_t pos, int32_t n);    // 0x0047D450
void StringAssignRange4BC560(GuestString *self, const char *p, uint32_t n); // 0x004BC560

void FsRegisterFunction(void (*fn)());               // 0x008C6AED  _onexit/atexit
void StackProbe(uint32_t size);                      // 0x008C70A0  __chkstk
void BuildModulePath(GuestString *out);              // 0x00771F30
int32_t PathFindLast(GuestString *path, char sep);   // 0x00772B00
int32_t StringCompare(const GuestString *a, const GuestString *b); // 0x008B3B8E
void FormatString(GuestString *out, const char *fmt, ...);         // 0x008C6F7E
void ModuleNameGet(GuestString *out);                // 0x00806010
void SharedPtrCopy(void *dst, const void *src);      // 0x008B2F71
void *SharedPtrRelease(void *p);                     // 0x008B2F99

// Log object lifecycle helpers defined in this file set.
class StreamObject;
void InitializeLogSubsystem(const char *modulePath);  // 0x0076EEE0
bool ShutdownLogObjects();                            // 0x00867180
// 0x0076F845 is reached by a tail jump from 0x0076EEE0 and reads that
// function's frame; the shared slots are passed explicitly here.
void ReleaseLogDebugger(StreamObject *logger, GuestString *path);
void LogFlushHelper();                                // 0x007702E0
void LogChildInit();                                  // 0x00770970

} // namespace xelib
} // namespace mkdx
