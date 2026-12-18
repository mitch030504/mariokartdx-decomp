// ---------------------------------------------------------------------------
// shared_file_resource.h - the `clSharedFileResource` group: a shared file
// resource whose vtable is 0x00A11D9C.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
class clSharedFileResource;
// Shared file resource (RTTI vtable 0x00A11D9C): a vtable pointer, a byte
// flag at +0x04 and an owned sub-object at +0x08.
class clSharedFileResource {
public:
    void *Release(bool deleting);          // 0x00868BC0 (vtable slot 0)
    bool IsFlagClear();                    // 0x00868C00 (vtable slot 8)
    void Forward3(void *arg);               // 0x00868B10 (vtable slot 3)
    bool Check4(void *arg, u8 mode);        // 0x00868C10 (vtable slot 4)

    void *vtable;                          // +0x00
    u8 field04;                            // +0x04
    u8 pad05[3];
    void *field08;                         // +0x08
    u32 field10;                           // +0x10 live-entry counter
    u8 pad14[4];                           // +0x14
    void *mutex18;                         // +0x18 guarding mutex
    bool Acquire(const char*, void**); // recovered from shared_file_resource.cpp
    void VSlot7(s32 value);                 // vtable slot 7 (+0x1C)  // recovered from batch variant
};
// 0x008494D0 - worker-thread teardown (repo symbol map).
void WorkerThreadTeardown(void *object);
// 0x00849560 - BinProcesser vtable init (repo symbol map).
void *BinProcesserVtableInit(void *object, void *callback);
// 0x00849420 - CRT file helper (repo symbol map: uses_crt_00849420).
void *CrtFileHelper();
// Entry stored in the shared-resource map (the value half of the map node).
class SharedResourceEntry {
public:
    clSharedFileResource *resource;  // +0x00  the shared object
    u32 refCount;                    // +0x04  users of the entry
    u32 state;                       // +0x08  entry state code
};
// Map node: MSVC tree node {left, parent, right} followed by
// std::string key (0x1C bytes) and the entry. Key buffer at +0x0C, size at
// +0x1C, capacity at +0x20; entry at +0x28.
class SharedResourceMapNode {
public:
    u8 pad00[0x0C];
    u8 keyString[0x1C];             // +0x0C  std::string key
    SharedResourceEntry entry;     // +0x28
};
// Guest imports used through their IAT slots by 0x0084AD00.
void *WaitForSingleObject(void *handle, u32 milliseconds);  // 0x009431C0
bool ReleaseMutex(void *handle);                            // 0x00943180
// 0x0084ABA0 - map lookup on the tree at +0x14; returns the candidate node
// or the head. (The symbol map calls it a constructor; it is called with
// `this` and the key string and its result is compared with [this+4].)
void *FindNodeByKey(void *key);
// 0x0084B640 - map insert for the key; returns the address of the entry.
void *InsertNodeForKey(void *key);
// 0x00404CA0 - std::string assignment/clear helper (sets capacity to 0xF).
void StdStringAssignHelper(void *dst, const char *text);
// 0x00429D30 - string compare of at most n bytes; the two strings arrive in
// ECX/EDX and the length is pushed.
int StringCompareN(const char *a, const char *b, u32 n);
// 0x00404710 - MSVC10 std::string destructor / storage release.
void StdStringDtor(void *str);
}
