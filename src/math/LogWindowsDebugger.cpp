// ---------------------------------------------------------------------------
// LogWindowsDebugger.cpp - xelib::LogWindowsDebugger (vtable 0x00A11D64)
//
// Group LogWindowsDebugger (4 functions): 00866BF0 deleting dtor,
// 00866C70 narrow output (slot 4), 00866D30 wide output (slot 3),
// 00868CD0 LogBasic::Flush.
// ---------------------------------------------------------------------------
#include "LogBasic.h"
namespace mkdx {
    namespace xelib {
// Format prefixes read from the PE:
//   0x00A11CD8 "*%s* %s"      0x00A11CE0 "*%s* %s\n"
//   0x00A11CEC "*USR %u* %s"  0x00A11CF8 "*USR %u* %s\n"
// and the wide counterparts at 0x00A11D08/18/2C/44.
extern const char kFmtA[];        // 0x00A11CD8
extern const char kFmtB[];        // 0x00A11CE0
extern const char kFmtC[];        // 0x00A11CEC
extern const char kFmtD[];        // 0x00A11CF8
extern const wchar_t kFmtWA[];    // 0x00A11D08
extern const wchar_t kFmtWB[];    // 0x00A11D18
extern const wchar_t kFmtWC[];    // 0x00A11D2C
extern const wchar_t kFmtWD[];    // 0x00A11D44
// Level-name tables. PE evidence (notes/pe_read.py):
//   0x00A5C360: { "DBG", "ERR", "WRN", "INF", "D", "E", "W", "I" } and then
//               unrelated .rdata (a CRC32 table starts at +0x54), so the
//               guest's `level < 100` bound is not backed by the data.
//   0x00A5C370: 0xA5C360 + 0x10, i.e. it starts at "D"; the entries stay
//               narrow-string pointers even though the wide writer uses them.
const char *const g_logLevelNameA[100] = {
    "DBG", "ERR", "WRN", "INF", "D", "E", "W", "I",
};
const wchar_t *const g_logLevelNameW[100] = {};
// Debug output sink ([0x00EC5104], vtable 0x00A13ADC = {0x00873460,
// 0x00831130, 0x00831130}) writers.
int32_t DebugOutputWriteA(void *self, const char *fmt, uint32_t level,
                         const char *text);      // 0x00873420
int32_t DebugOutputWriteW(void *self, const wchar_t *fmt, uint32_t level,
                         const wchar_t *text);   // 0x00873440
void Fn942D50();                                  // 0x00942D50  atexit hook
// ===========================================================================
// Deleting destructor (slot 0)
// ===========================================================================
// The plain destructor body (inlined in the deleting form): Flush, restore
// the LogBasic vtable, then destroy the mutex member.
LogWindowsDebugger::~LogWindowsDebugger()
{
    Flush();                                     // 0x00868CD0
    vtable = g_vtableLogBasic;                   // +0x00, 0x00A11DF4
    mutex.~Mutex();                              // vtable 0x00A111E8 + CloseHandle
}
// 0x00866BF0 - flushes, runs the destructor, then frees the object when the
// delete flag is set. ABI: this in ECX, flag on the stack (ret 4).
// @lift 00866BF0
// @this esi   (esi = ecx at entry)
// @class LogWindowsDebugger
// @branches 1
// @indirect 2
// @delegated 0x08 (mutex.handle inside the inlined Mutex destructor)
// @extra 0x04 (the source names `mutex`; the lift's access is its +0x08 handle)
void *LogWindowsDebuggerScalarDelete(LogWindowsDebugger *self, int flags)
{
    self->vtable = g_vtableLogWinDebugger;        // +0x00, 0x00A11D64
    self->Flush();                               // 0x00868CD0
    self->vtable = g_vtableLogBasic;              // +0x00, 0x00A11DF4
    *(void **)&self->mutex = g_vtableMutex;       // 0x00A111E8
    CloseHandle(self->mutex.handle);              // +0x08, 0x009431A4
    if ((flags & 1) != 0) {
        --g_liveBlockCount;
        GameFreeNoCount(self);
    }
    return self;
}
// ===========================================================================
// Output slots
// ===========================================================================
// 0x00866C70 - narrow output (slot 4): "level-name: text" to the debug sink.
// ABI: args (uint16 level, const char *text, int length); returns true.
// Level < 100 indexes the level-name table; a trailing '\n' selects the
// newline format prefix.
// @lift 00866C70
// @this none   (the sink is [0x00EC5104], not a this register)
// @branches 5
// @indirect 0
bool LogWindowsDebugger::OutputA(int level, const char *text, int length)
{
    if (static_cast<uint16_t>(level) < 0x64) {
        const char *prefix = (text[length - 1] == '\n') ? kFmtA : kFmtB;
        if ((g_debugOutputInit & 1) == 0) {
            g_debugOutputInit |= 1;               // 0x00EC51DC
            g_debugOutputState = 0;               // 0x00EC5108
            g_debugOutputObject = (void *)0x00A13ADC; // 0x00EC5104
            FsRegisterFunction(Fn942D50);         // 0x008C6AED
        }
        DebugOutputWriteA(&g_debugOutputObject, prefix,
                          (uint32_t)(uintptr_t)g_logLevelNameA[level], text);
    } else {
        const char *prefix = (text[length - 1] == '\n') ? kFmtC : kFmtD;
        if ((g_debugOutputInit & 1) == 0) {
            g_debugOutputInit |= 1;
            g_debugOutputState = 0;
            g_debugOutputObject = (void *)0x00A13ADC;
            FsRegisterFunction(Fn942D50);
        }
        DebugOutputWriteA(&g_debugOutputObject, prefix, (uint32_t)level, text);
    }
    return true;                                  // mov al, 1
}
// 0x00866D30 - wide output (slot 3), same shape as OutputA over the wide
// format prefixes; the level-name argument is still the narrow table entry.
// @lift 00866D30
// @this none
// @branches 5
// @indirect 0
bool LogWindowsDebugger::OutputW(int level, const wchar_t *text, int length)
{
    if (static_cast<uint16_t>(level) < 0x64) {
        const wchar_t *prefix = (text[length - 1] == L'\n') ? kFmtWA : kFmtWB;
        if ((g_debugOutputInit & 1) == 0) {
            g_debugOutputInit |= 1;
            g_debugOutputState = 0;
            g_debugOutputObject = (void *)0x00A13ADC;
            FsRegisterFunction(Fn942D50);
        }
        DebugOutputWriteW(&g_debugOutputObject, prefix,
                          (uint32_t)(uintptr_t)g_logLevelNameW[level], text);
    } else {
        const wchar_t *prefix = (text[length - 1] == L'\n') ? kFmtWC : kFmtWD;
        if ((g_debugOutputInit & 1) == 0) {
            g_debugOutputInit |= 1;
            g_debugOutputState = 0;
            g_debugOutputObject = (void *)0x00A13ADC;
            FsRegisterFunction(Fn942D50);
        }
        DebugOutputWriteW(&g_debugOutputObject, prefix, (uint32_t)level, text);
    }
    return true;
}
// ===========================================================================
// LogBasic::Flush (0x00868CD0)
// ===========================================================================
// Locks the mutex, drains at most one pending record, unlocks. The record is
// consumed through vtable slot 2; the pending byte is cleared only when the
// slot reports success. Returns whether a record was consumed.
// @lift 00868CD0
// @this esi
// @class LogBasic
// @branches 2
// @indirect 4
// @delegated 0x08 (mutex.handle inside the inlined Mutex methods)
// @extra 0x04 (the source names `mutex`; the lift's accesses are its +0x08 handle)
bool FlushImpl(LogBasic *self)
{
    void **vtable = static_cast<void **>(self->vtable); // +0x00
    WaitForSingleObject(self->mutex.handle, 0xFFFFFFFF);  // 0x009431C0
    if (self->pending == 0) {
        ReleaseMutex(self->mutex.handle);                  // 0x00943180
        return false;
    }
    bool consumed = reinterpret_cast<bool (*)(void *)>(vtable[2])(self); // vtable slot 2
    if (!consumed) {
        ReleaseMutex(self->mutex.handle);
        return false;
    }
    self->pending = 0;
    ReleaseMutex(self->mutex.handle);
    return true;
}
void LogBasic::Flush() { (void)FlushImpl(this); }   // 0x00868CD0
    }
}
