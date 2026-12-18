// ---------------------------------------------------------------------------
// update.h - the `update` group: update-progress probes, the update-record
// constructor and the boot-limit asset loader.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Offsets are guest byte offsets, kept in comments as `// +0xNN`.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"   // shared GuestString view

namespace mkdx {

// Singleton reached at [0x00EC29F8] (file-save system). The batch already
// names [0x00EC29FC] g_amUpdater and [0x00EC337C] g_systemFieldC; those are
// referenced by address here to avoid two spellings of one global.
extern void *g_fileSaveSystem;  // 0x00EC29F8

// 0x00404BA0 - std::string::assign(const char*, size_t); destination in ECX.
void StringAssign(void *dst, const char *text, size_t length);
// 0x00852F20 - clFileSaveSystem update (repo symbol map).
void ClFileSaveSystemUpdate(void *result, void *saveSystem, void *stringA,
                            void *stringB, u32 argC, u32 one, u32 arg10);

// Progress object of 0x007B5DA0.
class UpdateProgress {
public:
    bool TestBit();            // 0x007B5DA0 (object in EAX)
    u8 pad000[0xF4];
    u32 *fieldF4;              // +0xF4
    u32 fieldF8;               // +0xF8
};

// amUpdater view for the gate at 0x00802C60 (the batch's amupdater.h owns the
// real class; this is only the two fields the gate reads).
class AmUpdaterGateView {
public:
    u8 active;                 // +0x00
    u8 pad01[3];
    void *field04;             // +0x04
};

// Result block written by the +0x24 slot of the gate target's vtable.
struct AmGateResult {
    u8 pad00[0x48];
    u32 field48;               // +0x48
    u8 pad4C[0x2C];
    u32 field78;               // +0x78
};

// Probe object shared by 0x004013E0 and 0x00803280.
class UpdateProbe {
public:
    u8 flag00;                 // +0x00
    u8 pad01[3];
    void *field04;             // +0x04
};

// Result block of the 0x004013E0 probe: four words at +0x3C..+0x42.
struct UpdateProbeResult {
    u8 pad00[0x3C];
    u16 word3C;                // +0x3C
    u16 word3E;                // +0x3E
    u16 word40;                // +0x40
    u16 word42;                // +0x42
};

bool UpdateApplyGate();                          // 0x00802C60
bool UpdateServerLeInstalled(UpdateProbe *probe); // 0x004013E0
bool UpdateCheckPredicate(UpdateProbe *probe);    // 0x00803280

// Progress display object of 0x007B5BD0.
class UpdateProgressDisplay {
public:
    void SetValue(u32 value);  // 0x007B5BD0 (object in EDI)
    u8 pad00[0xD8];
    GuestString nameD8;        // +0xD8
    u8 padF4[0x0C];
    u32 field100;              // +0x100
};

// 0x007B62C0 - formats the wide progress text (repo symbol map:
// helper_clTestModeMenuUpDateCheck); EDX = destination, stack = format, arg.
void FormatProgressText(void *dst, const void *format, u32 value);
// 0x004BAB10 - ASCII to fullwidth conversion in place; EDX = text, ESI = 4.
void AsciiToFullwidth(void *text, u32 mode);
// 0x0040FFC0 - STL string runtime helper (declared in Common.h as
// StringAssignEx; repeated here with the string view types).

// Update record constructed by 0x00711040.
class UpdateRecord {
public:
    void Construct();          // 0x00711040 (the record arrives in ESI)
    u32 magic;                 // +0x00
    u32 magic2;                // +0x04
    u32 field08;               // +0x08
    u32 field0C;               // +0x0C
    u8 buf10[0x80];            // +0x10
    u8 buf90[0x80];            // +0x90
    u32 words110[0x28];        // +0x110
    u32 field1B0;              // +0x1B0
    u32 field1B4;              // +0x1B4
    u8 buf1B8[0xF7];           // +0x1B8
};

// 0x004012F0 - allnet auth status predicate (repo symbol map).
bool AllnetAuthStatusPredicate(void *updater);
// Detail-strings object of 0x00803A30: twelve std::string fields starting at
// +0x1420 (0x1C bytes each).
class UpdateDetailStrings {
public:
    u8 pad000[0x1420];
    GuestString names[12];     // +0x1420
};

// 0x00401210 - Mucha auth-info retrieval helper (repo symbol map).
bool MuchaAuthInfoRetrieval(void *updater, void *out);
// 0x00803C50 - std::string helper (repo symbol map).
const char *StdStringHelper803C50();
// 0x00803CE0 - AmUpdater string field +0x30 getter (repo symbol map).
const char *AmUpdaterGetStringField30();
// 0x00803A30 - copies the twelve detail strings out of the auth-info block.
void UpdateDetailStringsCopy(UpdateDetailStrings *self);

} // namespace mkdx
