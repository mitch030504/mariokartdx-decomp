// ---------------------------------------------------------------------------
// runtime_support.h - the guest allocation/CRT conventions shared by B01-math
//
// The guest tracks every heap block in one live counter ([0x00EAF02C]); the
// pair "dec counter; call free" is written here as GameFree(), and the
// matching "operator new (0x00830CA0)" as GameNew(). Imported CRT functions
// are declared with the IAT slot that provides them.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>

namespace mkdx {

// Number of live heap blocks ([0x00EAF02C]). Every allocation increments it
// and every release decrements it right before free().
extern int32_t g_liveBlockCount;          // 0x00EAF02C

void *GameNew(uint32_t size);             // 0x00830CA0  operator new
void GameFree(void *block);              // 0x00943480  free, with the counter--
void GameFreeNoCount(void *block);        // 0x00943480  free, counter untouched

// Imported Win32/CRT functions used by this batch (IAT slot in the comment).
void CoUninitialize();                   // 0x0094386C
void CoTaskMemFree(void *p);              // 0x00943868
void *CreateMutexW(void *sa, int32_t owner, const wchar_t *name); // 0x00943184
int32_t GetLastError();                  // 0x009431DC
int32_t WaitForSingleObject(void *handle, uint32_t ms); // 0x009431C0
int32_t ReleaseMutex(void *handle);      // 0x00943180
int32_t CloseHandle(void *handle);       // 0x009431A4
int32_t MultiByteToWideChar(uint32_t cp, uint32_t flags, const char *src,
                           int32_t srcLen, wchar_t *dst, int32_t dstLen); // 0x009431EC
char *strncpy(char *dst, const char *src, size_t n);  // 0x00943470
int32_t wcstombs_s(size_t *converted, char *dst, size_t dstSize,
                   const wchar_t *src, size_t maxLen);  // 0x00943354
void *signal(int sig, void *handler);    // 0x00943338

// NOTE: 0x00A57ABC (__security_cookie) is read by the compiler's SEH
// prologue, not by the source logic, so it is deliberately not modelled.

// ---------------------------------------------------------------------------
// GuestString - the MSVC std::string layout the guest uses everywhere:
// 16-byte SSO buffer / heap pointer at +0x00, size at +0x10, capacity at
// +0x14. Capacity >= 0x10 means the bytes live on the heap.
// ---------------------------------------------------------------------------
struct GuestString {
    union Storage {
        char sso[16];
        char *heap;
    } storage;                            // +0x00
    uint32_t size;                        // +0x10
    uint32_t capacity;                    // +0x14

    bool hasHeapStorage() const { return capacity >= 0x10; }
    char *heapData() { return storage.heap; }
    const char *c_str() const { return capacity >= 0x10 ? storage.heap : storage.sso; }
    void reset()
    {
        capacity = 0xF;
        size = 0;
        storage.sso[0] = 0;
    }
};

} // namespace mkdx

namespace mkdx {

// Guest virtual dispatch through a raw object's vtable.
inline void VCall(void *object, int slot)
{
    typedef void (*Fn)(void *);
    Fn fn = reinterpret_cast<Fn>((*static_cast<void ***>(object))[slot]);
    fn(object);
}
inline void VCallDelete(void *object, int slot, int flag = 1)
{
    typedef void (*Fn)(void *, int);
    Fn fn = reinterpret_cast<Fn>((*static_cast<void ***>(object))[slot]);
    fn(object, flag);
}

} // namespace mkdx
