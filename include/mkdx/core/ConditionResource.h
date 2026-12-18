// ---------------------------------------------------------------------------
// ConditionResource.h - condition resource (vtable 0x00A143F0).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Source descriptor passed to ConditionResource::Rebuild (arg1 of
// 0x0088D500): a base pointer plus a count and an element stride.
class ConditionResourceSource {
public:
    u8 pad00[4];
    u32 count;                 // +0x04
    u32 stride;                // +0x08
    u8 *base;                  // +0x0C
};

// Element of the array at ConditionResource::array38 (8 bytes).
class ConditionElement {
public:
    u32 first;                 // +0x00
    u32 second;                // +0x04
};

class ConditionResource {
public:
    void *Release(bool deleting);      // 0x008831C0 (vtable slot 0, object in ECX)
    bool Rebuild(ConditionResourceSource *source);  // 0x0088D500 (vtable slot 5)
    void *vtable;                      // +0x00
    u8 pad04[0x28];
    u8 *base2C;                        // +0x2C  source base
    u32 stride30;                      // +0x30  source stride
    u32 count34;                       // +0x34  element count
    ConditionElement *array38;         // +0x38  owned element array
    u8 map3C[0x40];                    // +0x3C  map head used by 0x0088D750
};

// Guest imports used through their IAT slots by 0x0088D500.
int Sprintf(char *buf, const char *fmt, ...);     // 0x009434CC MSVCR100.dll!sprintf
int MessageBoxA(void *hwnd, const char *text, const char *caption, u32 type);  // 0x00943658
long ChangeDisplaySettingsW(void *mode, u32 flags);  // 0x0094365C

// 0x008831F0 - helper used only by ConditionResource methods (repo symbol
// map), stdcall with one argument.
void ConditionResourceHelper8831F0(void *self);

// Element constructor / cleanup pair used by the array in 0x0088D500.
void ConditionEntryCtor(void *element, void *context);   // 0x0088B8F0
void ConditionEntryCleanup(void *element);               // 0x00886CD0

// 0x008922C0 - ConditionResource helper: looks up the entry for a key.
// Register ABI in 0x0088D500: node in ESI, 3*key in ECX, table entry in EDI.
void *ConditionResourceLookup(void *node, u32 key, void *tableEntry);

// 0x0088D750 - map find-or-insert returning the mapped slot; the key
// is an element address.
void *ConditionMapGetSlot(void *map, void *key);

} // namespace mkdx
