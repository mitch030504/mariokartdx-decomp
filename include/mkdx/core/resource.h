// ---------------------------------------------------------------------------
// resource.h - the `resource` group: resource-host readiness, block release
// and the file opener that prefixes the data base path.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"   // shared GuestString view

namespace mkdx {

// Resource host of 0x004032B0: +0x58 is the resource object whose +0x20 slot
// is called with ECX = &field58.
class ResourceHost {
public:
    bool IsReady(void *arg);   // 0x004032B0 (this in ECX)
    u8 pad00[0x58];
    void *field58;             // +0x58
};

// Resource block released by 0x007395D0: five owned slots at +0x04, one
// refcounted entry at +0x00, and the array at +0x1C/+0x24.
class ResourceBlock {
public:
    void Release();            // 0x007395D0 (the block arrives in EDI)
    void *field00;             // +0x00
    void *slots[5];            // +0x04
    void *field1C;             // +0x1C  array base
    u8 pad20[4];
    u32 field24;               // +0x24  array count
};

// File opener of 0x00806010 (repo symbol map: file_open_with_base_path):
// builds a std::string from the data base path and hands it to 0x00485DD0.
class FilePathOpener {
public:
    void *Open();              // 0x00806010 (this in ECX)
};

// Runtime-filled data base path ("Data/" prefix) - repo symbol map:
// g_data_base_path at 0x00EAF130.
extern char g_data_base_path[];  // 0x00EAF130

// 0x00485DD0 - clFileSaveSystem helper (repo symbol map).
void ClFileSaveSystemHelper485DD0(void *arg, void *string);

// 0x00806010 - builds `dst` from the data base path and `basePath`
// (repo symbol map: file_open_with_base_path; destination in ECX).
void BuildAssetPath(GuestString *dst, const char *basePath);
// 0x004601E0 - string-keyed container lookup (key on the stack, owner in EDX).
u8 MapFindString(void *container, void *owner, GuestString *key);

// Asset record of 0x00433E10: the loaded file block at +0x44, a 6-dword
// header copied out of it at +0x2C..+0x40 and a running size at +0x48.
class AssetLookup {
public:
    bool LookupOrOpen(const char *name);  // 0x00433E10 (object in ESI)
    u8 pad00[0x2C];
    void *field2C;             // +0x2C
    void *field30;             // +0x30
    void *field34;             // +0x34
    void *field38;             // +0x38
    void *field3C;             // +0x3C
    void *field40;             // +0x40
    void *field44;             // +0x44  loaded file block
    u32 field48;               // +0x48
};

} // namespace mkdx
