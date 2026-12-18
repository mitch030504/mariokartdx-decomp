// ---------------------------------------------------------------------------
// shared_file_resource_cont2.h - continuation of the `clSharedFileResource`
// group: the registry-acquire body 0x0084AD00 and the full layout of the
// object it works on.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/shared_file_resource.h"
#include "mkdx/core/HandleBase.h"   // GuestString

namespace mkdx {

// Full view of the object whose vtable is 0x00A11D9C. shared_file_resource.h
// declares only the vtable slots and the first fields; this view adds the
// registry members 0x0084AD00 works on.
//
// +0x04 is one dword that two different methods read differently: Check4
// (0x00868C10) writes its first byte as a flag, 0x0084AD00 compares the whole
// dword with a registry node pointer (end sentinel). Both views are kept.
class clSharedFileResourceFull : public clSharedFileResource {
public:
    // 0x0084AD00 - registry acquire: this in ECX, `name` in EDX, `out` at
    // [ebp+8]. Returns true when *out was filled.
    bool Acquire(const char *name, void **out);

    u32 field04End;            // +0x04  registry end sentinel (byte flag for Check4)
    u8 pad08[8];
    u32 field10;               // +0x10  live entry counter
    u32 field14;               // +0x14  registry container (only taken by lea)
    void *field18;             // +0x18  lock
};

// One 0x34-byte registry entry allocated by 0x0084AD00. The key is the
// std::string at +0x0C (buffer +0x0C, size +0x1C, capacity +0x20), the payload
// is +0x28, the use count +0x2C and the state +0x30 (6 = live).
class SharedFileEntry {
public:
    void *vtable;              // +0x00
    u32 entryFlag04;           // +0x04
    u32 entryKind08;           // +0x08
    GuestString key;           // +0x0C
    u32 field24;               // +0x24
    u32 payload28;             // +0x28
    u32 useCount2C;            // +0x2C
    u32 state30;               // +0x30
};

// Registry helpers called by 0x0084AD00. Names are from the call shape; the
// symbol map has no entry for them.
SharedFileEntry *SharedFileMapLowerBound(clSharedFileResourceFull *self,
                                         GuestString *key);        // 0x0084ABA0
s32 GuestStringCompare(const char *a, const char *b, u32 count);    // 0x00429D30
void StringHelper404CA0(GuestString *self, u32 value);              // 0x00404CA0
void StdStringDtor(GuestString *string);                            // 0x00404710
void *SharedFileMapInsert(SharedFileEntry *node);                   // 0x0084B640

// IAT slots used by 0x0084AD00 (function pointers, not code).
extern void (*g_iat9431C0)(void *lock, int timeout);   // 0x009431C0
extern void (*g_iat943180)(void *lock);                // 0x00943180

} // namespace mkdx
